#include "ErrorPublisherImpl.h"
#include "UxiUtils.h"
#include "include/evxio_support.h"
#include "comm_utils/TraceLog.h"
#include <cstdint>
#include <time.h>
#include <sstream>
#include <fstream>

using namespace std;
using namespace LTXC;

namespace {
    const int RESPOND_BUT_DONT_BROADCAST = -2;
    std::ofstream errorLogFile;
    // a severity counter tracker that is used specifically to keep track of each
    // severity count for logging purposes only
    std::map<LTXC::Uxi::ErrorSeverity, unsigned int> severityCountTracker = {
        {Uxi::ErrorSeverity::Advisory, 0},
        {Uxi::ErrorSeverity::Warning, 0},
        {Uxi::ErrorSeverity::Critical, 0},
        {Uxi::ErrorSeverity::Fatal, 0},
    };

    const char* toStr(Uxi::ErrorSeverity severity)
    {
        switch (severity)
        {
        case Uxi::ErrorSeverity::Question: return "Question";
        case Uxi::ErrorSeverity::Advisory: return "Advisory";
        case Uxi::ErrorSeverity::Warning: return "Warning";
        case Uxi::ErrorSeverity::Critical: return "Critical";
        case Uxi::ErrorSeverity::Fatal: return "Fatal";
        }

        return "Unknown";
    }

    const char* toStr(Uxi::ErrorButton button)
    {
        switch (button)
        {
        case Uxi::ErrorButton::Yes: return "Yes";
        case Uxi::ErrorButton::No: return "No";
        case Uxi::ErrorButton::Ok: return "Ok";
        case Uxi::ErrorButton::Reset: return "Reset";
        }

        return "Unknown";
    }

    // A toStr for errorseverity that is to replicate severity string outputs
    // as how errorTool would for potential backwards compatability issues
    // Such as SQA's QAF process that reads log/error.log file
    const char* toStrLegacy(Uxi::ErrorSeverity severity)
    {
        switch (severity)
        {
        case Uxi::ErrorSeverity::Advisory: return "ADVISORY";
        case Uxi::ErrorSeverity::Warning: return "ERROR";
        case Uxi::ErrorSeverity::Critical: return "CRITICAL";
        case Uxi::ErrorSeverity::Fatal: return "FATAL";
        }

        return "Unknown";
    }

    void writeErrorToErrorLog(const LTXC::Uxi::ErrorSeverity severity, const std::string& errorText)
    {
        // 1 less for new line
        static const unsigned int HEADER_LEN = 49; // from /vobs/src/include/tr_error.h

        // We don't care about certain Severity to be saved to the error.log file.
        // Such as a Question severity
        if (severityCountTracker.find(severity) == severityCountTracker.end())
            return;

        std::string severityString = toStrLegacy(severity);
        if (errorLogFile.is_open())
        {
            std::stringstream strm;
            strm << "<< __" << severityString << " " << std::to_string(++severityCountTracker[severity]) << ":";
            // Substract the string length against HEADER_LEN and append 
            if (strm.str().length() < HEADER_LEN)
            {
                strm << std::string((HEADER_LEN - strm.str().length()), '_');
            }
            strm << "\n";

            strm << errorText;
            errorLogFile << strm.str() << std::endl;
        }
    }
}

ErrorPublisherImpl::ErrorPublisherImpl()
    : messageHistory(1000)
    , errorIndex(0)
{
}

ErrorPublisherImpl::~ErrorPublisherImpl()
{
    if (errorLogFile.is_open())
    {
        errorLogFile.close();
    }
}

extern void replyToError(err_recv_rec &rec);


void ErrorPublisherImpl::Subscribe(const Uxi::ErrorCallback &Subscriber)
{
    lock_guard<mutex> lock(mtx);

	subscribers.insert(Subscriber);
}


void ErrorPublisherImpl::Unsubscribe(const Uxi::ErrorCallback &Subscriber)
{
    lock_guard<mutex> lock(mtx);

    subscribers.erase(Subscriber);
}

// Note: This does not go back into the Unison error message stream. i.e., this message will not
// come up in ErrorTool. This will only go to other uxi subscribers.
int32_t ErrorPublisherImpl::SendMessage(LTXC::Uxi::ErrorSeverity Severity , std::string &&Text , std::vector<LTXC::Uxi::ErrorButton> &&Buttons )
{
    return publish(Severity, std::move(Text), std::move(Buttons));
}

void ErrorPublisherImpl::Respond(Uxi::ErrorButton Button, int32_t SequenceNumber, int32_t Module)
{
    err_recv_rec rec{};
    rec.mtype = NORMAL_TYPE;

    switch (Button)
    {
        case Uxi::ErrorButton::Yes:
            rec.button_type = YES_BUTTON;
            rec.mtext[0] = 1;
            break;
        case Uxi::ErrorButton::No:
            rec.button_type = NO_BUTTON;
            rec.mtext[0] = '\0';
            break;
        case Uxi::ErrorButton::Ok:
            rec.button_type = ACK_BUTTON;
            rec.mtext[0] = 1;
            break;
        case Uxi::ErrorButton::Reset:
            rec.button_type = RESET_BUTTON;
            rec.mtext[0] = '\0';
            break;
    }

    replyToError(rec); // send the response into the legacy system

    // If the Sequence number is anything other than
    // RESPOND_BUT_DONT_BROADCAST (-2) or the last sent error, ignore
    if (SequenceNumber == (errorIndex - 1) || SequenceNumber == RESPOND_BUT_DONT_BROADCAST)
    {
        // Notify the other subscribers that the message has been responded to
        if (SequenceNumber != RESPOND_BUT_DONT_BROADCAST)
            DispatchResponse(Button, SequenceNumber, Module);
    }
}


ErrorPublisherImpl *ErrorPublisherImpl::instance()
{
    static ErrorPublisherImpl *errorPublisher = new ErrorPublisherImpl();

    return errorPublisher;
}

void ErrorPublisherImpl::publish(EVX_ERR_SEVERITY evxaSeverity, const char *message)
{
    lock_guard<mutex> lock(mtx);

    // Convert from the old EVXA-style severity

    Uxi::ErrorSeverity severity;
    vector<Uxi::ErrorButton> buttons;

    switch (evxaSeverity)
    {
    case EVX_ERR_UNKNOWN:
        severity = Uxi::ErrorSeverity::Critical;
        buttons.push_back(Uxi::ErrorButton::Ok);
        break;
    case EVX_ERR_ADVISORY:              // Runtime doesn't expect a
        severity = Uxi::ErrorSeverity::Advisory;   // reply, hence no buttons
        break;
    case EVX_ERR_WARNING:
        severity = Uxi::ErrorSeverity::Warning;
        break;
    case EVX_ERR_CRITICAL:
        severity = Uxi::ErrorSeverity::Critical;
        break;
    case EVX_ERR_FATAL:
        severity = Uxi::ErrorSeverity::Fatal;
        buttons.push_back(Uxi::ErrorButton::Reset);
        break;
    case EVX_ERR_DIALOG_YES_NO:
        severity = Uxi::ErrorSeverity::Question;
        buttons.push_back(Uxi::ErrorButton::Yes);
        buttons.push_back(Uxi::ErrorButton::No);
        buttons.push_back(Uxi::ErrorButton::Reset);
        break;
    case EVX_ERR_DIALOG_OK:
        severity = Uxi::ErrorSeverity::Question;
        buttons.push_back(Uxi::ErrorButton::Ok);
        break;
    }
    publish (severity, string(message), buttons);
}

int32_t ErrorPublisherImpl::publish(LTXC::Uxi::ErrorSeverity Severity, const std::string& Text, const std::vector<LTXC::Uxi::ErrorButton>& Buttons)
{
    LTXC::Uxi::TimestampData timestamp = LTXC::Uxi::createTimestampData();
    int32_t sequenceNumber = Buttons.empty() ? -1 : errorIndex++;
    messageHistory.push_back({Severity, Text, Buttons, sequenceNumber, -1, timestamp});
    stringstream ss;
    ss << " Severity: " << toStr(Severity) << ", SequenceNumber:" << sequenceNumber << " " << Text;
    if (!Buttons.empty())
    {
        ss << ", Buttons: <";
        for (unsigned idx = 0; idx < Buttons.size(); ++idx)
            ss << toStr(Buttons[idx]);
        ss << ">";
    }

    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << ss.str() << std::endl;
    // write error message text to error.log before publishing message
    writeErrorToErrorLog(Severity, Text);

    // Send to all subscribers
    for (auto it = subscribers.begin(); it != subscribers.end(); ++it)
    {
        try
        {
            Uxi::ErrorCallback cb = *it;
            cb.Message(timestamp, Severity, Text, Buttons, sequenceNumber, -1);
        }
        catch (Uipc::CommsException&)
        {
            subscribers.erase(it);
        }
        catch (...)
        {
            // Ignore everything else.
        }
    }

    // HACK:  Auto-respond to warning and critical messages for ErrorTool.
    // This is not intended to be in the final implementation.
    // TODO:  We need to modify the Unison error handler to not
    // require a response for Warning or Critical messages.
    if (Severity == Uxi::ErrorSeverity::Warning || Severity == Uxi::ErrorSeverity::Critical) {
        Respond(Uxi::ErrorButton::Ok, RESPOND_BUT_DONT_BROADCAST, -1);
    }
    return sequenceNumber;
}

bool ErrorPublisherImpl::hasSubscribers()
{
    return !subscribers.empty();
}

std::vector<LTXC::Uxi::ErrorDetails> ErrorPublisherImpl::GetHistory() {
    std::vector<LTXC::Uxi::ErrorDetails> clientHistory;
    lock_guard<mutex> lock(mtx);
    for (const auto &message : messageHistory) {
        clientHistory.push_back(message);
    }

    return clientHistory;
}

// Notify subscribers that a message has been responded to
void ErrorPublisherImpl::DispatchResponse(LTXC::Uxi::ErrorButton button, int32_t sequenceNumber, int32_t module)
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " SequenceNumber: " << sequenceNumber << "Button: " << toStr(button) << std::endl;
    LTXC::Uxi::TimestampData timestamp = LTXC::Uxi::createTimestampData();
    lock_guard<mutex> lock(mtx);

    // sequenceNumber == -1 means this response came from evxa. Most likely it's a 
    // response to the last message sent. So check whether the last message requires
    // a response and if so, use it's sequence number.
    if (sequenceNumber && !messageHistory.empty() && !messageHistory.back().buttons.empty())
        sequenceNumber = messageHistory.back().sequenceNumber;

    // clear the need for any response in the history
    // sequenceNumber == -1 means that the response came via evxa. We don't
    // to know what message they are responding, so clear them all.
    for (auto& message : messageHistory)
        if (sequenceNumber == -1 || message.sequenceNumber == sequenceNumber)
            message.buttons.clear();

    for (auto it = subscribers.begin(); it != subscribers.end(); ++it)
    {
        try
        {
            Uxi::ErrorCallback cb = *it;
            cb.Response(timestamp, button, sequenceNumber, module);
        }
        catch (Uipc::CommsException&)
        {
            subscribers.erase(it);
        }
        catch (...)
        {
            // Ignore any other exception that we may get from a client
        }
    }
}

void ErrorPublisherImpl::CreateErrorLog(const std::string& testerName)
{
    std::stringstream strm;
    if (getenv("LTXHOME") == nullptr)
    {
        strm << "/tmp/" << testerName << "/error.log";
    }
    else if (!testerName.empty())
    {
        strm << getenv("LTXHOME") << "/testers/" << testerName << "/log/error.log";
    }

    if (!strm.str().empty())
    {
        errorLogFile.open(strm.str(), std::ios::out | std::ios::trunc);
    }
}
