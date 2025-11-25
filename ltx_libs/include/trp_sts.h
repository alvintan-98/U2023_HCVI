/* trp_sts.h - contains status codes and messages from traps
 *
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 *
 * Assumes:
 *
 *  "include/status.h"                                      
 *
 *  Revision History:
 *      09/10/92    pk  add TRP_END_OF_LINE
 */ 

#define TRP_END_OF_PGM          (TRP_STS + 0x0001)
#define TRP_END_OF_PGM_M        "end of program (ltx/trap)"
#define TRP_BAD_STMT            (TRP_STS + 0x0002)
#define TRP_BAD_STMT_M          "bad statement (ltx/trap)"
#define TRP_STEP                (TRP_STS + 0x0003)
#define TRP_STEP_M              "single_step (ltx/trap)"
#define TRP_BREAKPOINT          (TRP_STS + 0x0004)
#define TRP_BREAKPOINT_M        "breakpoint (ltx/trap)"
#define TRP_BAD_JMP_ADDR        (TRP_STS + 0x0005)
#define TRP_BAD_JMP_ADDR_M      "bad jump address (ltx/trap)"
#define TRP_BAD_IFF             (TRP_STS + 0x0006)
#define TRP_BAD_IFF_M           "bad interface function (ltx/trap)"
#define TRP_BAD_LEVEL           (TRP_STS + 0x0007)
#define TRP_BAD_LEVEL_M         "bad trap level (intnl/trap)"
#define TRP_END_OF_LINE         (TRP_STS + 0x0008)
#define TRP_END_OF_LINE_M       "end of line (ltx/trap)"
#define TRP_MTP                 (TRP_STS + 0x0009)
#define TRP_MTP_M               "end of mtp call (ltx/trap)"
#define TRP_STOP                (TRP_STS + 0x000A)
#define TRP_STOP_M              "stop instuction trap (ltx/trap)"
#define TRP_HALT                (TRP_STS + 0x000B)
#define TRP_HALT_M              "halt/reset trap (ltx/trap)"
#define TRP_PHANTOM             (TRP_STS + 0x000C)
#define TRP_PHANTOM_M           "phantom procedure trap (ltx/trap)"
#define TRP_NO_RETURN           (TRP_STS + 0x000D)
#define TRP_NO_RETURN_M         "Missing return statement: A code path through this function needs a return"
