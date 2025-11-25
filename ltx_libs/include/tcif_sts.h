/* tcif_sts.h - contains status codes and messages from tcif
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 *
 * Assumes:
 *
 *  "include/status.h"
 *
 *  Revision History:
 *
 *  97-02-19    gjr     Added TCIF_OUT_OF_MEMORY status for inventory.
 *  96-04-12 bkd/ctucker Added ENET_NOT_RESPONDING & ENET_NOT_RESPONDING_M status
 *                          codes for SPR #7623.
 *  12-21-94    Ken     Added TCIF_POBJ_BAD_COMM
 *  07-30-93    alb     Added TCIF_POBJ_NO_HDR
 *  06-24-93    JHP     Added TCIF_NO_SOCKET
 *  09-22-92    jfs     Added TC_DBG_DISCONNECTED for ^Q handling.
 *  08-18-92    alb     spr 164: added error codes for multi-level test program
 *                          menus.
 *  92-May-7    RTP     Added TCIF_FILE_ERRONEOUS
 *  01-19-92    JHP     Added TCIF_CANT_READ_SOCK, TCIF_BAD_SOCK_CMD, and 
 *                          TCIF_CANT_SEND_TC
 *  06-26-91    FLB     Added TCIF_NULL_FNAME and TCIF_NULL_FNAME_M so that an proper
 *                          error message can be returned when asked to open/use a
 *                          file where the name provided is NULL.
 *  10-11-90    FLB     Added TCIF_FILE_NOT_FOUND to make error reporting more explicit.
 *                          Sequencer loads were using TC_PATTERN_MISSING which did
 *                          not make sense to users.
 *  03-08-90    FLB     Changed message TC_LWF_ATTACHED_M to read 'another' since that
 *                          is what is actually meant.
 *  02-01-90    NDG     Added TC_LWF_ATTACHED 
 *  12-12-89    FLB     Added TCIF_BAD_HEAD_CT so that the TCIF can report this just
 *                          as the TC does, but the source will be correct.
 *  ??-??-??    ???     Original code.
 */

/* we should obsolete this file eventually, useful status will be moved into
   tc_sts.h.
   Keep it for now, it should be taken care of when TCIF is completely removed
   */

#define TCIF_BAD_HEAD_CT        (TCIF_STS + 0x0017)
#define TCIF_BAD_HEAD_CT_M      "invalid number of heads specified (intnl/tcif)"

#define TC_LWF_ATTACHED         (TCIF_STS + 0x0018)
#define TC_LWF_ATTACHED_M       "another lwf is attached (ltx/tcif)"

#define TCIF_FILE_NOT_FOUND     (TCIF_STS + 0x0019)
#define TCIF_FILE_NOT_FOUND_M   "file not found (ltx/tcif)"

#define TCIF_FILE_ERRONEOUS     (TCIF_STS + 0x001a)
#define TCIF_FILE_ERRONEOUS_M   "file is erroneous (ltx/tcif)"

#define TCIF_NULL_FNAME         (TCIF_STS + 0x0020)
#define TCIF_NULL_FNAME_M       "NULL file name not allowed (ltx/tcif)"

#define TCIF_BAD_POBJ           (TCIF_STS + 0x0021)
#define TCIF_BAD_POBJ_M         "invalid pattern object file (ltx/tcif)"

#define TCIF_POBJ_NO_PAT        (TCIF_STS + 0x0022)
#define TCIF_POBJ_NO_PAT_M      "specified pattern is not in pattern object file (intnl/tcif)"

#define TCIF_CANT_LISTEN        (TCIF_STS + 0x0023) 
#define TCIF_CANT_LISTEN_M      "can't listen on debugger connection socket" 
 
#define TCIF_CANT_READ_SOCK     (TCIF_STS + 0x0024) 
#define TCIF_CANT_READ_SOCK_M   "error reading command from debugger socket" 
 
#define TCIF_BAD_SOCK_CMD       (TCIF_STS + 0x0025) 
#define TCIF_BAD_SOCK_CMD_M     "Unexpected command read from debugger socket" 
 
#define TCIF_CANT_SEND_TC       (TCIF_STS + 0x0026) 
#define TCIF_CANT_SEND_TC_M     "Can't send command to TC"

/* spr 164 -- errors for multi- level operator_tp files                . */

#define TCIF_LEVEL_ERR         (TCIF_STS + 0x0027)
#define TCIF_LEVEL_ERR_M       "operator_tp: bad level no. (ltx/tcif)"

#define TCIF_OPERTP_ERR       (TCIF_STS + 0x0028)
#define TCIF_OPERTP_ERR_M     "operator_tp: bad entry (ltx/tcif)"

#define TCIF_ORDER_ERR        (TCIF_STS + 0x0029)
#define TCIF_ORDER_ERR_M      "operator_tp: levels out of order (tcif)"

#define TCIF_OPERTP_SIZE      (TCIF_STS + 0x002a)
#define TCIF_OPERTP_SIZE_M    "operator_tp: too many entries (tcif)"

#define TCIF_LEVEL_NUM        (TCIF_STS + 0x002b)
#define TCIF_LEVEL_NUM_M      "operator_tp: too many entries per level"

#define TCIF_OPERTP_EMPTY     (TCIF_STS + 0x002c)
#define TCIF_OPERTP_EMPTY_M   "operator_tp: file is empty (ltx/tcif)"  

#define TC_OPERTP_MEM         (TCIF_STS + 0x002d)
#define TC_OPERTP_MEM_M       "operator_tp: not enough memory (ltx/tc)"

#define TC_DBG_DISCONNECTED   (TCIF_STS + 0x002e)
#define TC_DBG_DISCONNECTED_M "debugger is disconnected: use 'connect' (ltx/tc)" 

#define TCIF_NO_SOCKET        (TCIF_STS + 0x002f)
#define TCIF_NO_SOCKET_M      "can't create tcif socket: tcp/ip probably not running (ltx/tcif)"

#define TCIF_POBJ_NO_HDR      (TCIF_STS + 0x0030)
#define TCIF_POBJ_NO_HDR_M    "pattern load failed: no valid header (ltx/tcif)"

#define TCIF_POBJ_BAD_COMM    (TCIF_STS + 0x0031)
#define TCIF_POBJ_BAD_COMM_M  "pattern load failed: communication problem with TC (ltx/tcif)"

#define ENET_NOT_RESPONDING   (TCIF_STS + 0x0032)
#define ENET_NOT_RESPONDING_M "program not responding to dbus interrupt (ltx/tcif)"

#define TCIF_OUT_OF_MEMORY    (TCIF_STS + 0x0033)
#define TCIF_OUT_OF_MEMORY_M  "tcif is out of memory (ltx/tcif)"

#define TCIF_SIMULATED        (TCIF_STS + 0x0034)
#define TCIF_SIMULATED_M      "tcif is simulated (ltx/tcif)"

#define TCIF_NOT_SIMULATED    (TCIF_STS + 0x0035)
#define TCIF_NOT_SIMULATED_M  "tcif is not simulated (ltx/tcif)"

#define TCIF_EV_EXEC_DIED     (TCIF_STS + 0x0036)
#define TCIF_EV_EXEC_DIED_M   "Ev_exec crash: tcif unable to communicate with Ev_exec (ltx/tcif)"
