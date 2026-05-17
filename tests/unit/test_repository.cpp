#include "Repository.h"
#include "../third_party/catch2/catch_amalgamated.hpp"
#include "../utils/TestUtils.h"

#include <filesystem>

using namespace test_utils;

TEST_CASE("Repository reports uninitialized state before init", "[Repository]") {
    TempDir temp("repo_uninit");
    Repository repository(temp.str());

    REQUIRE_FALSE(repository.isInitialized());
}

TEST_CASE("Repository init creates vcs directories and head file", "[Repository]") {
    TempDir temp("repo_init");
    Repository repository(temp.str());

    repository.init();

    REQUIRE(repository.isInitialized());
    REQUIRE(std::filesystem::exists(temp.path() / ".vcs-lite" / "commits"));
    REQUIRE(std::filesystem::exists(temp.path() / ".vcs-lite" / "snapshots"));
    REQUIRE(std::filesystem::exists(temp.path() / ".vcs-lite" / "HEAD"));
}

TEST_CASE("Repository init rejects second initialization", "[Repository]") {
    TempDir temp("repo_reinit");
    Repository repository(temp.str());
    repository.init();

    REQUIRE_THROWS_AS(repository.init(), std::runtime_error);
}

TEST_CASE("Repository status before first commit marks files as untracked", "[Repository]") {
    TempDir temp("repo_status_untracked");
    writeText(temp.path() / "b.txt", "B");
    writeText(temp.path() / "a.txt", "A");
    Repository repository(temp.str());
    repository.init();

    const auto lines = toStatusLines(repository.status());

    REQUIRE(lines == std::vector<std::string>{"untracked:a.txt", "untracked:b.txt"});
}

TEST_CASE("Repository commit rejects empty message", "[Repository]") {
    TempDir temp("repo_empty_message");
    Repository repository(temp.str());
    repository.init();

    REQUIRE_THROWS_AS(repository.commit(""), std::runtime_error);
}

TEST_CASE("Repository commit creates clean working state and visible log entry", "[Repository]") {
    TempDir temp("repo_first_commit");
    writeText(temp.path() / "tracked.txt", "v1");
    Repository repository(temp.str());
    repository.init();

    const std::string hash = repository.commit("initial snapshot");
    const auto commits = repository.log();

    REQUIRE_FALSE(hash.empty());
    REQUIRE(repository.status().empty());
    REQUIRE(commits.size() == 1);
    REQUIRE(commits.front().getHash() == hash);
    REQUIRE(commits.front().getMessage() == "initial snapshot");
}

TEST_CASE("Repository commit returns empty hash when no changes detected", "[Repository]") {
    TempDir temp("repo_no_changes");
    writeText(temp.path() / "tracked.txt", "v1");
    Repository repository(temp.str());
    repository.init();
    REQUIRE_FALSE(repository.commit("first").empty());

    REQUIRE(repository.commit("second").empty());
}

TEST_CASE("Repository status reports modified deleted and untracked files", "[Repository]") {
    TempDir temp("repo_status_changes");
    writeText(temp.path() / "keep.txt", "base");
    writeText(temp.path() / "remove.txt", "remove");
    Repository repository(temp.str());
    repository.init();
    REQUIRE_FALSE(repository.commit("base").empty());

    writeText(temp.path() / "keep.txt", "changed");
    std::filesystem::remove(temp.path() / "remove.txt");
    writeText(temp.path() / "new.txt", "new");

    const auto items = toStatusMap(repository.status());

    REQUIRE(items.size() == 3);
    REQUIRE(items.at("keep.txt") == "modified");
    REQUIRE(items.at("remove.txt") == "deleted");
    REQUIRE(items.at("new.txt") == "untracked");
}

TEST_CASE("Repository checkout restores previous committed content", "[Repository]") {
    TempDir temp("repo_checkout");
    writeText(temp.path() / "tracked.txt", "v1");
    Repository repository(temp.str());
    repository.init();
    const std::string first = repository.commit("first");

    writeText(temp.path() / "tracked.txt", "v2");
    REQUIRE_FALSE(repository.commit("second").empty());

    repository.checkout(first);

    REQUIRE(readText(temp.path() / "tracked.txt") == "v1");
    REQUIRE(repository.status().empty());
}

TEST_CASE("Repository log returns newest commit first", "[Repository]") {
    TempDir temp("repo_log_order");
    writeText(temp.path() / "tracked.txt", "v1");
    Repository repository(temp.str());
    repository.init();
    const std::string first = repository.commit("first");

    ensureDistinctTimestamps();
    writeText(temp.path() / "tracked.txt", "v2");
    const std::string second = repository.commit("second");
    const auto commits = repository.log();

    REQUIRE(commits.size() == 2);
    REQUIRE(commits[0].getHash() == second);
    REQUIRE(commits[1].getHash() == first);
}
