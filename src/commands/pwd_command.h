#ifndef PWD_COMMAND_H
#define PWD_COMMAND_H

#include "command.h"
#include <filesystem>

class PwdCommand : public Command
{
public:
    PwdCommand() : Command(BUILT_IN) {}
    void execute(const std::vector<std::string> &args) override;
    std::string getName() const override { return "pwd"; }
};
#endif // PWD_COMMAND_H