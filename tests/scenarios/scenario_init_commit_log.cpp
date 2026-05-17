#include "Repository.h"
#include "../utils/TestUtils.h"

#include <iostream>

using namespace test_utils;

int main() {
    try {
        TempDir temp("scenario_init_commit_log");
        Repository repository(temp.str());

        repository.init();
        writeText(temp.path() / "README.md", "hello");
        const std::string firstHash = repository.commit("initial import");

        ensureDistinctTimestamps();
        writeText(temp.path() / "README.md", "hello world");
        const std::string secondHash = repository.commit("update readme");

        const auto commits = repository.log();
        if (firstHash.empty() || secondHash.empty() || commits.size() != 2) {
            throw std::runtime_error("Unexpected commit history size.");
        }

        if (commits[0].getHash() != secondHash || commits[1].getHash() != firstHash) {
            throw std::runtime_error("Commit order is incorrect.");
        }

        std::cout << "Scenario init->commit->log passed.\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Scenario init->commit->log failed: " << ex.what() << '\n';
        return 1;
    }
}
