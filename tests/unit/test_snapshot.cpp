#include "Snapshot.h"
#include "StorageManager.h"
#include "../third_party/catch2/catch_amalgamated.hpp"
#include "../utils/TestUtils.h"

#include <filesystem>

using namespace test_utils;

TEST_CASE("Snapshot create records hashes for working tree files", "[Snapshot]") {
    TempDir temp("snapshot_create");
    StorageManager storage(temp.str());
    writeText(temp.path() / "a.txt", "A");
    writeText(temp.path() / "dir" / "b.txt", "B");

    Snapshot snapshot("c1");
    snapshot.create(temp.str(), storage);

    REQUIRE(snapshot.files().size() == 2);
    REQUIRE(snapshot.files().find("a.txt") != snapshot.files().end());
    REQUIRE(snapshot.files().find("dir/b.txt") != snapshot.files().end());
}

TEST_CASE("Snapshot create skips files inside vcs directory", "[Snapshot]") {
    TempDir temp("snapshot_skip_vcs");
    StorageManager storage(temp.str());
    writeText(temp.path() / "tracked.txt", "tracked");
    writeText(temp.path() / ".vcs-lite" / "internal.txt", "ignored");

    Snapshot snapshot("c2");
    snapshot.create(temp.str(), storage);

    REQUIRE(snapshot.files().size() == 1);
    REQUIRE(snapshot.files().find("tracked.txt") != snapshot.files().end());
    REQUIRE_FALSE(snapshot.files().find(".vcs-lite/internal.txt") != snapshot.files().end());
}

TEST_CASE("Snapshot create on empty tree produces empty map", "[Snapshot]") {
    TempDir temp("snapshot_empty");
    StorageManager storage(temp.str());
    Snapshot snapshot("c3");

    snapshot.create(temp.str(), storage);

    REQUIRE(snapshot.files().empty());
}

TEST_CASE("Snapshot restore recreates files from stored snapshot", "[Snapshot]") {
    TempDir temp("snapshot_restore");
    StorageManager storage(temp.str());
    storage.writeFile(".vcs-lite/snapshots/hash1/file.txt", "restored");
    storage.writeFile(".vcs-lite/snapshots/hash1/dir/nested.txt", "nested");
    writeText(temp.path() / "stale.txt", "remove me");

    Snapshot snapshot("hash1");
    snapshot.restore(temp.str(), storage);

    REQUIRE(readText(temp.path() / "file.txt") == "restored");
    REQUIRE(readText(temp.path() / "dir" / "nested.txt") == "nested");
    REQUIRE_FALSE(std::filesystem::exists(temp.path() / "stale.txt"));
}

TEST_CASE("Snapshot restore removes working files when snapshot directory is missing", "[Snapshot]") {
    TempDir temp("snapshot_missing_restore");
    StorageManager storage(temp.str());
    writeText(temp.path() / "old.txt", "old");
    writeText(temp.path() / ".vcs-lite" / "keep.txt", "meta");

    Snapshot snapshot("missing");
    snapshot.restore(temp.str(), storage);

    REQUIRE_FALSE(std::filesystem::exists(temp.path() / "old.txt"));
    REQUIRE(std::filesystem::exists(temp.path() / ".vcs-lite" / "keep.txt"));
}

TEST_CASE("Snapshot restore uses commit hash set by setter", "[Snapshot]") {
    TempDir temp("snapshot_set_hash");
    StorageManager storage(temp.str());
    storage.writeFile(".vcs-lite/snapshots/first/file.txt", "first");
    storage.writeFile(".vcs-lite/snapshots/second/file.txt", "second");

    Snapshot snapshot;
    snapshot.setCommitHash("second");
    snapshot.restore(temp.str(), storage);

    REQUIRE(readText(temp.path() / "file.txt") == "second");
}
