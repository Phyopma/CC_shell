#ifndef COMMAND_REGISTRY_H
#define COMMAND_REGISTRY_H

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <sstream>
#include <filesystem>
#include <unistd.h>
#include <optional>
#include "../commands/command.h"

class CommandRegistry
{
public:
    CommandRegistry();
    void registerCommand(std::unique_ptr<Command> command);
    bool executeCommand(const std::string &commandName, const std::vector<std::string> &args);
    bool executeCommandInCurrentProcess(const std::string &commandName, const std::vector<std::string> &args);
    void handleUnknownCommand(const std::string &command);
    Command *findCommand(const std::string &name) const;

    // Completion helper
    std::vector<std::string> getBuildInCommands() const;
    std::vector<std::string> getCommandStartingWith(const std::string &prefix) const;
    std::vector<std::string> getAllCommandsStartingWith(const std::string &prefix) const;

    // path commands helper
    std::optional<std::filesystem::path> findInPath(const std::string &cmd) const;
    std::vector<std::string> getPathExecutables() const;
    std::vector<std::string> getPathExecutablesStartingWith(const std::string &prefix) const;

private:
    std::unordered_map<std::string, std::unique_ptr<Command>> commands;
    mutable std::vector<std::string> pathExecutables;
    mutable bool pathCacheValid = false;

    void updatePathCache() const;
    std::vector<std::string> getExecutableDirs() const;
};

#endif // COMMAND_REGISTRY_H
