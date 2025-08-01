#include "pwd_command.h"
#include <iostream>

void PwdCommand::execute(const std::vector<std::string> &args)
{
    std::cout << std::filesystem::current_path().c_str() << std::endl;
}
