#include "StreamPublisherImpl.h"
#include "UxiUtils.h"
#include "include/io_desc.hxx"
#include <stdexcept>
#include <time.h>

using namespace std;
using namespace LTXC;

extern void replyToStream(const string &message); // in utlio.cpp

// in utlio.cxx
extern IO_DESC_LIST clientList[MAX_HEAD_NUM+1];
extern SOCK_IPC utlnicSock;


StreamPublisherImpl::StreamPublisherImpl():
    messageHistory(1000)
{
}


StreamPublisherImpl::~StreamPublisherImpl()
{
}


void StreamPublisherImpl::Subscribe(const Uxi::StreamCallback &Subscriber, string &&ClientName)  //??
{
    lock_guard<mutex> lock(mtx);
    subscribers.insert(Subscriber);
}


void StreamPublisherImpl::Unsubscribe(const Uxi::StreamCallback &Subscriber)
{
    lock_guard<mutex> lock(mtx);

    subscribers.erase(Subscriber);
}


void StreamPublisherImpl::Response(string &&ResponseMsg, int32_t MessageSerialNumber, int32_t Module)
{
    // if we are waiting on a ReadInput call, this satisfies it
    if (waitingOnReadInput)
    {
        {
            std::unique_lock<std::mutex> lck(inputResponseMtx);
            inputResponse = ResponseMsg;
            inputResponseCondVar.notify_one();
        }
        publishResponse(ResponseMsg, MessageSerialNumber);
    }
    else // the input request came from Unison, so relay the response there.
        replyToStream(ResponseMsg);
}

bool StreamPublisherImpl::publishResponse(std::string const &ResponseMsg, int32_t MessageSerialNumber)
{
    {
        // Find the matching sequence number and mark it as not needing a response anymore
        lock_guard<mutex> lock(mtx);
        auto it = std::find_if(messageHistory.begin(), messageHistory.end(),
                   [MessageSerialNumber](const LTXC::Uxi::ConsoleDetails& message)
                   {
                       return message.responseNeeded && (MessageSerialNumber == -1 || MessageSerialNumber == message.sequenceNumber);
                   });
        if (it != messageHistory.end())
        {
            MessageSerialNumber = it->sequenceNumber;
            it->responseNeeded = false;
        }
    }

    // notify subscribers of response
    LTXC::Uxi::TimestampData timestamp = LTXC::Uxi::createTimestampData();
    for (std::set<LTXC::Uxi::StreamCallback>::iterator subIter = subscribers.begin(); subIter != subscribers.end();)
    {
        try
        {
            LTXC::Uxi::StreamCallback sub = *subIter;
            sub.Response(timestamp, ResponseMsg, MessageSerialNumber, -1);
            ++subIter;
        }
        catch (LTXC::Uipc::CommsException&) // bad subscriber
        {
            lock_guard<mutex> lock(mtx);
            subIter = subscribers.erase(subIter);
        }
        catch (std::exception&)
        {
        }
    }
    return true;
}

string StreamPublisherImpl::ReadInput(string &&Prompt)
{
    if (subscribers.empty())
        throw runtime_error("Uxi ReadInput, no subscribers. Aborting...");
        
    publish(Prompt, true, Uxi::StreamType::Stdin);
    // wait for the user response
    {
        std::unique_lock<std::mutex> lck(inputResponseMtx);
        waitingOnReadInput = true;
        inputResponseCondVar.wait(lck);
        waitingOnReadInput = false;
        return inputResponse;
    }
}

void StreamPublisherImpl::WriteOutput(vector<LTXC::Uxi::StreamType> &&Types, string &&Message)
{
    for (auto streamType : Types)
        publish(Message, false, streamType);
}


StreamPublisherImpl *StreamPublisherImpl::instance()
{
    static StreamPublisherImpl *streamPublisher = new StreamPublisherImpl();

    return streamPublisher;
}

bool StreamPublisherImpl::publish(const string &message, bool responseNeeded, Uxi::StreamType stream)
{
    LTXC::Uxi::TimestampData timestamp = LTXC::Uxi::createTimestampData();

    bool sent = false;

    lock_guard<mutex> lock(mtx);
    messageHistory.push_back({message, 0, responseNeeded, -1, stream, timestamp});
    for (auto it = subscribers.begin(); it != subscribers.end(); )
    {
        try
        {
            LTXC::Uxi::StreamCallback sub = *it;
            sub.Message(timestamp, message, 0, responseNeeded, -1, stream);
            sent = true;
            ++it; // iterate here so we don't iterate twice in the exception case
        }
        catch (std::exception &exp)
        {
            it = subscribers.erase(it); // remove subscriber and advance iterator
        }
    }

    return sent;}

bool StreamPublisherImpl::publish(const string &message, bool responseNeeded, unsigned int stream)
{
    Uxi::StreamType streamType;

    switch (stream)
    {
    case STDIN:         streamType = Uxi::StreamType::Stdin; break;
    case STDOUT:        streamType = Uxi::StreamType::Stdout; break;
    case STDERR:        streamType = Uxi::StreamType::Stderr; break;
    case BOOTUP_MSG:    streamType = Uxi::StreamType::Bootup; break;
    case SUM:           streamType = Uxi::StreamType::Summary; break;
    case WMAP:          streamType = Uxi::StreamType::Wafermap; break;
    case CHRTZ:         streamType = Uxi::StreamType::Characterization; break;
    case EXTVALIDATION: streamType = Uxi::StreamType::ExtValidation; break;
    case HWT:           streamType = Uxi::StreamType::HardwareTool; break;
    case DFLT_STRM:     streamType = Uxi::StreamType::Default; break;
    case EV_DLOG:       streamType = Uxi::StreamType::Datalog; break;
    case DLUSER0:       streamType = Uxi::StreamType::UserDatalog0; break;
    case DLUSER1:       streamType = Uxi::StreamType::UserDatalog1; break;
    case DLUSER2:       streamType = Uxi::StreamType::UserDatalog2; break;
    case DLUSER3:       streamType = Uxi::StreamType::UserDatalog3; break;
    case DLUSER4:       streamType = Uxi::StreamType::UserDatalog4; break;
    case DLUSER5:       streamType = Uxi::StreamType::UserDatalog5; break;
    case DLUSER6:       streamType = Uxi::StreamType::UserDatalog6; break;
    case DLUSER7:       streamType = Uxi::StreamType::UserDatalog7; break;
    case DLUSER8:       streamType = Uxi::StreamType::UserDatalog8; break;
    case DLUSER9:       streamType = Uxi::StreamType::UserDatalog9; break;
    }
    return publish(message, responseNeeded, streamType);
}

std::vector<LTXC::Uxi::ConsoleDetails> StreamPublisherImpl::GetHistory() {
    std::vector<LTXC::Uxi::ConsoleDetails> clientHistory;
    lock_guard<mutex> lock(mtx);
    for (const auto &message : messageHistory) {
        clientHistory.push_back(message);
    }

    return clientHistory;
}


