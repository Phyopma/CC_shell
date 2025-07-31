#include <iostream>
#include <string>
#include <vector>
#include <sstream>

std::vector<std::string> splitBySpace(const std::string &input)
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

int main()
{
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string input;
  while (true)
  {
    std::cout << "$ ";
    std::getline(std::cin, input);
    std::vector<std::string> currentLine = splitBySpace(input);
    if (currentLine[0] == "exit")
    {
      exit((std::stoi)(currentLine[1]));
    }
    std::cout
        << input << ": command not found"
        << std::endl;
  }
}
