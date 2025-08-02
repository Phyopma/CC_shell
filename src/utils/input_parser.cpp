#include "input_parser.h"
#include <unordered_set>

std::vector<std::string> InputParser::splitBySpace(const std::string &input)
{
    std::string current;
    std::vector<std::string> tokens;

    bool inSingleQuote = false;
    bool inDoubleQuote = false;
    bool nextEscape = false;
    std::unordered_set<char> doubleEscapes = {'\\', '"', '$', '`'};

    for (size_t i = 0; i < input.length(); ++i)
    {
        char c = input[i];

        if (nextEscape)
        {
            if (inDoubleQuote)
            {
                if (doubleEscapes.find(c) == doubleEscapes.cend())
                {
                    current += '\\';
                }
                current += c;
                nextEscape = false;
                continue;
            }
            else
            {
                current += c;
                nextEscape = false;
                continue;
            }
        }

        if (c == '\\' && !inSingleQuote)
        {
            nextEscape = true;
            continue;
        }

        if (c == '\'' && !inDoubleQuote)
        {
            inSingleQuote = !inSingleQuote;
            continue;
        }
        else if (c == '"' && !inSingleQuote)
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

    if (inSingleQuote || inDoubleQuote)
    {
        std::cout << "Unmatched quote in input" << std::endl;
        exit(1);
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
