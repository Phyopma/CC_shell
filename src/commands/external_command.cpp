#include "external_command.h"

void ExternalCommand::execute(const std::vector<std::string> &args)
{
    // std::cout << "Program was passed " << 1 + args.size() << " args (including program name)." << std::endl;
    // std::cout << "Arg #0 (program name): " << this->getName() << std::endl;
    // for (int i = 0; i < args.size(); ++i)
    // {
    //     std::cout << "Arg #" << i + 1 << ": " << args[i] << std::endl;
    // }
    // std::cout << "Program Signature: " << fork() << std::endl;
    std::string cmd = this->getName();
    for (const auto &arg : args)
    {
        cmd += " ";
        cmd += arg;
    }
    std::system(cmd.c_str());
}
