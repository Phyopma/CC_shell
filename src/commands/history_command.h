#ifndef HISTORY_COMMAND_H
#define HISTORY_COMMAND_H

#include "command.h"
#include "../core/history_provider.h"

class HistoryCommand : public Command
{
public:
    HistoryCommand(HistoryProvider *provider) : Command(BUILT_IN), historyProvider(provider) {}
    void execute(const std::vector<std::string> &args) override;
    std::string getName() const override { return "history"; }

private:
    HistoryProvider *historyProvider;
};

#endif // HISTORY_COMMAND_H
