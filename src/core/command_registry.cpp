#include "command_registry.h"
#include "../commands/exit_command.h"
#include "../commands/echo_command.h"
#include "../commands/type_command.h"
#include "../commands/external_command.h"
#include "../commands/pwd_command.h"
#include "../commands/cd_command.h"
#include "../commands/history_command.h"
#include <iostream>
#include <algorithm>

CommandRegistry::CommandRegistry()
{
    registerCommand(std::make_unique<ExitCommand>());
    registerCommand(std::make_unique<EchoCommand>());
    registerCommand(std::make_unique<TypeCommand>(this));
    registerCommand(std::make_unique<PwdCommand>());
    registerCommand(std::make_unique<CdCommand>());
}

void CommandRegistry::registerCommand(std::unique_ptr<Command> command)
{
    commands[command->getName()] = std::move(command);
}

bool CommandRegistry::executeCommand(const std::string &commandName, const std::vector<std::string> &args)
{
    Command *command = findCommand(commandName);
    if (command != nullptr)
    {
        command->execute(args);
        if (command->getType() != BUILT_IN)
        {
            delete command;
        }
    }
    return command != nullptr;
}

bool CommandRegistry::executeCommandInCurrentProcess(const std::string &commandName, const std::vector<std::string> &args)
{
    Command *command = findCommand(commandName);
    if (!command)
    {
        handleUnknownCommand(commandName);
        return false;
    }

    if (command->getType() == EXTERNAL)
    {
        ExternalCommand *extCmd = static_cast<ExternalCommand *>(command);
        extCmd->executeInCurrentProcess(args);
        // never get to this
        return false;
    }
    else
    {
        command->execute(args);
        return true;
    }
}

Command *CommandRegistry::findCommand(const std::string &name) const
{
    auto it = commands.find(name);
    if (it != commands.end())
    {
        return it->second.get();
    }
    auto result = findInPath(name);
    if (result)
        return new ExternalCommand(name, *result);
    return nullptr;
}

std::vector<std::string> CommandRegistry::getBuildInCommands() const
{
    std::vector<std::string> output(commands.size());
    for (const auto &entry : commands)
    {
        output.push_back(entry.first);
    }

    std::sort(output.begin(), output.end());
    return output;
}

std::vector<std::string> CommandRegistry::getCommandStartingWith(const std::string &prefix) const
{
    std::vector<std::string> matches;

    // search through builtin commands
    for (const auto &cmd : getBuildInCommands())
    {
        if (cmd.starts_with(prefix))
        {
            matches.push_back(cmd);
        }
    }
    return matches;
}

std::vector<std::string> CommandRegistry::getAllCommandsStartingWith(const std::string &prefix) const
{
    std::vector<std::string> matches = getCommandStartingWith(prefix);
    auto exeMatches = getPathExecutablesStartingWith(prefix);

    matches.insert(matches.end(), exeMatches.begin(), exeMatches.end());

    std::sort(matches.begin(), matches.end());
    matches.erase(std::unique(matches.begin(), matches.end()), matches.end());
    return matches;
}

void CommandRegistry::handleUnknownCommand(const std::string &command)
{
    std::cout << command << ": command not found" << std::endl;
}

void CommandRegistry::updatePathCache() const
{
    if (pathCacheValid)
        return;

    pathExecutables.clear();

    for (const auto &dir : getExecutableDirs())
    {
        try
        {
            for (const auto &entry : std::filesystem::directory_iterator(dir))
            {
                if (entry.is_regular_file() && access(entry.path().c_str(), X_OK) == 0)
                {
                    pathExecutables.push_back(entry.path().filename());
                }
            }
        }
        catch (...)
        {
        }
    }

    std::sort(pathExecutables.begin(), pathExecutables.end());
    pathExecutables.erase(std::unique(pathExecutables.begin(), pathExecutables.end()), pathExecutables.end());
    pathCacheValid = true;
}

std::vector<std::string> CommandRegistry::getExecutableDirs() const
{

    const char *path_cstr = std::getenv("PATH");
    if (!path_cstr)
        return {};

    std::vector<std::string> dirs;
    std::string path_env = path_cstr;
    std::istringstream ss(path_env);
    std::string dir;
    while (std::getline(ss, dir, ':'))
    {
        if (dir.empty())
            continue;
        dirs.push_back(dir);
    }
    return dirs;
}

std::optional<std::filesystem::path> CommandRegistry::findInPath(const std::string &cmd) const
{
    for (const auto &dir : getExecutableDirs())
    {
        auto candidate = std::filesystem::path(dir) / cmd;
        if (!std::filesystem::is_regular_file(candidate))
            continue;
        if (access(candidate.c_str(), X_OK) == 0)
        {
            return candidate;
        }
    }
    return std::nullopt;
}

std::vector<std::string> CommandRegistry::getPathExecutablesStartingWith(const std::string &prefix) const
{
    updatePathCache();

    std::vector<std::string> matches;

    for (const auto &exe : pathExecutables)
    {
        if (exe.starts_with(prefix))
            matches.push_back(exe);
    }
    return matches;
}
