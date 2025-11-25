//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_cmdf.hxx  --  
//
// This file declares the function prototypes in file proc_cmdf.cxx.
// Note: we don't have the partial power up function, if supported, the
// function will be the same as cmd_file. The only difference is that
// a global partial_powerup will be set to true;
//////////////////////////////////////////////////////////////////////
#ifndef PROC_CMDF_HXX
#define PROC_CMDF_HXX

#include "include/ltx_std.h"

extern VOID cmd_file (VOID **err_queue, TEXT *fname);
extern VOID cmdf_echo ( VOID **err_queue );
extern VOID cmdf_load_tm ( VOID **err_queue );
extern VOID cmdf_install_tc_tm ( VOID **err_queue );
extern VOID cmdf_install_tc_extm ( VOID **err_queue );
extern VOID cmdf_load_tm_seq ( VOID **err_queue );
extern VOID cmdf_power_up ( VOID **err_queue );
extern VOID cmdf_powerup_th ( VOID **err_queue );
extern VOID cmdf_virtual_power_up ( VOID **err_queue );
extern VOID cmdf_send_cmd ( VOID **err_queue );
extern VOID cmdf_send_cmd ( VOID **err_queue );
extern COUNT get_tmid ();
extern WORD  get_head_set();
extern "C" const char *pwrup_tkn_error_message (COUNT errnum);

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif




