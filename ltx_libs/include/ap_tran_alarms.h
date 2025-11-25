/*
 *                 ap_tran_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 * ap_tran_alarms.h -- Contains transient alarm codes index's to the transient alarm
 *                     table for TM's.  
 *
 *                     NOTE: This file is only to be used by tool that creates 
 *                           ap_sts.h header file.
 *
 *  Revision:
 *      11-20-89    DST     Changes for <tm>_alarm_init.blt.c functionality
 *      11-14-88    pbr     Created file.
 *
 */

/*     User TM Driver Specific Transient Alarm Error Code indexs  */
                            
/* Status code name -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

AP_BAD_MEASURE      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_DUP_CHAN_ID      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_BAD_COMPARE      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_CBIT_ALARM       -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
AP_HA_RANGE         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE


/*     User TM Driver Specific Transient Alarm Error Messages  */

AP_BAD_MEASURE_M        "value too large for measurement range (ltx/ap)"
AP_DUP_CHAN_ID_M        "duplicate channel in list (intern/ap)"
AP_BAD_COMPARE_M        "limits & measure range mismatch (ltx/ap)"
AP_CBIT_ALARM_M         "cbit short detected (ltx/ap)"
AP_HA_RANGE_M           "high accuracy measurement out of range (ltx/ap)"
