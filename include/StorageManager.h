#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <string>

class StorageManager {
public:
    explicit StorageManager(std::string rootPath);

    void copyFile(const std::string& src, const std::string& dest) const;
    std::string readFile(const std::string& path) const;
    void writeFile(const std::string& path, const std::string& content) const;
    std::string getFileHash(const std::string& path) const;
    void createDirectory(const std::string& path) const;
    bool fileExists(const std::string& path) const;

private:
    std::string rootPath_;

    std::string resolve(const std::string& path) const;
};

#endif // STORAGE_MANAGER_H
