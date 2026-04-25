#include "Commit.h"

#include "StorageManager.h"

#include <sstream>
#include <stdexcept>

namespace {

std::string commitMetaPath(const std::string& hash) {
    return ".vcs-lite/commits/" + hash + ".meta";
}

std::string extractValue(const std::string& text, const std::string& key) {
    const std::string prefix = key + "=";
    std::istringstream stream(text);
    std::string line;

    while (std::getline(stream, line)) {
        if (line.rfind(prefix, 0) == 0) {
            return line.substr(prefix.size());
        }
    }

    return {};
}

} // namespace

Commit::Commit() = default;

Commit::Commit(std::string hash, std::string timestamp, std::string message, std::string parentHash)
    : hash_(std::move(hash)),
      timestamp_(std::move(timestamp)),
      message_(std::move(message)),
      parentHash_(std::move(parentHash)) {}

void Commit::save(const StorageManager& storage) const {
    if (hash_.empty()) {
        throw std::runtime_error("Commit hash cannot be empty.");
    }

    std::ostringstream content;
    content << "hash=" << hash_ << '\n';
    content << "timestamp=" << timestamp_ << '\n';
    content << "message=" << message_ << '\n';
    content << "parent=" << parentHash_ << '\n';

    storage.writeFile(commitMetaPath(hash_), content.str());
}

Commit Commit::load(const StorageManager& storage, const std::string& hash) {
    const std::string raw = storage.readFile(commitMetaPath(hash));

    Commit commit;
    commit.hash_ = extractValue(raw, "hash");
    commit.timestamp_ = extractValue(raw, "timestamp");
    commit.message_ = extractValue(raw, "message");
    commit.parentHash_ = extractValue(raw, "parent");

    if (commit.hash_.empty()) {
        throw std::runtime_error("Invalid commit metadata for hash: " + hash);
    }

    return commit;
}

const std::string& Commit::getHash() const {
    return hash_;
}

const std::string& Commit::getTimestamp() const {
    return timestamp_;
}

const std::string& Commit::getMessage() const {
    return message_;
}

const std::string& Commit::getParentHash() const {
    return parentHash_;
}
