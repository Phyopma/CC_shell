#ifndef EXIT_COMMAND_H
#define EXIT_COMMAND_H

#include "command.h"

class Shell;
class ExitCommand : public Command
{
public:
    ExitCommand(Shell *shell) : Command(BUILT_IN), shell_(shell) {}
    void execute(const std::vector<std::string> &args) override;
    std::string getName() const override { return "exit"; }

private:
    Shell *shell_;
};

#endif // EXIT_COMMAND_H
