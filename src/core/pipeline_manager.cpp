#include "pipeline_manager.h"
#include <iostream>
#include <fcntl.h>

bool PipelineManager::executePipeline(const std::vector<ParsedCommand> &commands)
{
    if (commands.empty())
        return false;
    // sigle command , no pipeline
    if (commands.size() == 1)
        return commandRegistry->executeCommand(commands[0].command, commands[0].args);

    std::vector<int> pipes;
    std::vector<pid_t> children;

    // create pipes (n - 1 pipes for n commands)
    for (size_t i = 0; i < commands.size() - 1; ++i)
    {
        int pipefd[2]; // output and input
        if (pipe(pipefd) == -1)
            return false;
        pipes.push_back(pipefd[0]); // read end
        pipes.push_back(pipefd[1]); // write end
    }

    // execute each
    for (size_t i = 0; i < commands.size(); ++i)
    {
        pid_t pid = fork();

        if (pid == -1)
            return false;

        if (pid == 0)
        {
            // in child process
            int inputFd = STDIN_FILENO;
            int outputFd = STDOUT_FILENO;

            // setup input (from previous output)
            if (i > 0)
                inputFd = pipes[(i - 1) * 2]; // read end of previous pipe

            // setup output (to next pipe)
            if (i < commands.size() - 1)
            {
                outputFd = pipes[i * 2 + 1]; // write end of current pipe
            }

            // close all pipe fds in child except from current fd
            for (int fd : pipes)
            {
                if (fd != inputFd && fd != outputFd)
                {
                    close(fd);
                }
            }

            if (!executeCommandInChild(commands[i], inputFd, outputFd))
            {
                exit(1);
            }
            exit(0);
        }
        else
        {
            children.push_back(pid);
        }
    }

    // close all pipes in parent
    for (int fd : pipes)
        close(fd);

    // wait for all children
    bool success = true;
    for (pid_t pid : children)
    {
        int status;
        waitpid(pid, &status, 0);
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
            success = false;
    }
    return success;
}

bool PipelineManager::executeCommandInChild(const ParsedCommand &cmd, int inputFd, int outputFd)
{
    // setup
    setupPipeRedirections(inputFd, outputFd);

    // apply redirection
    if (!cmd.redirections.empty())
    {
        RedirectionManager redirManager;
        if (!redirManager.applyRedirection(cmd.redirections))
        {
            return false;
        } // redirManager destructor will clean
    }
    // execute
    return commandRegistry->executeCommandInCurrentProcess(cmd.command, cmd.args);
}

void PipelineManager::setupPipeRedirections(int inputFd, int outputFd)
{
    if (inputFd != STDIN_FILENO)
    {
        dup2(inputFd, STDIN_FILENO);
        close(inputFd);
    }

    if (outputFd != STDOUT_FILENO)
    {
        dup2(outputFd, STDOUT_FILENO);
        close(outputFd);
    }
}
