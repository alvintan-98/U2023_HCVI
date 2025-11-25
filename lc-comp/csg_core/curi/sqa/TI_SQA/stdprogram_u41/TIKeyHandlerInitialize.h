/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIKeyHandlerInitialize.h          ***/
/***                    Description : TIKeyHandlerInitialize include ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#if !defined(_TIKEYHANDLERINITIALIZE_H_)
#define _TIKEYHANDLERINITIALIZE_H_

// IMPORT LIBRARIES ************************************************************

#include "TIKeyHandler.h"


// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

const char* TIKeyHandlerOutput  = "/tmp/twkey_in";
const char* TIKeyHandlerInput   = "/tmp/twkey_out";
TWAC* TIKeyHandlerIO;


void LogError(const char * fmt, ...)
{
    const int DATETIME_BUF_SIZE = 128;
    const int ERROR_BUF_SIZE = 8192;
    const char                   STR_ERROR_BANNER[]            = "ERROR:";

    char DateTime[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(DateTime, DATETIME_BUF_SIZE-1, "%d %b %Y %H:%M:%S", localtime(&tt));

    char MsgBuf[ERROR_BUF_SIZE];
    int nPrinted = sprintf(MsgBuf, "%s: %s ERROR: ", STR_ERROR_BANNER, DateTime);
    if (fmt)
    {
        va_list argp;
        va_start(argp, fmt);
        nPrinted += vsprintf(&MsgBuf[nPrinted], fmt, argp);
        va_end(argp);
    }
    cerr << MsgBuf << "\n";
}

#endif // _TIKEYHANDLERINITIALIZE_H_

