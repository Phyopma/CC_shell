#ifndef REDIRECTION_MANAGER_H
#define REDIRECTION_MANAGER_H

#include <vector>
#include <unordered_map>
#include "../utils/input_parser.h"

class RedirectionManager
{

public:
    RedirectionManager() = default;
    ~RedirectionManager() { restoreRedirections(); }

    bool applyRedirection(const std::vector<Redirection> &redirections);
    void restoreRedirections();

private:
    std::unordered_map<int, int> saveFds; // fd -> backup_fd
    std::vector<int> openFiles;
};
#endif // REDIRECTION_MANAGER_H