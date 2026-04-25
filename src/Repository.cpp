#include "Repository.h"

#include "Snapshot.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iomanip>
#include <random>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace {

std::string nowAsString() {
    const auto now = std::chrono::system_clock::now();
    const auto tt = std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &tt);
#else
    localtime_r(&tt, &localTime);
#endif

    std::ostringstream oss;
    oss << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string generateCommitHash(const std::string& message) {
    static std::random_device rd;
    static std::mt19937_64 gen(rd());
    static std::uniform_int_distribution<std::uint64_t> dist;

    const std::string seed = message + nowAsString() + std::to_string(dist(gen));
    const std::size_t hash = std::hash<std::string>{}(seed);

    std::ostringstream oss;
    oss << std::hex << hash;
    return oss.str();
}

bool isInVcsDir(const std::filesystem::path& projectRoot, const std::filesystem::path& candidate) {
    const auto vcsPath = (projectRoot / ".vcs-lite").lexically_normal();
    const auto normalized = candidate.lexically_normal();

    const std::string vcs = vcsPath.generic_string();
    const std::string full = normalized.generic_string();

    if (full == vcs) {
        return true;
    }

    return full.rfind(vcs + "/", 0) == 0;
}

std::unordered_map<std::string, std::string> collectHashes(
    const std::string& rootPath,
    const StorageManager& storage,
    bool skipVcs
) {
    std::unordered_map<std::string, std::string> result;
    const std::filesystem::path root(rootPath);

    if (!std::filesystem::exists(root)) {
        return result;
    }

    for (const auto& entry : std::filesystem::recursive_directory_iterator(root)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        if (skipVcs && isInVcsDir(root, entry.path())) {
            continue;
        }

        const std::string relative = std::filesystem::relative(entry.path(), root).generic_string();
        result[relative] = storage.getFileHash(relative);
    }

    return result;
}

} // namespace

Repository::Repository(std::string path)
    : path(std::move(path)), vcsDir(".vcs-lite"), storage(this->path) {
    refreshHead();
}

void Repository::init() {
    if (isInitialized()) {
        throw std::runtime_error("Repository is already initialized.");
    }

    storage.createDirectory(vcsDir);
    storage.createDirectory(commitsDir());
    storage.createDirectory(snapshotsDir());
    storage.writeFile(headPath(), "");

    refreshHead();
}

std::string Repository::commit(const std::string& message) {
    if (message.empty()) {
        throw std::runtime_error("Commit message cannot be empty.");
    }

    if (!head.empty() && status().empty()) {
        return {};
    }

    const std::string hash = generateCommitHash(message);
    const std::string timestamp = nowAsString();

    storage.createDirectory(snapshotPath(hash));

    const std::filesystem::path root(path);
    const std::filesystem::path snapshotRoot(path + "/" + snapshotPath(hash));

    for (const auto& entry : std::filesystem::recursive_directory_iterator(root)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        if (isInVcsDir(root, entry.path())) {
            continue;
        }

        const std::string relative = std::filesystem::relative(entry.path(), root).generic_string();
        storage.copyFile(relative, (std::filesystem::path(snapshotPath(hash)) / relative).generic_string());
    }

    Commit newCommit(hash, timestamp, message, head);
    newCommit.save(storage);

    storage.writeFile(headPath(), hash);
    head = hash;

    Snapshot snapshot(hash);
    snapshot.create(path, storage);

    return hash;
}

std::vector<Commit> Repository::log() const {
    std::vector<Commit> commits;

    const std::filesystem::path commitsPath(path + "/" + commitsDir());
    if (!std::filesystem::exists(commitsPath)) {
        return commits;
    }

    for (const auto& entry : std::filesystem::directory_iterator(commitsPath)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        if (entry.path().extension() != ".meta") {
            continue;
        }

        const std::string hash = entry.path().stem().string();
        commits.push_back(Commit::load(storage, hash));
    }

    std::sort(commits.begin(), commits.end(), [](const Commit& left, const Commit& right) {
        return left.getTimestamp() > right.getTimestamp();
    });

    return commits;
}

void Repository::checkout(const std::string& commitHash) {
    const std::string targetSnapshot = snapshotPath(commitHash);
    if (!storage.fileExists(targetSnapshot)) {
        throw std::runtime_error("Commit hash does not exist: " + commitHash);
    }

    Snapshot snapshot(commitHash);
    snapshot.restore(path, storage);

    storage.writeFile(headPath(), commitHash);
    head = commitHash;
}

std::vector<FileStatus> Repository::status() const {
    std::vector<FileStatus> result;

    const auto current = collectHashes(path, storage, true);

    if (head.empty()) {
        for (const auto& item : current) {
            result.emplace_back(item.first, "untracked");
        }

        std::sort(result.begin(), result.end(), [](const FileStatus& left, const FileStatus& right) {
            return left.getFilePath() < right.getFilePath();
        });
        return result;
    }

    StorageManager headStorage(path + "/" + snapshotPath(head));
    const auto previous = collectHashes(path + "/" + snapshotPath(head), headStorage, false);

    for (const auto& file : current) {
        const auto it = previous.find(file.first);
        if (it == previous.end()) {
            result.emplace_back(file.first, "untracked");
        } else if (it->second != file.second) {
            result.emplace_back(file.first, "modified");
        }
    }

    for (const auto& file : previous) {
        if (current.find(file.first) == current.end()) {
            result.emplace_back(file.first, "deleted");
        }
    }

    std::sort(result.begin(), result.end(), [](const FileStatus& left, const FileStatus& right) {
        return left.getFilePath() < right.getFilePath();
    });

    return result;
}

bool Repository::isInitialized() const {
    return storage.fileExists(vcsDir);
}

std::string Repository::headPath() const {
    return vcsDir + "/HEAD";
}

std::string Repository::commitsDir() const {
    return vcsDir + "/commits";
}

std::string Repository::snapshotsDir() const {
    return vcsDir + "/snapshots";
}

std::string Repository::snapshotPath(const std::string& commitHash) const {
    return snapshotsDir() + "/" + commitHash;
}

void Repository::refreshHead() {
    if (!storage.fileExists(headPath())) {
        head.clear();
        return;
    }

    head = storage.readFile(headPath());
    while (!head.empty() && (head.back() == '\n' || head.back() == '\r')) {
        head.pop_back();
    }
}
