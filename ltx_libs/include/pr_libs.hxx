//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// pr_libs.hxx  --  
//
// header file for pr_xxx functions
//////////////////////////////////////////////////////////////////////
#pragma once 

#include <stdarg.h>
#include "include/dsp_msg.h"
#include "include/pr_defines.h"

// The #define flags for pr() and pr_queue() have been moved to pr_defines.h

extern VOID pr_queue_free ( VOID **hd );
extern WORD pr_queue_dump ( VOID *hd, WORD flags );
extern WORD pr_queue_dump ( VOID *hd, const char *file );
extern BOOL pr_queue_add ( VOID **hd, WORD flags, const char *format, ... );
//this one is almost the same as the following one, but with crate/slot information added to the
//message, it is used to record mismatch between what's user configured and what's found in a tester
extern BOOL pr_queue_add ( VOID **hd, WORD flags, WORD crate, WORD slot, const char *format, ... );
extern VOID pr (WORD flags, const char *format, ...);
//this one provide a direct call of va_args, to distinguish from the above one,
//we name it pr_v
extern VOID pr_v (WORD flags, const char *format, va_list &args);
//extern function to send dsp_msg to nicif
extern VOID send_dspif_msg (DSP_MSG *msg);
//
// Local Variables:
// c-file-style: "ltx"
// End:
//

