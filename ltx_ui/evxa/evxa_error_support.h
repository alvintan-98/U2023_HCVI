//////////////////////////////////////////////////////////////////////
//             Copyright 2011, LTX -Credence
//
// Author: Jim Panopulos
// evxa_error_support.h  --  support file to pass errors thru the evxa.  
// Keep seperate from evxio.hxx for compile reasons.
//
// HISTORY:
//   yymmdd    name   description
//   --------------------------------------------------------------
//  
//
//////////////////////////////////////////////////////////////////////

#ifndef EVXA_ERROR_SUPPORT_H
#define EVXA_ERROR_SUPPORT_H

#include "evxa/EVX_Types.hxx"
#include <include/dsp_msg.h> // Need MAX_MBUF for evx_err_msgrec



const int EVX_ERR_BUF_MAX = 0x8000; // same as in error_msg_support.h MSGBUF

// structure for holding error message for evxa clients
// that connect to the error stream
struct evx_err_msgrec
{
    // Default constructor
    evx_err_msgrec()
        : severity(EVX_ERR_UNKNOWN), err_msg_len(0)
    {
        error_msg[0] = '\0';
    }

    EVX_ERR_SEVERITY severity;
    int err_msg_len; // includes line terminating character '\0'.
    char error_msg[EVX_ERR_BUF_MAX];
};


// structure for holding error response message for evxa clients
// that connect to the error stream
// UTL_ErrorHandler needs these fields so they are the same as err_recv_rec.
struct evx_err_recv_rec
{
    EVX_ERROR_MTYPE mtype;
    EVX_ERROR_BUTTON_TYPE button_type;
    char mtext[1];
};


#endif // EVXA_ERROR_SUPPORT_H
