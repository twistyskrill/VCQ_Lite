#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "FileStatus.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <map>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

namespace test_utils {

inline std::filesystem::path makeUniquePath(const std::string& prefix) {
    static std::size_t counter = 0;
    const auto stamp = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    return std::filesystem::temp_directory_path() /
           (prefix + "_" + std::to_string(stamp) + "_" + std::to_string(counter++));
}

class TempDir {
public:
    explicit TempDir(const std::string& prefix = "vcs_lite_test")
        : path_(makeUniquePath(prefix)) {
        std::filesystem::create_directories(path_);
    }

    ~TempDir() {
        std::error_code error;
        std::filesystem::remove_all(path_, error);
    }

    const std::filesystem::path& path() const {
        return path_;
    }

    std::string str() const {
        return path_.string();
    }

private:
    std::filesystem::path path_;
};

class ScopedCurrentPath {
public:
    explicit ScopedCurrentPath(const std::filesystem::path& path)
        : original_(std::filesystem::current_path()) {
        std::filesystem::current_path(path);
    }

    ~ScopedCurrentPath() {
        std::filesystem::current_path(original_);
    }

private:
    std::filesystem::path original_;
};

class StreamCapture {
public:
    explicit StreamCapture(std::ostream& stream)
        : stream_(stream), previous_(nullptr) {
        previous_ = stream_.rdbuf(buffer_.rdbuf());
    }

    ~StreamCapture() {
        stream_.rdbuf(previous_);
    }

    std::string str() const {
        return buffer_.str();
    }

private:
    std::ostream& stream_;
    std::streambuf* previous_;
    std::ostringstream buffer_;
};

inline void writeText(const std::filesystem::path& path, const std::string& content) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output) {
        throw std::runtime_error("Cannot write file: " + path.string());
    }
    output << content;
}

inline std::string readText(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot read file: " + path.string());
    }

    std::ostringstream content;
    content << input.rdbuf();
    return content.str();
}

inline std::map<std::string, std::string> toStatusMap(const std::vector<FileStatus>& items) {
    std::map<std::string, std::string> result;
    for (const auto& item : items) {
        result[item.getFilePath()] = item.getStatus();
    }
    return result;
}

inline std::vector<std::string> toStatusLines(const std::vector<FileStatus>& items) {
    std::vector<std::string> result;
    for (const auto& item : items) {
        result.push_back(item.getStatus() + ":" + item.getFilePath());
    }
    return result;
}

inline void ensureDistinctTimestamps() {
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
}

} // namespace test_utils

#endif // TEST_UTILS_H
