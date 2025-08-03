#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include <memory>
#include "command_registry.h"
#include "../core/redirection_manager.h"

class Shell
{
public:
    Shell() : commandRegistry(std::make_unique<CommandRegistry>()) {};
    void run();

private:
    std::vector<std::string> parseInput(const std::string &input);
    void executeCommand(const std::string &command, const std::vector<std::string> &args, const std::vector<Redirection> &redirections);
    std::unique_ptr<CommandRegistry> commandRegistry;
};

#endif // SHELL_H
