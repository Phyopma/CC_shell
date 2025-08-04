#include "external_command.h"
#include <sys/wait.h>
#include <unistd.h>

void ExternalCommand::execute(const std::vector<std::string> &args)
{

    auto argv = buildArgv(args);

    pid_t pid = fork();
    if (pid == 0)
    {
        // Child process
        execv(path_.c_str(), const_cast<char **>(argv.data()));
        // If execv returns, there was an error
        perror("execv failed");
        exit(1);
    }
    else if (pid > 0)
    {
        // Parent process - wait for child to complete
        int status;
        waitpid(pid, &status, 0);
    }
    else
    {
        // Fork failed
        perror("fork failed");
    }
}

void ExternalCommand::executeInCurrentProcess(const std::vector<std::string> &args)
{
    // for use in pipelines where fork/exec is handled externally
    auto argv = buildArgv(args);
    execv(path_.c_str(), const_cast<char **>(argv.data()));
    perror("execv failed");
    exit(1);
}

std::vector<const char *> ExternalCommand::buildArgv(const std::vector<std::string> &args)
{
    std::vector<const char *> argv;
    argv.push_back(const_cast<char *>(name_.c_str()));

    for (const auto &arg : args)
    {
        argv.push_back(const_cast<char *>(arg.c_str()));
    }
    argv.push_back(nullptr);
    return argv; // execv req null-terminated array
}
