//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tm_load_config.hxx  --  
//
// This file defines those functions that deal with load tm/tm_seq and
// configure TMs
//////////////////////////////////////////////////////////////////////
#ifndef TM_LOAD_CONFIG_HXX
#define TM_LOAD_CONFIG_HXX

#include "include/ltx_std.h"

extern  BOOL load_tm      (TEXT *fname, COUNT tmid, LWORD *status, VOID** err_queue); 
extern    void reboot_dpro_tm();
extern    BOOL load_dpro_tm (TEXT *fname, LWORD *status, VOID** err_queue);
extern  BOOL config_tm    (WORD tmid, LWORD *status);

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

