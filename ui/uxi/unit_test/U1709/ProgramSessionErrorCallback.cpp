#include "ProgramSessionErrorCallback.h"
#include <iostream>
#include <sstream>

using namespace std;

ProgramSessionErrorCallback::ProgramSessionErrorCallback(LTXC::Uxi::UxiManager& manager)
    : manager(manager)
    , sequenceNumber(0)
    , respond(false)
{
}

void ProgramSessionErrorCallback::Respond()
{
    lock_guard<std::mutex> lck(messageMutex);

    if (buttons.size() > 0)
    {
        manager.errorPublisher().Respond(buttons[buttons.size() > 1 ? 1 : 0], sequenceNumber, -1);
    }
    respond = false;
}

void ProgramSessionErrorCallback::waitMessage()
{
    unique_lock<std::mutex> lck(messageMutex);
    while (!respond)
        condVar.wait(lck);
}

void ProgramSessionErrorCallback::Message(LTXC::Uxi::TimestampData&&,
                                          LTXC::Uxi::ErrorSeverity              Severity,
                                          std::string&&                         Text,
                                          std::vector<LTXC::Uxi::ErrorButton>&& Buttons,
                                          int32_t                               SequenceNumber,
                                          int32_t                               Module)
{
    lock_guard<std::mutex> lck(messageMutex);
    buttons        = Buttons;
    sequenceNumber = SequenceNumber;
    respond        = true;
    condVar.notify_all();
}
