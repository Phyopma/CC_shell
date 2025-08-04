#include "shell.h"
#include <cstdlib>
#include "../utils/input_parser.h"
#include <iostream>

void Shell::run()
{
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::string input;
    while (true)
    {

        input = readlineManager->getInput("$ ");

        if (input.empty() && std::cin.eof())
        {
            std::cout << std::endl;
            break;
        }

        // ParsedCommand parsed = InputParser::parsedCommandWithRedirection(input);

        if (input.empty())
            continue;

        executeParsedInput(input);

        // executeCommand(parsed.command, parsed.args, parsed.redirections);
    }
}

std::vector<std::string> Shell::parseInput(const std::string &input)
{
    return InputParser::splitBySpace(input);
}

void Shell::executeCommand(const std::string &command, const std::vector<std::string> &args, const std::vector<Redirection> &redirections)
{
    RedirectionManager redirManager;

    if (!redirections.empty() && !redirManager.applyRedirection(redirections))
    {
        return;
    }
    if (!commandRegistry->executeCommand(command, args))
    {
        commandRegistry->handleUnknownCommand(command);
    }
    // redir manager destructor will restore
}

void Shell::executeParsedInput(const std::string &input)
{
    ParsedPipeline parsed = InputParser::parsedPipeline(input);

    if (parsed.commands.empty())
        return;

    if (parsed.isPipeline)
    {
        pipelineManager->executePipeline(parsed.commands);
    }
    else
    {
        // signle command
        const auto &cmd = parsed.commands[0];
        executeCommand(cmd.command, cmd.args, cmd.redirections);
    }
}
