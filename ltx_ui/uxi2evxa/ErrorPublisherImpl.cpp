#include "evxa/EvxioErrorClientTypes.hxx"
#include "ErrorPublisherImpl.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcClient.h"
#include "uipc/UipcException.h"
#include "uipc/UipcObject.h"
#include "ErrorSubscriber.h"
#include "common.h"
#include <unistd.h>

using namespace std;
using namespace LTXC;

extern void errorExit(const char* file, int line, const string& message);
extern bool isInstrumentedBuild();
// A magic Sequence number for internal use. Send a response, but don't broadcast
// to subscribers that we sent a response
const int RESPOND_BUT_DONT_BROADCAST = -2;

static vector<Uxi::ErrorDetails> errorMessages;


ErrorPublisherImpl::ErrorPublisherImpl(const string&       testerName,
                                       TestheadConnection* testheadConnection)
    : errorIndex(0)
{
    const int TimeOut = 600;
    string    errorMsg;
    int       i;

    for (i = 0; i < TimeOut; ++i)
    {
        evxioStream = new ErrorSubscriber((char*)testerName.c_str());

        if (evxioStream->getStatus() == EVXA::OK)
            break;

        errorMsg = evxioStream->getStatusBuffer();

        delete evxioStream;
        usleep(100000);

        // Never timeout if we are being run in an instrumented build

        if (isInstrumentedBuild())
            i = 0;
    }

    if (i >= TimeOut)
        errorExit(__FILE__, __LINE__, errorMsg);

#if UNISON_RELEASE >= 420
    for (i = 0; i < TimeOut; ++i)
    {
        if (evxioStream->ConnectEvxioError() == EVXA::OK)
            break;

        usleep(100000);

        // Never timeout if we are being run in an instrumented build

        if (isInstrumentedBuild())
            i = 0;
    }

    if (i >= TimeOut)
        errorExit(__FILE__, __LINE__, evxioStream->getStatusBuffer());
#endif
}


ErrorPublisherImpl::~ErrorPublisherImpl()
{
    delete evxioStream;
}


void ErrorPublisherImpl::Subscribe(const Uxi::ErrorCallback& Subscriber)
{
#if UNISON_RELEASE >= 420
    lock_guard<mutex> lock(mtx);
    subscribers.insert(Subscriber);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


void ErrorPublisherImpl::Unsubscribe(const Uxi::ErrorCallback& Subscriber)
{
#if UNISON_RELEASE >= 420
    lock_guard<mutex> lock(mtx);
    subscribers.erase(Subscriber);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

#if UNISON_RELEASE >= 420

static ErrorResponseType UxiErrButtonToEvxaErrorResponseType(Uxi::ErrorButton button)
{
    ErrorResponseType type = err_NoneButton;

    switch (button)
    {
    case Uxi::ErrorButton::Yes: type = err_YesButton; break;
    case Uxi::ErrorButton::No: type = err_NoButton; break;
    case Uxi::ErrorButton::Ok: type = err_AckButton; break;
    case Uxi::ErrorButton::Reset: type = err_ResetButton; break;
    }

    return type;
}
#endif

// Note: This does not go back into the Unison error message stream. i.e., this message will not
// come up in ErrorTool. This will only go to other uxi subscribers.
int32_t ErrorPublisherImpl::SendMessage(LTXC::Uxi::ErrorSeverity Severity , std::string &&Text , std::vector<LTXC::Uxi::ErrorButton> &&Buttons )
{
    int32_t SequenceNumber = Buttons.empty() ? -1 : (int)errorIndex;
    DispatchMessage(Severity, move(Text), move(Buttons), -1);
    return SequenceNumber;
}



void ErrorPublisherImpl::Respond(LTXC::Uxi::ErrorButton Button, int32_t SequenceNumber, int32_t /* Module */)
{
#if UNISON_RELEASE >= 420
    // If the Sequence number is anything other than -2 or the last sent error, ignore
    if (SequenceNumber == (errorIndex - 1) || SequenceNumber == RESPOND_BUT_DONT_BROADCAST)
    {
        if (evxioStream->ErrorResponseAndModule(UxiErrButtonToEvxaErrorResponseType(Button), -1) != EVXAStatus::OK) // Lookup Module ??
            throw runtime_error(evxioStream->getStatusBuffer());

        // Notify the other subscribers that the message has been responded to

        if (SequenceNumber != RESPOND_BUT_DONT_BROADCAST)
        {
            int32_t module = -1;
            DispatchResponse(Button, module);
        }
    }
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


vector<Uxi::ErrorDetails> ErrorPublisherImpl::GetHistory()
{
    lock_guard<mutex> lock(mtx);
    return errorMessages;
}


fd_set ErrorPublisherImpl::getSockets()
{
    fd_set fds;
    FD_ZERO(&fds);

#if UNISON_RELEASE >= 420
    int sock = evxioStream->getErrorSocketId();
    if (sock != -1)
        FD_SET(sock, &fds);
#endif

    return fds;
}


void ErrorPublisherImpl::handleSockets(const fd_set& fds)
{
#if UNISON_RELEASE >= 420
    if (FD_ISSET(evxioStream->getErrorSocketId(), &fds))
        (void)evxioStream->ErrorRespond();
#endif
}


void ErrorPublisherImpl::DispatchMessage(LTXC::Uxi::ErrorSeverity Severity, const string& MessageStr, const vector<LTXC::Uxi::ErrorButton>& Buttons, int32_t Module)
{
    // If this is a warning or critical message, send an empty button list because it will not require a response. That's part of the warning hack described below
    const vector<LTXC::Uxi::ErrorButton>& sendButtons = (Severity == Uxi::ErrorSeverity::Warning || Severity == Uxi::ErrorSeverity::Critical) ? vector<LTXC::Uxi::ErrorButton>() : Buttons;

    // If this request requires a response, keep track of it's index. We only honor response requests from the last sent error
    // Messages that do not require a response get a sequence number of -1
    int32_t SequenceNumber = sendButtons.empty() ? -1 : errorIndex++;

    LTXC::Uxi::TimestampData timestamp {createTimestampData()};

    lock_guard<mutex> lock(mtx);
    errorMessages.push_back({Severity, MessageStr, sendButtons, SequenceNumber, -1, timestamp});

    for (auto it = subscribers.begin(); it != subscribers.end(); ++it)
    {
        try
        {
            Uxi::ErrorCallback cb = *it;
            cb.Message(timestamp, Severity, MessageStr, sendButtons, SequenceNumber, -1);
        }
        catch (Uipc::CommsException&)
        {
            subscribers.erase(*it);
        }
        catch (...)
        {
            // Ignore any other exception that we may get from a client
        }
    }
    // HACK:  Auto-respond to warning and critical messages for ErrorTool.
    if (Severity == Uxi::ErrorSeverity::Warning || Severity == Uxi::ErrorSeverity::Critical) {
        Respond(Uxi::ErrorButton::Ok, RESPOND_BUT_DONT_BROADCAST, -1);
    }
}

// Notify subscribers that a message has been responded to
void ErrorPublisherImpl::DispatchResponse(Uxi::ErrorButton Button, int32_t Module)
{
    LTXC::Uxi::TimestampData timestamp {createTimestampData()};
    lock_guard<mutex>        lock(mtx);
    // clear the need for any response in the history
    // This should only be the last message in the history
    if (!errorMessages.empty())
        errorMessages.back().buttons.clear();

    for (auto it = subscribers.begin(); it != subscribers.end(); ++it)
    {
        try
        {
            Uxi::ErrorCallback cb = *it;
            cb.Response(timestamp, Button, errorIndex - 1, -1);
        }
        catch (Uipc::CommsException&)
        {
            subscribers.erase(*it);
        }
        catch (...)
        {
            // Ignore any other exception that we may get from a client
        }
    }
}
