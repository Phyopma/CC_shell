#include "cd_command.h"
#include "iostream"

void CdCommand::execute(const std::vector<std::string> &args)
{
    if (!args.empty())
    {
        auto destination = std::filesystem::current_path() / std::filesystem::path(args[0]);
        if (std::filesystem::is_directory(destination))
        {
            std::filesystem::current_path(destination);
        }
        else
        {
            // cd: /does_not_exist: No such file or directory
            std::cout << this->getName() << ": " << args[0] << ": No such file or directory" << std::endl;
        }
    }
}