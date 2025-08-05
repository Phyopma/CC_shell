#include "readline_manager.h"

ReadlineManager *ReadlineManager::instance = nullptr;
std::string ReadlineManager::getInput(const std::string &prompt)
{

    char *input = readline(prompt.c_str());

    if (input == nullptr)
        return "";

    std::string result(input);

    // if (!result.empty())
    // {
    //     add_history(input);
    // }
    free(input);
    return result;
}

void ReadlineManager::setupCompletion()
{
    // setup readline for command completion
    rl_attempted_completion_function = commandCompletion;
    rl_completion_entry_function = nullptr; // disable file completion
}

void ReadlineManager::initializeHistory()
{
    using_history();

    syncHistoryFromProvider();
}

void ReadlineManager::syncHistoryFromProvider()
{
    if (!historyProvider)
        return;
    clear_history();
    auto history = historyProvider->getHistory();
    for (const auto &cmd : history)
    {
        add_history(cmd.c_str());
    }
}

char **ReadlineManager::commandCompletion(const char *text, int start, int end)
{
    if (start == 0)
        return rl_completion_matches(text, commandGenerator);
    // for arg, disable completion TODO: later implement this
    rl_attempted_completion_over = 1;
    return nullptr;
}

char *ReadlineManager::commandGenerator(const char *text, int state)
{
    static std::vector<std::string> matches;
    static size_t matchIdx;

    // first call
    if (state == 0)
    {
        matches.clear();
        matchIdx = 0;
    }

    std::string prefix(text);
    // builtin commands
    matches = instance->commandRegistry->getAllCommandsStartingWith(prefix);

    if (matchIdx < matches.size())
    {
        return strdup(matches[matchIdx++].c_str());
    }
    return nullptr;
}