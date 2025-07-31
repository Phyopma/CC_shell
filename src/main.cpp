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
    std::string command;
    std::vector<std::string> args;
    if (currentLine.size() > 0)
    {
      command = currentLine[0];
      args = std::vector<std::string>(currentLine.begin() + 1, currentLine.end());
    }
    else
    {
      exit(1);
    }

    if (command == "exit")
    {
      if (args.size() > 0)
      {
        exit(std::stoi(args[0]));
      }
      else
      {
        exit(1);
      }
    }
    else if (command == "echo")
    {
      for (const std::string &cur : args)
      {
        std::cout << cur << " ";
      }
      std::cout << std::endl;
    }
    else
    {
      std::cout
          << input << ": command not found"
          << std::endl;
    }
  }
}
