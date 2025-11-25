/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * tc_baselines.h  --  
 * 
 *******************************************************************************
 */

#ifndef TC_BASELINES_H
#define TC_BASELINES_H

#include "include/ltx_std.h"

extern
    LWORD tc_get_current_tm_baseline( TEXT *tm_name, WORD bank, 
                                      TEXT *iu_name, WORD chan, WORD *baseline );

extern
    LWORD tc_re_enable_baselines ( );
    
extern
    LWORD tc_disable_tm_baseline( TEXT *tm_name, WORD bank, 
                                  TEXT *iu_name, WORD chan );

#endif

