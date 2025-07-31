#include "type_command.h"

void TypeCommand::execute(const std::vector<std::string> &args)
{
    const std::string &target = args[0];
    std::cout << target;

    const Command *targetCommand = registry_->findCommand(target);
    // finding in cmd reg
    if (targetCommand != nullptr)
    {
        std::cout << " is a shell " << targetCommand->getType() << std::endl;
        return;
    }

    auto result = InputParser::findInPath(target);

    if (result)
    {
        std::cout << " is " << result->string() << std::endl;
    }
    else
    {
        std::cout << ": not found" << std::endl;
    }
}
