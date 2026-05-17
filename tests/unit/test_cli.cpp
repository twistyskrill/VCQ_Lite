#include "CLI.h"
#include "../third_party/catch2/catch_amalgamated.hpp"
#include "../utils/TestUtils.h"

#include <filesystem>
#include <iostream>

using namespace test_utils;

TEST_CASE("CLI without arguments prints help", "[CLI]") {
    CLI cli;
    StreamCapture stdoutCapture(std::cout);

    const int code = cli.run({});

    REQUIRE(code == 0);
    REQUIRE(stdoutCapture.str().find("VCS Lite - lightweight local version control") != std::string::npos);
    REQUIRE(stdoutCapture.str().find("Usage:\n") != std::string::npos);
}

TEST_CASE("CLI init command creates repository in provided path", "[CLI]") {
    TempDir temp("cli_init");
    CLI cli;
    StreamCapture stdoutCapture(std::cout);

    const int code = cli.run({"init", temp.str()});

    REQUIRE(code == 0);
    REQUIRE(stdoutCapture.str().find("Repository initialized.") != std::string::npos);
    REQUIRE(std::filesystem::exists(temp.path() / ".vcs-lite" / "HEAD"));
}

TEST_CASE("CLI commit in uninitialized directory returns error", "[CLI]") {
    TempDir temp("cli_commit_uninit");
    ScopedCurrentPath scope(temp.path());
    CLI cli;
    StreamCapture stderrCapture(std::cerr);

    const int code = cli.run({"commit", "-m", "msg"});

    REQUIRE(code == 1);
    REQUIRE(stderrCapture.str().find("repository is not initialized") != std::string::npos);
}

TEST_CASE("CLI reports usage error for invalid commit arguments", "[CLI]") {
    CLI cli;
    StreamCapture stderrCapture(std::cerr);

    const int code = cli.run({"commit", "message"});

    REQUIRE(code == 1);
    REQUIRE(stderrCapture.str().find("Usage: vcs-lite commit -m") != std::string::npos);
}

TEST_CASE("CLI status reports clean working tree after commit", "[CLI]") {
    TempDir temp("cli_status_clean");
    writeText(temp.path() / "tracked.txt", "v1");
    ScopedCurrentPath scope(temp.path());
    CLI cli;

    REQUIRE(cli.run({"init"}) == 0);
    REQUIRE(cli.run({"commit", "-m", "first"}) == 0);

    StreamCapture stdoutCapture(std::cout);
    const int code = cli.run({"status"});

    REQUIRE(code == 0);
    REQUIRE(stdoutCapture.str().find("Working tree clean.") != std::string::npos);
}

TEST_CASE("CLI log prints created commit information", "[CLI]") {
    TempDir temp("cli_log");
    writeText(temp.path() / "tracked.txt", "v1");
    ScopedCurrentPath scope(temp.path());
    CLI cli;

    REQUIRE(cli.run({"init"}) == 0);
    REQUIRE(cli.run({"commit", "-m", "visible message"}) == 0);

    StreamCapture stdoutCapture(std::cout);
    const int code = cli.run({"log"});

    REQUIRE(code == 0);
    REQUIRE(stdoutCapture.str().find("commit ") != std::string::npos);
    REQUIRE(stdoutCapture.str().find("visible message") != std::string::npos);
}
