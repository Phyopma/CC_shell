#include "input_parser.h"
#include <sstream>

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
