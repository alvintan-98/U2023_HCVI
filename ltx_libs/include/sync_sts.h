/*
 *  include/sync_sts.h  --  Sync panel status codes.
 *
 *          needs "include/status.h"
 */
/*
 *  Revision History:
 *  
 *  10-08-90    FLB     Added SYNC_BAD_STORED_STATE and SYNC_BAD_USE_STATES
 *                          to support stored states.
 *  ??-??-??    ???     Original
 */

#define SYNC_BAD_OPCODE         (SYNC_STS + 0x0001)
#define SYNC_BAD_OPCODE_M       "unknown opcode (intl/sync)"
                                                   
#define SYNC_BAD_PM_CLK         (SYNC_STS + 0x0002)
#define SYNC_BAD_PM_CLK_M       "invalid pm clock (ltx/sync)"

#define SYNC_BAD_PM_EVT         (SYNC_STS + 0x0003)
#define SYNC_BAD_PM_EVT_M       "invalid pm event (ltx/sync)"

#define SYNC_BAD_TRIG           (SYNC_STS + 0x0004)
#define SYNC_BAD_TRIG_M         "invalid trigger (ltx/sync)"

#define SYNC_BAD_PORT           (SYNC_STS + 0x0005)
#define SYNC_BAD_PORT_M         "invalid sync port (ltx/sync)"

#define SYNC_NO_PH_CTRL         (SYNC_STS + 0x0006)
#define SYNC_NO_PH_CTRL_M       "PH Control not present (ltx/sync)"

#define SYNC_BAD_STORED_STATE   (SYNC_STS + 0x0007)
#define SYNC_BAD_STORED_STATE_M "illegal stored state id (ltx/sync)"

#define SYNC_BAD_USE_STATES     (SYNC_STS + 0x0008)
#define SYNC_BAD_USE_STATES_M   "Stored states number exceeded allowed total (ltx/sync)"

