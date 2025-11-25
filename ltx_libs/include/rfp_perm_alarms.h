#ifndef RFP_PERM_ALARMS_H
#define RFP_PERM_ALARMS_H

/* 
 *          rfp_perm_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991, LTX Corporation
 *
 *
 * rfp_perm_alarms.h -- Contains permanemt alarm codes index's to the permanent alarm
 *                     table for pvi. 
 *
 *  Revision:
 *      98-12-01        rjn     changed over to rfp
 *	98-03-12	pk	add RF3G_MAX_LEVEL_CANT_BE_USED
 *      97-07-30	pk	created
 *
 */

/*     RFP Permanent alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...> 	*/
/*                                   (see tm_flt.h)  (see tm_alarm.h)	*/
RFP_BAD_TIMEOUT_VAL           -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_BAD_TIMEOUT_VAL_M         "bad generator (ltx/rfp)" 

RFP_SINGLE_PORT_ONLY          -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_SINGLE_PORT_ONLY_M        "single port usage only (ltx/rfp)"

RFP_TWOTONE_LEVELS            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_TWOTONE_LEVELS_M          "insufficient levels specified on twotone (ltx/rfp)"

RFP_TWOTONE_FREQS             -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_TWOTONE_FREQS_M           "insufficient frequencies specified on twotone (ltx/rfp)"

RFP_TWOTONE_MAXLEVELS         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_TWOTONE_MAXLEVELS_M       "insufficient maxlevels specified on twotone (ltx/rfp)"

RFP_MAX_LEVEL_CANT_BE_USED    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_MAX_LEVEL_CANT_BE_USED_M "max level range doesn't include level, using level (ltx/rfp)"

RFP_GEN_LEVEL_TOO_LOW         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_GEN_LEVEL_TOO_LOW_M       "Gen output lower than gen spec (ltx/rfp)"

RFP_OUTPUT_NEAR_1DB_COMP      -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
RFP_OUTPUT_NEAR_1DB_COMP_M    "Port output is outside specification limits (ltx/rfp)"

#endif /* RFP_PERM_ALARMS_H */
