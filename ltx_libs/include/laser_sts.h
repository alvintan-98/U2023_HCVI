/* laser_sts.h - contains status codes and messages from laser
 */
/*
 *             Copyright 1989, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */

#define LASER_VEL_ERROR         (LASER_STS + 0x0001)
#define LASER_VEL_ERROR_M       "vel not set (ltx/laser)"

#define LASER_BAD_OPCODE        (LASER_STS + 0x0002)
#define LASER_BAD_OPCODE_M      "unimplemented instruction (ltx/laser)"

#define LASER_MOV_ERROR         (LASER_STS + 0x0003)
#define LASER_MOV_ERROR_M      "laser move error (ltx/laser)"

#define LASER_VEL_TO_LARGE      (LASER_STS + 0x0004)
#define LASER_VEL_TO_LARGE_M    "vel setting to large (ltx/laser)"

#define LASER_OFFSET_ERROR      (LASER_STS + 0x0005)
#define LASER_OFFSET_ERROR_M    "offset not set (ltx/laser)"

#define LASER_TV_ERROR          (LASER_STS + 0x0006)
#define LASER_TV_ERROR_M        "tv not set (ltx/laser)"

#define LASER_TV_TOUT_ERROR     (LASER_STS + 0x0007)
#define LASER_TV_TOUT_ERROR_M   "tv time out not set (ltx/laser)"

#define LASER_POWER_ERROR       (LASER_STS + 0x0008)
#define LASER_POWER_ERROR_M     "power not set (ltx/laser)"

#define LASER_PULSE_ERROR       (LASER_STS + 0x0009)
#define LASER_PULSE_ERROR_M     "laser pulse not set (ltx/laser)"

#define LASER_TRIM_ERROR        (LASER_STS + 0x000a)
#define LASER_TRIM_ERROR_M      "laser trim not set (ltx/laser)"

#define LASER_TRIM_LM_ERROR     (LASER_STS + 0x000b)
#define LASER_TRIM_LM_ERROR_M   "laser trim limit not set (ltx/laser)"

#define LASER_CLEAR_ERROR       (LASER_STS + 0x000c)
#define LASER_CLEAR_ERROR_M     "laser limits not cleared (ltx/laser)"

#define LASER_HEAD_ERROR        (LASER_STS + 0x000d)
#define LASER_HEAD_ERROR_M      "tm head not active (ltx/laser)"

#define LASER_SET_ADR_ERROR     (LASER_STS + 0x000e)
#define LASER_SET_ADR_ERROR_M   "laser set adr error (ltx/laser)"

#define LASER_GATE_ERROR        (LASER_STS + 0x000F)
#define LASER_GATE_ERROR_M      "laser gate error (ltx/laser)"

#define LASER_START_ERROR       (LASER_STS + 0x0010)
#define LASER_START_ERROR_M     "laser start error (ltx/laser)"

#define LASER_STOP_ERROR        (LASER_STS + 0x0011)
#define LASER_STOP_ERROR_M     "laser stop error (ltx/laser)"

#define LASER_BUTTON_ERROR      (LASER_STS + 0x0012)
#define LASER_BUTTON_ERROR_M    "laser button error (ltx/laser)"

#define LASER_ENB_XING_ERROR    (LASER_STS + 0x0013)
#define LASER_ENB_XING_ERROR_M  "laser xing error (ltx/laser)"

#define LASER_ANGLE_MV_ERROR    (LASER_STS + 0x0014)
#define LASER_ANGLE_MV_ERROR_M  "laser angular move error (ltx/laser)"

#define LASER_WAFER_MV_ERROR    (LASER_STS + 0x0015)
#define LASER_WAFER_MV_ERROR_M  "laser wafer move error (ltx/laser)"

#define LASER_PRP_S_TRM_ERROR   (LASER_STS + 0x0016)
#define LASER_PRP_S_TRM_ERROR_M "laser not in sync trim mode (ltx/laser)"

#define LASER_CLR_S_TRM_ERROR   (LASER_STS + 0x0017)
#define LASER_CLR_S_TRM_ERROR_M "error in clearing from sync trim mode (ltx/laser)"

#define LASER_TV_MAG_ERROR      (LASER_STS + 0x0018)
#define LASER_TV_MAG_ERROR_M    "tv magnification not set (ltx/laser)"

#define LASER_ENERGY_ERROR      (LASER_STS + 0x0019)
#define LASER_ENERGY_ERROR_M    "laser energy not set (ltx/laser)"

#define LASER_ANGLE_TRM_ERROR   (LASER_STS + 0x001a)
#define LASER_ANGLE_TRM_ERROR_M "laser angular trim error (ltx/laser)"

#define LASER_TARGET_ERROR      (LASER_STS + 0x001b)
#define LASER_TARGET_ERROR_M    "laser .target parameters not set (ltx/laser)"

#define LASER_PARAM_ERROR       (LASER_STS + 0x001c)
#define LASER_PARAM_ERROR_M     "laser .param parameters not set (ltx/laser)"

#define LASER_PROBER_ERROR      (LASER_STS + 0x001d)
#define LASER_PROBER_ERROR_M    "laser .prober parameters not set (ltx/laser)"

#define LASER_ALIGN_ERROR       (LASER_STS + 0x001e)
#define LASER_ALIGN_ERROR_M     "laser .align parameters not set (ltx/laser)"

#define LASER_FOCUS_ERROR       (LASER_STS + 0x001f)
#define LASER_FOCUS_ERROR_M     "laser .focus parameters not set (ltx/laser)"

#define LASER_CHUCK_TMP_ERROR   (LASER_STS + 0x0020)
#define LASER_CHUCK_TMP_ERROR_M "laser wafer chuck temperature not set (ltx/laser)"

#define LASER_WAFER_ST_ERROR    (LASER_STS + 0x0021)
#define LASER_WAFER_ST_ERROR_M  "laser wafer start error (ltx/laser)"

#define LASER_DIE_STRT_ERROR    (LASER_STS + 0x0022)
#define LASER_DIE_STRT_ERROR_M  "laser die start error (ltx/laser)"

#define LASER_VAL_ILL_ERROR     (LASER_STS + 0x0023)
#define LASER_VAL_ILL_ERROR_M   "type can only be set during simulation (ltx/laser)"

#define LASER_VAL_OPT_ERROR     (LASER_STS + 0x0024)
#define LASER_VAL_OPT_ERROR_M   "illegal option for validate config (ltx/laser)"

#define LASER_UPDATE_ERROR      (LASER_STS + 0x0025)
#define LASER_UPDATE_ERROR_M    "laser database file update unsuccessful (ltx/laser)"

#define LASER_LX100_TYP_ERROR   (LASER_STS + 0x0026)
#define LASER_LX100_TYP_ERROR_M "statement valid for LX100 laser only (ltx/laser)"

#define LASER_UTILITY_ERROR     (LASER_STS + 0x0027)
#define LASER_UTILITY_ERROR_M   "error starting LX100 laser utility (ltx/laser)"

#define LASER_PRB_ALGN_ERROR    (LASER_STS + 0x0028)
#define LASER_PRB_ALGN_ERROR_M  "laser wafer start probe align error (ltx/laser)"  

#define LASER_PRB_PARAM_ERROR   (LASER_STS + 0x0029)
#define LASER_PRB_PARAM_ERROR_M "laser set probe parameter error (ltx/laser)"

#define LASER_PRB_PLATE_ERROR   (LASER_STS + 0x002a)
#define LASER_PRB_PLATE_ERROR_M "laser set probe plate error (ltx/laser)"

#define LASER_Z_STAGE_ERROR     (LASER_STS + 0x002b)
#define LASER_Z_STAGE_ERROR_M   "laser set z stage error (ltx/laser)"

