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
        // std::cout << "$ ";
        // std::getline(std::cin, input);
        input = readlineManager->getInput("$ ");

        if (input.empty() && std::cin.eof())
        {
            std::cout << std::endl;
            break;
        }

        ParsedCommand parsed = InputParser::parsedCommandWithRedirection(input);

        if (parsed.command.empty())
            continue;

        executeCommand(parsed.command, parsed.args, parsed.redirections);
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
