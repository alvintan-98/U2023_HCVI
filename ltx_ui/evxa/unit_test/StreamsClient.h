#pragma once
#include <evxa/EvxioStreamsClient.hxx>
#include <thread>
#include <atomic>
#include <mutex>
#include <map>
#include <set>
#include <condition_variable>

class BasicEvxioStreamClient : public EvxioStreamsClient
{
public:
    BasicEvxioStreamClient(std::shared_ptr<TestheadConnection> connection);
    virtual ~BasicEvxioStreamClient();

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

    bool waitFor(const char* str, int timeout = 5000)
    {
        std::unique_lock<std::mutex> lock(mtx);
        int timeoutCount = timeout / 100;
        while (log.find(str) == log.npos && --timeoutCount)
            condVar.wait_for(lock, std::chrono::milliseconds(100), []{return false;});

        return (log.find(str) != log.npos);
    }

    // This function is called when there is data available from the evxio process.
    // responseNeeded is a flag that is set when data is expected back.
    // responseNeeded = 1 when data is expected back on the socket.
    // responseNeeded = 0 when no data is expected back.
    // responseAquired is a flag that is set when the response has been sent to
    // evxio.  Since multiple processes can send a response, a flag is used.
    // responseAquired = 1 when response has been received by evxio.
    // responseAauired = 0 when a respsonse has not been received yet.
    // Typically the application will set a variable if responseNeeded and unset
    // the variable when responseAquired is set.
    virtual void EvxioMessage(int responseNeeded, int responseAquired, const char* evxio_msg) override;

    virtual void EvxioMessageWithType(int responseNeeded, int responseAquired, const char* evxioMsg, MsgDeviceType devType) override;

    virtual void EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char* evxio_msg, MsgDeviceType devType, int moduleNum) override;

    // This function is called when there is an error available from the evxio process.
    virtual void ErrorMessage(evx_err_msgrec errMsg) override;

    virtual void ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum) override;

    //  This funciton is called when the response to an error is available from the evxio process.
    virtual void ErrorResponseMessage(evx_err_recv_rec reply) override;

    virtual void ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum) override;

    bool ConnectIOStream();
    bool ConnectErrorStream();
    bool evxioConnected() { return isEvxioConnected; }
    bool errorConnected() { return isErrorConnected; }

    void        stopReconnect();
    std::string getClientName() const { return clientName; }

    int GetLastModuleNumber() { return lastModuleNum; }

private:
    std::shared_ptr<TestheadConnection> connection;
    std::shared_ptr<std::thread>        pollingThread;
    std::atomic<bool>                   exitLoop;
    std::atomic<bool>                   reconnect;
    std::atomic<bool>                   isEvxioConnected;
    std::atomic<bool>                   isErrorConnected;
    void                                mainLoop();
    void                                signalStop();

    std::string             clientName;
    std::string             lastMessage;
    std::string             lastError;
    std::string             log;
    std::string             errorLog;
    int                     lastModuleNum;
    mutable std::mutex      mtx;
    std::condition_variable condVar;

    void messageReceived(std::string&& Message)
    {
        std::lock_guard<std::mutex> lck(mtx);
        lastMessage = Message;
        condVar.notify_one();
    }

    void errorReceived(std::string&& Message)
    {
        std::lock_guard<std::mutex> lck(mtx);
        lastError = Message;
        condVar.notify_one();
    }
};
