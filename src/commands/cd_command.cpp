#include "cd_command.h"
#include "iostream"

void CdCommand::execute(const std::vector<std::string> &args)
{
    if (!args.empty())
    {
        std::filesystem::path destination;
        if (args[0].starts_with('~'))
        {
            const std::string &target = args[0].size() > 1 ? args[0].substr(2) : args[0].substr(1);
            destination = std::filesystem::path(std::getenv("HOME")) / std::filesystem::path(target);
        }
        else
        {
            destination = std::filesystem::current_path() / std::filesystem::path(args[0]);
        }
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