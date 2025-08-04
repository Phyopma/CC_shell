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
            if (inDoubleQuote && doubleEscapes.find(c) == doubleEscapes.cend())
            {
                current += '\\';
            }

            current += c;
            nextEscape = false;
            continue;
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
        if (c == '"' && !inSingleQuote)
        {
            inDoubleQuote = !inDoubleQuote;
            continue;
        }

        if (c == ' ' && !inSingleQuote && !inDoubleQuote)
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

ParsedCommand InputParser::parsedCommandWithRedirection(const std::string &input)
{
    std::vector<std::string> tokens = splitBySpace(input);
    ParsedCommand result;

    if (tokens.empty())
        return result;

    result.command = tokens[0];

    for (size_t i = 1; i < tokens.size(); ++i)
    {
        const std::string &token = tokens[i];

        bool consumed = false;

        if (token == ">" || token == "1>")
        {
            if (i + 1 < tokens.size())
            {
                result.redirections.push_back({FileDescriptor::STDOUT, tokens[i + 1], false});
                ++i;
                consumed = true;
            }
        }
        else if (token == "2>")
        {
            if (i + 1 < tokens.size())
            {
                result.redirections.push_back({FileDescriptor::STDERR, tokens[i + 1], false});
                ++i;
                consumed = true;
            }
        }
        else if (token == "1>>" || token == ">>")
        {
            if (i + 1 < tokens.size())
            {
                result.redirections.push_back({FileDescriptor::STDOUT, tokens[i + 1], true});
                ++i;
                consumed = true;
            }
        }

        else if (token == "2>>")
        {
            if (i + 1 < tokens.size())
            {
                result.redirections.push_back({FileDescriptor::STDERR, tokens[i + 1], true});
                i++;
                consumed = true;
            }
        }
        else
        {
            size_t pos = 0;

            while (pos < token.size() && std::isdigit(token[pos]))
                ++pos;
            if (pos > 0)
            {
                bool append = false;
                size_t arrow_len = 0;

                if (pos < token.size() && token[pos] == '>')
                {
                    if (pos + 1 < token.size() && token[pos + 1] == '>')
                    {
                        append = true;
                        arrow_len = 2;
                    }
                    else
                    {
                        arrow_len = 1;
                    }

                    std::string fdStr = token.substr(0, pos);
                    int fdNum = std::stoi(fdStr);
                    FileDescriptor fd = FileDescriptor::STDOUT;

                    switch (fdNum)
                    {
                    case 0:
                    {
                        fd = FileDescriptor::STDIN;
                        break;
                    }
                    case 1:
                    {
                        fd = FileDescriptor::STDOUT;
                        break;
                    }
                    case 2:
                    {
                        fd = FileDescriptor::STDERR;
                        break;
                    }
                    default:
                    {
                        fd = FileDescriptor::STDOUT;
                    }
                    }

                    std::string remainder = token.substr(pos + arrow_len);
                    if (!remainder.empty())
                    {
                        result.redirections.push_back({fd, remainder, append});
                        consumed = true;
                    }
                    continue;
                }
            }
        }
        if (!consumed)
            result.args.push_back(token);
    }
    return result;
}

ParsedPipeline InputParser::parsedPipeline(const std::string &input)
{
    ParsedPipeline result;
    result.isPipeline = false;

    // check if | contains in input
    size_t pipePos = input.find('|');

    if (pipePos == std::string::npos)
    {
        // no pipe, single command
        result.commands.push_back(parsedCommandWithRedirection(input));
        return result;
    }

    result.isPipeline = true;

    // split by pipe and parse each segment

    std::string remaining = input;
    while (!remaining.empty())
    {
        size_t pos = remaining.find('|');
        std::string segment;
        if (pos == std::string::npos)
        {
            segment = remaining;
            remaining.clear();
        }
        else
        {
            segment = remaining.substr(0, pos);
            remaining = remaining.substr(pos + 1);
        }

        if (segment.find_first_not_of(" \t") == std::string::npos)
        {
            continue;
        }
        result.commands.push_back(parsedCommandWithRedirection(segment));
    }
    return result;
}
