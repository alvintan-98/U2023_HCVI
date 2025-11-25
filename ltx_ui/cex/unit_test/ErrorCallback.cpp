#include "ErrorCallback.h"
#include "uxi/UxiDefs.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace LTXC;

namespace {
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
        case Uxi::ErrorButton::Yes: return "(Yes)";
        case Uxi::ErrorButton::No: return "(No)";
        case Uxi::ErrorButton::Ok: return "(Ok)";
        case Uxi::ErrorButton::Reset: return "(Reset)";
        }

        return "Unknown";
    }
}


ErrorCallback::ErrorCallback(LTXC::Uxi::UxiManager& manager)
    : compButton(Uxi::ErrorButton::Ok)
    , compSequenceNumber(0)
    , compModule(-1)
    , sequenceNumber(0)
    , manager(manager)
    , ready(true)
    , messageReceived(false)
    , responseReceived(false)
    , severity(Uxi::ErrorSeverity::Question)
{
}


void ErrorCallback::Message(LTXC::Uxi::TimestampData&&,
                            Uxi::ErrorSeverity         Severity,
                            string&&                   Text,
                            vector<Uxi::ErrorButton>&& Buttons,
                            int32_t                    SequenceNumber,
                            int32_t                    /* Module */)
{
    {
        unique_lock<std::mutex> readyLck(readyMtx);
        cout << "UnisonError Message Severity(" << int(Severity) << ")\n    :" << Text << endl;
        if (Severity == Uxi::ErrorSeverity::Advisory) 
            return;
        while (!ready)
            readyCondVar.wait(readyLck);
        ready = false;
    }
    { // lock scope
        std::lock_guard<std::mutex> lck(mtx);
        std::ostringstream           strm;
        strm << "[" << toStr(Severity) << "] ";

        size_t pos = Text.find(" test");
        if (pos != Text.npos)
            strm << Text.substr(0, pos + 5);

        if (!Buttons.empty())
        {
            strm << ", buttons=";
            for (int idx = 0; idx < (int)Buttons.size(); ++idx)
                strm << toStr(Buttons[idx]);
        }
        strm << endl;

        log += strm.str();
        fullLog = log;
        fullLog += '\n';
        fullLog += Text;
    } // end of lock scope
    unique_lock<std::mutex> msgLock(messageReceivedMtx);
    severity        = Severity;
    buttons         = Buttons;
    sequenceNumber  = SequenceNumber;
    messageReceived = true;
    messageReceivedCondVar.notify_all();
}

void ErrorCallback::waitMessage()
{
    unique_lock<std::mutex> msgLock(messageReceivedMtx);
    while (!messageReceived)
        messageReceivedCondVar.wait(msgLock);
    messageReceived = false;
}

void ErrorCallback::respond()
{
    unique_lock<std::mutex> msgLock(messageReceivedMtx);

    if (buttons.size() > 0 && severity != LTXC::Uxi::ErrorSeverity::Warning)
    {
        // Doesn't return until Respond is finished
        manager.errorPublisher().Respond(buttons[buttons.size() > 1 ? 1 : 0], sequenceNumber, -1);
    }
}

void ErrorCallback::Response(LTXC::Uxi::TimestampData&&,
                             Uxi::ErrorButton Button,
                             int32_t          SequenceNumber,
                             int32_t          Module)
{
    std::lock_guard<std::mutex> lck(responseReceivedMtx);
    compButton         = Button;
    compSequenceNumber = SequenceNumber;
    compModule         = Module;
    responseReceived   = true;
    responseReceivedCondVar.notify_all();
}

void ErrorCallback::waitForPublisherResponse()
{
    unique_lock<std::mutex> msgLock(responseReceivedMtx);
    while (!responseReceived)
        responseReceivedCondVar.wait(msgLock);
    responseReceived = false;
}


void ErrorCallback::readyForNextMessage()
{
    unique_lock<std::mutex> readyLck(readyMtx);
    ready = true;
    readyCondVar.notify_all();
}
