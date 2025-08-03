#include "command_registry.h"
#include "../commands/exit_command.h"
#include "../commands/echo_command.h"
#include "../commands/type_command.h"
#include "../commands/external_command.h"
#include "../commands/pwd_command.h"
#include "../commands/cd_command.h"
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

Command *CommandRegistry::findCommand(const std::string &name) const
{
    auto it = commands.find(name);
    if (it != commands.end())
    {
        return it->second.get();
    }
    auto result = InputParser::findInPath(name);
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

void CommandRegistry::handleUnknownCommand(const std::string &command)
{
    std::cout << command << ": command not found" << std::endl;
}
