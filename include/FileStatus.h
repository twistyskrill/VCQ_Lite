#ifndef FILE_STATUS_H
#define FILE_STATUS_H

#include <string>

class FileStatus {
public:
    FileStatus(std::string filePath, std::string status);

    const std::string& getFilePath() const;
    const std::string& getStatus() const;

private:
    std::string filePath_;
    std::string status_;
};

#endif // FILE_STATUS_H
