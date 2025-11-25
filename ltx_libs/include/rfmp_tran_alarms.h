#ifndef RFMP_TRAN_ALARMS_H
#define RFMP_TRAN_ALARMS_H

/*
 *                 rfmp_tran_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991, LTX Corporation
 *
 *
 * rfmp_tran_alarms.h -- Contains transient alarm codes index's to the transient alarm
 *                      table for rfmp.  
 *
 *  Revision:
 *      00-08-07    dlr     Created from rfp_tran_alarms.h
 *
 */

/*     rfmp Transient alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

RFMP_MEAS_INT_ALARM            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_MEAS_INT_ALARM_M            "timeout occurred in interval mode (ltx/rfmp)"

RFMP_BAD_MEAS_MODE             -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_BAD_MEAS_MODE_M             "Channel not set up for requested measure mode (ltx/rfmp)"

RFMP_BAD_LCL_VAR_NUM           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_BAD_LCL_VAR_NUM_M           "Local var num < 1 or > maximum allowed (ltx/rfmp)"

RFMP_EEROM_CAL_LOAD_FAILED     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_EEROM_CAL_LOAD_FAILED_M     "Cal Factors Invalid, loading nominals (ltx/rfmp)"

RFMP_NO_MORE_STORED_STATES     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_NO_MORE_STORED_STATES_M     "Out of stored states, state not stored (ltx/rfmp)"

RFMP_NO_STATE_STORED           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_NO_STATE_STORED_M           "No state was stored for this state number (ltx/rfmp)"

RFMP_INTERNAL_GPIB_FAILURE     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_INTERNAL_GPIB_FAILURE_M     "Internal GPIB bus failure (ltx/rfmp)"
#endif /* RFMP_TRAN_ALARMS_H */
