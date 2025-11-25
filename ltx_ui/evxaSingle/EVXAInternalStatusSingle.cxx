//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: David E. Mutch
// EVXAInternalStatusSingle.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include "EVXAInternalStatusSingle.hxx"

#include <sys/param.h>
#include <stdarg.h>

#ifndef EVXA_HXX
#endif

#ifndef LTX_LIB_H
#endif
#ifndef TCIF_STS_H
#define TCIF_STS_H
#endif
#ifndef TC_STS_H
#include "include/tc_sts.h"
#define TC_STS_H
#endif
#ifndef INTP_STS_H
#include "include/intp_sts.h"
#define INTP_STS_H
#endif
#ifndef DSP_STS_H
#include "include/dsp_sts.h"
#define DSP_STS_H
#endif

//-h- EVXAInternalStatusSingle::EVXAInternalStatusSingle()
// 
//
EVXAInternalStatusSingle::EVXAInternalStatusSingle()
    : d_sts(STS_MSG),
      d_code(EVXA::OK)
    {
    }


//-h- EVXAInternalStatusSingle::~EVXAInternalStatusSingle() 
// 
//
EVXAInternalStatusSingle::~EVXAInternalStatusSingle()
    {
    }


//-h- EVXAStatus EVXAInternalStatusSingle::code() 
// 
// 
//
EVXAStatus EVXAInternalStatusSingle::code()
    {
    update();
    return (d_code);
    }


//-h- int EVXAInternalStatusSingle::ok()
// 
// 
//
int EVXAInternalStatusSingle::ok()
    {
    update();
    return (d_code == EVXA::OK);
    }


//-h- const char *EVXAInternalStatusSingle::buffer()
// 
//
const char *EVXAInternalStatusSingle::buffer()
    {
    update();
    return (d_buffer);
    }


//-h- STS& EVXAInternalStatusSingle::sts()
// 
//
STS& EVXAInternalStatusSingle::sts()
    {
    return (d_sts);
    }


//-h- STS& EVXAInternalStatusSingle::operator()() const 
// 
// 
//
STS& EVXAInternalStatusSingle::operator()()
    {
    return (d_sts);
    }


//-h- EVXAStatus EVXAInternalStatusSingle::clear() 
// 
// 
//
EVXAStatus EVXAInternalStatusSingle::clear()
    {
    d_code = EVXA::OK;
    d_buffer = "";
    d_sts.clear();
    return (d_code);
    }


//-h- void EVXAInternalStatusSingle::update() 
// 
// Update the EVXA status code and buffer based on any sts errors.
//
void EVXAInternalStatusSingle::update()
    {
    // Do not overwrite previous status or status buffer.
    if (d_code != EVXA::OK)
        {
        return;
        }

    // Return if the sts is ok.
    if (d_sts.ok())
        {
        return;
        }
    
    // Check for a unix error.
    if ((d_sts.code() & S_MODULE_MASK) == UNIX_STS) 
        {
        // We handle losing the connection to the tester separately.
        if (errno == ECONNRESET)
            {
            char szError[1024];
            set(EVXA::CONNECTION_RESET,
                "Connection to tester has been lost: %s",
                strerror_r(errno, szError, 1024));
            }
        else if (strstr(d_sts.msg(),"SOCK_IPC::rd timeout:"))
            {
            set(EVXA::CONNECTION_TIMEDOUT,
                "Connection timed out while waiting for a reply from the tester.");
            }
        else
            {
            set(EVXA::UNIX_ERR, d_sts.msg());
            }
        }
    else
        {
        // Change from LTX status to EVXA status.
        switch (d_sts.code())
            {
            case TC_TP_LOADED:
                set(EVXA::PROGRAM_LOADED, "Program is loaded");
                break;
            case TC_TP_NOT_LOADED:
            case TC_NO_ACT_TP:
                set(EVXA::NO_PROGRAM_LOADED, "No program is loaded");
                break;
            case TC_FILE_NOT_OPEN:
                set(EVXA::FILE_NOT_OPEN, "File is not open");
                break;
            case TC_SESSION_IN_USE:
                set(EVXA::DEBUG_SESSION, "Debug session");
                break;
            case INTP_BAD_INDEX:
                set(EVXA::BAD_INDEX, "Bad index");
                break;
            case TC_MVAR_NOT_FOUND:
                set(EVXA::MODEVAR_NO_EXIST, "Mode variable does no exist");
                break;
            case TC_BOOTING:
                set(EVXA::TC_IS_BOOTING, "TC is booting");
                break;
            case TC_BUSY:
                set(EVXA::TC_IS_BUSY, "TC is busy");
                break;
            case TC_DOWN:
                set(EVXA::TC_IS_DOWN, "TC is down");
                break;
            case TC_RUNNING_TP:
                set(EVXA::PROGRAM_RUNNING, "Program is running");
                break;
            case STS_UNKNOWN_CMD:
                set(EVXA::UNKNOWN_COMMAND, "Unknown command");
                break;
            case DSP_OBJECT_DOWN:
                if (strstr(d_sts.msg(), "CMD_R_ENVIF") &&
                    strstr(d_sts.msg(), "object is unavailable (ltx/dspif)"))
                    {
                    set(EVXA::NO_ENVIF,
                        "No test program is loaded on this head.");
                    }
                else
                    {
                    set(EVXA::OBJECT_DOWN, d_sts.msg());
                    }
                break;
            default:
                set(EVXA::BAD_STATUS, d_sts.msg());
                break;
            }
        }

    return;
    }


//-h- void EVXAInternalStatusSingle::set(EVXAStatus code, const char *format, ...) 
// 
//       code    - Enum value from EVXA.hxx.
//       *format - printf format.
//       ...     - Variable length arguments for the buffer.
//
void EVXAInternalStatusSingle::set(EVXAStatus code, const char *format, ...)
    {
    // Do not overwrite previous status or status buffer.
    if (d_code != EVXA::OK)
        {
        return;
        }

    d_code = code;

    if (format)
        {
        char buf [MAXPATHLEN];
    
        // Create the status buffer.
        va_list args;
        va_start(args, format);
        vsprintf(buf, format, args);
        va_end(args);

        // Save the status buffer.
        d_buffer = buf;
        }

    return;
    }


//-h- void EVXAInternalStatusSingle::force(EVXAStatus code, const char *format, ...) 
// 
//       code    - Enum value from EVXA.hxx.
//       *format - printf format.
//       ...     - Variable length arguments for the buffer.
//
void EVXAInternalStatusSingle::force(EVXAStatus code, const char *format, ...)
    {
    d_code = code;

    if (format)
        {
        char buf [MAXPATHLEN];
    
        // Create the status buffer.
        va_list args;
        va_start(args, format);
        vsprintf(buf, format, args);
        va_end(args);

        // Save the status buffer.
        d_buffer = buf;
        }
    
    return;
    }






