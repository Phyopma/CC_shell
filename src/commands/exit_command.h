#ifndef EXIT_COMMAND_H
#define EXIT_COMMAND_H

#include "command.h"

class ExitCommand : public Command
{
public:
    ExitCommand() : Command(BUILT_IN) {}
    void execute(const std::vector<std::string> &args) override;
    std::string getName() const override { return "exit"; }
};

#endif // EXIT_COMMAND_H
