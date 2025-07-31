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

class InputParser
{
public:
    static std::vector<std::string> splitBySpace(const std::string &input);
    static std::optional<std::filesystem::path> findInPath(const std::string &cmd);
};

#endif // INPUT_PARSER_H
