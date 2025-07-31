#include "echo_command.h"
#include <iostream>

void EchoCommand::execute(const std::vector<std::string> &args)
{
    for (size_t i = 0; i < args.size(); ++i)
    {
        std::cout << args[i];
        if (i < args.size() - 1)
        {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
}
