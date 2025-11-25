/*
 *                 dps_tran_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1990, LTX Corporation
 *
 *
 * dps_tran_alarms.h -- Contains transient alarm codes index's to the transient alarm
 *                      table for dps.  
 *
 *                      NOTE: This file is only to be used by tool that creates 
 *                            dps_sts.h header file.
 *
 *  Revision:
 *     Mar-09-90    dre     Created file.
 *
 */ 

/*     User TM Driver Specific Transient Alarm Error Code indexs  */
                            
/* Status code name -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

DPS_BAD_MEASURE      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_DUP_CHAN_ID      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_BAD_COMPARE      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_CBIT_ALARM       -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_DC100_NO_NULL    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
DPS_DC100_BAD_NULL   -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE


/*     User TM Driver Specific Transient Alarm Error Messages  */

DPS_BAD_MEASURE_M        "value too large for measurement range (ltx/dps)"
DPS_DUP_CHAN_ID_M        "duplicate channel in list (intern/dps)"
DPS_BAD_COMPARE_M        "limits & measure range mismatch (ltx/dps)"
DPS_CBIT_ALARM_M         "cbit short detected (ltx/dps)"
DPS_DC100_NO_NULL_M      "difference measurement without null (ltx/dc100)"
DPS_DC100_BAD_NULL_M     "null not performed (ltx/dc100)"
