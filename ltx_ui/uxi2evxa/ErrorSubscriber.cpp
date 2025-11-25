#include <iostream>
#include <string.h>
#include "ErrorPublisherImpl.h"

using namespace std;
using namespace LTXC;

extern ErrorPublisherImpl* errorPublisher;


ErrorSubscriber::ErrorSubscriber(char* tester_name)
    : EvxioStreamsClient(tester_name, 1)
{
}

ErrorSubscriber::~ErrorSubscriber()
{
}

#if UNISON_RELEASE >= 420
void ErrorSubscriber::ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum)
{
    // Convert from the old EVXA-style severity

    Uxi::ErrorSeverity       severity = Uxi::ErrorSeverity::Critical;
    vector<Uxi::ErrorButton> buttons;

    switch (errMsg.severity)
    {
    case EVX_ERR_UNKNOWN:
        severity = Uxi::ErrorSeverity::Critical;
        buttons.push_back(Uxi::ErrorButton::Ok);
        break;
    case EVX_ERR_ADVISORY:
        severity = Uxi::ErrorSeverity::Advisory;
        break;
    case EVX_ERR_WARNING:
        severity = Uxi::ErrorSeverity::Warning;
        buttons.push_back(Uxi::ErrorButton::Ok);
        break;
    case EVX_ERR_CRITICAL:
        severity = Uxi::ErrorSeverity::Critical;
        buttons.push_back(Uxi::ErrorButton::Ok);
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

    errorPublisher->DispatchMessage(severity, string(errMsg.error_msg, errMsg.err_msg_len - 1), buttons, -1);
}


static Uxi::ErrorButton EvxaErrorButtonTypeUxi(EVX_ERROR_BUTTON_TYPE evxButton)
{
    Uxi::ErrorButton uxiButton = Uxi::ErrorButton::Ok;

    switch (evxButton)
    {
    case EVX_YES_BUTTON: uxiButton = Uxi::ErrorButton::Yes; break;
    case EVX_NO_BUTTON: uxiButton = Uxi::ErrorButton::No; break;
    case EVX_RESET_BUTTON: uxiButton = Uxi::ErrorButton::Reset; break;
    case EVX_ACK_BUTTON: uxiButton = Uxi::ErrorButton::Ok; break;
    default: uxiButton = Uxi::ErrorButton::Ok; break;
    }

    return uxiButton;
}

void ErrorSubscriber::ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum)
{
    errorPublisher->DispatchResponse(EvxaErrorButtonTypeUxi(reply.button_type), -1);
}
#endif
