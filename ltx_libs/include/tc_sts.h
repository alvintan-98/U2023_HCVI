/* tc_sts.h - contains status codes and messages from tc
**
**         Copyright 1986-1995, LTX Corporation, Westwood, MA
**
** Assumes:
**
**  "include/status.h"
**
** Revision History:
**
**  Nov 11,2008 Albert  Added EVX_INVALID_LOT_TYPE, EVX_INVALID_PARTIAL_OR_FINAL for output_summary BIF
**  00-05-02    cheil   Added Socket Adapter power status messages
**  99-12-31    wbm     Added new Procedure run error messages
**  95-08-01    bkd     Added TC_BAD_TMUX_TM_ID fault.
**  94-07-27    RTP     SPR # 5421  Add faults
**  10/25/93    pk      SPR #540 - add a fault 
**  04-06-92    FLB     Moved MATH_NEG_WAIT and MATH_BAD_IL to here from math_sts.h
**                          because they are system level errors which have nothing
**                          to do with MATH.  Also changed them to TC_.
**                      Added TC_NESTED_WAIT_ERR.
**  10-02-91    FLB     Added TC_TM_NO_MULTI_LOAD and TC_UNIMPLEMENTED to help report 
**                          TM load and init problems.
**  09-30-91    FLB     Added TC_BAD_MC_LIST and TC_SIM_BAD_TM_REG to help report 
**                          simulator problems.
**  05-20-91    FLB     Added TC_HEAP_CORRUPTED and TC_HEAP_CORRUPTED_M so that there
**                          would be a means of announcing this fact before reboot.
**                      Altered TC_BAD_MENU_SIZE_M to be more appropriate.
**  06-15-90    FLB     Added TC_BAD_MENU_SIZE and TC_BAD_MENU_SIZE_M for use by Frank's
**                          new bif: user_ocs_menu.
**  03-21-90    ALEX    Added TC_MISSING_RESOURCE for loading the Resources Table
**  03-19-90    FLB     Added definitions for TC_BAD_PM_BIDIR_CLK and TC_BAD_PM_BIDIR_CLK_M
**                          so that tc_crate_data would be able to complain about this.
**  08-30-89    FLB     Added definitions for TC_ANOTHER_TP_ACTIVE, 
**                          TC_ANOTHER_TP_ACTIVE_M, TC_TOO_MANY_TP_LOADS, and
**                          TC_TOO_MANY_TP_LOADS_M so that the appropriate error
**                          would occur when attempting to load a program.
**                      Added definitions for TC_PH_BUSY, and TC_PH_BUSY_M so that the
**                          ph_ready_check routine would have a status to return.
**  08-17-89    FLB     Added definitions for TC_BAD_TM_HEAD_SET and TC_BAD_TM_HEAD_SET_M
**                          so that a better message would result than when TC_BAD_HEAD_SET
**                          is used.
**  08-14-89    FLB     Added definitions for TC_NO_ACT_HEAD, TC_NO_ACT_HEAD_M,
**                          TC_ANOTHER_HEAD_ACT, and TC_ANOTHER_HEAD_ACT_M so that an
**                          intellegent status can be returned when something gets out
**                          of synch between the TC and the TCIF.
**  06-06-89    FLB     Added definitions for TC_BAD_HEAD_SET and TC_BAD_HEAD_SET_M
**                          so that the distinction between the set and head number
**                          can be made.
**  05-19-89    FLB     Added definitions for TC_TM_NOT_TC_BASED and TC_TM_NOT_TC_BASED_M
**                          because they are now needed during powerup.
*/

#include "status.h"

#define TC_NO_STATUS            (TC_STS + 0x0000)
#define TC_NO_STATUS_M          " "

#define TC_OUT_OF_MEMORY        (TC_STS + 0x0001)
#define TC_OUT_OF_MEMORY_M      "out of memory (ltx/tc)"
#define TC_FFP_ERROR            (TC_STS + 0x0002)
#define TC_FFP_ERROR_M          "error loading ffp (ltx/tc)"
#define TC_TP_ERROR             (TC_STS + 0x0003)
#define TC_TP_ERROR_M           "error loading test program (ltx/tc)"
#define TC_BAD_TP_NUM           (TC_STS + 0x0004)
#define TC_BAD_TP_NUM_M         "invalid test program number (ltx/tc)"
#define TC_TP_TOO_BIG           (TC_STS + 0x0005)
#define TC_TP_TOO_BIG_M         "program too big for available memory (ltx/tc)"
#define TC_NO_ACT_TP            (TC_STS + 0x0006)
#define TC_NO_ACT_TP_M          "no active test program (ltx/tc)"
#define TC_BAD_TM_ID            (TC_STS + 0x0007)
#define TC_BAD_TM_ID_M          "bad test module id (ltx/tc)"
#define TC_TM_NOT_READY         (TC_STS + 0x0008)
#define TC_TM_NOT_READY_M       "test module not ready (ltx/tc)"
#define TC_BAD_AP_NUM           (TC_STS + 0x0009) 
#define TC_BAD_AP_NUM_M         "bad action packet number (intnl/tc)"
#define TC_BAD_PROC_NUM         (TC_STS + 0x000a)
#define TC_BAD_PROC_NUM_M       "bad procedure number (intnl/tc)"
#define TC_BAD_DCLASS           (TC_STS + 0x000b)
#define TC_BAD_DCLASS_M         "invalid data class (intnl/tc)"
#define TC_BAD_LOAD_ADDR        (TC_STS + 0x000c)
#define TC_BAD_LOAD_ADDR_M      "bad load address (intnl/tc)"
#define TC_LOAD_TOO_BIG         (TC_STS + 0x000d)
#define TC_LOAD_TOO_BIG_M       "load too big for available memory (ltx/tc)"
#define TC_AT_TRAP              (TC_STS + 0x000e)
#define TC_AT_TRAP_M            "at trap (ltx/tc)"
#define TC_BAD_TRAP_LEVEL       (TC_STS + 0x000f)
#define TC_BAD_TRAP_LEVEL_M     "bad trap level (intnl/tc)"
#define TC_MVAR_NOT_FOUND       (TC_STS + 0x0010)
#define TC_MVAR_NOT_FOUND_M     "mode variable not found (intnl/tc)"
#define TC_BAD_DATA_SIZE        (TC_STS + 0x0011)
#define TC_BAD_DATA_SIZE_M      "bad data size (intnl/tc)"
#define TC_BAD_DEBUG_SWITCH     (TC_STS + 0x0012)
#define TC_BAD_DEBUG_SWITCH_M   "unknown debug switch (ltx/tc)"
#define TC_VP_ERROR             (TC_STS + 0x0013)
#define TC_VP_ERROR_M           "error loading vector processor (ltx/tc)"
#define TC_BAD_CRATE            (TC_STS + 0x0014)
#define TC_BAD_CRATE_M          "invalid crate number (intnl/tc)"
#define TC_ACCESS_VIOLATION     (TC_STS + 0x0015)
#define TC_ACCESS_VIOLATION_M   "access to TCOS memory space attempted (ltx/tc)"
#define TC_TM_NOT_PRESENT       (TC_STS + 0x0016)
#define TC_TM_NOT_PRESENT_M     "test module not found in system (ltx/tc)"
#define TC_JOIN_TIMEOUT         (TC_STS + 0x0017)
#define TC_JOIN_TIMEOUT_M       "timeout in join (intnl/tc)"
#define TC_NOT_VTI_FILE         (TC_STS + 0x0018)
#define TC_NOT_VTI_FILE_M       "Invalid test program file (ltx/tc)"
#define TC_BAD_VTI_VERSION      (TC_STS + 0x0019)
#define TC_BAD_VTI_VERSION_M    "incompatible program file version (ltx/tc)"
#define TC_BAD_LINE_FREQ        (TC_STS + 0x001A)
#define TC_BAD_LINE_FREQ_M      "AC line frequency specified not 50 or 60 Hz (ltx/power up)"
#define TC_OLD_COMPILER_VER     (TC_STS + 0x001B)
#define TC_OLD_COMPILER_VER_M   "program object out of date (ltx/tc)"
#define TC_BAD_HEAD_CT          (TC_STS + 0x001C)
#define TC_BAD_HEAD_CT_M        "invalid number of heads specified (intnl/tc)"
#define TC_BAD_HEAD_NUM         (TC_STS + 0x001D)
#define TC_BAD_HEAD_NUM_M       "invalid head number (ltx/tc)"
#define TC_STUCK_NMI            (TC_STS + 0x001E)
#define TC_STUCK_NMI_M          "NMI line (level 4 int.) may be stuck (ltx/tc)"
#define TC_LOCAL_COLLISION      (TC_STS + 0x001F)
#define TC_LOCAL_COLLISION_M    "Out of Cadence memory: Probably caused by a very large local array (ltx/tc)"
#define TC_SCRATCH_COLLISION    (TC_STS + 0x0020)
#define TC_SCRATCH_COLLISION_M  "Stack collided with heap due to temporary stack usage within this procedure"
#define TC_CRATE_POWERUP        (TC_STS + 0x0021)
#define TC_CRATE_POWERUP_M      "crate power was cycled (ltx/tc)"
#define TC_TM_NOT_TC_BASED      (TC_STS + 0x0022)
#define TC_TM_NOT_TC_BASED_M    "unknown TC based TM was addressed (intnl/tc)"
#define TC_BAD_HEAD_SET         (TC_STS + 0x0023)
#define TC_BAD_HEAD_SET_M       "non-existant head specified in set (intnl/tc)"
#define TC_NO_ACT_HEAD          (TC_STS + 0x0024)
#define TC_NO_ACT_HEAD_M        "no currently active head (intnl/tc)"
#define TC_ANOTHER_HEAD_ACT     (TC_STS + 0x0025)
#define TC_ANOTHER_HEAD_ACT_M   "another head is currently active (intnl/tc)"
#define TC_BAD_TM_HEAD_SET      (TC_STS + 0x0026)
#define TC_BAD_TM_HEAD_SET_M    "TM not muxed to all heads specified in set (ltx/tc)"
#define TC_ANOTHER_TP_ACTIVE    (TC_STS + 0x0027)
#define TC_ANOTHER_TP_ACTIVE_M  "Another TP already active on this head (ltx/tc)"
#define TC_TOO_MANY_TP_LOADS    (TC_STS + 0x0028)
#define TC_TOO_MANY_TP_LOADS_M  "Too many TPs already loaded (ltx/tc)"
#define TC_PH_BUSY              (TC_STS + 0x0029)
#define TC_PH_BUSY_M            "PH control too busy to respond (ltx/tc)"
#define TC_BAD_PM_BIDIR_CLK     (TC_STS + 0x002A)
#define TC_BAD_PM_BIDIR_CLK_M   "Invalid bidirectional PM line specified (ltx/tc)"
#define TC_MISSING_RESOURCE     (TC_STS + 0x002B)
#define TC_MISSING_RESOURCE_M   "Required resource missing (ltx/tc)"
#define TC_BAD_MENU_SIZE        (TC_STS + 0x002C)
#define TC_BAD_MENU_SIZE_M      "Invalid number of choices provided (ltx/tc)"
#define TC_HEAP_CORRUPTED       (TC_STS + 0x002D)
#define TC_HEAP_CORRUPTED_M     "TC memory heap has been corrupted (ltx/tc)"
#define TC_BAD_MC_LIST          (TC_STS + 0x002E)
#define TC_BAD_MC_LIST_M        "TC attempted use of bad multicast tm list (intnl/tc)"
#define TC_SIM_BAD_TM_REG       (TC_STS + 0x002F)
#define TC_SIM_BAD_TM_REG_M     "TC attempted use of tm reg not simulated (intnl/tc)"
#define TC_TM_NO_MULTI_LOAD     (TC_STS + 0x0030)
#define TC_TM_NO_MULTI_LOAD_M   "TC cannot load multiple tc-based drivers simultaneously (ltx/tc)"
#define TC_UNIMPLEMENTED        (TC_STS + 0x0031)
#define TC_UNIMPLEMENTED_M      "TC lacks code to comply with request (intnl/tc)"

#define TC_NESTED_WAIT_ERR      (TC_STS + 0x0032)
#define TC_NESTED_WAIT_ERR_M    "illegal attempt to wait during a wait (ltx/tc)"
#define TC_NEG_WAIT             (TC_STS + 0x0033)
#define TC_NEG_WAIT_M           "negative wait length (ltx/tc)"
#define TC_BAD_IL               (TC_STS + 0x0034)
#define TC_BAD_IL_M             "system error, bad interrupt level (ltx/tc)"
#define TC_BAD_XTRM_SIZE        (TC_STS + 0x0035)
#define TC_BAD_XTRM_SIZE_M      "input array size too large for valid result (ltx/tc)"

#define TC_BAD_GPIB_TM_ID       (TC_STS + 0x0036)
#define TC_BAD_GPIB_TM_ID_M     "bad tm id (ltx/gpib)"
#define TC_BAD_PM_TM_ID         (TC_STS + 0x0037)
#define TC_BAD_PM_TM_ID_M       "bad tm id (ltx/pm)"
#define TC_BAD_SYNC_TM_ID       (TC_STS + 0x0038)
#define TC_BAD_SYNC_TM_ID_M     "bad tm id (ltx/sync)"
#define TC_BAD_CBITS_TM_ID      (TC_STS + 0x0039)
#define TC_BAD_CBITS_TM_ID_M    "bad tm id (ltx/cbits)"
#define TC_BAD_TH_TM_ID         (TC_STS + 0x003a)
#define TC_BAD_TH_TM_ID_M       "bad tm id (ltx/th matrix)"
#define TC_BAD_LASER_TM_ID      (TC_STS + 0x003b)
#define TC_BAD_LASER_TM_ID_M    "bad tm id (ltx/laser)"
#define TC_BAD_RS232_TM_ID      (TC_STS + 0x003c)
#define TC_BAD_RS232_TM_ID_M    "bad tm id (ltx/rs232"
#define TC_BAD_TM_TM_ID         (TC_STS + 0x003d)
#define TC_BAD_TM_TM_ID_M       "bad tm id (ltx/tm matrix)"
#define TC_BAD_AP_TM_ID         (TC_STS + 0x003e)
#define TC_BAD_AP_TM_ID_M       "bad tm id (ltx/ap)"
#define TC_BAD_DPS_TM_ID        (TC_STS + 0x003f)
#define TC_BAD_DPS_TM_ID_M      "bad tm id (ltx/dps)"
#define TC_BAD_MS_TM_ID         (TC_STS + 0x0040)
#define TC_BAD_MS_TM_ID_M       "bad tm id (ltx/ms)"
#define TC_BAD_TMU_TM_ID        (TC_STS + 0x0041)
#define TC_BAD_TMU_TM_ID_M      "bad tm id (ltx/tmu)"
#define TC_BAD_PH_TM_ID         (TC_STS + 0x0042)
#define TC_BAD_PH_TM_ID_M       "bad tm id (ltx/ph)"
#define TC_BAD_UTM_TM_ID        (TC_STS + 0x0043)
#define TC_BAD_UTM_TM_ID_M      "bad tm id (ltx/utm)"
#define TC_BAD_WBS_TM_ID        (TC_STS + 0x0044)
#define TC_BAD_WBS_TM_ID_M      "bad tm id (ltx/wbs)"
#define TC_BAD_RF01_TM_ID       (TC_STS + 0x0045)
#define TC_BAD_RF01_TM_ID_M     "bad tm id (ltx/rf01)"
#define TC_BAD_RF02_TM_ID       (TC_STS + 0x0046)
#define TC_BAD_RF02_TM_ID_M     "bad tm id (ltx/rf02)"
#define TC_BAD_PVI_TM_ID        (TC_STS + 0x0047)
#define TC_BAD_PVI_TM_ID_M      "bad tm id (ltx/pvi)"
#define TC_BAD_TVIF_TM_ID       (TC_STS + 0x0048)
#define TC_BAD_TVIF_TM_ID_M     "bad tm id (ltx/tvif)"
#define TC_BAD_DP_TM_ID         (TC_STS + 0x0049)
#define TC_BAD_DP_TM_ID_M       "bad tm id (ltx/dp)"
#define TC_BAD_TMUX_TM_ID       (TC_STS + 0x004a)
#define TC_BAD_TMUX_TM_ID_M     "bad tm id (ltx/tmux)"

#define TC_BAD_SMS_TM_ID        (TC_STS + 0x004b)
#define TC_BAD_SMS_TM_ID_M      "bad tm id (ltx/sms)"
#define TC_BAD_SMS_DIST_TM_ID   (TC_STS + 0x004c)
#define TC_BAD_SMS_DIST_TM_ID_M "bad tm id (ltx/sms_dist)"

#define TC_BAD_PPS_TM_ID        (TC_STS + 0x004d)
#define TC_BAD_PPS_TM_ID_M      "bad tm id (ltx/pps)"
#define TC_BAD_CPS_TM_ID        (TC_STS + 0x004e)
#define TC_BAD_CPS_TM_ID_M      "bad tm id (ltx/cps)"

#define TC_TV_TV_TOO_SMALL      (TC_STS + 0x004f)
#define TC_TV_TV_TOO_SMALL_M    "data-value array too small for number of pins (ltx/tc)"
#define TC_TV_LV_TOO_SMALL      (TC_STS + 0x0050)
#define TC_TV_LV_TOO_SMALL_M    "low-value array too small for number of pins (ltx/tc)"
#define TC_TV_HV_TOO_SMALL      (TC_STS + 0x0051)
#define TC_TV_HV_TOO_SMALL_M    "high-value array too small for number of pins (ltx/tc)"
#define TC_TV_AV_TOO_SMALL      (TC_STS + 0x0052)
#define TC_TV_AV_TOO_SMALL_M    "alarm array too small for number of pins (ltx/tc)"
#define TC_TV_FV_TOO_SMALL      (TC_STS + 0x0053)
#define TC_TV_FV_TOO_SMALL_M    "fail array too small for number of pins (ltx/tc)"

#define TC_PINMAP_SYS_ERR       (TC_STS + 0x0054)
#define TC_PINMAP_SYS_ERR_M     "pinmap error: no active head or no pinmap (ltx/tc)"

#define TC_PINMAP_BOUND_ERR     (TC_STS + 0x0055)
#define TC_PINMAP_BOUND_ERR_M   "pinmap error: parameter out of bounds (ltx/tc)"

#define TC_PM_NULL_ENTRY        (TC_STS + 0x0056)
#define TC_PM_NULL_ENTRY_M      "pinmap error: no entry for given pin (ltx/tc)"

#define TC_CM_ARR_TOO_SMALL     (TC_STS + 0x0057)
#define TC_CM_ARR_TOO_SMALL_M   "data array too small for number of pins specified (ltx/tc)"

#define TC_BLF_TOO_BIG         (TC_STS + 0x0058)
#define TC_BLF_TOO_BIG_M       "tcos load file is too big (ltx/tc)"

#define TC_BAD_BANK_VAL         (TC_STS + 0x0059)
#define TC_BAD_BANK_VAL_M       "invalid bank value for tm (ltx/tc)"

#define TC_UNEXPECTED_CMD       (TC_STS + 0x005a)
#define TC_UNEXPECTED_CMD_M     "TC received unexpected command from TCIF (ltx/tc)"

#define TC_INTERNAL_ERROR       (TC_STS + 0x005b)
#define TC_INTERNAL_ERROR_M     "Internal software error! (ltx/tc)"

#define TC_BAD_SITE             (TC_STS + 0x005c)
#define TC_BAD_SITE_M           "sites must be in range 1..MAX_SITES (ltx/tc)"

#define TC_BAD_MOD_ID           (TC_STS + 0x005d)
#define TC_BAD_MOD_ID_M         "Bad module_id sent to TC (ltx/tc)"

#define TC_GPIB_BAD_OPEN        (TC_STS + 0x005f)
#define TC_GPIB_BAD_OPEN_M      "unable to open or map /dev/tc1 (ltx/gpib)"

#define TC_TV_TID_TOO_SMALL     (TC_STS + 0x0060)
#define TC_TV_TID_TOO_SMALL_M   "Test ID array too small for number of pins (ltx/tc)"

#define TC_INPUT_STRING_TOO_LONG    (TC_STS + 0x0061)
#define TC_INPUT_STRING_TOO_LONG_M  "Input string too long. (ltx/tc)"

#define TC_BAD_TM_NAME_SPEC      (TC_STS + 0x0062)
#define TC_BAD_TM_NAME_SPEC_M    "Bad TM name specified. (ltx/tc)"

#define TC_BASED_TM_UNSUPPORTED   (TC_STS + 0x0063)
#define TC_BASED_TM_UNSUPPORTED_M "TC-based TMs not supported with baselines. (ltx/tc)"

#define TC_SINGLE_TM_BANK_BAD     (TC_STS + 0x0064)
#define TC_SINGLE_TM_BANK_BAD_M   "Bank must be 0 for non-multiple TMs. (ltx/tc)"

#define TC_MULTI_TM_BANK_BAD      (TC_STS + 0x0065)
#define TC_MULTI_TM_BANK_BAD_M    "Bank must be nonzero for multiple TMs. (ltx/tc)"

#define TC_NO_BASELINE_EXISTS      (TC_STS + 0x0066)
#define TC_NO_BASELINE_EXISTS_M    "No baseline exists for this iu, chan, on this tm/chan (ltx/tc)"

#define TC_IS_NOT_ON_PROCEDURE             (TC_STS + 0x0067)
#define TC_IS_NOT_ON_PROCEDURE_M           "Procedure is not an ON procedure (ltx/tc)"

#define TC_NO_ACTIVE_PROGRAM               (TC_STS + 0x0068)
#define TC_NO_ACTIVE_PROGRAM_M             "Trying to run ON procedure but no active program (ltx/tc)"

#define TC_PROCEDURE_FAILS_SETUP           (TC_STS + 0x0069)
#define TC_PROCEDURE_FAILS_SETUP_M         "On procedure fails to setup (ltx/tc)"

#define TC_PROCEDURE_FAILS_CONTEXT_SETUP   (TC_STS + 0x006a)
#define TC_PROCEDURE_FAILS_CONTEXT_SETUP_M "On procedure context fails to setup (ltx/tc)"

#define TC_TV_TIN_TOO_SMALL     (TC_STS + 0x006b)
#define TC_TV_TIN_TOO_SMALL_M   "Instrument array too small for number of pins (ltx/tc)"

#define TC_TV_TUN_TOO_SMALL     (TC_STS + 0x006c)
#define TC_TV_TUN_TOO_SMALL_M   "Units array too small for number of pins (ltx/tc)"

#define TC_TV_TCO_TOO_SMALL     (TC_STS + 0x006d)
#define TC_TV_TCO_TOO_SMALL_M   "Comment array too small for number of pins (ltx/tc)"

#define TC_TV_PINLIST_EMPTY     (TC_STS + 0x006e)
#define TC_TV_PINLIST_EMPTY_M   "Empty pinlist in the test value instruction (ltx/tc)"

#define TC_SA_PWR_SWITCH_OFF    (TC_STS + 0x006f)
#define TC_SA_PWR_SWITCH_OFF_M  "Socket adapter switch off (ltx/tc)"

#define TC_SA_PWR_OFF           (TC_STS + 0x0070)
#define TC_SA_PWR_OFF_M         "Socket adapater power unavailable (ltx/tc)"

#define TC_TMD_DATA_NULL        (TC_STS + 0x0071)
#define TC_TMD_DATA_NULL_M      "TC test method data pointer is null (ltx/tc)"

#define TC_NO_SSIDS_FOR_TM      (TC_STS + 0x0072)
#define TC_NO_SSIDS_FOR_TM_M    "Stored state ids not set for TM (ltx/tc)"

#define TC_NO_SSID_AVAIL        (TC_STS + 0x0073)
#define TC_NO_SSID_AVAIL_M      "Stored state id not available for TM (ltx/tc)"

#define TC_NO_SYSTEM_SSID_AVAIL   (TC_STS + 0x0074)
#define TC_NO_SYSTEM_SSID_AVAIL_M "System stored state id not available for TM list (ltx/tc)"

#define TC_BAD_RFP_TM_ID        (TC_STS + 0x0075)
#define TC_BAD_RFP_TM_ID_M      "bad tm id (ltx/rfp)"

#define TC_BAD_RFMP_TM_ID        (TC_STS + 0x0076)
#define TC_BAD_RFMP_TM_ID_M      "bad tm id (ltx/rfmp)"

#define TC_BAD_RFMP_QUAD_PORT_TM_ID    (TC_STS + 0x0077)
#define TC_BAD_RFMP_QUAD_PORT_TM_ID_M  "bad tm id (ltx/rfmp_quad_port)"

#define TC_HTML_STATUS_TOO_BIG        (TC_STS + 0x0078)
#define TC_HTML_STATUS_TOO_BIG_M      "html status from TM too big (ltx/tc)"
#define TC_BAD_MEM_ADDR               (TC_STS + 0x0079)
#define TC_BAD_MEM_ADDR_M             "bad memory address"

#define TC_BAD_EXTM_STATUS        (TC_STS + 0x007a)
#define TC_BAD_EXTM_STATUS_M      "Check dataviewer for CX fault (ltx/extm)"


#define TC_BAD_EXTM_DLOPEN        (TC_STS + 0x007b)
#define TC_BAD_EXTM_DLOPEN_M      "TC failed dlopen extm_wrapper file (ltx/tc)"

#define TC_BAD_EXTM_DLSYM       (TC_STS + 0x007c)
#define TC_BAD_EXTM_DLSYM_M     "TC failed dlsym extm_wrapper file (ltx/tc)"


#define TC_BAD_EXTM_WRAPPER_INIT        (TC_STS + 0x007d)
#define TC_BAD_EXTM_WRAPPER_INIT_M      "TC failed to inititialize extm_wrapper(ltx/tc)"

#define TC_HTML_BAD_STATUS         (TC_STS + 0x007e)
#define TC_HTML_BAD_STATUS_M       "html status could not be read from the TM (ltx/tc)"
#define TC_EXTM_WRAPPER_ERROR          (TC_STS + 0x007f)
#define TC_EXTM_WRAPPER_ERROR_M        "TC failed to open wrapper. Refer to evtc.log file(ltx/tc)"

#define TC_EXTM_AP_NULL               (TC_STS + 0x0080)
#define TC_EXTM_AP_NULL_M             "TC action packet sent to unopened wrapper(/tx/tc)"

#define TC_TV_TID_IS_ZERO          (TC_STS + 0x0081)
#define TC_TV_TID_IS_ZERO_M        "Test ID cannot be zero! Must be a positive integer(ltx/tc)"

#define TC_TV_TV_REQ_MULTISITE     (TC_STS + 0x0082)
#define TC_TV_TV_REQ_MULTISITE_M   "Test values for a multisite program must be multisite (ltx/tc)"

#define TC_TV_PINS_NO_PINS         (TC_STS + 0x0083)
#define TC_TV_PINS_NO_PINS_M       "Either all limits must have pins, or all limits must have no pins (ltx/tc)"

#define TC_PINS_TOO_SMALL          (TC_STS + 0x0084)
#define TC_PINS_TOO_SMALL_M        "The destination pin list is too small for the number of test_pins (ltx/tc)"

#define TC_NOT_IMPL_HW             (TC_STS + 0x0085)
#define TC_NOT_IMPL_HW_M           "Routine not implemented for hardware TC (ltx/tc)"

#define TC_BAD_SSID                (TC_STS + 0x0086)
#define TC_BAD_SSID_M              "Invalid stored state id (ltx/tc)"

#define TC_SSID_SYSERR             (TC_STS + 0x0087)
#define TC_SSID_SYSERR_M           "Stored state id system error -- please report (ltx/tc)"

#define TC_TV_TV_TOO_SMALL_LIMS    (TC_STS + 0x0088)
#define TC_TV_TV_TOO_SMALL_LIMS_M  "With more than 1 value to test, you need at least as many values to test as you have limits (ltx/tc)"
#define TC_TV_TV_TOO_SMALL_PINS    (TC_STS + 0x0089)
#define TC_TV_TV_TOO_SMALL_PINS_M  "You need at least as many values to test as you have test_pins (ltx/tc)"


/*copied from the old tcif_sts.h file*/
#define TC_BUSY                 (TC_STS + 0x008a)
#define TC_BUSY_M               "tc is busy (ltx/tc)"  
#define TC_DOWN                 (TC_STS + 0x008b)
#define TC_DOWN_M               "tc is down (ltx/tc)"

#define TC_FILE_NOT_OPEN        (TC_STS + 0x008c)
#define TC_FILE_NOT_OPEN_M      "file not open (ltx/tc)"

#define TC_TP_LOADED            (TC_STS + 0x008d)
#define TC_TP_LOADED_M          "test program already loaded (ltx/tc)"
#define TC_TP_NOT_LOADED        (TC_STS + 0x008e)
#define TC_TP_NOT_LOADED_M      "test program not loaded (ltx/tc)"

#define TC_SESSION_IN_USE       (TC_STS + 0x008f)
#define TC_SESSION_IN_USE_M     "debug session already in progress (ltx/tc)"
#define TC_NO_SESSION           (TC_STS + 0x0090)
#define TC_NO_SESSION_M         "no active debug session (ltx/tc)"
#define TC_INVALID_ON_DBG       (TC_STS + 0x0091)
#define TC_INVALID_ON_DBG_M     "invalid on debug session object (intnl/tcif)"
#define TC_OBJECT_MISMATCH      (TC_STS + 0x0092)
#define TC_OBJECT_MISMATCH_M    "object number did not match (intnl/tcif)"
#define TC_HEAD_MISMATCH        (TC_STS + 0x0093)
#define TC_HEAD_MISMATCH_M      "head number did not match (intnl/tcif)"

#define TC_REBOOTED             (TC_STS + 0x0094)
#define TC_REBOOTED_M           "tc has rebooted (ltx/tc)"
#define TC_TIMED_OUT            (TC_STS + 0x0095)
#define TC_TIMED_OUT_M          "tc did not respond before timeout (ltx/tc)"
#define TC_RUNNING_TP           (TC_STS + 0x0096)
#define TC_RUNNING_TP_M         "tc is running a test program (ltx/tc)"

#define TC_INVALID_FOR_SIM      (TC_STS + 0x0097)
#define TC_INVALID_FOR_SIM_M    "command invalid for simulator (ltx/tc)"  
#define TC_LOCKED               (TC_STS + 0x0098)
#define TC_LOCKED_M             "tc is locked (ltx/tc)"
#define TC_NOT_LOCKED           (TC_STS + 0x0099)
#define TC_NOT_LOCKED_M         "tc is not locked (ltx/tc)"

#define TC_CRASHED              (TC_STS + 0x009a)
#define TC_CRASHED_M            "tc crashed, restarting (ltx/tc)"

#define TC_DBG_ATTACHED         (TC_STS + 0x009b)
#define TC_DBG_ATTACHED_M       "debugger is attached (ltx/tc)"
#define TC_BOOTING              (TC_STS + 0x009c)
#define TC_BOOTING_M            "tc is loading (ltx/tc)"

#define TC_PATTERN_MISSING      (TC_STS + 0x009d)
#define TC_PATTERN_MISSING_M    "pattern not found (ltx/tc)"
#define TC_PAT_LOAD_ERROR       (TC_STS + 0x009e)
#define TC_PAT_LOAD_ERROR_M     "error loading pattern (ltx/tc)"
 
#define TC_BAD_LIBRARY_HANDLE         (TC_STS + 0x009f)
#define TC_BAD_LIBRARY_HANDLE_M      " Bad library handle(ltx/tc)"
#define TC_MAX_C_LIBRARIES_OPEN         (TC_STS + 0x0100)
#define TC_MAX_C_LIBRARIES_OPEN_M      " Max number of libraries open(ltx/tc)"
#define TC_LIBRARY_ALLREADY_OPEN         (TC_STS + 0x0101)
#define TC_LIBRARY_ALLREADY_OPEN_M      " Library allready open(ltx/tc)"

#define TC_CANNOT_OPEN_C_LIBRARY         (TC_STS + 0x0102)
#define TC_CANNOT_OPEN_C_LIBRARY_M      " Cannot open library(ltx/tc)"

#define TC_CANNOT_FIND_SYMBOL         (TC_STS + 0x0103)
#define TC_CANNOT_FIND_SYMBOL_M      " Cannot find function name(ltx/tc)"

#define TC_2         (TC_STS + 0x0104)
#define TC_2_M      " (ltx/tc)"

#define TC_3         (TC_STS + 0x0105)
#define TC_3_M      " (ltx/tc)"
#define TC_C_FUNCTION_NAME_LENGTH         (TC_STS + 0x0106)
#define TC_C_FUNCTION_NAME_LENGTH_M      "Function name has zero length (ltx/tc)"
#define TC_C_FUNCTION_SYMBOL         (TC_STS + 0x0107)
#define TC_C_FUNCTION_SYMBOL_M      "Unable to find symbol in c libraries (ltx/tc)"
#define TC_NO_OPEN_C_LIB         (TC_STS + 0x0108)
#define TC_NO_OPEN_C_LIB_M      "No c libraries open(ltx/tc)"
#define TC_BAD_LIB_HANDLE         (TC_STS + 0x0109)
#define TC_BAD_LIB_HANDLE_M      "No C library associated with handle(ltx/tc)"
#define TC_OBJECT_DOWN          (TC_STS + 0x010a)
#define TC_OBJECT_DOWN_M        "object is unavailable (ltx/tc)"

#define TC_NO_NICIF_SOCK        (TC_STS + 0x010b)
#define TC_NO_NICIF_SOCK_M      "NICIF socket not established (ltx/tc)"

#define TC_CLASS_ENTRY_TOO_SMALL        (TC_STS + 0x010c)
#define TC_CLASS_ENTRY_TOO_SMALL_M      "Class entry smaller than minimum allowed (ltx/tc)"

#define TC_POWER_FAIL         (TC_STS + 0x010d)
#define TC_POWER_FAIL_M      "Crate power failed to come on (ltx/tc)"

#define TC_BAD_INSTANCE            (TC_STS + 0x010e)
#define TC_BAD_INSTANCE_M          "Bad test method instance sent to TC (ltx/tc)"

#define TC_CANNOT_READ_TM_STS     (TC_STS + 0x010f)
#define TC_CANNOT_READ_TM_STS_M   "Requested TM status is only available at a breakpoint(ltx/tc)"

#define TC_TV_LS_TOO_SMALL     (TC_STS + 0x0110)
#define TC_TV_LS_TOO_SMALL_M   "Lo Suppress array too small for number of pins (ltx/tc)"
#define TC_TV_HS_TOO_SMALL     (TC_STS + 0x0111)
#define TC_TV_HS_TOO_SMALL_M   "Hi Suppress array too small for number of pins (ltx/tc)"

#define TC_EXTM_READ_DIM_NOT_MATCH_STS    (TC_STS + 0x0112)
#define TC_EXTM_READ_DIM_NOT_MATCH_STS_M  "Number of dimensions does not match the array in driver buffer(ltx/tc)"
#define TC_EXTM_READ_DIM_SIZE_NOT_MATCH_STS    (TC_STS + 0x0113)
#define TC_EXTM_READ_DIM_SIZE_NOT_MATCH_STS_M  "Size of a dimension is smaller than the array in driver buffer(ltx/tc)"

#define TC_PHASE_NOISE_RETURN_WHAT    (TC_STS + 0x0114)
#define TC_PHASE_NOISE_RETURN_WHAT_M  "Return_what parameter invalid(ltx/tc)"

#define TC_TV_ILLEGAL_MODE         (TC_STS + 0x0115)
#define TC_TV_ILLEGAL_MODE_M       "Unrecognized test mode for test_value (ltx/tc)"
#define TC_TV_HAS_NO_PINS          (TC_STS + 0x0116)
#define TC_TV_HAS_NO_PINS_M        "Testing in pin modes requires that pins are specified (ltx/tc)"
#define TC_TV_HAS_PINS             (TC_STS + 0x0117)
#define TC_TV_HAS_PINS_M           "Testing in limit mode requires that no pins are specified (ltx/tc)"
#define TC_BAD_LIBRARY_FUNCTION_HANDLE         (TC_STS + 0x0118)
#define TC_BAD_LIBRARY_FUNCTION_HANDLE_M      " Bad library function handle(ltx/tc)"

#define TC_BGC_SITE_MISMATCH       (TC_STS + 0x0119)
#define TC_BGC_SITE_MISMATCH_M     "Specified site and background site are different (ltx/tc)"
#define TC_FG_SITE_MISSING         (TC_STS + 0x011a)
#define TC_FG_SITE_MISSING_M     "Site is required for scalar data in the foreground"

#define TC_UP_SAMPLE_WHICH         (TC_STS + 0x011b)
#define TC_UP_SAMPLE_WHICH_M     "Invalid value for WHICH parameter"

#define TC_NB_ARY_SIZE         (TC_STS + 0x011c)
#define TC_NB_ARY_SIZE_M     "small_ary larger than big_ary"

#define TC_NB_RATIO_ERR         (TC_STS + 0x011d)
#define TC_NB_RATIO_ERR_M     "ratio of small_ary to big_ary not integer"

#define TC_NB_FFT_ERR         (TC_STS + 0x011e)
#define TC_NB_FFT_ERR_M     "error returned by fft or inverse fft"


/* Some error messages for DIGRF.  Move these is the bif is moved.
 */  

#define TC_DIGRF_BAD_WIDTH         (TC_STS + 0x011f)
#define TC_DIGRF_BAD_WIDTH_M       "Illegal word width. Word width should be 8, 12, or 16, (ltx/digrf)"

#define TC_DIGRF_BAD_PAYLOAD       (TC_STS + 0x0120)
#define TC_DIGRF_BAD_PAYLOAD_M     "Illegal payload size, Legal values are 8, 32, 64, 96, 128, 256 and 512. (ltx/digrf)"

#define TC_DIGRF_BAD_PAYLOAD12     (TC_STS + 0x0121)
#define TC_DIGRF_BAD_PAYLOAD12_M   "96 is the only legal payload size for a word width of 12 (ltx/digrf)"

#define TC_DIGRF_BAD_IQ_SIZE       (TC_STS + 0x0122)
#define TC_DIGRF_BAD_IQ_SIZE_M     "IQ Data does not divide evenly into packets (ltx/digrf)"

#define TC_DIGRF_BAD_NUM_BITS      (TC_STS + 0x0123)
#define TC_DIGRF_BAD_NUM_BITS_M    "Num_bits was insufficient to create packet stream (ltx/digrf)"

#define TC_DIGRF_BAD_ARRAY_SIZE    (TC_STS + 0x0124)
#define TC_DIGRF_BAD_ARRAY_SIZE_M  "Declared return array size is not large enough to contain the generated words (ltx/digrf)"

#define TC_DIGRF_GEN_ERROR         (TC_STS + 0x0125)
#define TC_DIGRF_GEN_ERROR_M       "General DigRF error (ltx/digrf)"

#define TC_DIGRF_BAD_CHAN          (TC_STS + 0x0126)
#define TC_DIGRF_BAD_CHAN_M        "Illegal logical channel type, legal values are 0-15. (ltx/digrf)"

#define TC_DIGRF_BAD_PAYLOAD16     (TC_STS + 0x0127)
#define TC_DIGRF_BAD_PAYLOAD16_M   "Payload size of 16 is illegal with a word width of 8. (ltx/digrf)"

#define TC_ILLEGAL_PACKET_SPACING   (TC_STS + 0x0128)
#define TC_ILLEGAL_PACKET_SPACING_M  "Packet spacing needs to be at least 1. (ltx/digrf)"

#define TC_ILLEGAL_ARRAY_SIZE      (TC_STS + 0x0129)
#define TC_ILLEGAL_ARRAY_SIZE_M     "Declared size of output array needs to match number of generated lwords. (ltx/digrf)"

#define TC_AWT_NOT_AT_BREAK        (TC_STS + 0x012a)
#define TC_AWT_NOT_AT_BREAK_M      "Cannot execute awt command, not at a cadence breakpoint (ltx/awt)"
     
#define TC_AWT_WRONG_SIZE          (TC_STS + 0x012b)
#define TC_AWT_WRONG_SIZE_M        "AWT array size different from tc  (ltx/awt)"
     
#define TC_AWT_INVALID_CMD         (TC_STS + 0x012c)
#define TC_AWT_INVALID_CMD_M       "AWT command is invalid  (ltx/awt)"
     
#define TC_AWT_INVALID_WRITE       (TC_STS + 0x012d)
#define TC_AWT_INVALID_WRITE_M     "AWT cannot modify read only array (ltx/awt)"
     
#define TC_AWT_NAME_NOT_FOUND      (TC_STS + 0x012e)
#define TC_AWT_NAME_NOT_FOUND_M    "AWT cannot find array name in procedure (ltx/awt)"



#define EVX_SEND_FAIL              (EVX_STS + 0x0001)
#define EVX_SEND_FAIL_M            "Cadence to enVision send failed (ltx_ui/tc_bifs)"
#define EVX_RPC_FAIL               (EVX_STS + 0x0002)
#define EVX_RPC_FAIL_M             "Call to ev_exec code failed (ltx_ui/tc_bifs)"
#define EVX_STACK_CONTENT_FAIL     (EVX_STS + 0x0003)   
#define EVX_STACK_CONTENT_FAIL_M   "TC Stack content flag out of range (ltx_ui/tc_bifs)"
#define EVX_ALL_TRAP               (EVX_STS + 0x0004)
#define EVX_ALL_TRAP_M             "All error trapping condition reached (ltx_ui/tc_bifs)"    
#define EVX_EMPTY_EXPRESSION       (EVX_STS + 0x0005)
#define EVX_EMPTY_EXPRESSION_M     "Empty expression. (ltx_ui/tc_bifs)"
#define EVX_EXPRESSION_TOO_LONG    (EVX_STS + 0x0006)
#define EVX_EXPRESSION_TOO_LONG_M  "Expression too long. (ltx_ui/tc_bifs)"
#define EVX_GET_EXPR_FAIL          (EVX_STS + 0x0007)
#define EVX_GET_EXPR_FAIL_M        "get_expr() call fail - The expression does not exist. (ltx_ui/tc_bifs)"
#define EVX_SET_EXPR_FAIL          (EVX_STS + 0x0008)
#define EVX_SET_EXPR_FAIL_M        "set_expr() call fail - The expression does not exist or is not an output expression. (ltx_ui/tc_bifs)"
#define EVX_BAD_EXPR               (EVX_STS + 0x0009)
#define EVX_BAD_EXPR_M             "bad expression bif call (ltx_ui/tc_bifs)"
#define EVX_BAD_OBJECT             (EVX_STS + 0x000a)
#define EVX_BAD_OBJECT_M           "bad object call (ltx_ui/tc_bifs)"
#define EVX_OBJECT_FAIL            (EVX_STS + 0x000b)
#define EVX_OBJECT_FAIL_M          "object call fail(ltx_ui/tc_bifs)"
#define EVX_STRING_TOO_LONG        (EVX_STS + 0x000c)
#define EVX_STRING_TOO_LONG_M      "Returned string too long (> 255 chars). (ltx_ui/tc_bifs)"
#define EVX_BAD_ETIC               (EVX_STS + 0x000d)
#define EVX_BAD_ETIC_M             "bad etic call (ltx_ui/tc_bifs)"
#define EVX_BAD_ENTRY_POINT        (EVX_STS + 0x000e)
#define EVX_BAD_ENTRY_POINT_M      "undefined entry point of flow object"
#define EVX_MULT_ACT_SITES         (EVX_STS + 0x000f)
#define EVX_MULT_ACT_SITES_M       "scalar cannot hold multisite data (ltx/tc_bifs)"
#define EVX_READ_DPRO_FAIL         (EVX_STS + 0x0010)
#define EVX_READ_DPRO_FAIL_M       "read dpro variable call fail (ltx_ui/tc_bifs)"
#define EVX_SET_DPRO_FAIL          (EVX_STS + 0x0011)
#define EVX_SET_DPRO_FAIL_M        "set dpro variable call fail (ltx_ui/tc_bifs)"
#define EVX_EVAL_TYPE_NOT_SINGLE   (EVX_STS + 0x0012)
#define EVX_EVAL_TYPE_NOT_SINGLE_M "eval_<type>_expr functions cannot return multisite data (ltx/tc_bifs)"
#define EVX_GET_EXPR_BAD_SLICE     (EVX_STS + 0x0013)
#define EVX_GET_EXPR_BAD_SLICE_M   "Bad slice index in get_expr_slice (ltx_ui/tc_bifs)"
#define EVX_GET_EXPR_ARRAY_TOO_BIG    (EVX_STS + 0x0014)
#define EVX_GET_EXPR_ARRAY_TOO_BIG_M  "enVision array larger than Cadence array: Can use get_expr_slice to slice enVision array (ltx_ui/tc_bifs)"
#define EVX_GET_EXPR_STRING_TOO_BIG   (EVX_STS + 0x0015)
#define EVX_GET_EXPR_STRING_TOO_BIG_M "enVision string larger than Cadence string (ltx_ui/tc_bifs)"
#define EVX_INVALID_CALC      (EVX_STS + 0x0016)
#define EVX_INVALID_CALC_M    "Invalid calc name (ltx/tc)"
#define EVX_INVALID_PG        (EVX_STS + 0x0017)
#define EVX_INVALID_PG_M      "Invalid pin or pin group name(ltx/tc)"
#define EVX_INVALID_MOD       (EVX_STS + 0x0018)
#define EVX_INVALID_MOD_M     "Invalid module name (ltx/tc)"
#define EVX_INVALID_CAP       (EVX_STS + 0x0019)
#define EVX_INVALID_CAP_M     "Invalid capture name (ltx/tc)"
#define EVX_WAIT_TIMEOUT      (EVX_STS + 0x0020)
#define EVX_WAIT_TIMEOUT_M    "Wait timed out (ltx/tc)"
#define EVX_BAD_EXPR_NAME          (EVX_STS + 0x0021)
#define EVX_BAD_EXPR_NAME_M        "get/set_expr() call fail - bad expression name (ltx_ui/tc_bifs)"
#define EVX_BAD_EXPR_TYPE          (EVX_STS + 0x0022)
#define EVX_BAD_EXPR_TYPE_M        "get/set_expr() call fail - bad expression type (ltx_ui/tc_bifs)"
#define EVX_INVALID_LOT_TYPE          (EVX_STS + 0x0023)
#define EVX_INVALID_LOT_TYPE_M        "output_summary() call fail - only valid lot type is lot or sublot (ltx_sys/tc)"
#define EVX_INVALID_PARTIAL_OR_FINAL     (EVX_STS + 0x0024)
#define EVX_INVALID_PARTIAL_OR_FINAL_M   "output_summary() call fail - partial or final expected (ltx_sys/tc)"
