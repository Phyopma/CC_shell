#include "type_command.h"
#include <iostream>

void TypeCommand::execute(const std::vector<std::string> &args)
{
    // if (!registry_) {
    // }

    // if (args.empty()) {
    // }

    const std::string &target = args[0];
    std::cout << target;
    const Command *targetCommand = registry_->findCommand(target);
    if (targetCommand != nullptr)
    {
        std::cout << " is a shell " << targetCommand->getType() << std::endl;
        return;
    }
    std::cout << ": not found" << std::endl;
}
