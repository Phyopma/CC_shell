#include "input_parser.h"

std::vector<std::string> InputParser::splitBySpace(const std::string &input)
{
    std::string current;
    std::vector<std::string> tokens;

    bool inSingleQuote = false;
    bool inDoubleQuote = false;
    bool nextEscape = false;

    for (size_t i = 0; i < input.length(); ++i)
    {
        char c = input[i];

        if (nextEscape)
        {
            current += c;
            nextEscape = false;
        }
        else if (c == '\\' && !inSingleQuote && !inDoubleQuote)
        {
            nextEscape = true;
        }

        else if (c == '\'' && !inDoubleQuote)
        {
            inSingleQuote = !inSingleQuote;
            continue;
        }
        else if (c == '\"' && !inSingleQuote)
        {
            inDoubleQuote = !inDoubleQuote;
            continue;
        }
        else if (c == ' ' && !inSingleQuote && !inDoubleQuote)
        {
            if (!current.empty())
            {
                tokens.push_back(current);
                current.clear();
            }
        }
        else
        {
            current += c;
        }
    }

    if (!current.empty())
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
