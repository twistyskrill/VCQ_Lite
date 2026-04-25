#include "Snapshot.h"

#include "StorageManager.h"

#include <filesystem>

Snapshot::Snapshot() = default;

Snapshot::Snapshot(std::string commitHash)
    : commitHash_(std::move(commitHash)) {}

void Snapshot::create(const std::string& workingDir, const StorageManager& storage) {
    files_.clear();

    const std::filesystem::path root(workingDir);
    const std::filesystem::path vcsPath = root / ".vcs-lite";

    for (const auto& entry : std::filesystem::recursive_directory_iterator(root)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        const auto absolute = entry.path();
        if (absolute.string().rfind(vcsPath.string(), 0) == 0) {
            continue;
        }

        const auto relative = std::filesystem::relative(absolute, root).generic_string();
        files_[relative] = storage.getFileHash(relative);
    }
}

void Snapshot::restore(const std::string& workingDir, const StorageManager& storage) const {
    const std::filesystem::path root(workingDir);
    const std::filesystem::path snapshotRoot = root / ".vcs-lite" / "snapshots" / commitHash_;

    for (const auto& entry : std::filesystem::directory_iterator(root)) {
        if (entry.path().filename() == ".vcs-lite") {
            continue;
        }
        std::filesystem::remove_all(entry.path());
    }

    if (!std::filesystem::exists(snapshotRoot)) {
        return;
    }

    for (const auto& entry : std::filesystem::recursive_directory_iterator(snapshotRoot)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        const auto relative = std::filesystem::relative(entry.path(), snapshotRoot).generic_string();
        storage.copyFile(
            (std::filesystem::path(".vcs-lite") / "snapshots" / commitHash_ / relative).generic_string(),
            relative
        );
    }
}

void Snapshot::setCommitHash(const std::string& commitHash) {
    commitHash_ = commitHash;
}

const std::map<std::string, std::string>& Snapshot::files() const {
    return files_;
}
