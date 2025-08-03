#include "redirection_manager.h"
#include <fcntl.h>
#include <unistd.h>
#include <iostream>

bool RedirectionManager::applyRedirection(const std::vector<Redirection> &redirections)
{
    for (const auto &redir : redirections)
    {
        // save original fd if not already save
        if (saveFds.find(redir.fd) == saveFds.end())
        {
            saveFds[redir.fd] = dup(redir.fd);
        }

        // open target files
        int flags = O_WRONLY | O_CREAT;

        if (redir.append)
        {
            flags |= O_APPEND;
        }
        else
        {
            flags |= O_TRUNC;
        }

        int targetFd = open(redir.filename.c_str(), flags, 0644);
        if (targetFd == -1)
        {
            restoreRedirections();
            return false;
        }

        openFiles.push_back(targetFd);

        // Redirect
        if (dup2(targetFd, redir.fd) == -1)
        {
            restoreRedirections();
            return false;
        }
        close(targetFd);
    }
    return true;
}

void RedirectionManager::restoreRedirections()
{

    for (const auto &entry : saveFds)
    {
        dup2(entry.second, entry.first); // replacing old with new
        close(entry.second);             // close new
    }

    saveFds.clear();

    // close any files opened
    for (int fd : openFiles)
    {
        close(fd);
    }

    openFiles.clear();
}
