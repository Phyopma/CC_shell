#ifndef TYPE_COMMAND_H
#define TYPE_COMMAND_H

#include "command.h"
#include "external_command.h"
#include <iostream>
#include "../utils/input_parser.h"
#include "../core/command_registry.h"

class TypeCommand : public Command
{
public:
    TypeCommand(CommandRegistry *registry) : Command(BUILT_IN), registry_(registry) {}
    void execute(const std::vector<std::string> &args) override;
    std::string getName() const override { return "type"; }

private:
    CommandRegistry *registry_;
};

#endif // TYPE_COMMAND_H
