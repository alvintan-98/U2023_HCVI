#include "DspError.h"
extern "C" {
    #include "tekspd.h"
};

DspError::ErrorSeverity DspError::getSeverity(ErrorType errorCode)
{
    ERRORTYPE severity;
    DSP_GET_ERRORTYPE(errorCode,severity);
    return (static_cast<ErrorSeverity>(severity));
}

DspError::ErrorType DspError::makeErrorCode(ErrorSeverity severity, MsgId msgId)
{
    ERRORTYPE code;
    DSP_SET_ERR(code,severity,msgId);
    return (static_cast<ErrorType>(code));
}

