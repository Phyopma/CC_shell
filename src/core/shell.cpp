#include "shell.h"
#include <cstdlib>
#include <memory>
#include <fstream>
#include "../utils/input_parser.h"
#include <iostream>

static bool isValidCommand(const std::string &input)
{
    ParsedPipeline parsed = InputParser::parsedPipeline(input);
    return !parsed.commands.empty();
}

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

        if (input.empty())
            continue;

        if (isValidCommand(input))
        {
            addToHistory(input);
        }

        executeParsedInput(input);
    }
    syncHistoryOnExit();
}

const std::string Shell::getHistPath(bool isRead)
{
    const char *path_cstr = std::getenv("HISTFILE");
    if (!path_cstr)
        return "";

    auto histFile = std::filesystem::path(path_cstr);
    if (!std::filesystem::is_regular_file(histFile))
        return "";
    if (access(histFile.c_str(), isRead ? R_OK : W_OK) != 0)
        return "";
    return histFile.string();
}

std::vector<std::string> Shell::getHistory() const
{
    return std::vector<std::string>(commandHistory.begin(), commandHistory.end());
}

std::string Shell::getHistoryItem(size_t index) const
{
    if (index < commandHistory.size())
    {
        return commandHistory[index];
    }
    return "";
}

void Shell::addToHistory(const std::string &command)
{
    if (command.empty() || (!commandHistory.empty() && commandHistory.back() == command))
        return;

    commandHistory.push_back(command);
    if (commandHistory.size() > MAX_HISTORY_SIZE)
        commandHistory.pop_front();

    syncHistoryToReadline();
}

size_t Shell::getLastAppendIndex() const
{
    return lastAppendIndex;
}

void Shell::setLastAppendIndex(size_t index)
{
    lastAppendIndex = index;
}

void Shell::setupOnStart()
{
    const auto histFile = getHistPath(true);
    if (histFile.empty())
        return;
    std::ifstream file(histFile);
    if (!file.is_open())
        return;
    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            commandHistory.push_back(line);
            if (commandHistory.size() > MAX_HISTORY_SIZE)
                commandHistory.pop_front();
        }
    }

    for (const auto &cmd : commandHistory)
        add_history(cmd.c_str());

    lastAppendIndex = commandHistory.size();
}

void Shell::syncHistoryOnExit()
{
    const auto histFile = getHistPath(false);
    if (histFile.empty())
        return;
    std::ofstream file(histFile);
    if (!file.is_open())
        return;
    auto history = getHistory();
    for (const auto &cmd : history)
    {
        file << cmd << std::endl;
    }
    lastAppendIndex = commandHistory.size();
}

void Shell::syncHistoryToReadline()
{
    if (!commandHistory.empty())
    {
        add_history(commandHistory.back().c_str());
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
