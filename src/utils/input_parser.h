#ifndef INPUT_PARSER_H
#define INPUT_PARSER_H

#include <cstdlib>
#include <string>
#include <vector>
#include <filesystem>
#include <iostream>
#include <unistd.h>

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

typedef struct
{
    std::vector<ParsedCommand> commands;
    bool isPipeline;
} ParsedPipeline;

class InputParser
{
public:
    static std::vector<std::string> splitBySpace(const std::string &input);
    static ParsedCommand parsedCommandWithRedirection(const std::string &input);
    static ParsedPipeline parsedPipeline(const std::string &input);
};

#endif // INPUT_PARSER_H
