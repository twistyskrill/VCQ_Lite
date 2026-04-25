#include "CLI.h"

#include "Repository.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>

int CLI::run(const std::vector<std::string>& args) {
    try {
        const Command command = parseArguments(args);

        if (command.name == "help") {
            std::cout << helpText();
            return 0;
        }

        Repository repository(std::filesystem::current_path().string());

        if (command.name == "init") {
            repository = Repository(command.args.empty() ? std::filesystem::current_path().string() : command.args[0]);
            repository.init();
            std::cout << "Repository initialized.\n";
            return 0;
        }

        if (!repository.isInitialized()) {
            std::cerr << "Error: repository is not initialized. Run 'vcs-lite init'.\n";
            return 1;
        }

        if (command.name == "commit") {
            const std::string commitHash = repository.commit(command.args[0]);
            if (commitHash.empty()) {
                std::cout << "No changes detected since the last commit.\n";
            } else {
                std::cout << "Committed as " << commitHash << "\n";
            }
            return 0;
        }

        if (command.name == "log") {
            const auto commits = repository.log();
            if (commits.empty()) {
                std::cout << "No commits yet.\n";
                return 0;
            }

            for (const auto& commit : commits) {
                std::cout << "commit " << commit.getHash() << '\n';
                std::cout << "Date: " << commit.getTimestamp() << '\n';
                std::cout << "    " << commit.getMessage() << "\n\n";
            }
            return 0;
        }

        if (command.name == "checkout") {
            repository.checkout(command.args[0]);
            std::cout << "Checked out commit " << command.args[0] << "\n";
            return 0;
        }

        if (command.name == "status") {
            const auto items = repository.status();
            if (items.empty()) {
                std::cout << "Working tree clean.\n";
                return 0;
            }

            for (const auto& item : items) {
                std::cout << item.getStatus() << ": " << item.getFilePath() << '\n';
            }
            return 0;
        }

        std::cout << helpText();
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }
}

CLI::Command CLI::parseArguments(const std::vector<std::string>& args) const {
    if (args.empty()) {
        return {"help", {}};
    }

    const std::string& cmd = args[0];

    if (cmd == "help" || cmd == "--help" || cmd == "-h") {
        return {"help", {}};
    }

    if (cmd == "init") {
        if (args.size() > 2) {
            throw std::runtime_error("Usage: vcs-lite init [path]");
        }
        if (args.size() == 2) {
            return {"init", {args[1]}};
        }
        return {"init", {}};
    }

    if (cmd == "commit") {
        if (args.size() != 3 || args[1] != "-m") {
            throw std::runtime_error("Usage: vcs-lite commit -m \"message\"");
        }
        return {"commit", {args[2]}};
    }

    if (cmd == "log") {
        if (args.size() != 1) {
            throw std::runtime_error("Usage: vcs-lite log");
        }
        return {"log", {}};
    }

    if (cmd == "checkout") {
        if (args.size() != 2) {
            throw std::runtime_error("Usage: vcs-lite checkout <commit-hash>");
        }
        return {"checkout", {args[1]}};
    }

    if (cmd == "status") {
        if (args.size() != 1) {
            throw std::runtime_error("Usage: vcs-lite status");
        }
        return {"status", {}};
    }

    throw std::runtime_error("Unknown command: " + cmd);
}

std::string CLI::helpText() {
    return
        "VCS Lite - lightweight local version control\\n"
        "\\n"
        "Usage:\\n"
        "  vcs-lite init [path]\\n"
        "  vcs-lite commit -m \"message\"\\n"
        "  vcs-lite log\\n"
        "  vcs-lite checkout <commit-hash>\\n"
        "  vcs-lite status\\n"
        "  vcs-lite help\\n";
}
