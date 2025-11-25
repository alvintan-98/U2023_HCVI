#pragma once
#include "uxi/Uxi.h"
#include "uxi/UxiManager.h"
#include <condition_variable>
#include <atomic>
#include <mutex>


class ErrorCallback : public LTXC::Uxi::ErrorCallbackServant
{
public:
    ErrorCallback(std::shared_ptr<LTXC::Uxi::UxiManager> manager);

    const std::string& getLog() const
    {
        std::unique_lock<std::mutex> lck(mtx);
        return log;
    }
    const std::string& getFullLog() const
    {
        std::unique_lock<std::mutex> lck(mtx);
        return fullLog;
    }
    void clearLog()
    {
        std::unique_lock<std::mutex> lck(mtx);
        log.clear();
    }

    void waitMessage(int32_t timeout);

    void readyForNextMessage();

    void waitForPublisherResponse();

    void respond();

    LTXC::Uxi::ErrorSeverity getSeverity() { return severity; }

    //compare variables
    LTXC::Uxi::ErrorButton compButton;
    int32_t                compSequenceNumber;
    int32_t                compModule;
    int32_t                sequenceNumber;

protected:
    virtual void Message(LTXC::Uxi::TimestampData&&            Timestamp,
                         LTXC::Uxi::ErrorSeverity              Severity,
                         std::string&&                         Text,
                         std::vector<LTXC::Uxi::ErrorButton>&& Buttons,
                         int32_t                               SequenceNumber,
                         int32_t                               Module) override;
    virtual void Response(LTXC::Uxi::TimestampData&& Timestamp,
                          LTXC::Uxi::ErrorButton     Button,
                          int32_t                    SequenceNumber,
                          int32_t                    Module) override;

    std::shared_ptr<LTXC::Uxi::UxiManager> manager;
    std::string log;
    std::string fullLog;
    mutable std::mutex mtx;

    std::atomic<bool>       ready;
    std::mutex              readyMtx;
    std::condition_variable readyCondVar;

    std::atomic<bool>       messageReceived;
    std::mutex              messageReceivedMtx;
    std::condition_variable messageReceivedCondVar;

    std::atomic<bool>       responseReceived;
    std::mutex              responseReceivedMtx;
    std::condition_variable responseReceivedCondVar;

    LTXC::Uxi::ErrorSeverity            severity;
    std::vector<LTXC::Uxi::ErrorButton> buttons;
};
