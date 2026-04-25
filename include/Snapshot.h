#ifndef SNAPSHOT_H
#define SNAPSHOT_H

#include <map>
#include <string>

class StorageManager;

class Snapshot {
public:
    Snapshot();
    explicit Snapshot(std::string commitHash);

    void create(const std::string& workingDir, const StorageManager& storage);
    void restore(const std::string& workingDir, const StorageManager& storage) const;

    void setCommitHash(const std::string& commitHash);
    const std::map<std::string, std::string>& files() const;

private:
    std::map<std::string, std::string> files_;
    std::string commitHash_;
};

#endif // SNAPSHOT_H
