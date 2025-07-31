#ifndef INPUT_PARSER_H
#define INPUT_PARSER_H

#include <string>
#include <vector>

class InputParser
{
public:
    static std::vector<std::string> splitBySpace(const std::string &input);
};

#endif // INPUT_PARSER_H
