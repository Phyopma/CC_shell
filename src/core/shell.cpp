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
        std::cout << "$ ";
        std::getline(std::cin, input);

        ParsedCommand parsed = InputParser::parsedCommandWithRedirection(input);

        if (parsed.command.empty())
            continue;

        // std::string command = tokens[0];
        // std::vector<std::string> args(tokens.begin() + 1, tokens.end());

        // std::cout << "Args: ";
        // for (auto const &arg : args)
        // {
        //     std::cout << "[" << arg << "]";
        // }
        // std::cout << std::endl;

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
