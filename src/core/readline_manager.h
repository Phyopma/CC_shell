#ifndef READLINE_MANAGER_H
#define READLINE_MANAGER_H

#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <readline/history.h>
#include <readline/readline.h>
#include "../utils/input_parser.h"
#include <cstring>
#include "command_registry.h"

class ReadlineManager
{
public:
    ReadlineManager(CommandRegistry *cmdReg) : commandRegistry(cmdReg)
    {
        instance = this;
        setupCompletion();
    };
    ~ReadlineManager() { instance = nullptr; }

    std::string getInput(const std::string &prompt);
    void setupCompletion();

private:
    CommandRegistry *commandRegistry;
    static ReadlineManager *instance;

    // completion
    static char **commandCompletion(const char *text, int start, int end);
    static char *commandGenerator(const char *text, int state);
};

#endif