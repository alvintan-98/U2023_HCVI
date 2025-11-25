#ifndef PPC603_TRAN_ALARMS_H
#define PPC603_TRAN_ALARMS_H

/*
 *                 ppc603_tran_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991, LTX Corporation
 *
 *
 * ppc603_tran_alarms.h -- Contains transient alarm codes index's to the transient alarm
 *                      table for ppc603.  
 *
 *  Revision:
 *      97-07-30    pk   created
 *
 */

/*     ppc603 Transient alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

PPC603_MEAS_INT_ALARM            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPC603_BAD_MEAS_MODE             -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPC603_BAD_LCL_VAR_NUM           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPC603_EEROM_CAL_LOAD_FAILED     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE

/*     ppc603 Transient alarms Error Messages  */ 

PPC603_MEAS_INT_ALARM_M            "timeout occurred in interval mode (ltx/ppc603)"
PPC603_BAD_MEAS_MODE_M             "Channel not set up for requested measure mode (ltx/ppc603)"
PPC603_BAD_LCL_VAR_NUM_M           "Local var num < 1 or > maximum allowed (ltx/ppc603)"
PPC603_EEROM_CAL_LOAD_FAILED_M     "Cal Factors Invalid, loading nominals (ltx/ppc603)"

#endif /* PPC603_TRAN_ALARMS_H */
