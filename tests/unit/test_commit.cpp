#include "Commit.h"
#include "StorageManager.h"
#include "../third_party/catch2/catch_amalgamated.hpp"
#include "../utils/TestUtils.h"

using namespace test_utils;

TEST_CASE("Commit constructor exposes provided values", "[Commit]") {
    Commit commit("abc123", "2026-05-17 11:11:11", "initial", "prev001");

    REQUIRE(commit.getHash() == "abc123");
    REQUIRE(commit.getTimestamp() == "2026-05-17 11:11:11");
    REQUIRE(commit.getMessage() == "initial");
    REQUIRE(commit.getParentHash() == "prev001");
}

TEST_CASE("Default commit starts with empty fields", "[Commit]") {
    Commit commit;

    REQUIRE(commit.getHash().empty());
    REQUIRE(commit.getTimestamp().empty());
    REQUIRE(commit.getMessage().empty());
    REQUIRE(commit.getParentHash().empty());
}

TEST_CASE("Commit save and load preserve metadata", "[Commit]") {
    TempDir temp("commit_roundtrip");
    StorageManager storage(temp.str());
    Commit original("c001", "2026-05-17 11:12:00", "save/load", "c000");

    original.save(storage);
    const Commit loaded = Commit::load(storage, "c001");

    REQUIRE(loaded.getHash() == "c001");
    REQUIRE(loaded.getTimestamp() == "2026-05-17 11:12:00");
    REQUIRE(loaded.getMessage() == "save/load");
    REQUIRE(loaded.getParentHash() == "c000");
}

TEST_CASE("Commit save supports root commit without parent hash", "[Commit]") {
    TempDir temp("commit_root");
    StorageManager storage(temp.str());
    Commit original("root01", "2026-05-17 11:13:00", "root", "");

    original.save(storage);
    const Commit loaded = Commit::load(storage, "root01");

    REQUIRE(loaded.getParentHash().empty());
}

TEST_CASE("Commit save rejects empty hash", "[Commit]") {
    TempDir temp("commit_no_hash");
    StorageManager storage(temp.str());
    Commit invalid("", "2026-05-17 11:13:30", "broken", "");

    REQUIRE_THROWS_AS(invalid.save(storage), std::runtime_error);
}

TEST_CASE("Commit load throws for missing metadata file", "[Commit]") {
    TempDir temp("commit_missing");
    StorageManager storage(temp.str());

    REQUIRE_THROWS_AS(Commit::load(storage, "missing"), std::runtime_error);
}

TEST_CASE("Commit load throws for invalid metadata without hash", "[Commit]") {
    TempDir temp("commit_invalid");
    StorageManager storage(temp.str());
    storage.writeFile(".vcs-lite/commits/bad.meta", "timestamp=2026-05-17 11:14:00\nmessage=oops\n");

    REQUIRE_THROWS_AS(Commit::load(storage, "bad"), std::runtime_error);
}
