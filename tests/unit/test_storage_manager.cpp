#include "StorageManager.h"
#include "../third_party/catch2/catch_amalgamated.hpp"
#include "../utils/TestUtils.h"

#include <filesystem>

using namespace test_utils;

TEST_CASE("StorageManager writes and reads file content", "[StorageManager]") {
    TempDir temp("storage_rw");
    StorageManager storage(temp.str());

    storage.writeFile("notes.txt", "hello");

    REQUIRE(storage.readFile("notes.txt") == "hello");
}

TEST_CASE("StorageManager creates parent directories when writing", "[StorageManager]") {
    TempDir temp("storage_nested_write");
    StorageManager storage(temp.str());

    storage.writeFile("nested/deep/file.txt", "value");

    REQUIRE(std::filesystem::exists(temp.path() / "nested" / "deep" / "file.txt"));
}

TEST_CASE("StorageManager overwrites existing file content", "[StorageManager]") {
    TempDir temp("storage_overwrite");
    StorageManager storage(temp.str());

    storage.writeFile("sample.txt", "first");
    storage.writeFile("sample.txt", "second");

    REQUIRE(storage.readFile("sample.txt") == "second");
}

TEST_CASE("StorageManager creates directories and reports their existence", "[StorageManager]") {
    TempDir temp("storage_mkdir");
    StorageManager storage(temp.str());

    storage.createDirectory("objects/pack");

    REQUIRE(storage.fileExists("objects"));
    REQUIRE(storage.fileExists("objects/pack"));
}

TEST_CASE("StorageManager copies file into nested destination", "[StorageManager]") {
    TempDir temp("storage_copy");
    StorageManager storage(temp.str());

    storage.writeFile("source.txt", "copied");
    storage.copyFile("source.txt", "copies/archive/source.txt");

    REQUIRE(storage.readFile("copies/archive/source.txt") == "copied");
}

TEST_CASE("StorageManager hashes identical file content consistently", "[StorageManager]") {
    TempDir temp("storage_hash_same");
    StorageManager storage(temp.str());

    storage.writeFile("a.txt", "same");
    storage.writeFile("b.txt", "same");

    REQUIRE(storage.getFileHash("a.txt") == storage.getFileHash("b.txt"));
}

TEST_CASE("StorageManager hash changes when file content changes", "[StorageManager]") {
    TempDir temp("storage_hash_change");
    StorageManager storage(temp.str());

    storage.writeFile("file.txt", "before");
    const std::string oldHash = storage.getFileHash("file.txt");

    storage.writeFile("file.txt", "after");

    REQUIRE(storage.getFileHash("file.txt") != oldHash);
}

TEST_CASE("StorageManager throws when reading missing file", "[StorageManager]") {
    TempDir temp("storage_missing");
    StorageManager storage(temp.str());

    REQUIRE_THROWS_AS(storage.readFile("missing.txt"), std::runtime_error);
}
