/* tm_sts.h - contains status codes and messages for general tm and 
**            action packet stuff
**
**             Copyright 1986-1995, LTX Corporation, Westwood, MA
**
** Assumes:
**
**  "include/status.h"
**
** Revision History:
**
**  04-07-09    bkd     Added TM_BAD_HSS_TAG_ID
**  00-12-14    dlr     Added multisite dimension error message
**  98-07-24    gjr     Added addtional dimension messages 
**  98-05-12    cheil   Added TM_BAD_MCLK_STATE_ID, TM_BAD_MCLK_STATE_ID_M,
**                          TM_BAD_MCLK_STATES, TM_BAD_MCLK_STATES_M
**  95-08-01    bkd     Added TM_BAD_TMUX_STATE_ID, TM_BAD_TMUX_STATE_ID_M,
**                          TM_BAD_TMUX_STATES, TM_BAD_TMUX_STATES_M
**  94-07-27    RTP     SPR # 5421  Add faults
**  90-09-11    FLB     Added fault TM_BAD_STORED_STATE
*/

#define TM_DEAD                 (TM_STS + 0x0001)
#define TM_DEAD_M               "tm is dead (ltx/tm)"
#define TM_NO_DRVR              (TM_STS + 0x0002)
#define TM_NO_DRVR_M            "tm driver not loaded (ltx/tm)"
#define TM_BAD_ID               (TM_STS + 0x0003)
#define TM_BAD_ID_M             "bad tm id (intnl/tm)"
#define TM_BAD_RD_FLAGS         (TM_STS + 0x0004)
#define TM_BAD_RD_FLAGS_M       "illegal block data or pattern source (intnl/tm)"
#define TM_BAD_XFER_FLAGS       (TM_STS + 0x0005)
#define TM_BAD_XFER_FLAGS_M     "illegal block data or pattern destination (intnl/tm)"

#define TM_PROM_ERROR           (TM_STS + 0x0006)
#define TM_PROM_ERROR_M         "Boot PROM Checksum Error (intnl/tm rom)"
#define TM_DATA_ERROR           (TM_STS + 0x0007)
#define TM_DATA_ERROR_M         "Bad tm data line (intnl/tm rom)"
#define TM_ADDR_ERROR           (TM_STS + 0x0008)
#define TM_ADDR_ERROR_M         "Bad tm address line (intnl/tm rom)"
#define TM_PM_ERROR             (TM_STS + 0x0009)
#define TM_PM_ERROR_M           "Bad tm pacemaker interface (intnl/tm rom)"
#define TM_HALTED               (TM_STS + 0x000A)
#define TM_HALTED_M             "TM Halted by TC command (intnl/tm rom)"
#define TM_BAD_LOAD_HS          (TM_STS + 0x000B)
#define TM_BAD_LOAD_HS_M        "Bad handshaking during code download (intnl/tm rom)"
#define TM_ILLEGAL_COMMAND      (TM_STS + 0x000C)
#define TM_ILLEGAL_COMMAND_M    "Unknown TM ROM Command (intnl/tm rom)"
#define TM_ILLEGAL_COOKIE       (TM_STS + 0x000D)
#define TM_ILLEGAL_COOKIE_M     "Unknown TM ROM Cookie (intnl/tm rom)"
#define TM_BAD_HANDSHAKE        (TM_STS + 0x000E)
#define TM_BAD_HANDSHAKE_M      "Bad handshake from TC (intnl/tm rom)"
#define TM_UNIMPL_EXC           (TM_STS + 0x000F)
#define TM_UNIMPL_EXC_M         "Unimplemented exception ocurred in TM (intnl/tm rom)"
#define TM_BAD_STORED_STATE     (TM_STS + 0x0010)
#define TM_BAD_STORED_STATE_M   "illegal stored state id (intern/tm)"

#define TM_BAD_TH_STATE_ID      (TM_STS + 0x0011)
#define TM_BAD_TH_STATE_ID_M    "illegal stored state id (intnl/th matrix)"
#define TM_BAD_SYNC_STATE_ID    (TM_STS + 0x0012)
#define TM_BAD_SYNC_STATE_ID_M  "illegal stored state id (intnl/sync)"
#define TM_BAD_PM_STATE_ID      (TM_STS + 0x0013)
#define TM_BAD_PM_STATE_ID_M    "illegal stored state id (intnl/pm)"
#define TM_BAD_CBITS_STATE_ID   (TM_STS + 0x0014)
#define TM_BAD_CBITS_STATE_ID_M "illegal stored state id (intnl/cbits)"

#define TM_BAD_USE_STATES       (TM_STS + 0x0015)
#define TM_BAD_USE_STATES_M     "Stored state number out of range (intnl/tm)"

#define TM_BAD_TH_STATES        (TM_STS + 0x0016)
#define TM_BAD_TH_STATES_M      "Stored state number out of range (intnl/th matrix)"
#define TM_BAD_SYNC_STATES      (TM_STS + 0x0017)
#define TM_BAD_SYNC_STATES_M    "Stored state number out of range (intnl/sync)"
#define TM_BAD_PM_STATES        (TM_STS + 0x0018)
#define TM_BAD_PM_STATES_M      "Stored state number out of range (intnl/pm)"
#define TM_BAD_CBITS_STATES     (TM_STS + 0x0019)
#define TM_BAD_CBITS_STATES_M   "Stored state number out of range (intnl/cbits)"

#define TM_BAD_TMUX_STATE_ID     (TM_STS + 0x001a)
#define TM_BAD_TMUX_STATE_ID_M   "illegal stored state id (intnl/tmux)"
#define TM_BAD_TMUX_STATES       (TM_STS + 0x001b)
#define TM_BAD_TMUX_STATES_M     "Stored state number out of range (intnl/tmux)"

#define TM_DIMENSION_TOO_LOW       (TM_STS + 0x001c)
#define TM_DIMENSION_TOO_LOW_M     "cadence variable dimension value too low (ltx/tm)"
#define TM_NOT_ENOUGH_DIMENSIONS   (TM_STS + 0x001d)
#define TM_NOT_ENOUGH_DIMENSIONS_M "cadence variable not dimensioned high enough (ltx/tm)"
#define TM_WRONG_DATA_TYPE         (TM_STS + 0x001e)
#define TM_WRONG_DATA_TYPE_M       "wrong data type for this variable (ltx/tm)"
#define TM_BAD_READBACK            (TM_STS + 0x001f) 
#define TM_BAD_READBACK_M          "bad data read back from tm (ltx/tm)"
#define TM_DIMS_NOT_CONSISTENT     (TM_STS + 0x0020) 
#define TM_DIMS_NOT_CONSISTENT_M   "dimensions for the variable are not consistent (ltx/tm)"
#define TM_DIMENSION_TOO_HIGH      (TM_STS + 0x0021)
#define TM_DIMENSION_TOO_HIGH_M    "cadence variable dimension value too high (ltx/tm)"
#define TM_VAR_HAS_TOO_MANY_DIMS   (TM_STS + 0x0022)
#define TM_VAR_HAS_TOO_MANY_DIMS_M "cadence variable has too many dimensions (ltx/tm)"
#define TM_VAR_HAS_TOO_FEW_DIMS    (TM_STS + 0x0023)
#define TM_VAR_HAS_TOO_FEW_DIMS_M  "cadence variable has too few dimensions (ltx/tm)"
#define TM_VAR_HAS_MAXED_DIMS      (TM_STS + 0x0024)
#define TM_VAR_HAS_MAXED_DIMS_M    "tm variable has more than max dimensions (ltx/tm)"

   
#define TM_BAD_MCLK_STATE_ID       (TM_STS + 0x0025)
#define TM_BAD_MCLK_STATE_ID_M     "illegal stored state id (intnl/mclk)"
#define TM_BAD_MCLK_STATES         (TM_STS + 0x0026)
#define TM_BAD_MCLK_STATES_M       "Stored state number out of range (intnl/mclk)"
#define TM_VAR_NEEDS_MULTI_DIMS    (TM_STS + 0x0027)
#define TM_VAR_NEEDS_MULTI_DIMS_M  "cadence variable not dimensioned for multisite (ltx/tm)"

#define TM_BAD_HSS_TAG_ID          (TM_STS + 0x0028)
#define TM_BAD_HSS_TAG_ID_M        "Invalid tag id (ltx/HSS)"

