#include "history_command.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <filesystem>

bool HistoryCommand::readHistoryFromFile(const std::string &filepath)
{
    std::ifstream file(filepath);
    if (!file.is_open())
        return false;

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            // add each line to history
            historyProvider->addToHistory(line);
        }
    }
    return true;
}
bool HistoryCommand::appendHistoryToFile(const std::string &filepath)
{
    std::ofstream file(filepath, std::ios::app);
    if (!file.is_open())
        return false;

    auto history = historyProvider->getHistory();
    size_t lastAppendIndex = historyProvider->getLastAppendIndex();

    for (size_t i = lastAppendIndex; i < history.size(); ++i)
    {
        file << history[i] << std::endl;
    }

    historyProvider->setLastAppendIndex(history.size());
    return true;
}
bool HistoryCommand::writeHistoryToFile(const std::string &filepath)
{
    std::ofstream file(filepath);
    if (!file.is_open())
    {
        return false;
    }

    auto history = historyProvider->getHistory();
    for (const auto &cmd : history)
        file << cmd << std::endl;
    return true;
}

void HistoryCommand::execute(const std::vector<std::string> &args)
{
    auto history = historyProvider->getHistory();
    int startIndex = 0;
    if (!args.empty())
    {
        if (args[0] == "-r")
        {
            if (args.size() < 2)
                return;

            std::string filepath = args[1];
            if (!readHistoryFromFile(filepath))
                std::cerr << "history: " << filepath << ": cannot read history file" << std::endl;
            return;
        }
        else if (args[0] == "-w")
        {
            if (args.size() < 2)
                return;

            if (!writeHistoryToFile(args[1]))
                std::cerr << "history: cannot write history file" << std::endl;

            historyProvider->setLastAppendIndex(historyProvider->getHistory().size());
            return;
        }
        else if (args[0] == "-a")
        {
            if (args.size() < 2)
                return;

            if (!appendHistoryToFile(args[1]))
            {
                std::cerr << "history: cannot append history file" << std::endl;
            }
            return;
        }
        else
        {
            try
            {
                int numLines = std::stoi(args[0]);
                startIndex = std::max(0, static_cast<int>(history.size() - numLines));
            }
            catch (...)
            {
                return;
            }
        }
    }
    for (size_t i = startIndex; i < history.size(); ++i)
        std::cout << std::setw(5) << (i + 1) << " " << history[i] << std::endl;
}