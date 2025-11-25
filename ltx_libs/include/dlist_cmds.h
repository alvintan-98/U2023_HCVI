/* dlist_cmds.h - mailbox commands for dlist
 */ 
/* 
 *          Copyright 1988 - 1990, LTX Corporation
 */
/*
 *  Revision History:   
 *
 *  12-19-89    Dick    - added support for quick filter
 *  10-14-88    Dick    - changed 'cpm' text to 'tcm'
 *  04-27-88    Dick    - original
 */

/* Assumes:
 *
 *      "include/cmds.h"
 */
#pragma once
#include "ltx_std.h"

/* ignore */

/* Defines for DLIST_STATE_CHANGE */

#define DLIST_STATE         WORD
#define DLIST_ST_INPUT      1   /* data - DLIST_INPUT_INFO  */
#define DLIST_ST_OUTPUT     2   /* data - DLIST_OUTPUT_INFO */
#define DLIST_ST_KEY_TAB    4
#define DLIST_ST_KEY_EXPR   5
#define DLIST_ST_KEY_VALS   6
#define DLIST_ST_EQUATION   7 
#define DPLOT_ST_INPUT      8   /* data - DPLOT_INPUT_INFO  */
#define DPLOT_ST_OUTPUT     9   /* data - DPLOT_OUTPUT_INFO */
#define DPLOT_ST_PLOT       10  /* data - DPLOT_PLOT_INFO   */
#define DPLOT_ST_LABEL      11  /* data - DPLOT_LABEL_INFO  */
#define DLIST_ST_QFILTER    12  /* data - DQF_FILTER        */

/* end_ignore */

/*-h- VOID dlist_cl_input (len, line)
 *
 *      LCOUNT  len
 *      TEXT    *line   -- Command input line
 *
 *      Dlist_cl_input sends line through the command line parser.
 *      Before termination with dlist_r_cl_input, dlist_print and 
 *      dlist_change state may occur.
 */

#define DLIST_CL_INPUT          (DLIST_CMDS + 0x0001)
#define DLIST_R_CL_INPUT        (DLIST_CMDS + 0x0002)
             
typedef struct
    {
    LWORD   len;        /* walign (strlen + 1) */
    /* Line */
    } DLIST_CL_INPUT_T;

/*-h- VOID dlist_print (error, len, line)
 *
 *      BOOL    error   - use errout or stdout
 *      LCOUNT  len
 *      TEXT    *line   - line to print
 *
 *      Dlist_print allows line to be printed to either stdour or errout.
 *
 *      Note: Strings are send as LWORD len followed by NULL terminated,
 *            word aligned strings.
 */

#define DLIST_PRINT             (DLIST_CMDS + 0x0011 + NO_REPLY_NEEDED)
             
typedef struct
    {
    BOOL    error;      /* YES - use errout, NO - use stdout    */
    LWORD   len;        /* walign (strlen + 1)                  */
    /* String */
    } DLIST_PRINT_T;

/*-h- VOID dlist_state_change (state, data, state2, data2, ... )
 *
 *      WORD    state   - which state changed
 *              data    - data corresponding to state
 *
 *      Dlist_state_change sends state change information packets.  Data
 *      size depends on state.  State change implies that something changed.
 *      It does NOT imply that everything in data changed.
 */

#define DLIST_STATE_CHANGE      (DLIST_CMDS + 0x0005 + NO_REPLY_NEEDED)

/*-h- VOID dlist_display_on ()
 *
 *      Dlist_display_on indicates that dlist is currently displaying.
 *      No reply is needed.
 */

#define DLIST_DISPLAY_ON        (DLIST_CMDS + 0x0007 + NO_REPLY_NEEDED)

/*-h- VOID dlist_display_off ()
 *
 *      Dlist_display_off indicates that dlist has stopped displaying.
 *      No reply is needed.
 */

#define DLIST_DISPLAY_OFF       (DLIST_CMDS + 0x0009 + NO_REPLY_NEEDED)

/*-h- UID dlist_inq_uid ()
 *
 *      Dlist_inq_uid returns the process uid for dlist_server.  Data returned
 *      is UID structure only. (Not defined here because if include dependency.)
 */

#define DLIST_INQ_UID           (DLIST_CMDS + 0x000B)
#define DLIST_R_INQ_UID         (DLIST_CMDS + 0x000C)

/*-h- VOID dlist_tcm_send_state ()
 *
 *      Dlist_cmd_send_state tells dlist it is ok to send cmd the current
 *      dlist data.
 *      No reply is needed.
 */

#define DLIST_TCM_SEND_STATE    (DLIST_CMDS + 0x000D + NO_REPLY_NEEDED)

/*-h- VOID dlist_dplot_on ()
 *
 *      dlist_dplot_on indicates that dplot is currently processing data.
 *      No reply is needed.
 */

#define DLIST_DPLOT_ON          (DLIST_CMDS + 0x000F + NO_REPLY_NEEDED)

/*-h- VOID dlist_dplot_off ()
 *
 *      Dlist_dplot_off indicates that dplot has stopped processing data.
 *      No reply is needed.
 */

#define DLIST_DPLOT_OFF         (DLIST_CMDS + 0x0010 + NO_REPLY_NEEDED)

/*-h- VOID dlist_set_wd ()
 *
 *      Dlist_set_wd sets the current working directory to that sent.
 *      No reply is needed.
 */

#define DLIST_SET_WD            (DLIST_CMDS + 0x0013 + NO_REPLY_NEEDED)




