/*
**  This source file is the property of LTX Corporation.
**    Copyright 1995, LTX Corporation, Westwood, MA.
**
** tmux_ops.h
**
**     needs include/global_opcodes.h
**
** Revision History:
**
**  02-05-16    phu     Disabled ALIGN_WORD/ALIGN_BYTE macros from struct defs
**  96-01-17    bkd     Added TMUX_CHAN_STAT, TMUX_STAT, and macros for
**                          tmux status page.
**  95-11-28    bkd     Added TMUX_STORE_STATE and TMUX_LOAD_STATE.
**  95-07-20    bkd     Created file.
*/

#ifndef TMUX_OPS_H
#define TMUX_OPS_H

#include "include/ltx_std.h"

/*
** **********************  NOTICE!!!!! **************************
** Structures declared in this header CAN and ARE used by various
** subsystems (such as editor, ltx2), besides in the tmux itself.
** Therefore, they MUST be declared with the ALIGN_WORD macro!!!!
*/

/*
** Opcodes
*/
#define  TMUX_DP_CONN     (TM_MAX_GLOBAL_OP + 1)
#define  TMUX_INIT        (TM_MAX_GLOBAL_OP + 2)
#define  TMUX_HW_INFO     (TM_MAX_GLOBAL_OP + 3)
#define  TMUX_START_TMU   (TM_MAX_GLOBAL_OP + 4)
#define  TMUX_STORE_STATE (TM_MAX_GLOBAL_OP + 5)
#define  TMUX_LOAD_STATE  (TM_MAX_GLOBAL_OP + 6)
#define  TMUX_ALLOT_SS    (TM_MAX_GLOBAL_OP + 7)
#define  TMUX_STATUS      (TM_MAX_GLOBAL_OP + 8)

#define  TMUX_MAX_OPCODE  (TM_MAX_GLOBAL_OP + 8)

/*
** TMUX channel definitions
**
** NOTE: to avoid confusion, these defs should match up
**   with the TMU channel defs so that the TMUX can
**   communicate with the TMU more easily.
*/
#define TMUX_CHAN_1      0
#define TMUX_CHAN_2      1
#define TMUX_CHAN_3      2

/*
** DP cmp definitions
*/
#define TMUX_CMP_LO      0
#define TMUX_CMP_HI      1

/*
** slope definitions
*/
#define TMUX_POS_SLOPE  0
#define TMUX_NEG_SLOPE  1
#define CH3_NO_SLOPE    2

/*
** delay count definitions
*/
#define TMUX_NODELAY    0
#define TMUX_SETDELAY   1

/*
** divider definitions
*/
#define TMUX_NO_DIV      0
#define TMUX_SETDIV      1

#define TMUX_DIV_1       1
#define TMUX_DIV_4       4
#define TMUX_DIV_16      16
#define TMUX_DIV_64      64

/*
** chan3 gate definitions
*/
#define TMUX_NO_GATE    0
#define TMUX_CHAN3_GATE 1
#define CH3_NO_CH3_EN   2


/*
** status page definitions and structs
*/

/* number of lines of info in Status Display */
#define TMUX_HW_LINES   3    

/* divider value index for div_stat_tab in pr_tmux_hw.c */
#define TMUX_STAT_DIV_1       0
#define TMUX_STAT_DIV_4       1
#define TMUX_STAT_DIV_16      2
#define TMUX_STAT_DIV_64      3
#define CH3_NO_DIV            4

/* relay connection index for rly_conn_tab in pr_tmux_hw.c */
#define TMU_DIR_MODE        0
#define TMUX_TMU_MODE       1
#define DEBUG_OUT_MODE      2
#define TMUX_OUTPUT_MODE    3
#define OPEN_MODE           4
#define TMUX_UNKNOWN_MODE   5



typedef struct tmux_chan_stat
    {
    WORD tmux_chan ;
    WORD dp_chan ;
    WORD dp_comp ;
    WORD slope ;
    WORD div_stat ;
    WORD delay ;
    WORD ch3_en ;
    WORD rly_conn ;
    } TMUX_CHAN_STAT;



typedef struct tmux_stat
    {
    WORD tmux_hw_present ;
    TMUX_CHAN_STAT chanstat[3] ;
    } TMUX_STAT;



#endif /* TMUX_OPS_H */
