#include "Repository.h"
#include "../utils/TestUtils.h"

#include <iostream>

using namespace test_utils;

int main() {
    try {
        TempDir temp("scenario_checkout_restore");
        Repository repository(temp.str());

        repository.init();
        writeText(temp.path() / "app.txt", "version one");
        const std::string firstHash = repository.commit("first version");

        ensureDistinctTimestamps();
        writeText(temp.path() / "app.txt", "version two");
        repository.commit("second version");

        repository.checkout(firstHash);
        if (readText(temp.path() / "app.txt") != "version one") {
            throw std::runtime_error("Checkout did not restore expected content.");
        }

        if (!repository.status().empty()) {
            throw std::runtime_error("Working tree is not clean after checkout.");
        }

        std::cout << "Scenario checkout restore passed.\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Scenario checkout restore failed: " << ex.what() << '\n';
        return 1;
    }
}
