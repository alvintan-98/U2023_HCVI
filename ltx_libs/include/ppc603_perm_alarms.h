#ifndef PPC603_PERM_ALARMS_H
#define PPC603_PERM_ALARMS_H

/* 
 *          ppc603_perm_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991, LTX Corporation
 *
 *
 * ppc603_perm_alarms.h -- Contains permanemt alarm codes index's to the permanent alarm
 *                     table for pvi. 
 *
 *  Revision:
 *      97-07-30    pk   created
 *
 */

/*     PPC603 Permanent alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/

PPC603_BAD_TIMEOUT_VAL      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE

/*     PPC603 Permanent alarms Error Messages  */

PPC603_BAD_TIMEOUT_VAL_M      "bad generator (ltx/ppc603)" 

#endif /* PPC603_PERM_ALARMS_H */
