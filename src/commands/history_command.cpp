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
void HistoryCommand::execute(const std::vector<std::string> &args)
{

    if (!args.empty() && args[0] == "-r")
    {
        if (args.size() < 2)
            return;

        std::string filepath = args[1];
        if (!readHistoryFromFile(filepath))
            return;
    }

    auto history = historyProvider->getHistory();

    int startIndex = 0;
    if (!args.empty())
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

    for (size_t i = startIndex; i < history.size(); ++i)
        std::cout << std::setw(5) << (i + 1) << " " << history[i] << std::endl;
}