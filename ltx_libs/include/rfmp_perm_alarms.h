#ifndef RFMP_PERM_ALARMS_H
#define RFMP_PERM_ALARMS_H

/* 
 *          rfmp_perm_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991, LTX Corporation
 *
 *
 * rfmp_perm_alarms.h -- Contains permanemt alarm codes index's to the permanent alarm
 *                     table for pvi. 
 *
 *  Revision:
 * 
 *  00-08-07    dlr     Created from rfp_perm_alarms.h
 *
 */

/*     RFMP Permanent alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/
RFMP_BAD_TIMEOUT_VAL           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_BAD_TIMEOUT_VAL_M         "bad generator (ltx/rfmp)" 

RFMP_SINGLE_PORT_ONLY          -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_SINGLE_PORT_ONLY_M        "single port usage only (ltx/rfmp)"

RFMP_TWOTONE_LEVELS            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_TWOTONE_LEVELS_M          "insufficient levels specified on twotone (ltx/rfmp)"

RFMP_TWOTONE_FREQS             -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_TWOTONE_FREQS_M           "insufficient frequencies specified on twotone (ltx/rfmp)"

RFMP_TWOTONE_MAXLEVELS         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_TWOTONE_MAXLEVELS_M       "insufficient maxlevels specified on twotone (ltx/rfmp)"

RFMP_MAX_LEVEL_CANT_BE_USED    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_MAX_LEVEL_CANT_BE_USED_M "max level range doesn't include level, using level (ltx/rfmp)"

RFMP_GEN_LEVEL_TOO_LOW         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_GEN_LEVEL_TOO_LOW_M       "Gen output lower than gen spec (ltx/rfmp)"

RFMP_OUTPUT_NEAR_1DB_COMP      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFMP_OUTPUT_NEAR_1DB_COMP_M    "Port output is outside specification limits (ltx/rfmp)"

#endif /* RFMP_PERM_ALARMS_H */
