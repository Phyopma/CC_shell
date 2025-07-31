#include "input_parser.h"

std::vector<std::string> InputParser::splitBySpace(const std::string &input)
{
    std::istringstream iss(input);
    std::string current;
    std::vector<std::string> tokens;

    while (iss >> current)
    {
        tokens.push_back(current);
    }
    return tokens;
}

std::optional<std::filesystem::path> InputParser::findInPath(const std::string &cmd)
{
    const char *path_cstr = std::getenv("PATH");
    if (!path_cstr)
        return std::nullopt;

    std::string path_env = path_cstr;
    std::istringstream ss(path_env);
    std::string dir;
    while (std::getline(ss, dir, ':'))
    {
        if (dir.empty())
            continue;
        auto candidate = std::filesystem::path(dir) / cmd;
        if (!std::filesystem::is_regular_file(candidate))
            continue;
        if (access(candidate.c_str(), X_OK) == 0)
        {
            return candidate;
        }
    }
    return std::nullopt;
}
