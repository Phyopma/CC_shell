#include "external_command.h"
#include <sys/wait.h>
#include <unistd.h>

void ExternalCommand::execute(const std::vector<std::string> &args)
{

    std::vector<char *> argv;
    argv.push_back(const_cast<char *>(name_.c_str()));

    for (const auto &arg : args)
    {
        argv.push_back(const_cast<char *>(arg.c_str()));
    }

    argv.push_back(nullptr); // execv req null-terminated array

    pid_t pid = fork();
    if (pid == 0)
    {
        // Child process
        execv(path_.c_str(), argv.data());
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
