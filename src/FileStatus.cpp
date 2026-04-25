#include "FileStatus.h"

FileStatus::FileStatus(std::string filePath, std::string status)
    : filePath_(std::move(filePath)), status_(std::move(status)) {}

const std::string& FileStatus::getFilePath() const {
    return filePath_;
}

const std::string& FileStatus::getStatus() const {
    return status_;
}
