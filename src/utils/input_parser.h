#ifndef INPUT_PARSER_H
#define INPUT_PARSER_H

#include <cstdlib>
#include <string>
#include <vector>
#include <sstream>
#include <filesystem>
#include <iostream>
#include <unistd.h>
#include <optional>

typedef enum
{
    STDIN = 0,
    STDOUT = 1,
    STDERR = 2
} FileDescriptor;

typedef struct
{
    FileDescriptor fd;
    std::string filename;
    bool append; // true for >>, false for >

} Redirection;

typedef struct
{
    std::string command;
    std::vector<std::string> args;
    std::vector<Redirection> redirections;
} ParsedCommand;

class InputParser
{
public:
    static std::vector<std::string> splitBySpace(const std::string &input);
    static std::optional<std::filesystem::path> findInPath(const std::string &cmd);
    static ParsedCommand parsedCommandWithRedirection(const std::string &input);
};

#endif // INPUT_PARSER_H
