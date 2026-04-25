#include "StorageManager.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {

std::string hashFileFnv1a(const std::string& absolutePath) {
    constexpr std::uint64_t fnvOffsetBasis = 14695981039346656037ull;
    constexpr std::uint64_t fnvPrime = 1099511628211ull;

    std::ifstream input(absolutePath, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot read file: " + absolutePath);
    }

    std::uint64_t hash = fnvOffsetBasis;
    char buffer[4096];

    while (input) {
        input.read(buffer, static_cast<std::streamsize>(sizeof(buffer)));
        const std::streamsize bytesRead = input.gcount();
        for (std::streamsize i = 0; i < bytesRead; ++i) {
            hash ^= static_cast<unsigned char>(buffer[i]);
            hash *= fnvPrime;
        }
    }

    std::ostringstream oss;
    oss << std::hex << hash;
    return oss.str();
}

} // namespace

StorageManager::StorageManager(std::string rootPath)
    : rootPath_(std::move(rootPath)) {}

void StorageManager::copyFile(const std::string& src, const std::string& dest) const {
    const std::filesystem::path source = resolve(src);
    const std::filesystem::path destination = resolve(dest);

    std::filesystem::create_directories(destination.parent_path());
    std::filesystem::copy_file(source, destination, std::filesystem::copy_options::overwrite_existing);
}

std::string StorageManager::readFile(const std::string& path) const {
    const std::filesystem::path filePath = resolve(path);

    std::ifstream input(filePath, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot read file: " + filePath.string());
    }

    std::ostringstream content;
    content << input.rdbuf();
    return content.str();
}

void StorageManager::writeFile(const std::string& path, const std::string& content) const {
    const std::filesystem::path filePath = resolve(path);
    std::filesystem::create_directories(filePath.parent_path());

    std::ofstream output(filePath, std::ios::binary | std::ios::trunc);
    if (!output) {
        throw std::runtime_error("Cannot write file: " + filePath.string());
    }

    output << content;
}

std::string StorageManager::getFileHash(const std::string& path) const {
    return hashFileFnv1a(resolve(path));
}

void StorageManager::createDirectory(const std::string& path) const {
    std::filesystem::create_directories(resolve(path));
}

bool StorageManager::fileExists(const std::string& path) const {
    return std::filesystem::exists(resolve(path));
}

std::string StorageManager::resolve(const std::string& path) const {
    std::filesystem::path base(rootPath_);
    std::filesystem::path rel(path);
    return (base / rel).string();
}
