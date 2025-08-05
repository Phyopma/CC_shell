#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include <memory>
#include <deque>
#include "command_registry.h"
#include "../core/redirection_manager.h"
#include "readline_manager.h"
#include "pipeline_manager.h"
#include "history_provider.h"
#include "../commands/history_command.h"
#include "../commands/exit_command.h"

class Shell : public HistoryProvider
{
public:
    Shell() : commandRegistry(std::make_unique<CommandRegistry>()),
              readlineManager(std::make_unique<ReadlineManager>(commandRegistry.get())),
              pipelineManager(std::make_unique<PipelineManager>(commandRegistry.get()))
    {
        commandRegistry->registerCommand(std::make_unique<ExitCommand>(this));
        commandRegistry->registerCommand(std::make_unique<HistoryCommand>(this));
        setupOnStart();
    };
    void run();
    const std::string getHistPath(bool isRead);

    // HistoryProvider Interface methods
    virtual std::vector<std::string> getHistory() const override;
    virtual std::string getHistoryItem(size_t index) const override;
    virtual void addToHistory(const std::string &command) override;
    virtual size_t getLastAppendIndex() const override;
    virtual void setLastAppendIndex(size_t index) override;
    void syncHistoryOnExit();

private:
    void setupOnStart();
    void syncHistoryToReadline();
    std::vector<std::string> parseInput(const std::string &input);
    void executeCommand(const std::string &command, const std::vector<std::string> &args, const std::vector<Redirection> &redirections);
    void executeParsedInput(const std::string &input);

    std::unique_ptr<CommandRegistry> commandRegistry;
    std::unique_ptr<ReadlineManager> readlineManager;
    std::unique_ptr<PipelineManager> pipelineManager;

    std::deque<std::string> commandHistory;
    static constexpr size_t MAX_HISTORY_SIZE = 1000;
    size_t lastAppendIndex = 0;
};

#endif // SHELL_H
