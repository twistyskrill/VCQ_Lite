#ifndef CLI_H
#define CLI_H

#include <string>
#include <vector>

class CLI {
public:
    int run(const std::vector<std::string>& args);

private:
    struct Command {
        std::string name;
        std::vector<std::string> args;
    };

    Command parseArguments(const std::vector<std::string>& args) const;
    static std::string helpText();
};

#endif // CLI_H
