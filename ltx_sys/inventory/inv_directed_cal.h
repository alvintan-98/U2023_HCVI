/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * tcif_directed_cal.h  --  
 * 
 *******************************************************************************
 */
#ifndef TCIF_DIRECTED_CAL_H
#define TCIF_DIRECTED_CAL_H

#include "include/ltx_std.h"

/* Max channels possible */
#define MAX_DIR_CAL_CHANS       0x7fff  /* Limited by the max set size representable by sets */
#define MAX_DIR_CAL_CHAN_CHARS  256

extern LWORD get_dir_cal_data_type_sizeof( LWORD data_type );
extern VOID do_dir_cal_load_calfactors(BOOL force_reload,  VOID **err_queue );

#endif



