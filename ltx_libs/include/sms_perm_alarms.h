/* 
**  sms_perm_alarms.h
**
**  This header file is the property of LTX Corporation.
**
**          Copyright 1998, LTX Corporation
**
**
** sms_perm_alarms.h -- Contains permanemt alarm codes index's to the permanent alarm
**                      table for the SMS. 
**
**  Revision:
**  98-01-20   bkd  Created.
**
*/

#ifndef SMS_PERM_ALARMS_H
#define SMS_PERM_ALARMS_H

/* SMS Permanent alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

SMS_VOLTAGE_OUT_OF_RANGE    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE 
SMS_ATTEN_OUT_OF_RANGE      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
SMS_SRC_CMODE_OUT_OF_RANGE  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
SMS_MEAS_CMODE_OUT_OF_RANGE -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE



/* SMS Permanent alarms Error Messages  */

SMS_VOLTAGE_OUT_OF_RANGE_M     "force voltage out of operating range (ltx/sms)"
SMS_ATTEN_OUT_OF_RANGE_M       "source attenuator out of operating range (ltx/sms)"
SMS_SRC_CMODE_OUT_OF_RANGE_M   "common mode out of operating range (ltx/sms)"
SMS_MEAS_CMODE_OUT_OF_RANGE_M  "common mode out of operating range (ltx/sms)"

#endif /* SMS_PERM_ALARMS_H */
