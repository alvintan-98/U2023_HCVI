#pragma once
#include "uxi/Uxi.h"
#include "uxi/UxiManager.h"
#include <condition_variable>
#include <atomic>
#include <mutex>

class GemCallback : public LTXC::Uxi::GemNotifyCallbackServant
{
public:
    unsigned GetNumberMessages();
    std::string GetLastMessage();
    void clear();
    bool waitFor(const std::string& expectedMessages, int timeout = 10);

protected:
    virtual void GemTerminalMessage(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ , uint32_t /* MessageID*/) override;

private:
    std::mutex mtx;
    std::condition_variable condVar;
    std::vector<std::string> receivedMessages;
};
