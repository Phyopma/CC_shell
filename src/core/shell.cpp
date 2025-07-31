#include "shell.h"
#include <cstdlib>
#include "../utils/input_parser.h"
#include <iostream>

Shell::Shell() : commandRegistry(std::make_unique<CommandRegistry>())
{
}

void Shell::run()
{
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::string input;
    while (true)
    {
        std::cout << "$ ";
        std::getline(std::cin, input);

        std::vector<std::string> tokens = parseInput(input);

        if (tokens.empty())
        {
            continue;
        }

        std::string command = tokens[0];
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());

        executeCommand(command, args);
    }
}

std::vector<std::string> Shell::parseInput(const std::string &input)
{
    return InputParser::splitBySpace(input);
}

void Shell::executeCommand(const std::string &command, const std::vector<std::string> &args)
{
    if (!commandRegistry->executeCommand(command, args))
    {
        commandRegistry->handleUnknownCommand(command);
    }
}
