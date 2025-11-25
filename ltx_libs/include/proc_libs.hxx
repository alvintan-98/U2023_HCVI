//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_libs.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef PROC_LIBS_HXX
#define PROC_LIBS_HXX

#include "include/dsp_msg.h"

extern VOID panic(BOOL fatal, DSP_HDR *msg, const char *format, ...);
extern VOID bad_cmd (DSP_HDR *cmd, TEXT *format, ...);
extern BOOL proc_load_file (WORD tmid, WORD cmd, TEXT *file_name, LWORD *status);
extern VOID send_dspif_msg (DSP_MSG *msg);
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

