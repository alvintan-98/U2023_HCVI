/*
**  sms_tran_alarms.h
**
**  This header file is the property of LTX Corporation.
**
**          Copyright 1998, LTX Corporation
**
**
** sms_tran_alarms.h -- Contains transient alarm codes index's to the transient alarm
**                      table for the SMS.
**
**  Revision:
**  98-01-20   bkd  Created.
**
*/

#ifndef SMS_TRAN_ALARMS_H
#define SMS_TRAN_ALARMS_H

/* SMS Transient alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

/* RF3G_MEAS_INT_ALARM            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE */

/* SMS Transient alarms Error Messages  */ 

/* RF3G_MEAS_INT_ALARM_M            "timeout occurred in interval mode (ltx/rf3g)" */

#endif /* SMS_TRAN_ALARMS_H */
