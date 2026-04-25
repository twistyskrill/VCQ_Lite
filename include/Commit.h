#ifndef COMMIT_H
#define COMMIT_H

#include <string>

class StorageManager;

class Commit {
public:
    Commit();
    Commit(std::string hash, std::string timestamp, std::string message, std::string parentHash);

    void save(const StorageManager& storage) const;
    static Commit load(const StorageManager& storage, const std::string& hash);

    const std::string& getHash() const;
    const std::string& getTimestamp() const;
    const std::string& getMessage() const;
    const std::string& getParentHash() const;

private:
    std::string hash_;
    std::string timestamp_;
    std::string message_;
    std::string parentHash_;
};

#endif // COMMIT_H
