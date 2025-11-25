/*
 *                 dps_perm_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1990, LTX Corporation
 *
 *
 * dps_perm_alarms.h -- Contains permament alarm codes index's to the permament alarm
 *                      table for the dps driver
 *
 *                      NOTE: This file is only to be used by tool that creates 
 *                            dps_sts.h header file.
 *
 *  Revision:
 *     Mar-09-90    dre     Created file.
 *
 */ 

/*     User TM Driver Specific Permament Alarm Error Code indexs  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

DPS_BAD_M_RANGE            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_RANGE_CH           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_F_RANGE            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_VALUE_OVERRANGE        -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_CLAMP              -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_RAIL_VHI           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_RAIL_VLO           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_LIMITS             -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_GAIN               -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_DC100_BAD_CAL_RANGE    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_DC100_BAD_CAL_VAL      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_DC100_BAD_CMRR_VAL     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_DC100_MAX_DEV_OB       -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE

/*     User TM Driver Specific Permament Alarm Error Messages  */

DPS_BAD_M_RANGE_M           "attempt to set illegal measure range (ltx/dps)"
DPS_BAD_RANGE_CH_M          "attempt to change forcing range with measure max (ltx/dps)"
DPS_BAD_F_RANGE_M           "attempt to set illegal force range (ltx/dps)"
DPS_VALUE_OVERRANGE_M       "force value out of range (intern/dps)"
DPS_BAD_CLAMP_M             "illegal clamp value requested (ltx/dps)"
DPS_BAD_RAIL_VHI_M          "illegal vhi rail voltage (ltx/dps)"
DPS_BAD_RAIL_VLO_M          "illegal vlo rail voltage (ltx/dps)"
DPS_BAD_LIMITS_M            "illegal limits requested (ltx/dps)"
DPS_BAD_GAIN_M              "illegal gain value requested (ltx/dps)"                           
DPS_DC100_BAD_CAL_RANGE_M   "calibration value out of measure range (intern/dc100)"
DPS_DC100_BAD_CAL_VAL_M     "illegal calibration value requested (intern/dc100)"
DPS_DC100_BAD_CMRR_VAL_M    "illegal cal cmrr value requested (intern/dc100)"
DPS_DC100_MAX_DEV_OB_M      "max deviation is out of bounds (ltx/dc100)"
