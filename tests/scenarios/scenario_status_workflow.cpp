#include "Repository.h"
#include "../utils/TestUtils.h"

#include <filesystem>
#include <iostream>

using namespace test_utils;

int main() {
    try {
        TempDir temp("scenario_status_workflow");
        Repository repository(temp.str());

        writeText(temp.path() / "tracked.txt", "base");
        writeText(temp.path() / "old.txt", "old");
        repository.init();
        repository.commit("baseline");

        writeText(temp.path() / "tracked.txt", "changed");
        std::filesystem::remove(temp.path() / "old.txt");
        writeText(temp.path() / "new.txt", "new");

        const auto items = toStatusMap(repository.status());
        if (items.at("tracked.txt") != "modified") {
            throw std::runtime_error("Modified file was not detected.");
        }
        if (items.at("old.txt") != "deleted") {
            throw std::runtime_error("Deleted file was not detected.");
        }
        if (items.at("new.txt") != "untracked") {
            throw std::runtime_error("Untracked file was not detected.");
        }

        std::cout << "Scenario status workflow passed.\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Scenario status workflow failed: " << ex.what() << '\n';
        return 1;
    }
}
