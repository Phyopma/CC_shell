#ifndef EXTERNAL_COMMAND_H
#define EXTERNAL_COMMAND_H

#include "command.h"
#include "filesystem"
#include "../utils/input_parser.h"

class ExternalCommand : public Command
{
public:
    ExternalCommand(const std::string &name, const std::filesystem::path &path) : Command(EXTERNAL), name_(name), path_(path)
    {
    }
    void execute(const std::vector<std::string> &args) override;
    void executeInCurrentProcess(const std::vector<std::string> &args);
    std::string getName() const override { return name_; }
    std::filesystem::path getPath() { return path_; }

private:
    std::string name_;
    std::filesystem::path path_;
    std::vector<const char *> buildArgv(const std::vector<std::string> &args);
};

#endif // EXTERNAL_COMMAND_H