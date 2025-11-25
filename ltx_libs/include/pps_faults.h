#ifndef PPS_FAULTS_H
#define PPS_FAULTS_H

/*
 *                 pps_faults.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998, LTX Corporation
 *
 * pps_faults.h -- Contains fault codes index's to the fault_table for tm's.
 *                Must be included when using 'tm_alarms.h' or
 *                tm_sys_alarms.h
 *
 *  Revision:
 *
 *  98-02-24    rtp Created from pvi_faults.h and the design spec.
 *
 */

/*     pps's Fault Error Codes  */

/*  Status code name    -- FAULT_INFO = <tc_flag value> */
/*                                       (see tm_flt.h) */

PPS_PMPC_NOT_OKAY               -- FAULT_INFO = FLT_NO_RELOAD
PPS_PMPC_NOT_OKAY_M             "Hardware fault, 'add alarms' for details (ltx/pps)"

PPS_SEQ_FI_RANGE_CHANGE         -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_FI_RANGE_CHANGE_M       "Attempt to change chan fi range in a sequence (ltx/pps)"

PPS_SEQ_FV_RANGE_CHANGE         -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_FV_RANGE_CHANGE_M       "Attempt to change chan fv range in a sequence (ltx/pps)"

PPS_SEQ_ALARMED_STATE           -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_ALARMED_STATE_M         "Attempt to define/start sequence with active alarms (ltx/pps)"

PPS_FORCE_MODE_NOT_SET          -- FAULT_INFO = FLT_NO_RELOAD
PPS_FORCE_MODE_NOT_SET_M        "Attempt to gate on without setting force v or i (ltx/pps)"

PPS_SEQ_REUSED_LCL_VAR          -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_REUSED_LCL_VAR_M        "Attempt to reuse local variable in sequence (ltx/pps)"

PPS_SEQ_FORCE_MODE_CHANGE       -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_FORCE_MODE_CHANGE_M     "Attempt to switch chan force mode in a sequence (ltx/pps)"

PPS_CPS_CLAMP_PGM_ERROR         -- FAULT_INFO = FLT_NO_RELOAD
PPS_CPS_CLAMP_PGM_ERROR_M       "CPS mode, Clamp value out of range (ltx/cps)"

PPS_NO_AVERAGE_CHANGE_IN_CELL   -- FAULT_INFO = FLT_NO_RELOAD
PPS_NO_AVERAGE_CHANGE_IN_CELL_M "Cannot change average number in a cell (ltx/pps)"

PPS_NO_AVERAGE_CHANGE_IN_SEQ    -- FAULT_INFO = FLT_NO_RELOAD
PPS_NO_AVERAGE_CHANGE_IN_SEQ_M  "Cannot change channel average number in a sequence (ltx/pps)"

PPS_SEQ_DEF_COMMAND_CONTEXT     -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_DEF_COMMAND_CONTEXT_M   "Command is illegal during sequence definition (ltx/pps)"

PPS_ILLEGAL_COMMAND_CONTEXT     -- FAULT_INFO = FLT_NO_RELOAD
PPS_ILLEGAL_COMMAND_CONTEXT_M   "Command is illegal in this context (ltx/pps)"

PPS_NEED_SEQ_DEF_CONTEXT        -- FAULT_INFO = FLT_NO_RELOAD
PPS_NEED_SEQ_DEF_CONTEXT_M      "Command is illegal unless defining a sequence (ltx/pps)"

PPS_NEED_SEQ_RUN_CONTEXT        -- FAULT_INFO = FLT_NO_RELOAD
PPS_NEED_SEQ_RUN_CONTEXT_M      "Command is illegal unless running a sequence (ltx/pps)"

PPS_SEQ_RUN_COMMAND_CONTEXT     -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_RUN_COMMAND_CONTEXT_M   "Command is illegal while sequence is running (ltx/pps)"

PPS_SEQ_CELL_GATE_CMD_PLUS      -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_CELL_GATE_CMD_PLUS_M    "Gate command in sequence requires its own cell (ltx/pps)"

PPS_INVALID_SITE_GROUP          -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_SITE_GROUP_M        "Groups must be the same size on all sites (ltx/pps)"

PPS_SEQ_STATE_MISMATCH          -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_STATE_MISMATCH_M        "Hardware state doesn't match sequence definition state (ltx/pps)"

PPS_BAD_AVERAGE_VALUE           -- FAULT_INFO = FLT_NO_RELOAD
PPS_BAD_AVERAGE_VALUE_M         "Illegal average value specified (ltx/pps)"

PPS_INVALID_SEQUENCE            -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_SEQUENCE_M          "Invalid Sequence Number Specified (ltx/pps)"

PPS_SEQ_INVALID_WAIT_TIME       -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_INVALID_WAIT_TIME_M     "Invalid Sequence Wait Time Specified (ltx/pps)"

PPS_MAX_LVAR_DEPTH_EXCEEDED     -- FAULT_INFO = FLT_NO_RELOAD
PPS_MAX_LVAR_DEPTH_EXCEEDED_M   "Invalid local var depth specified (ltx/pps)"

PPS_INVALID_LCL_VAR             -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_LCL_VAR_M           "Invalid local variable number specified (ltx/pps)"

PPS_INVALID_SER_PAR_COMBO       -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_SER_PAR_COMBO_M     "Invalid parallel or series channel group (ltx/pps)"

PPS_INVALID_REGISTER_NUMBER     -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_REGISTER_NUMBER_M   "Invalid register number specified (ltx/pps)"

PPS_INVALID_SITE_MAP_LIST       -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_SITE_MAP_LIST_M     "Invalid site map list (ltx/pps)"

PPS_MEAS_DELAY_NOT_IN_SEQ       -- FAULT_INFO = FLT_NO_RELOAD
PPS_MEAS_DELAY_NOT_IN_SEQ_M     "Measure delay clause is illegal outside of a sequence (ltx/pps)"

PPS_MEAS_DELAY_TOO_LARGE        -- FAULT_INFO = FLT_NO_RELOAD
PPS_MEAS_DELAY_TOO_LARGE_M      "Measure delay is too large (ltx/pps)"

PPS_MEAS_DELAY_TOO_SMALL        -- FAULT_INFO = FLT_NO_RELOAD
PPS_MEAS_DELAY_TOO_SMALL_M      "Measure delay is too small (ltx/pps)"

PPS_MEAS_DELAY_XN_TOO_LARGE     -- FAULT_INFO = FLT_NO_RELOAD
PPS_MEAS_DELAY_XN_TOO_LARGE_M   "Measure delay requires too large of a cell (ltx/pps)"

PPS_MEAS_DLY_W_AVE_TOO_SMALL    -- FAULT_INFO = FLT_NO_RELOAD
PPS_MEAS_DLY_W_AVE_TOO_SMALL_M  "Measure delay with average is too small (ltx/pps)"

PPS_MEAS_IN_SEQ_WO_LOCAL        -- FAULT_INFO = FLT_NO_RELOAD
PPS_MEAS_IN_SEQ_WO_LOCAL_M      "Measurements in a sequence require 'into local' (ltx/pps)"

PPS_SEQ_NO_WAIT_BEFORE_END      -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_NO_WAIT_BEFORE_END_M    "Missing sequencer wait at end of sequence (ltx/pps)"

PPS_SITE_SIZE_TOO_LARGE         -- FAULT_INFO = FLT_NO_RELOAD
PPS_SITE_SIZE_TOO_LARGE_M       "Multi-site size too large (ltx/pps)"

PPS_NO_TM_MEM_AVAILABLE         -- FAULT_INFO = FLT_RELOAD_DRVR
PPS_NO_TM_MEM_AVAILABLE_M       "No multisite memory Found (ltx/pps)"

PPS_PIN_MAP_EXISTS_NOT          -- FAULT_INFO = FLT_NO_RELOAD
PPS_PIN_MAP_EXISTS_NOT_M        "No pin map for this pin exists (ltx/pps)"

PPS_NO_PIN_MAPS_EXIST           -- FAULT_INFO = FLT_NO_RELOAD
PPS_NO_PIN_MAPS_EXIST_M         "No pin maps exist (ltx/pps)"

PPS_SEQ_CELL_OVERRUN            -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_CELL_OVERRUN_M          "Not enough time between sequencer cells (ltx/pps)"

PPS_NOT_PRESENT_ONLY_CPS        -- FAULT_INFO = FLT_NO_RELOAD
PPS_NOT_PRESENT_ONLY_CPS_M      "Only CPS modes allowed (ltx/pps)"

PPS_HIGH_VOLTAGE_DISABLED       -- FAULT_INFO = FLT_NO_RELOAD
PPS_HIGH_VOLTAGE_DISABLED_M     "PPS modes disabled (ltx/pps)"

PPS_CPS_COMBO_NOT_ALLOWED       -- FAULT_INFO = FLT_NO_RELOAD
PPS_CPS_COMBO_NOT_ALLOWED_M     "PPS with 'CPS only' channels not allowed (ltx/pps)"

PPS_INVALID_PIN_MAP_LIST        -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_PIN_MAP_LIST_M      "Pin list length not equal number of sites (ltx/pps)"

PPS_PIN_MAP_PIN_INVALID         -- FAULT_INFO = FLT_NO_RELOAD
PPS_PIN_MAP_PIN_INVALID_M       "Pin number greater than maximum pin number allowed (ltx/pps)"

PPS_PIN_MAP_SIZE_OUT_OF_RANGE   -- FAULT_INFO = FLT_NO_RELOAD
PPS_PIN_MAP_SIZE_OUT_OF_RANGE_M "Requested pin map size out of range (ltx/pps)"

PPS_SEQ_MEM_OVERFLOW            -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_MEM_OVERFLOW_M          "Sequencer Memory Overflow detected (ltx/pps)"

PPS_INVALID_SITE_SIZE           -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_SITE_SIZE_M         "Site number is greater than number of sites (ltx/pps)"

PPS_CHAN_IN_ANOTHER_GROUP       -- FAULT_INFO = FLT_NO_RELOAD
PPS_CHAN_IN_ANOTHER_GROUP_M     "Some channels are in other groups (ltx/pps)"

PPS_INVALID_CHANNEL_DATA        -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_CHANNEL_DATA_M      "Some or all of the specified channels do not exist (ltx/pps)"

PPS_UNIMPLEMENTED_INSTR         -- FAULT_INFO = FLT_NO_RELOAD
PPS_UNIMPLEMENTED_INSTR_M       "Tried to execute an unimplemented instruction (ltx/pps)"

PPS_UNSUPPORTED_IN_CPS          -- FAULT_INFO = FLT_NO_RELOAD
PPS_UNSUPPORTED_IN_CPS_M        "This function is not supported in CPS (ltx/cps)"

/* the following are alarms also */

PPS_F_HA_TEMP_SHUTDOWN          -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_HA_TEMP_SHUTDOWN_M        "Head amp over temperature shutdown (ltx/pps)"

PPS_F_HA_HEAD_PWR_DOWN	        -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_HA_HEAD_PWR_DOWN_M        "Head amp power shutdown (ltx/pps)"

PPS_F_HA_INTERLOCK_OPEN         -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_HA_INTERLOCK_OPEN_M       "Interlock open detected (ltx/pps)"

PPS_F_HA_CLAMP_FAULT            -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_HA_CLAMP_FAULT_M         "Head amp clamp fault condition (ltx/pps)"

PPS_F_HA_INVALID_SCM            -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_HA_INVALID_SCM_M          "Invalid SCM key detected (ltx/pps)"

PPS_F_PMPC_CTRL_CABLE_OPEN      -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_PMPC_CTRL_CABLE_OPEN_M    "Controller cable open detected (ltx/pps)"

PPS_F_PMPC_PMPC_CABLE_OPEN      -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_PMPC_PMPC_CABLE_OPEN_M    "Inter Rail PS cable open detected (ltx/pps)"

PPS_F_PMPC_HA_CABLE_OPEN      -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_PMPC_HA_CABLE_OPEN_M    "Head 1 cable open detected (ltx/pps)"

PPS_F_PMPC_UNDER_VOLTAGE_FAULT  -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_PMPC_UNDER_VOLTAGE_FAULT_M "Rail PS under Voltage fault detected (ltx/pps)"

PPS_F_PMPC_OVER_VOLTAGE_FAULT   -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_PMPC_OVER_VOLTAGE_FAULT_M "Rail PS over Voltage fault detected (ltx/pps)"

PPS_F_PMPC_TEMP_SHUTDOWN        -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_PMPC_TEMP_SHUTDOWN_M      "Rail PS over temperature shutdown (ltx/pps)"

PPS_F_PMPC_OVER_GLOBAL_LIMIT    -- FAULT_INFO = FLT_NO_RELOAD
PPS_F_PMPC_OVER_GLOBAL_LIMIT_M  "Rail PS global limit exceeded (ltx/pps)"

PPS_REF_AND_GATED_OFF           -- FAULT_INFO = FLT_NO_RELOAD
PPS_REF_AND_GATED_OFF_M         "Cannot connect ref while gated off (ltx/pps)"

PPS_GENERIC_FAULT               -- FAULT_INFO = FLT_NO_RELOAD
PPS_GENERIC_FAULT_M             "PPS Generic fault (ltx/pps)"

PPS_GLOBAL_LIMIT_VAL_ERROR      -- FAULT_INFO = FLT_NO_RELOAD
PPS_GLOBAL_LIMIT_VAL_ERROR_M    "Programmed global limit value out of range (ltx/pps)"

PPS_SEQ_CELL_MEAS_CMD_PLUS      -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_CELL_MEAS_CMD_PLUS_M    "Measure command in sequence requires its own cell (ltx/pps)"

PPS_CANNOT_SET_MEAS_V_MAX       -- FAULT_INFO = FLT_NO_RELOAD
PPS_CANNOT_SET_MEAS_V_MAX_M     "Cannot set measure v max while in force v mode (ltx/pps)"

PPS_CANNOT_SET_MEAS_I_MAX       -- FAULT_INFO = FLT_NO_RELOAD
PPS_CANNOT_SET_MEAS_I_MAX_M     "Cannot set measure i max while in force i mode (ltx/pps)"

PPS_SEQ_WAIT_TIME_TOO_SMALL     -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_WAIT_TIME_TOO_SMALL_M   "Sequence Wait Time too small (ltx/pps)"

PPS_SEQ_WAIT_TIME_TOO_LARGE     -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_WAIT_TIME_TOO_LARGE_M   "Sequence Wait Time too large (ltx/pps)"

PPS_SA_POWER_OFF                -- FAULT_INFO = FLT_NO_RELOAD
PPS_SA_POWER_OFF_M              "SA switch is off (ltx/pps)"

PPS_CHAN_CONN_STATE_DIFF        -- FAULT_INFO = FLT_NO_RELOAD
PPS_CHAN_CONN_STATE_DIFF_M      "Connect status of all channels must be the same (ltx/pps)"

PPS_ERROR_DECODING_RNG_BITS     -- FAULT_INFO = FLT_NO_RELOAD
PPS_ERROR_DECODING_RNG_BITS_M   "Error decoding range bits (ltx/pps)"

PPS_SEQ_CELL_EXT_WAIT_PLUS      -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_CELL_EXT_WAIT_PLUS_M    "Gate command not allowed with wait for pm line (ltx/pps)"

PPS_SEQ_WAIT_EMPTY_PM_SET       -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_WAIT_EMPTY_PM_SET_M     "Wait for empty pm set not allowed (ltx/pps)"

PPS_SEQ_START_REQUIRES_PPS      -- FAULT_INFO = FLT_NO_RELOAD
PPS_SEQ_START_REQUIRES_PPS_M    "Sequences not supported for CPS (ltx/pps)"

PPS_HW_FAULT_CHANS_01_04        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_01_04_M      "Hardware fault from channels [1..4] (ltx/pps)"

PPS_HW_FAULT_CHANS_05_08        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_05_08_M      "Hardware fault from channels [5..8] (ltx/pps)"

PPS_HW_FAULT_CHANS_09_12        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_09_12_M      "Hardware fault from channels [9..12] (ltx/pps)"

PPS_HW_FAULT_CHANS_13_16        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_13_16_M      "Hardware fault from channels [13..16] (ltx/pps)"

PPS_HW_FAULT_CHANS_17_20        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_17_20_M      "Hardware fault from channels [17..20] (ltx/pps)"

PPS_HW_FAULT_CHANS_21_24        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_21_24_M      "Hardware fault from channels [21..24] (ltx/pps)"

PPS_HW_FAULT_CHANS_25_28        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_25_28_M      "Hardware fault from channels [25..28] (ltx/pps)"

PPS_HW_FAULT_CHANS_29_32        -- FAULT_INFO = FLT_NO_RELOAD
PPS_HW_FAULT_CHANS_29_32_M      "Hardware fault from channels [29..32] (ltx/pps)"

PPS_RAW_MEASURE_DISABLED        -- FAULT_INFO = FLT_NO_RELOAD
PPS_RAW_MEASURE_DISABLED_M      "Measure into short is disabled (ltx/pps)"

PPS_INDEXED_FOR_REQUIRES_PPS     -- FAULT_INFO = FLT_NO_RELOAD
PPS_INDEXED_FOR_REQUIRES_PPS_M   "'indexed for' not supported for CPS (ltx/pps)"

PPS_GATE_ON_REQUIRED_FOR_SEQ     -- FAULT_INFO = FLT_NO_RELOAD
PPS_GATE_ON_REQUIRED_FOR_SEQ_M   "Start sequence requires channels gated on (ltx/pps)"

PPS_REQUIRES_BASELINE_3          -- FAULT_INFO = FLT_NO_RELOAD
PPS_REQUIRES_BASELINE_3_M        "Not supported - requires baseline 3 or better (ltx/pps)"

PPS_INVALID_STEP_SIZE            -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_STEP_SIZE_M          "Invalid step size for power ramp (ltx/pps)"

PPS_INVALID_RAMP_SETUP           -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_RAMP_SETUP_M         "Invalid setup for power ramp (ltx/pps)"

PPS_INVALID_ECPS_CHANNEL         -- FAULT_INFO = FLT_NO_RELOAD
PPS_INVALID_ECPS_CHANNEL_M       "Invalid ECPS channel specified (ltx/pps)"

#endif  /* PPS_FAULTS_H */
