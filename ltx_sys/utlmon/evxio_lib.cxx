//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// evxio_lib.cxx  -- common routines amongst the evxio and fileio modules 
// 
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdarg.h> // Need for va_arg stuff.
#include "include/cmd_text.h"  // Need for dsp_cmd_text(). 
#include "include/status_text.h" // Need for dsp_status_text().
#include "include/evxio.ph"
#include "include/util.h"

FILE *logFP           = NULL; // Log file.
FILE *debugFP         = NULL; // Debug service.
 int  debug_logStatus = FALSE;
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID logStatus(logDest dest, TEXT *format, ...)
 *
 *  This function takes a variable number of parameters that are
 *  formatted exactly like the printf function.  It prints them
 *  to the log file and one or more EvxioDebug service sockets, if any are active.
 *  If the dest variable is debugOnly, then the message is not sent to the log file.
 */
VOID logStatus(logDest dest, const char *format, ...)
    {
    va_list ap;
    TEXT string[256] = "";
    INT len = 0;
    
    time_str(string);
    strcat(string, " ");
    len = strlen(string);
    
    va_start(ap,format);
    vsnprintf(&string[len], 256 - len - 1, format, ap);
    va_end(ap);
    if (logFP!=NULL && dest!=debugOnly && ftell(logFP)<MAX_LOG_FILE_SIZE*4) 
        {
        fprintf(logFP, string);
        fflush(logFP);
        }
    if (debugFP)
        {
        fputs(string, debugFP);
        fflush(debugFP);
        }
    if (debug_logStatus)
        {
        printf("%s", string);
        fflush(stdout);
        }
    }//END logStatus
/////////////////////////////////////////////////////////////////////////////////////
/*-h- static VOID badCmd(DSP_MSG *msg, TEXT *string)
 *
 *  This function prints the contents of a DSP message in a
 *  form more easily digestible by a human.  The TEXT *string
 *  parameter is used to add some additional information to the printout.
 */
VOID badCmd(DSP_MSG *msg, const char *string)
    {
    logStatus(fileAndDebug,"Bad command encountered -- %s\n", string);
    logStatus(fileAndDebug,"source      = %d\n", msg->source);
    logStatus(fileAndDebug,"destination = %d\n", msg->dest);
    logStatus(fileAndDebug,"command     = %s\n", dsp_cmd_text(msg->cmd));
    logStatus(fileAndDebug,"head(s)     = 0x%x\n", msg->head);
    logStatus(fileAndDebug,"status      = %s\n", dsp_status_text(msg->status));
    logStatus(fileAndDebug,"len         = %d\n", msg->len);
    logStatus(fileAndDebug,"eoc         = %d\n", msg->eoc);
    }//END badCmd


//
// Local Variables:
// c-file-style: "ltx"
// End:
//

