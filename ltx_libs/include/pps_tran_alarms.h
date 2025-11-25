#ifndef PPS_TRAN_ALARMS_H
#define PPS_TRAN_ALARMS_H

/*
 *                 pps_tran_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1999, LTX Corporation
 *
 *
 * pps_tran_alarms.h -- Contains transient alarm codes index's to the transient alarm
 *                      table for pps.
 *
 *  Revision:
 *
 *    1999/02/19    rtp Created this file from design spec.
 *
 */

/*     pps Transient alarms Error Codes  */

/* Status code name  -- ALARM_INFO = <tc_flag value>, <alarm_flags...>     */
/*                                   (see tm_flt.h)  (see tm_alarm.h)    */

PPS_HA_I_CLAMP_ALARM          -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_I_CLAMP_ALARM_M          "Head amp current clamp (ltx/pps)"

PPS_HA_V_CLAMP_ALARM          -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_V_CLAMP_ALARM_M          "Head amp Voltage clamp (ltx/pps)"

PPS_HA_HS_OPEN_KELVIN         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_HS_OPEN_KELVIN_M         "Head amp open HS Kelvin (ltx/pps)"

PPS_HA_LS_OPEN_KELVIN         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_LS_OPEN_KELVIN_M         "Head amp open LS Kelvin (ltx/pps)"

PPS_HA_TEMP_SHUTDOWN          -- ALARM_INFO = FLT_NO_RELOAD, TM_NON_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_TEMP_SHUTDOWN_M          "Head amp over temperature shutdown (ltx/pps)"

PPS_HA_INTERLOCK_OPEN         -- ALARM_INFO = FLT_NO_RELOAD, TM_NON_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_INTERLOCK_OPEN_M         "Interlock open detected (ltx/pps)"

PPS_HA_INVALID_SCM            -- ALARM_INFO = FLT_NO_RELOAD, TM_NON_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_INVALID_SCM_M            "Invalid SCM key detected (ltx/pps)"

PPS_PMPC_CTRL_CABLE_OPEN      -- ALARM_INFO = FLT_NO_RELOAD, TM_NON_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_CTRL_CABLE_OPEN_M      "Control cable to Rail PS open detected (ltx/pps)"

PPS_HA_TEMP_PWR_SHUTDOWN      -- ALARM_INFO = FLT_NO_RELOAD, TM_NON_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_TEMP_PWR_SHUTDOWN_M      "Head amp power shutdown (over temperature) (ltx/pps)"

PPS_PMPC_HA_CABLE_OPEN        -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_HA_CABLE_OPEN_M        "Rail PS to head amp cable open detected (ltx/pps)"

PPS_PMPC_ID_EEPROM_RD_ERR     -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_ID_EEPROM_RD_ERR_M     "Rail PS id eeprom read error (ltx/pps)"

PPS_PMPC_UNDER_VOLTAGE_FAULT  -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_UNDER_VOLTAGE_FAULT_M  "Rail PS under Voltage fault detected (ltx/pps)"

PPS_PMPC_OVER_VOLTAGE_FAULT   -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_OVER_VOLTAGE_FAULT_M   "Rail PS over Voltage fault detected (ltx/pps)"

PPS_PMPC_TEMP_SHUTDOWN       -- ALARM_INFO = FLT_NO_RELOAD, TM_NON_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_TEMP_SHUTDOWN_M       "Rail PS over temperature shutdown (ltx/pps)"

PPS_PMPC_OVER_GLOBAL_LIMIT   -- ALARM_INFO = FLT_NO_RELOAD, TM_NON_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_OVER_GLOBAL_LIMIT_M   "Rail PS global limit exceeded (ltx/pps)"

PPS_PMPC_LOW_ENERGY_FAULT    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PMPC_LOW_ENERGY_FAULT_M    "Rail PS low energy detected (ltx/pps)"

PPS_TH_POWER_OFF             -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_TH_POWER_OFF_M             "Test Head Power is OFF (ltx/pps)"

PPS_SEQ_MEAS_OVERANGE        -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_SEQ_MEAS_OVERANGE_M        "Measurement ADC overranged (ltx/pps)"

PPS_SEQ_INDEXED_LVAR_EXCEEDED   -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_SEQ_INDEXED_LVAR_EXCEEDED_M "Indexed lcl var depth exceeded in sequence (ltx/pps)"

PPS_SEQ_FIFO_FULL            -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_SEQ_FIFO_FULL_M            "Sequencer measurement data lost (ltx/pps)"

PPS_HA_IXT_CLAMP_ALARM       -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_IXT_CLAMP_ALARM_M       "Head amp extended time Current clamp (ltx/pps)"

PPS_PC_EEROM_CAL_BOOT_FAILED    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PC_EEROM_CAL_BOOT_FAILED_M    "Reading Rail PS EEPROM Cal Factors failed, loading nominals (ltx/pps)"

PPS_HA_EEROM_CAL_BOOT_FAILED    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_EEROM_CAL_BOOT_FAILED_M    "Reading Head Amp EEPROM Cal Factors failed, loading nominals (ltx/pps)"

PPS_PC_EEROM_CAL_OBS_FAILED    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_PC_EEROM_CAL_OBS_FAILED_M    "Rail PS EEPROM Cal Factors OBSOLETE, loading nominals (ltx/pps)"

PPS_HA_EEROM_CAL_OBS_FAILED    -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HA_EEROM_CAL_OBS_FAILED_M    "Head Amp EEPROM Cal Factors OBSOLETE, loading nominals (ltx/pps)"

PPS_HW_ALARM                   -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_HW_ALARM_M                   "Hardware alarm interrupt received. Details unavailable when sequence is running (ltx/pps)" 

PPS_UNSUPPORTED_FILTER         -- ALARM_INFO = FLT_NO_RELOAD, TM_MASKABLE | TM_UPGRADABLE, TM_NON_PRE_UPGRADE
PPS_UNSUPPORTED_FILTER_M         "Filter not supported by PPS below baseline 4 (ltx/pps)"

#endif /* PPS_TRAN_ALARMS_H */
