#pragma once

#include "uxi/idl/UxiIf.h"
#include "ErrorSubscriber.h"
#include <set>
#include <mutex>

class ErrorPublisherImpl : public LTXC::Uxi::ErrorPublisherServant
{
public:
    ErrorPublisherImpl(const std::string&  testerName,
                       TestheadConnection* testheadConnection);
    virtual ~ErrorPublisherImpl();

    ErrorPublisherImpl(const ErrorPublisherImpl&) = delete;
    ErrorPublisherImpl& operator=(const ErrorPublisherImpl&) = delete;

    virtual void                                 Subscribe(const LTXC::Uxi::ErrorCallback& Subscriber) override;
    virtual void                                 Unsubscribe(const LTXC::Uxi::ErrorCallback& Subscriber) override;
    virtual void                                 Respond(LTXC::Uxi::ErrorButton Button, int32_t SequenceNumber, int32_t Module) override;
    virtual int32_t                              SendMessage(LTXC::Uxi::ErrorSeverity /* Severity*/, std::string&& /* Text*/, std::vector<LTXC::Uxi::ErrorButton>&& /* Buttons*/) override;
    virtual std::vector<LTXC::Uxi::ErrorDetails> GetHistory() override;

    fd_set getSockets();
    void   handleSockets(const fd_set& fds);

    void DispatchMessage(LTXC::Uxi::ErrorSeverity Severity, const std::string& MessageStr, const std::vector<LTXC::Uxi::ErrorButton>& Buttons, int32_t Module);
    void DispatchResponse(LTXC::Uxi::ErrorButton Button, int32_t Module);

private:
    std::mutex                                 mtx;
    typedef std::set<LTXC::Uxi::ErrorCallback> Subscribers;
    Subscribers                                subscribers;

    ErrorSubscriber*     evxioStream;
    std::atomic<int32_t> errorIndex;
};
