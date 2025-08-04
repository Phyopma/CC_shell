#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include <memory>
#include "command_registry.h"
#include "../core/redirection_manager.h"
#include "readline_manager.h"
#include "pipeline_manager.h"

class Shell
{
public:
    Shell() : commandRegistry(std::make_unique<CommandRegistry>()),
              readlineManager(std::make_unique<ReadlineManager>(commandRegistry.get())),
              pipelineManager(std::make_unique<PipelineManager>(commandRegistry.get())) {};
    void run();

private:
    std::vector<std::string> parseInput(const std::string &input);
    void executeCommand(const std::string &command, const std::vector<std::string> &args, const std::vector<Redirection> &redirections);
    void executeParsedInput(const std::string &input);

    std::unique_ptr<CommandRegistry> commandRegistry;
    std::unique_ptr<ReadlineManager> readlineManager;
    std::unique_ptr<PipelineManager> pipelineManager;
};

#endif // SHELL_H
