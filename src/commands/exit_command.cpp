#include "exit_command.h"
#include "../core/shell.h"
#include <cstdlib>

void ExitCommand::execute(const std::vector<std::string> &args)
{
    if (shell_)
    {
        shell_->syncHistoryOnExit();
    }
    if (args.size() > 0)
    {
        exit(std::stoi(args[0]));
    }
    else
    {
        exit(1);
    }
}
