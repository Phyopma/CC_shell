#ifndef ECHO_COMMAND_H
#define ECHO_COMMAND_H

#include "command.h"

class EchoCommand : public Command
{
public:
    EchoCommand() : Command(BUILT_IN) {}
    void execute(const std::vector<std::string> &args) override;
    std::string getName() const override { return "echo"; }
};

#endif // ECHO_COMMAND_H
