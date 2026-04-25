#ifndef REPOSITORY_H
#define REPOSITORY_H

#include "Commit.h"
#include "FileStatus.h"
#include "StorageManager.h"

#include <string>
#include <vector>

class Repository {
public:
    explicit Repository(std::string path);

    void init();
    std::string commit(const std::string& message);
    std::vector<Commit> log() const;
    void checkout(const std::string& commitHash);
    std::vector<FileStatus> status() const;
    bool isInitialized() const;

private:
    std::string path;
    std::string vcsDir;
    std::string head;
    StorageManager storage;

    std::string headPath() const;
    std::string commitsDir() const;
    std::string snapshotsDir() const;
    std::string snapshotPath(const std::string& commitHash) const;

    void refreshHead();
};

#endif // REPOSITORY_H
