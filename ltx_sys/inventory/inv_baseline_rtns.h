/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * inv_baseline_rtns.h  --  Entry point for sending baseline info to TMs.
 * 
 *******************************************************************************
 */

#ifndef INV_BASELINE_RTNS_H
#define INV_BASELINE_RTNS_H

#include "include/ltx_std.h"

extern
    VOID send_baseline_info_to_tms ( VOID **err_queue, WORD flags);

#endif

