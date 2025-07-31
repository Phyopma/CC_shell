#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>
#include <ostream>

typedef enum
{
    BUILT_IN,
    EXTERNAL
} CommandType;

class Command
{
public:
    explicit Command(CommandType t) : type(t) {}
    virtual ~Command() = default;
    virtual void execute(const std::vector<std::string> &args) = 0;
    virtual std::string getName() const = 0;
    CommandType getType() const { return type; }
    static const char *to_string(CommandType t)
    {
        switch (t)
        {
        case BUILT_IN:
            return "builtin";
        case EXTERNAL:
            return "external";
        default:
            return "";
        }
    }

private:
    CommandType type;
};

inline std::ostream &operator<<(std::ostream &os, CommandType t)
{
    return os << Command::to_string(t);
}

#endif // COMMAND_H
