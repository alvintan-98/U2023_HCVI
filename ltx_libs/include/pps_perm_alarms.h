#ifndef PPS_PERM_ALARMS_H
#define PPS_PERM_ALARMS_H

/* 
 *          pps_perm_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998, LTX Corporation
 *
 *
 * pps_perm_alarms.h -- Contains permanemt alarm codes index's to the permanent alarm
 *                     table for pps. 
 *
 *  Revision:            
 *
 *  98-01-09    rtp Created from pvi_perm_alarms.h and the design spec
 *
 */

/*     PPS Permanent alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...>     */
/*                                   (see tm_flt.h)  (see tm_alarm.h)    */

/*     PPS Permanent alarms Error Messages  */

PPS_PC_EEROM_CAL_LOAD_FAILED     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PC_EEROM_CAL_LOAD_FAILED_M     "Rail PS EEPROM Cal Factor read failed (ltx/pps)"

PPS_CHAN_ICLAMP_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_CHAN_ICLAMP_OUT_OF_RANGE_M  "Channel clamp imax/imin value out of operating range (ltx/pps)"

PPS_CHAN_VCLAMP_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_CHAN_VCLAMP_OUT_OF_RANGE_M  "Channel clamp vmax/vmin value out of operating range (ltx/pps)"

PPS_CHAN_FI_MAX_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_CHAN_FI_MAX_OUT_OF_RANGE_M  "Channel fi max value out of operating range (ltx/pps)"

PPS_CHAN_FV_MAX_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_CHAN_FV_MAX_OUT_OF_RANGE_M  "Channel fv max value out of operating range (ltx/pps)"

PPS_CHAN_MI_MAX_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_CHAN_MI_MAX_OUT_OF_RANGE_M  "Channel meas i max value out of operating range (ltx/pps)"

PPS_CHAN_MS_MAX_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_CHAN_MS_MAX_OUT_OF_RANGE_M  "Channel meas ms max value out of operating range (ltx/pps)"

PPS_CHAN_MV_MAX_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_CHAN_MV_MAX_OUT_OF_RANGE_M  "Channel meas v max value out of operating range (ltx/pps)"

PPS_FI_OVERRANGE              -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_FI_OVERRANGE_M              "Force value exceeds max chan I range (ltx/pps)"

PPS_FV_OVERRANGE              -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_FV_OVERRANGE_M              "Force value exceeds max chan V range (ltx/pps)"

PPS_MEAS_AVE_DLY_TOO_SMALL    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_MEAS_AVE_DLY_TOO_SMALL_M    "Channel meas average delay too small (ltx/pps)"

PPS_HA_EEROM_CAL_LOAD_FAILED     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_EEROM_CAL_LOAD_FAILED_M     "Head Amp EEPROM Cal Factor read failed (ltx/pps)"

#endif /* PPS_PERM_ALARMS_H */
