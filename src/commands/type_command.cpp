#include "type_command.h"

void TypeCommand::execute(const std::vector<std::string> &args)
{
    const std::string &target = args[0];
    std::cout << target;

    Command *targetCommand = registry_->findCommand(target);
    // std::unique_ptr<Command> targetCommand(registry_->findCommand(target));
    if (targetCommand != nullptr)
    {
        if (targetCommand->getType() == BUILT_IN)
        {
            std::cout << " is a shell " << targetCommand->getType() << std::endl;
        }
        else if (targetCommand->getType() == EXTERNAL)
        {
            std::cout << " is " << ((ExternalCommand *)targetCommand)->getPath().string() << std::endl;
            delete targetCommand;
        }
        return;
    }

    std::cout << ": not found" << std::endl;
}
