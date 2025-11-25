
#pragma once
#include "evxa/CommandNotification.hxx"
#include <iostream>
#include <mutex>
#include <thread>
#include <atomic>
#include <condition_variable>

class BasicCommandNotification : public CommandNotification
{
public:
    BasicCommandNotification(const TestheadConnection& thc);
    virtual ~BasicCommandNotification();

    const std::string getLastMessage()
    {
        std::lock_guard<std::mutex> lck(mtx);
        return lastMessage;
    }

    void clear()
    {
        std::lock_guard<std::mutex> lck(mtx);
        lastMessage.clear();
    }

    bool waitFor(const char* str, int timeout = 5000)
    {
        int timeoutCount = timeout / 100;

        std::unique_lock<std::mutex> lock(mtx);
        while (lastMessage.find(str) == lastMessage.npos && --timeoutCount)
            condVar.wait_for(lock, std::chrono::milliseconds(100), []{return false;});

        return (lastMessage.find(str) != lastMessage.npos);
    }

    virtual void RecipeStatus(const EVX_RECIPE_PARSE_STATUS recipe_status) override
    {
        messageReceived(getRecipeParseStatusName(recipe_status));
    }

    // virtual void RecipeDecodeAvailable(const char* recipe_text, bool& result) override {}
    // virtual void RecipeDecode(const char* recipe_text) override {}

    void stopReconnect();

    bool Connect();
    bool connected() { return isConnected; }

private:
    std::shared_ptr<std::thread> commandNotificationThread;
    std::atomic<bool>            exitLoop;
    std::atomic<bool>            reconnect;
    std::atomic<bool>            isConnected;
    std::mutex                   mtx;
    std::condition_variable      condVar;
    std::string                  lastMessage;
    void                         commandNotificationMainLoop();
    void                         commandNotificationSignalStop();

    void messageReceived(std::string&& Message)
    {
        std::lock_guard<std::mutex> lck(mtx);
        lastMessage = Message;
        condVar.notify_one();
    }
};
