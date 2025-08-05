#ifndef HISTORY_PROVIDER_H
#define HISTORY_PROVIDER_H

#include <vector>
#include <string>

class HistoryProvider
{
public:
    virtual ~HistoryProvider() = default;
    virtual std::vector<std::string> getHistory() const = 0;
    virtual std::string getHistoryItem(size_t index) const = 0;
    virtual void addToHistory(const std::string &command) = 0;
    virtual size_t getLastAppendIndex() const = 0;
    virtual void setLastAppendIndex(size_t index) = 0;
};

#endif // HISTORY_PROVIDER_H