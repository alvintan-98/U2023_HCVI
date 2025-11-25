#include "uxi/Uxi.h"
#include "uxi/UxiManager.h"
#include <condition_variable>

class StreamCallback : public LTXC::Uxi::StreamCallbackServant
{
public:
    StreamCallback(LTXC::Uxi::UxiManager& manager);
    ~StreamCallback() { }

    const std::string getLastMessage() const
    {
        std::lock_guard<std::mutex> lck(mtx);
        return lastMessage;
    }
    const std::string getLog() const
    {
        std::lock_guard<std::mutex> lck(mtx);
        return log;
    }
    void clear()
    {
        std::lock_guard<std::mutex> lck(mtx);
        log.clear();
        lastMessage.clear();
    }

    void waitFor(const char* str)
    {
        std::unique_lock<std::mutex> lock(mtx);
        while (log.find(str) == log.npos)
            condVar.wait(lock);
    }

private:
    virtual void Message(LTXC::Uxi::TimestampData&& Timestamp,
                         std::string&&              MessageStr,
                         int32_t                    MessageSerialNumber,
                         bool                       ResponseNeeded,
                         int32_t                    Module,
                         LTXC::Uxi::StreamType      Source) override;

    virtual void Response(LTXC::Uxi::TimestampData &&/* Timestamp*/ ,
                         std::string &&/* MessageStr*/ , 
                         int32_t /* SequenceNumber*/ , 
                         int32_t /* Module*/ ) override;

    LTXC::Uxi::UxiManager&  manager;
    std::string             lastMessage;
    std::string             log;
    mutable std::mutex      mtx;
    std::condition_variable condVar;

    void messageReceived(std::string&& Message)
    {
        std::lock_guard<std::mutex> lck(mtx);
        lastMessage = Message;
        condVar.notify_one();
    }
};
