#include "FileStatus.h"
#include "../third_party/catch2/catch_amalgamated.hpp"

TEST_CASE("FileStatus stores file path and status", "[FileStatus]") {
    FileStatus status("main.cpp", "modified");

    REQUIRE(status.getFilePath() == "main.cpp");
    REQUIRE(status.getStatus() == "modified");
}

TEST_CASE("FileStatus keeps nested relative paths unchanged", "[FileStatus]") {
    FileStatus status("src/core/module.cpp", "untracked");

    REQUIRE(status.getFilePath() == "src/core/module.cpp");
}

TEST_CASE("FileStatus keeps status keywords unchanged", "[FileStatus]") {
    FileStatus status("README.md", "deleted");

    REQUIRE(status.getStatus() == "deleted");
}

TEST_CASE("FileStatus allows empty file path", "[FileStatus]") {
    FileStatus status("", "modified");

    REQUIRE(status.getFilePath().empty());
    REQUIRE(status.getStatus() == "modified");
}

TEST_CASE("FileStatus allows empty status string", "[FileStatus]") {
    FileStatus status("empty.txt", "");

    REQUIRE(status.getFilePath() == "empty.txt");
    REQUIRE(status.getStatus().empty());
}
