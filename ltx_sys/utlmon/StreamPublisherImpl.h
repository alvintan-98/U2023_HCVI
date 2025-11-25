#pragma once

#include "uxi/UxiIf.h"
#include <set>
#include <boost/circular_buffer.hpp>
#include <mutex>
#include <atomic>
#include <condition_variable>


//-----------------------------------------------------------------------------
//
// This class implements the StreamPublisher servant.
//
//-----------------------------------------------------------------------------

class StreamPublisherImpl : public LTXC::Uxi::StreamPublisherServant
{
public:
    StreamPublisherImpl();
    ~StreamPublisherImpl();

    // Callable from client processes

    virtual void Subscribe(const LTXC::Uxi::StreamCallback &Subscriber, std::string &&ClientName) override;
    virtual void Unsubscribe(const LTXC::Uxi::StreamCallback &Subscriber) override;
    virtual void Response(std::string &&ResponseMsg, int32_t MessageSerialNumber, int32_t Module) override;
    virtual std::string ReadInput(std::string &&Prompt) override;
    virtual void WriteOutput(std::vector<LTXC::Uxi::StreamType> &&Types, std::string &&Message) override;
    virtual std::vector<LTXC::Uxi::ConsoleDetails> GetHistory();

    // Called from the utlmon process

    static StreamPublisherImpl *instance();

    bool publish(const std::string &message, bool responseNeeded, unsigned int stream);
    bool publish(const std::string &message, bool responseNeeded, LTXC::Uxi::StreamType stream);
    bool publishResponse(std::string const &ResponseMsg, int32_t MessageSerialNumber = -1);

private:
    std::mutex mtx;
    std::set<LTXC::Uxi::StreamCallback> subscribers;
    boost::circular_buffer<LTXC::Uxi::ConsoleDetails> messageHistory;
    std::mutex                                           inputResponseMtx;
    std::condition_variable                              inputResponseCondVar;
    std::string                                          inputResponse;
    std::atomic<bool>                                    waitingOnReadInput;
};


