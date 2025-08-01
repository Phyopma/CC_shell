#ifndef CD_COMMAND_H
#define CD_COMMAND_H

#include "command.h"
#include "filesystem"

class CdCommand : public Command
{
public:
    CdCommand() : Command(BUILT_IN) {}
    void execute(const std::vector<std::string> &args) override;
    std::string getName() const override { return "cd"; }
};

#endif