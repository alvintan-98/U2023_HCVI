/* pif_lib.h  - header file for pif_lib.c
 */
/*
 *             Copyright 1996, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~ 
 *
 *  96-06-03    bnk     Added EG2001 as another supported prober.
 *  96-05-23    bnk     Added additional timeouts
 *  96-04-26    bnk     Created
 */
#ifndef PIF_LIB_H
#define PIF_LIB_H

#include <util/ltx_trans_path.h>
#include "include/tkn.h"

/* constants */
#define PIF_CMD_TBL_SIZE     1
#define PROBER_TYPES_TBL     3
#define PROBER_CMDS         27
#define PIF_TMO_TBL         18

#define   MAX_PROBERS                3
#define   MAX_COMMAND_LEN          255
#define   MAX_PROBER_NAME_LEN       32
#define   MAX_RESP_LEN             255
#define   PIF_MAX_PROTOCOL           1

#define   PIF_GPIB                   1

#define   PIF_TOKEN_TBL_START     TKN_MAX_TYP + 1

/***********************************************/
/*          GPIB Timeout ids                   */
/***********************************************/
#define PIF_TMO_NONE         PIF_TOKEN_TBL_START
#define PIF_TMO_10USEC       PIF_TMO_NONE        + 1
#define PIF_TMO_30USEC       PIF_TMO_10USEC      + 1
#define PIF_TMO_100USEC      PIF_TMO_30USEC      + 1
#define PIF_TMO_300USEC      PIF_TMO_100USEC     + 1
#define PIF_TMO_1MSEC        PIF_TMO_300USEC     + 1
#define PIF_TMO_3MSEC        PIF_TMO_1MSEC       + 1
#define PIF_TMO_10MSEC       PIF_TMO_3MSEC       + 1
#define PIF_TMO_30MSEC       PIF_TMO_10MSEC      + 1
#define PIF_TMO_100MSEC      PIF_TMO_30MSEC      + 1
#define PIF_TMO_300MSEC      PIF_TMO_100MSEC     + 1
#define PIF_TMO_1SEC         PIF_TMO_300MSEC     + 1
#define PIF_TMO_3SEC         PIF_TMO_1SEC        + 1
#define PIF_TMO_10SEC        PIF_TMO_3SEC        + 1
#define PIF_TMO_30SEC        PIF_TMO_10SEC       + 1
#define PIF_TMO_100SEC       PIF_TMO_30SEC       + 1
#define PIF_TMO_300SEC       PIF_TMO_100SEC      + 1
#define PIF_TMO_1000SEC      PIF_TMO_300SEC      + 1

/***********************************************/
/*          Supported pifrc commands           */
/***********************************************/
#define PIF_CMD_SET                 PIF_TOKEN_TBL_START

/***********************************************/
/*          Supported prober types             */
/***********************************************/
#define EG2001                      PIF_TOKEN_TBL_START
#define EG2010                      EG2001 + 1
#define EG4080                      EG2010 + 1

/***********************************************/
/*          pif command key indices            */
/***********************************************/
#define   TIMEOUT                   PIF_TOKEN_TBL_START
#define   PROBER_TYPE               TIMEOUT + 1
#define   REQUEST_WAFER_ID          PROBER_TYPE + 1
#define   REQUEST_STATUS            REQUEST_WAFER_ID + 1
#define   REQUEST_ERROR_CODE        REQUEST_STATUS + 1
#define   REQUEST_START_STATUS      REQUEST_ERROR_CODE + 1
#define   REQUEST_XY_POSITION       REQUEST_START_STATUS + 1
#define   REQUEST_HOTCHUCK_DATA     REQUEST_XY_POSITION + 1
#define   REQUEST_PROBER_ID         REQUEST_HOTCHUCK_DATA + 1
#define   XY_WITH_START             REQUEST_PROBER_ID + 1
#define   SET_OPTIONS               XY_WITH_START + 1
#define   MOVE_Z_DOWN               SET_OPTIONS + 1
#define   MOVE_Z_UP                 MOVE_Z_DOWN + 1
#define   MOVE_Z_RELATIVE           MOVE_Z_UP + 1
#define   BIN_DEVICE                MOVE_Z_RELATIVE + 1
#define   BIN_MULTISITE             BIN_DEVICE + 1
#define   UNLOAD_WAFER              BIN_MULTISITE + 1
#define   UNLOAD_LOAD_WAFER         UNLOAD_WAFER + 1
#define   ENABLE_RESPONSE           UNLOAD_LOAD_WAFER + 1
#define   AUTO_ALIGN_WAFER          ENABLE_RESPONSE + 1
#define   ABORT_PROBING             AUTO_ALIGN_WAFER + 1
#define   BEGIN_AUTOPROBE           ABORT_PROBING + 1
#define   CLEAN_PROBER              BEGIN_AUTOPROBE + 1
#define   DISPLAY_MSG               CLEAN_PROBER + 1
#define   HANDLE_WAFER              DISPLAY_MSG + 1
#define   FIRST_DIE                 HANDLE_WAFER + 1
#define   WAFER_NOT_AVAIL           FIRST_DIE + 1
#define   TEST_START                WAFER_NOT_AVAIL + 1
#define   MAX_PROBER_COMMANDS       TEST_START

/***********************************************/
/*         EG4080 error codes                 */
/***********************************************/
#define    HANDLER_BUSY   110
#define    OUTPUT_FULL     10
#define    INPUT_EMPTY     11

/***********************************************/
/*       special pif command keys              */
/***********************************************/
#define   TIMEOUT_KEY                   "timeout"
#define   PROBER_TYPE_KEY               "prober_type"

/***********************************************/
/**             pifrc commands                **/
/***********************************************/
#define   PIFRC_DEF_CMD           "set"

/***********************************************/
/*                pif macros                   */
/***********************************************/

#define TKN_TYP_TO_INDEX(a)    ( (a) - (PIF_TOKEN_TBL_START))  /* converts a token table type to the */
                                                          /* appropriate prober_syntax_table index */

#endif /* PIF_LIB_H */
