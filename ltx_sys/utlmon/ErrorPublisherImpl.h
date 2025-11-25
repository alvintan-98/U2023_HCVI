#pragma once

#include "uxi/UxiIf.h"
#include "evxa/EVX_Types.hxx"
#include <boost/circular_buffer.hpp>
#include <atomic>
#include <set>

class ErrorPublisherImpl : public LTXC::Uxi::ErrorPublisherServant
{
public:
    // Called by clients

    ErrorPublisherImpl();
    ~ErrorPublisherImpl();
    virtual void Subscribe(const LTXC::Uxi::ErrorCallback &Subscriber) override;
    virtual void Unsubscribe(const LTXC::Uxi::ErrorCallback &Subscriber) override;
    virtual void Respond(LTXC::Uxi::ErrorButton Button, int32_t SequenceNumber, int32_t Module) override;
    int32_t SendMessage(LTXC::Uxi::ErrorSeverity /* Severity*/ , std::string &&/* Text*/ , std::vector<LTXC::Uxi::ErrorButton> &&/* Buttons*/ ) override;
    virtual std::vector<LTXC::Uxi::ErrorDetails> GetHistory() override;

    // Called from the utlmon process

    static ErrorPublisherImpl *instance();
    void publish(EVX_ERR_SEVERITY severity, const char *message);
    int32_t publish(LTXC::Uxi::ErrorSeverity Severity, const std::string& Text, const std::vector<LTXC::Uxi::ErrorButton>& Buttons);
    bool hasSubscribers();
    void DispatchResponse(LTXC::Uxi::ErrorButton button, int32_t sequenceNumber, int32_t module);

    void CreateErrorLog(const std::string& testerName);

private:
    std::mutex mtx;
    std::set<LTXC::Uxi::ErrorCallback> subscribers; 
    boost::circular_buffer<LTXC::Uxi::ErrorDetails> messageHistory;
    std::atomic<int32_t> errorIndex;
};
