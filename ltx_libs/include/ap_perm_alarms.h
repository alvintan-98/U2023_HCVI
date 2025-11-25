/*
 *                 ap_perm_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 * ap_perm_alarms.H -- Contains permament alarm codes index's to the permament alarm
 *                     table for the utm driver
 *
 *                     NOTE: This file is only to be used by tool that creates 
 *                           ap_sts.h header file.
 *
 *  Revision:
 *      10-15-90    yur     Added AP_HA_RANGE.
 *      11-20-89    DST     Changes for <tm>_alarm_init.blt.c functionality
 *      11-14-88    pbr     Created file.
 *
 */

/*     User TM Driver Specific Permament Alarm Error Code indexs  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

AP_BAD_M_RANGE      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_RANGE_CH     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_F_RANGE      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_VALUE_OVERRANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_CLAMP        -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_RAIL_VHI     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_RAIL_VLO     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_LIMITS       -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_MTX_RLY      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_SNS_RLY      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_GRD_RLY      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE


/*     User TM Driver Specific Permament Alarm Error Messages  */

AP_BAD_M_RANGE_M        "attempt to set illegal measure range (ltx/ap)"
AP_BAD_RANGE_CH_M       "attempt to change forcing range with measure max (ltx/ap)"
AP_BAD_F_RANGE_M        "attempt to set illegal force range (ltx/ap)"
AP_VALUE_OVERRANGE_M    "force value out of range (intern/ap)"
AP_BAD_CLAMP_M          "illegal clamp value requested (ltx/ap)"
AP_BAD_RAIL_VHI_M       "illegal vhi rail voltage (ltx/ap)"
AP_BAD_RAIL_VLO_M       "illegal vlo rail voltage (ltx/ap)"
AP_BAD_LIMITS_M         "illegal limits requested (ltx/ap)"
AP_BAD_MTX_RLY_M        "attempt to close non-existing matrix relay(ltx/ap)"
AP_BAD_SNS_RLY_M        "attempt to close non-existing sense relay(ltx/ap)"
AP_BAD_GRD_RLY_M        "attempt to open non-existing guard relay(ltx/ap)"

