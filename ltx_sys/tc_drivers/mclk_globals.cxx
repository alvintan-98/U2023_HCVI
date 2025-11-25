/* 
 *   This source file is the property of LTX Corporation.
 *             Copyright 1998, LTX Corporation
 *
 *  mclk_globals.c -- Global data structures
 *
 *  Revision History:
 *
 *  99-11-11    cheil   Added mclk_sys_state. This global is true if
 *                      we are processing a system stored state request.
 *  98-05-05    cheil   Created.        
 *  
 */

#include "include/ltx_std.h"
#include "include/mclk_structs.h"
#include <stdio.h>


MCLK_DATA_SPACE *mclk_data_space = NULL;
MCLK_REGISTERS  *mclk_registers  = NULL;
BOOL            mclk_sys_state   = FALSE;
WORD            mclk_sqa_mode_enabled = FALSE;
FILE            *mclk_reg_log;

