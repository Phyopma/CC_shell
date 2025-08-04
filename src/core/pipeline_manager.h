#ifndef PIPELINE_MANAGER_H
#define PIPELINE_MANAGER_H

#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#include "../utils/input_parser.h"
#include "command_registry.h"
#include "redirection_manager.h"

class PipelineManager
{
public:
    explicit PipelineManager(CommandRegistry *registry) : commandRegistry(registry) {}

    bool executePipeline(const std::vector<ParsedCommand> &commands);

private:
    CommandRegistry *commandRegistry;

    bool executeCommandInChild(const ParsedCommand &cmd, int inputFd, int outputFd);
    void setupPipeRedirections(int inputFd, int outputFd);
};

#endif // PIPELINE_MANAGER_H