#include "history_command.h"
#include <iostream>
#include <iomanip>

void HistoryCommand::execute(const std::vector<std::string> &args)
{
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