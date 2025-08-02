#include "cd_command.h"
#include "iostream"

void CdCommand::execute(const std::vector<std::string> &args)
{
    if (args.empty())
        return;

    std::filesystem::path destination;
    const std::string &input = args[0];

    if (input.starts_with('~'))
    {
        const char *home = std::getenv("HOME");
        if (!home)
            return;

        std::string relativePath = input.size() > 1 ? input.substr(2) : input.substr(1); // remove '~/' or '~'
        destination = std::filesystem::path(home) / relativePath;
    }
    else
    {
        destination = std::filesystem::current_path() / input;
    }

    if (std::filesystem::is_directory(destination))
    {
        std::filesystem::current_path(destination);
    }
    else
    {
        std::cout << this->getName() << ": " << input << ": No such file or directory" << std::endl;
    }
}