/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1995, LTX Corporation, Westwood, MA.
**
**  tc_tm_ss.c
**
**      TC drivers' stored states.
**      This module supports the allocation, initialization, and management of a
**      stored state table for a TC driver.  A pointer to each table a driver needs
**      is expected to be stored by the driver in its data space.
**
**  Revision History:
**
**  98-05-12    cheil   Added support to MCLK tm.
**  98-05-12    cheil   Fixed init_tc_tm_ss. It was *not* copying the initial state
**                      to the state table. It was actually doing the other way around.
**                      Also the routine expected the state size to be in bytes, while
**                      it is actually passed in words.
**  95-08-01    bkd     Added TM_BAD_TMUX_STATE_ID, TM_BAD_TMUX_STATES to tc_tm_state().
**  94-07-27    RTP     SPR 5421 use tm_id in tc_tm_state to create different msgs
**  91-12-09    FLB     Changed routine init_tc_tm_ss to accept a (VOID *) rather than
**                          a (WORD *) to make using it easier.
**  91-12-06    HCM     ANSI Conversion
**  90-10-09    FLB     Altered routine tc_tm_state to check for a NULL table_ptr.
**  90-09-04    FLB     Originated file to provide TC drivers with stored states.
*/

#include <stdio.h>


