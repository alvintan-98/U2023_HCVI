/*
 * include/include/pps_sts.blt.h -- Alarm and fault status codes for the PPS driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:17 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define PPS_BAD_EVENT                    (PPS_STS + TM_FAULT_SEG + 0x0001)
#define PPS_BAD_EVENT_M                  "bad event number (ltx/pps)"

#define PPS_BAD_NORMAL_MODE              (PPS_STS + TM_FAULT_SEG + 0x0002)
#define PPS_BAD_NORMAL_MODE_M            "bad normal mode command (ltx/pps)"

#define PPS_BAD_COMMAND                  (PPS_STS + TM_FAULT_SEG + 0x0003)
#define PPS_BAD_COMMAND_M                "bad command mode command (ltx/pps)"

#define PPS_BAD_COOKIE                   (PPS_STS + TM_FAULT_SEG + 0x0004)
#define PPS_BAD_COOKIE_M                 "bad cookie mode command (ltx/pps)"

#define PPS_BAD_OPCODE_FOUND             (PPS_STS + TM_FAULT_SEG + 0x0005)
#define PPS_BAD_OPCODE_FOUND_M           "illegal operation requested (intern/pps)"

#define PPS_BAD_HANDSHAKE                (PPS_STS + TM_FAULT_SEG + 0x0006)
#define PPS_BAD_HANDSHAKE_M              "bad tc-tm communication handshake (intern/pps)"

#define PPS_PANIC                        (PPS_STS + TM_FAULT_SEG + 0x0007)
#define PPS_PANIC_M                      "software panic - oops (intern/pps)"

#define PPS_BAD_BANK                     (PPS_STS + TM_FAULT_SEG + 0x0008)
#define PPS_BAD_BANK_M                   "illegal controller number (ltx/pps)"

#define PPS_PM_EVENT_FAIL                (PPS_STS + TM_FAULT_SEG + 0x0009)
#define PPS_PM_EVENT_FAIL_M              "failed pm ram - event test (intern/pps)"

#define PPS_BAD_LCL_VAR                  (PPS_STS + TM_FAULT_SEG + 0x000A)
#define PPS_BAD_LCL_VAR_M                "illegal tm variable id (intern/pps)"

#define PPS_BAD_LCL_LST                  (PPS_STS + TM_FAULT_SEG + 0x000B)
#define PPS_BAD_LCL_LST_M                "illegal local list id (intern/pps)"

#define PPS_BAD_STORED_STATE             (PPS_STS + TM_FAULT_SEG + 0x000C)
#define PPS_BAD_STORED_STATE_M           "illegal stored state id (intern/pps)"

#define PPS_ALARMED_STATE                (PPS_STS + TM_FAULT_SEG + 0x000D)
#define PPS_ALARMED_STATE_M              "attempt to store a state with active alarms (ltx/pps)"

#define PPS_BAD_ADDRESS                  (PPS_STS + TM_FAULT_SEG + 0x000E)
#define PPS_BAD_ADDRESS_M                "illegal read or write address (intern/pps)"

#define PPS_BAD_LIST2                    (PPS_STS + TM_FAULT_SEG + 0x000F)
#define PPS_BAD_LIST2_M                  "local list id too big (intern/pps)"

#define PPS_ILLEGAL_TIMER_READ           (PPS_STS + TM_FAULT_SEG + 0x0010)
#define PPS_ILLEGAL_TIMER_READ_M         "timer must be stopped to be read (intern/pps)"

#define PPS_OUT_OF_MEMORY                (PPS_STS + TM_FAULT_SEG + 0x0011)
#define PPS_OUT_OF_MEMORY_M              "out of allocatable processor memory (intern/pps)"

#define PPS_BUS_ERROR                    (PPS_STS + TM_FAULT_SEG + 0x0012)
#define PPS_BUS_ERROR_M                  "Received a Processor BUS ERROR (ltx/pps)"

#define PPS_ADR_ERROR                    (PPS_STS + TM_FAULT_SEG + 0x0013)
#define PPS_ADR_ERROR_M                  "Received a Processor ADDRESS ERROR (ltx/pps)"

#define PPS_NO_ACTIVE_HEAD               (PPS_STS + TM_FAULT_SEG + 0x0014)
#define PPS_NO_ACTIVE_HEAD_M             "No active head received (ltx/pps)"

#define PPS_BAD_USE_STATES               (PPS_STS + TM_FAULT_SEG + 0x0015)
#define PPS_BAD_USE_STATES_M             "Stored states number exceeded allowed total (ltx/pps)"

#define PPS_BAD_USE_DYN_MEM              (PPS_STS + TM_FAULT_SEG + 0x0016)
#define PPS_BAD_USE_DYN_MEM_M            "Amount of dynamic memory exceeded allowed total (ltx/pps)"

#define PPS_MATH_OVERFLOW                (PPS_STS + TM_FAULT_SEG + 0x0017)
#define PPS_MATH_OVERFLOW_M              "math overflow (intern/pps)"

#define PPS_MATH_UNDERFLOW               (PPS_STS + TM_FAULT_SEG + 0x0018)
#define PPS_MATH_UNDERFLOW_M             "math underflow (intern/pps)"

#define PPS_LOGIC_ERR                    (PPS_STS + TM_FAULT_SEG + 0x0019)
#define PPS_LOGIC_ERR_M                  "Error detected in driver's internal logic (intern/pps)"

#define PPS_FAST_FFT_NO_SINE_TABLES      (PPS_STS + TM_FAULT_SEG + 0x001A)
#define PPS_FAST_FFT_NO_SINE_TABLES_M    "Optimized FFT routine requires sine table initialization (intern/pps)"

#define PPS_FFT_BAD_LENGTH               (PPS_STS + TM_FAULT_SEG + 0x001B)
#define PPS_FFT_BAD_LENGTH_M             "FFT length must be a power of 2 (intern/pps)"

#define PPS_BAD_HEAD_NUMBER              (PPS_STS + TM_FAULT_SEG + 0x001C)
#define PPS_BAD_HEAD_NUMBER_M            "The head number specified is not valid (ltx/pps)"

#define PPS_BAD_IU_NAME                  (PPS_STS + TM_FAULT_SEG + 0x001D)
#define PPS_BAD_IU_NAME_M                "The IU name specified is not valid (ltx/pps)"

#define PPS_STRING_TOO_LONG              (PPS_STS + TM_FAULT_SEG + 0x001E)
#define PPS_STRING_TOO_LONG_M            "The string input is too long (ltx/pps)"

#define PPS_BASELINE_OVERFLOW            (PPS_STS + TM_FAULT_SEG + 0x001F)
#define PPS_BASELINE_OVERFLOW_M          "This baseline entry exceeds baseline table memory (ltx/pps)"

/* PPS driver defined faults */

#define PPS_PMPC_NOT_OKAY                (PPS_STS + TM_FAULT_SEG + 0x0020)
#define PPS_PMPC_NOT_OKAY_M              "Hardware fault, 'add alarms' for details (ltx/pps)"

#define PPS_SEQ_FI_RANGE_CHANGE          (PPS_STS + TM_FAULT_SEG + 0x0021)
#define PPS_SEQ_FI_RANGE_CHANGE_M        "Attempt to change chan fi range in a sequence (ltx/pps)"

#define PPS_SEQ_FV_RANGE_CHANGE          (PPS_STS + TM_FAULT_SEG + 0x0022)
#define PPS_SEQ_FV_RANGE_CHANGE_M        "Attempt to change chan fv range in a sequence (ltx/pps)"

#define PPS_SEQ_ALARMED_STATE            (PPS_STS + TM_FAULT_SEG + 0x0023)
#define PPS_SEQ_ALARMED_STATE_M          "Attempt to define/start sequence with active alarms (ltx/pps)"

#define PPS_FORCE_MODE_NOT_SET           (PPS_STS + TM_FAULT_SEG + 0x0024)
#define PPS_FORCE_MODE_NOT_SET_M         "Attempt to gate on without setting force v or i (ltx/pps)"

#define PPS_SEQ_REUSED_LCL_VAR           (PPS_STS + TM_FAULT_SEG + 0x0025)
#define PPS_SEQ_REUSED_LCL_VAR_M         "Attempt to reuse local variable in sequence (ltx/pps)"

#define PPS_SEQ_FORCE_MODE_CHANGE        (PPS_STS + TM_FAULT_SEG + 0x0026)
#define PPS_SEQ_FORCE_MODE_CHANGE_M      "Attempt to switch chan force mode in a sequence (ltx/pps)"

#define PPS_CPS_CLAMP_PGM_ERROR          (PPS_STS + TM_FAULT_SEG + 0x0027)
#define PPS_CPS_CLAMP_PGM_ERROR_M        "CPS mode, Clamp value out of range (ltx/cps)"

#define PPS_NO_AVERAGE_CHANGE_IN_CELL    (PPS_STS + TM_FAULT_SEG + 0x0028)
#define PPS_NO_AVERAGE_CHANGE_IN_CELL_M  "Cannot change average number in a cell (ltx/pps)"

#define PPS_NO_AVERAGE_CHANGE_IN_SEQ     (PPS_STS + TM_FAULT_SEG + 0x0029)
#define PPS_NO_AVERAGE_CHANGE_IN_SEQ_M   "Cannot change channel average number in a sequence (ltx/pps)"

#define PPS_SEQ_DEF_COMMAND_CONTEXT      (PPS_STS + TM_FAULT_SEG + 0x002A)
#define PPS_SEQ_DEF_COMMAND_CONTEXT_M    "Command is illegal during sequence definition (ltx/pps)"

#define PPS_ILLEGAL_COMMAND_CONTEXT      (PPS_STS + TM_FAULT_SEG + 0x002B)
#define PPS_ILLEGAL_COMMAND_CONTEXT_M    "Command is illegal in this context (ltx/pps)"

#define PPS_NEED_SEQ_DEF_CONTEXT         (PPS_STS + TM_FAULT_SEG + 0x002C)
#define PPS_NEED_SEQ_DEF_CONTEXT_M       "Command is illegal unless defining a sequence (ltx/pps)"

#define PPS_NEED_SEQ_RUN_CONTEXT         (PPS_STS + TM_FAULT_SEG + 0x002D)
#define PPS_NEED_SEQ_RUN_CONTEXT_M       "Command is illegal unless running a sequence (ltx/pps)"

#define PPS_SEQ_RUN_COMMAND_CONTEXT      (PPS_STS + TM_FAULT_SEG + 0x002E)
#define PPS_SEQ_RUN_COMMAND_CONTEXT_M    "Command is illegal while sequence is running (ltx/pps)"

#define PPS_SEQ_CELL_GATE_CMD_PLUS       (PPS_STS + TM_FAULT_SEG + 0x002F)
#define PPS_SEQ_CELL_GATE_CMD_PLUS_M     "Gate command in sequence requires its own cell (ltx/pps)"

#define PPS_INVALID_SITE_GROUP           (PPS_STS + TM_FAULT_SEG + 0x0030)
#define PPS_INVALID_SITE_GROUP_M         "Groups must be the same size on all sites (ltx/pps)"

#define PPS_SEQ_STATE_MISMATCH           (PPS_STS + TM_FAULT_SEG + 0x0031)
#define PPS_SEQ_STATE_MISMATCH_M         "Hardware state doesn't match sequence definition state (ltx/pps)"

#define PPS_BAD_AVERAGE_VALUE            (PPS_STS + TM_FAULT_SEG + 0x0032)
#define PPS_BAD_AVERAGE_VALUE_M          "Illegal average value specified (ltx/pps)"

#define PPS_INVALID_SEQUENCE             (PPS_STS + TM_FAULT_SEG + 0x0033)
#define PPS_INVALID_SEQUENCE_M           "Invalid Sequence Number Specified (ltx/pps)"

#define PPS_SEQ_INVALID_WAIT_TIME        (PPS_STS + TM_FAULT_SEG + 0x0034)
#define PPS_SEQ_INVALID_WAIT_TIME_M      "Invalid Sequence Wait Time Specified (ltx/pps)"

#define PPS_MAX_LVAR_DEPTH_EXCEEDED      (PPS_STS + TM_FAULT_SEG + 0x0035)
#define PPS_MAX_LVAR_DEPTH_EXCEEDED_M    "Invalid local var depth specified (ltx/pps)"

#define PPS_INVALID_LCL_VAR              (PPS_STS + TM_FAULT_SEG + 0x0036)
#define PPS_INVALID_LCL_VAR_M            "Invalid local variable number specified (ltx/pps)"

#define PPS_INVALID_SER_PAR_COMBO        (PPS_STS + TM_FAULT_SEG + 0x0037)
#define PPS_INVALID_SER_PAR_COMBO_M      "Invalid parallel or series channel group (ltx/pps)"

#define PPS_INVALID_REGISTER_NUMBER      (PPS_STS + TM_FAULT_SEG + 0x0038)
#define PPS_INVALID_REGISTER_NUMBER_M    "Invalid register number specified (ltx/pps)"

#define PPS_INVALID_SITE_MAP_LIST        (PPS_STS + TM_FAULT_SEG + 0x0039)
#define PPS_INVALID_SITE_MAP_LIST_M      "Invalid site map list (ltx/pps)"

#define PPS_MEAS_DELAY_NOT_IN_SEQ        (PPS_STS + TM_FAULT_SEG + 0x003A)
#define PPS_MEAS_DELAY_NOT_IN_SEQ_M      "Measure delay clause is illegal outside of a sequence (ltx/pps)"

#define PPS_MEAS_DELAY_TOO_LARGE         (PPS_STS + TM_FAULT_SEG + 0x003B)
#define PPS_MEAS_DELAY_TOO_LARGE_M       "Measure delay is too large (ltx/pps)"

#define PPS_MEAS_DELAY_TOO_SMALL         (PPS_STS + TM_FAULT_SEG + 0x003C)
#define PPS_MEAS_DELAY_TOO_SMALL_M       "Measure delay is too small (ltx/pps)"

#define PPS_MEAS_DELAY_XN_TOO_LARGE      (PPS_STS + TM_FAULT_SEG + 0x003D)
#define PPS_MEAS_DELAY_XN_TOO_LARGE_M    "Measure delay requires too large of a cell (ltx/pps)"

#define PPS_MEAS_DLY_W_AVE_TOO_SMALL     (PPS_STS + TM_FAULT_SEG + 0x003E)
#define PPS_MEAS_DLY_W_AVE_TOO_SMALL_M   "Measure delay with average is too small (ltx/pps)"

#define PPS_MEAS_IN_SEQ_WO_LOCAL         (PPS_STS + TM_FAULT_SEG + 0x003F)
#define PPS_MEAS_IN_SEQ_WO_LOCAL_M       "Measurements in a sequence require 'into local' (ltx/pps)"

#define PPS_SEQ_NO_WAIT_BEFORE_END       (PPS_STS + TM_FAULT_SEG + 0x0040)
#define PPS_SEQ_NO_WAIT_BEFORE_END_M     "Missing sequencer wait at end of sequence (ltx/pps)"

#define PPS_SITE_SIZE_TOO_LARGE          (PPS_STS + TM_FAULT_SEG + 0x0041)
#define PPS_SITE_SIZE_TOO_LARGE_M        "Multi-site size too large (ltx/pps)"

#define PPS_NO_TM_MEM_AVAILABLE          (PPS_STS + TM_FAULT_SEG + 0x0042)
#define PPS_NO_TM_MEM_AVAILABLE_M        "No multisite memory Found (ltx/pps)"

#define PPS_PIN_MAP_EXISTS_NOT           (PPS_STS + TM_FAULT_SEG + 0x0043)
#define PPS_PIN_MAP_EXISTS_NOT_M         "No pin map for this pin exists (ltx/pps)"

#define PPS_NO_PIN_MAPS_EXIST            (PPS_STS + TM_FAULT_SEG + 0x0044)
#define PPS_NO_PIN_MAPS_EXIST_M          "No pin maps exist (ltx/pps)"

#define PPS_SEQ_CELL_OVERRUN             (PPS_STS + TM_FAULT_SEG + 0x0045)
#define PPS_SEQ_CELL_OVERRUN_M           "Not enough time between sequencer cells (ltx/pps)"

#define PPS_NOT_PRESENT_ONLY_CPS         (PPS_STS + TM_FAULT_SEG + 0x0046)
#define PPS_NOT_PRESENT_ONLY_CPS_M       "Only CPS modes allowed (ltx/pps)"

#define PPS_HIGH_VOLTAGE_DISABLED        (PPS_STS + TM_FAULT_SEG + 0x0047)
#define PPS_HIGH_VOLTAGE_DISABLED_M      "PPS modes disabled (ltx/pps)"

#define PPS_CPS_COMBO_NOT_ALLOWED        (PPS_STS + TM_FAULT_SEG + 0x0048)
#define PPS_CPS_COMBO_NOT_ALLOWED_M      "PPS with 'CPS only' channels not allowed (ltx/pps)"

#define PPS_INVALID_PIN_MAP_LIST         (PPS_STS + TM_FAULT_SEG + 0x0049)
#define PPS_INVALID_PIN_MAP_LIST_M       "Pin list length not equal number of sites (ltx/pps)"

#define PPS_PIN_MAP_PIN_INVALID          (PPS_STS + TM_FAULT_SEG + 0x004A)
#define PPS_PIN_MAP_PIN_INVALID_M        "Pin number greater than maximum pin number allowed (ltx/pps)"

#define PPS_PIN_MAP_SIZE_OUT_OF_RANGE    (PPS_STS + TM_FAULT_SEG + 0x004B)
#define PPS_PIN_MAP_SIZE_OUT_OF_RANGE_M  "Requested pin map size out of range (ltx/pps)"

#define PPS_SEQ_MEM_OVERFLOW             (PPS_STS + TM_FAULT_SEG + 0x004C)
#define PPS_SEQ_MEM_OVERFLOW_M           "Sequencer Memory Overflow detected (ltx/pps)"

#define PPS_INVALID_SITE_SIZE            (PPS_STS + TM_FAULT_SEG + 0x004D)
#define PPS_INVALID_SITE_SIZE_M          "Site number is greater than number of sites (ltx/pps)"

#define PPS_CHAN_IN_ANOTHER_GROUP        (PPS_STS + TM_FAULT_SEG + 0x004E)
#define PPS_CHAN_IN_ANOTHER_GROUP_M      "Some channels are in other groups (ltx/pps)"

#define PPS_INVALID_CHANNEL_DATA         (PPS_STS + TM_FAULT_SEG + 0x004F)
#define PPS_INVALID_CHANNEL_DATA_M       "Some or all of the specified channels do not exist (ltx/pps)"

#define PPS_UNIMPLEMENTED_INSTR          (PPS_STS + TM_FAULT_SEG + 0x0050)
#define PPS_UNIMPLEMENTED_INSTR_M        "Tried to execute an unimplemented instruction (ltx/pps)"

#define PPS_UNSUPPORTED_IN_CPS           (PPS_STS + TM_FAULT_SEG + 0x0051)
#define PPS_UNSUPPORTED_IN_CPS_M         "This function is not supported in CPS (ltx/cps)"

#define PPS_F_HA_TEMP_SHUTDOWN           (PPS_STS + TM_FAULT_SEG + 0x0052)
#define PPS_F_HA_TEMP_SHUTDOWN_M         "Head amp over temperature shutdown (ltx/pps)"

#define PPS_F_HA_HEAD_PWR_DOWN           (PPS_STS + TM_FAULT_SEG + 0x0053)
#define PPS_F_HA_HEAD_PWR_DOWN_M         "Head amp power shutdown (ltx/pps)"

#define PPS_F_HA_INTERLOCK_OPEN          (PPS_STS + TM_FAULT_SEG + 0x0054)
#define PPS_F_HA_INTERLOCK_OPEN_M        "Interlock open detected (ltx/pps)"

#define PPS_F_HA_CLAMP_FAULT             (PPS_STS + TM_FAULT_SEG + 0x0055)
#define PPS_F_HA_CLAMP_FAULT_M           "Head amp clamp fault condition (ltx/pps)"

#define PPS_F_HA_INVALID_SCM             (PPS_STS + TM_FAULT_SEG + 0x0056)
#define PPS_F_HA_INVALID_SCM_M           "Invalid SCM key detected (ltx/pps)"

#define PPS_F_PMPC_CTRL_CABLE_OPEN       (PPS_STS + TM_FAULT_SEG + 0x0057)
#define PPS_F_PMPC_CTRL_CABLE_OPEN_M     "Controller cable open detected (ltx/pps)"

#define PPS_F_PMPC_PMPC_CABLE_OPEN       (PPS_STS + TM_FAULT_SEG + 0x0058)
#define PPS_F_PMPC_PMPC_CABLE_OPEN_M     "Inter Rail PS cable open detected (ltx/pps)"

#define PPS_F_PMPC_HA_CABLE_OPEN         (PPS_STS + TM_FAULT_SEG + 0x0059)
#define PPS_F_PMPC_HA_CABLE_OPEN_M       "Head 1 cable open detected (ltx/pps)"

#define PPS_F_PMPC_UNDER_VOLTAGE_FAULT   (PPS_STS + TM_FAULT_SEG + 0x005A)
#define PPS_F_PMPC_UNDER_VOLTAGE_FAULT_M "Rail PS under Voltage fault detected (ltx/pps)"

#define PPS_F_PMPC_OVER_VOLTAGE_FAULT    (PPS_STS + TM_FAULT_SEG + 0x005B)
#define PPS_F_PMPC_OVER_VOLTAGE_FAULT_M  "Rail PS over Voltage fault detected (ltx/pps)"

#define PPS_F_PMPC_TEMP_SHUTDOWN         (PPS_STS + TM_FAULT_SEG + 0x005C)
#define PPS_F_PMPC_TEMP_SHUTDOWN_M       "Rail PS over temperature shutdown (ltx/pps)"

#define PPS_F_PMPC_OVER_GLOBAL_LIMIT     (PPS_STS + TM_FAULT_SEG + 0x005D)
#define PPS_F_PMPC_OVER_GLOBAL_LIMIT_M   "Rail PS global limit exceeded (ltx/pps)"

#define PPS_REF_AND_GATED_OFF            (PPS_STS + TM_FAULT_SEG + 0x005E)
#define PPS_REF_AND_GATED_OFF_M          "Cannot connect ref while gated off (ltx/pps)"

#define PPS_GENERIC_FAULT                (PPS_STS + TM_FAULT_SEG + 0x005F)
#define PPS_GENERIC_FAULT_M              "PPS Generic fault (ltx/pps)"

#define PPS_GLOBAL_LIMIT_VAL_ERROR       (PPS_STS + TM_FAULT_SEG + 0x0060)
#define PPS_GLOBAL_LIMIT_VAL_ERROR_M     "Programmed global limit value out of range (ltx/pps)"

#define PPS_SEQ_CELL_MEAS_CMD_PLUS       (PPS_STS + TM_FAULT_SEG + 0x0061)
#define PPS_SEQ_CELL_MEAS_CMD_PLUS_M     "Measure command in sequence requires its own cell (ltx/pps)"

#define PPS_CANNOT_SET_MEAS_V_MAX        (PPS_STS + TM_FAULT_SEG + 0x0062)
#define PPS_CANNOT_SET_MEAS_V_MAX_M      "Cannot set measure v max while in force v mode (ltx/pps)"

#define PPS_CANNOT_SET_MEAS_I_MAX        (PPS_STS + TM_FAULT_SEG + 0x0063)
#define PPS_CANNOT_SET_MEAS_I_MAX_M      "Cannot set measure i max while in force i mode (ltx/pps)"

#define PPS_SEQ_WAIT_TIME_TOO_SMALL      (PPS_STS + TM_FAULT_SEG + 0x0064)
#define PPS_SEQ_WAIT_TIME_TOO_SMALL_M    "Sequence Wait Time too small (ltx/pps)"

#define PPS_SEQ_WAIT_TIME_TOO_LARGE      (PPS_STS + TM_FAULT_SEG + 0x0065)
#define PPS_SEQ_WAIT_TIME_TOO_LARGE_M    "Sequence Wait Time too large (ltx/pps)"

#define PPS_SA_POWER_OFF                 (PPS_STS + TM_FAULT_SEG + 0x0066)
#define PPS_SA_POWER_OFF_M               "SA switch is off (ltx/pps)"

#define PPS_CHAN_CONN_STATE_DIFF         (PPS_STS + TM_FAULT_SEG + 0x0067)
#define PPS_CHAN_CONN_STATE_DIFF_M       "Connect status of all channels must be the same (ltx/pps)"

#define PPS_ERROR_DECODING_RNG_BITS      (PPS_STS + TM_FAULT_SEG + 0x0068)
#define PPS_ERROR_DECODING_RNG_BITS_M    "Error decoding range bits (ltx/pps)"

#define PPS_SEQ_CELL_EXT_WAIT_PLUS       (PPS_STS + TM_FAULT_SEG + 0x0069)
#define PPS_SEQ_CELL_EXT_WAIT_PLUS_M     "Gate command not allowed with wait for pm line (ltx/pps)"

#define PPS_SEQ_WAIT_EMPTY_PM_SET        (PPS_STS + TM_FAULT_SEG + 0x006A)
#define PPS_SEQ_WAIT_EMPTY_PM_SET_M      "Wait for empty pm set not allowed (ltx/pps)"

#define PPS_SEQ_START_REQUIRES_PPS       (PPS_STS + TM_FAULT_SEG + 0x006B)
#define PPS_SEQ_START_REQUIRES_PPS_M     "Sequences not supported for CPS (ltx/pps)"

#define PPS_HW_FAULT_CHANS_01_04         (PPS_STS + TM_FAULT_SEG + 0x006C)
#define PPS_HW_FAULT_CHANS_01_04_M       "Hardware fault from channels [1..4] (ltx/pps)"

#define PPS_HW_FAULT_CHANS_05_08         (PPS_STS + TM_FAULT_SEG + 0x006D)
#define PPS_HW_FAULT_CHANS_05_08_M       "Hardware fault from channels [5..8] (ltx/pps)"

#define PPS_HW_FAULT_CHANS_09_12         (PPS_STS + TM_FAULT_SEG + 0x006E)
#define PPS_HW_FAULT_CHANS_09_12_M       "Hardware fault from channels [9..12] (ltx/pps)"

#define PPS_HW_FAULT_CHANS_13_16         (PPS_STS + TM_FAULT_SEG + 0x006F)
#define PPS_HW_FAULT_CHANS_13_16_M       "Hardware fault from channels [13..16] (ltx/pps)"

#define PPS_HW_FAULT_CHANS_17_20         (PPS_STS + TM_FAULT_SEG + 0x0070)
#define PPS_HW_FAULT_CHANS_17_20_M       "Hardware fault from channels [17..20] (ltx/pps)"

#define PPS_HW_FAULT_CHANS_21_24         (PPS_STS + TM_FAULT_SEG + 0x0071)
#define PPS_HW_FAULT_CHANS_21_24_M       "Hardware fault from channels [21..24] (ltx/pps)"

#define PPS_HW_FAULT_CHANS_25_28         (PPS_STS + TM_FAULT_SEG + 0x0072)
#define PPS_HW_FAULT_CHANS_25_28_M       "Hardware fault from channels [25..28] (ltx/pps)"

#define PPS_HW_FAULT_CHANS_29_32         (PPS_STS + TM_FAULT_SEG + 0x0073)
#define PPS_HW_FAULT_CHANS_29_32_M       "Hardware fault from channels [29..32] (ltx/pps)"

#define PPS_RAW_MEASURE_DISABLED         (PPS_STS + TM_FAULT_SEG + 0x0074)
#define PPS_RAW_MEASURE_DISABLED_M       "Measure into short is disabled (ltx/pps)"

#define PPS_INDEXED_FOR_REQUIRES_PPS     (PPS_STS + TM_FAULT_SEG + 0x0075)
#define PPS_INDEXED_FOR_REQUIRES_PPS_M   "'indexed for' not supported for CPS (ltx/pps)"

#define PPS_GATE_ON_REQUIRED_FOR_SEQ     (PPS_STS + TM_FAULT_SEG + 0x0076)
#define PPS_GATE_ON_REQUIRED_FOR_SEQ_M   "Start sequence requires channels gated on (ltx/pps)"

#define PPS_REQUIRES_BASELINE_3          (PPS_STS + TM_FAULT_SEG + 0x0077)
#define PPS_REQUIRES_BASELINE_3_M        "Not supported - requires baseline 3 or better (ltx/pps)"

#define PPS_INVALID_STEP_SIZE            (PPS_STS + TM_FAULT_SEG + 0x0078)
#define PPS_INVALID_STEP_SIZE_M          "Invalid step size for power ramp (ltx/pps)"

#define PPS_INVALID_RAMP_SETUP           (PPS_STS + TM_FAULT_SEG + 0x0079)
#define PPS_INVALID_RAMP_SETUP_M         "Invalid setup for power ramp (ltx/pps)"

#define PPS_INVALID_ECPS_CHANNEL         (PPS_STS + TM_FAULT_SEG + 0x007A)
#define PPS_INVALID_ECPS_CHANNEL_M       "Invalid ECPS channel specified (ltx/pps)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define PPS_ILLEGAL_TIMER_PERIOD         (PPS_STS + TM_P_ALARM_SEG + 0x0001)
#define PPS_ILLEGAL_TIMER_PERIOD_M       "illegal timer period (ltx/pps)"

#define PPS_ILLEGAL_ALARM_STS_CODE       (PPS_STS + TM_P_ALARM_SEG + 0x0002)
#define PPS_ILLEGAL_ALARM_STS_CODE_M     "illegal alarm status code (ltx/pps)"

/* PPS driver defined permanent alarms */

#define PPS_PC_EEROM_CAL_LOAD_FAILED     (PPS_STS + TM_P_ALARM_SEG + 0x0003)
#define PPS_PC_EEROM_CAL_LOAD_FAILED_M   "Rail PS EEPROM Cal Factor read failed (ltx/pps)"

#define PPS_CHAN_ICLAMP_OUT_OF_RANGE     (PPS_STS + TM_P_ALARM_SEG + 0x0004)
#define PPS_CHAN_ICLAMP_OUT_OF_RANGE_M   "Channel clamp imax/imin value out of operating range (ltx/pps)"

#define PPS_CHAN_VCLAMP_OUT_OF_RANGE     (PPS_STS + TM_P_ALARM_SEG + 0x0005)
#define PPS_CHAN_VCLAMP_OUT_OF_RANGE_M   "Channel clamp vmax/vmin value out of operating range (ltx/pps)"

#define PPS_CHAN_FI_MAX_OUT_OF_RANGE     (PPS_STS + TM_P_ALARM_SEG + 0x0006)
#define PPS_CHAN_FI_MAX_OUT_OF_RANGE_M   "Channel fi max value out of operating range (ltx/pps)"

#define PPS_CHAN_FV_MAX_OUT_OF_RANGE     (PPS_STS + TM_P_ALARM_SEG + 0x0007)
#define PPS_CHAN_FV_MAX_OUT_OF_RANGE_M   "Channel fv max value out of operating range (ltx/pps)"

#define PPS_CHAN_MI_MAX_OUT_OF_RANGE     (PPS_STS + TM_P_ALARM_SEG + 0x0008)
#define PPS_CHAN_MI_MAX_OUT_OF_RANGE_M   "Channel meas i max value out of operating range (ltx/pps)"

#define PPS_CHAN_MS_MAX_OUT_OF_RANGE     (PPS_STS + TM_P_ALARM_SEG + 0x0009)
#define PPS_CHAN_MS_MAX_OUT_OF_RANGE_M   "Channel meas ms max value out of operating range (ltx/pps)"

#define PPS_CHAN_MV_MAX_OUT_OF_RANGE     (PPS_STS + TM_P_ALARM_SEG + 0x000A)
#define PPS_CHAN_MV_MAX_OUT_OF_RANGE_M   "Channel meas v max value out of operating range (ltx/pps)"

#define PPS_FI_OVERRANGE                 (PPS_STS + TM_P_ALARM_SEG + 0x000B)
#define PPS_FI_OVERRANGE_M               "Force value exceeds max chan I range (ltx/pps)"

#define PPS_FV_OVERRANGE                 (PPS_STS + TM_P_ALARM_SEG + 0x000C)
#define PPS_FV_OVERRANGE_M               "Force value exceeds max chan V range (ltx/pps)"

#define PPS_MEAS_AVE_DLY_TOO_SMALL       (PPS_STS + TM_P_ALARM_SEG + 0x000D)
#define PPS_MEAS_AVE_DLY_TOO_SMALL_M     "Channel meas average delay too small (ltx/pps)"

#define PPS_HA_EEROM_CAL_LOAD_FAILED     (PPS_STS + TM_P_ALARM_SEG + 0x000E)
#define PPS_HA_EEROM_CAL_LOAD_FAILED_M   "Head Amp EEPROM Cal Factor read failed (ltx/pps)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define PPS_NESTED_EVENTS                (PPS_STS + TM_T_ALARM_SEG + 0x0001)
#define PPS_NESTED_EVENTS_M              "nested events have occurred (ltx/pps)"

#define PPS_INTR_HANDLER_NOT_INIT        (PPS_STS + TM_T_ALARM_SEG + 0x0002)
#define PPS_INTR_HANDLER_NOT_INIT_M      "interrupt handler not initialized (ltx/pps)"

#define PPS_WATCHDOG_TIMEOUT             (PPS_STS + TM_T_ALARM_SEG + 0x0003)
#define PPS_WATCHDOG_TIMEOUT_M           "watchdog timer timed out (ltx/pps)"

#define PPS_MANY_USE_STATES              (PPS_STS + TM_T_ALARM_SEG + 0x0004)
#define PPS_MANY_USE_STATES_M            "stored states number exceeded half of total (ltx/pps)"

#define PPS_LARGE_USE_MEM                (PPS_STS + TM_T_ALARM_SEG + 0x0005)
#define PPS_LARGE_USE_MEM_M              "desired dynamic memory exceeded half of total (ltx/pps)"

/* PPS driver defined transient alarms */

#define PPS_HA_I_CLAMP_ALARM             (PPS_STS + TM_T_ALARM_SEG + 0x0006)
#define PPS_HA_I_CLAMP_ALARM_M           "Head amp current clamp (ltx/pps)"

#define PPS_HA_V_CLAMP_ALARM             (PPS_STS + TM_T_ALARM_SEG + 0x0007)
#define PPS_HA_V_CLAMP_ALARM_M           "Head amp Voltage clamp (ltx/pps)"

#define PPS_HA_HS_OPEN_KELVIN            (PPS_STS + TM_T_ALARM_SEG + 0x0008)
#define PPS_HA_HS_OPEN_KELVIN_M          "Head amp open HS Kelvin (ltx/pps)"

#define PPS_HA_LS_OPEN_KELVIN            (PPS_STS + TM_T_ALARM_SEG + 0x0009)
#define PPS_HA_LS_OPEN_KELVIN_M          "Head amp open LS Kelvin (ltx/pps)"

#define PPS_HA_TEMP_SHUTDOWN             (PPS_STS + TM_T_ALARM_SEG + 0x000A)
#define PPS_HA_TEMP_SHUTDOWN_M           "Head amp over temperature shutdown (ltx/pps)"

#define PPS_HA_INTERLOCK_OPEN            (PPS_STS + TM_T_ALARM_SEG + 0x000B)
#define PPS_HA_INTERLOCK_OPEN_M          "Interlock open detected (ltx/pps)"

#define PPS_HA_INVALID_SCM               (PPS_STS + TM_T_ALARM_SEG + 0x000C)
#define PPS_HA_INVALID_SCM_M             "Invalid SCM key detected (ltx/pps)"

#define PPS_PMPC_CTRL_CABLE_OPEN         (PPS_STS + TM_T_ALARM_SEG + 0x000D)
#define PPS_PMPC_CTRL_CABLE_OPEN_M       "Control cable to Rail PS open detected (ltx/pps)"

#define PPS_HA_TEMP_PWR_SHUTDOWN         (PPS_STS + TM_T_ALARM_SEG + 0x000E)
#define PPS_HA_TEMP_PWR_SHUTDOWN_M       "Head amp power shutdown (over temperature) (ltx/pps)"

#define PPS_PMPC_HA_CABLE_OPEN           (PPS_STS + TM_T_ALARM_SEG + 0x000F)
#define PPS_PMPC_HA_CABLE_OPEN_M         "Rail PS to head amp cable open detected (ltx/pps)"

#define PPS_PMPC_ID_EEPROM_RD_ERR        (PPS_STS + TM_T_ALARM_SEG + 0x0010)
#define PPS_PMPC_ID_EEPROM_RD_ERR_M      "Rail PS id eeprom read error (ltx/pps)"

#define PPS_PMPC_UNDER_VOLTAGE_FAULT     (PPS_STS + TM_T_ALARM_SEG + 0x0011)
#define PPS_PMPC_UNDER_VOLTAGE_FAULT_M   "Rail PS under Voltage fault detected (ltx/pps)"

#define PPS_PMPC_OVER_VOLTAGE_FAULT      (PPS_STS + TM_T_ALARM_SEG + 0x0012)
#define PPS_PMPC_OVER_VOLTAGE_FAULT_M    "Rail PS over Voltage fault detected (ltx/pps)"

#define PPS_PMPC_TEMP_SHUTDOWN           (PPS_STS + TM_T_ALARM_SEG + 0x0013)
#define PPS_PMPC_TEMP_SHUTDOWN_M         "Rail PS over temperature shutdown (ltx/pps)"

#define PPS_PMPC_OVER_GLOBAL_LIMIT       (PPS_STS + TM_T_ALARM_SEG + 0x0014)
#define PPS_PMPC_OVER_GLOBAL_LIMIT_M     "Rail PS global limit exceeded (ltx/pps)"

#define PPS_PMPC_LOW_ENERGY_FAULT        (PPS_STS + TM_T_ALARM_SEG + 0x0015)
#define PPS_PMPC_LOW_ENERGY_FAULT_M      "Rail PS low energy detected (ltx/pps)"

#define PPS_TH_POWER_OFF                 (PPS_STS + TM_T_ALARM_SEG + 0x0016)
#define PPS_TH_POWER_OFF_M               "Test Head Power is OFF (ltx/pps)"

#define PPS_SEQ_MEAS_OVERANGE            (PPS_STS + TM_T_ALARM_SEG + 0x0017)
#define PPS_SEQ_MEAS_OVERANGE_M          "Measurement ADC overranged (ltx/pps)"

#define PPS_SEQ_INDEXED_LVAR_EXCEEDED    (PPS_STS + TM_T_ALARM_SEG + 0x0018)
#define PPS_SEQ_INDEXED_LVAR_EXCEEDED_M  "Indexed lcl var depth exceeded in sequence (ltx/pps)"

#define PPS_SEQ_FIFO_FULL                (PPS_STS + TM_T_ALARM_SEG + 0x0019)
#define PPS_SEQ_FIFO_FULL_M              "Sequencer measurement data lost (ltx/pps)"

#define PPS_HA_IXT_CLAMP_ALARM           (PPS_STS + TM_T_ALARM_SEG + 0x001A)
#define PPS_HA_IXT_CLAMP_ALARM_M         "Head amp extended time Current clamp (ltx/pps)"

#define PPS_PC_EEROM_CAL_BOOT_FAILED     (PPS_STS + TM_T_ALARM_SEG + 0x001B)
#define PPS_PC_EEROM_CAL_BOOT_FAILED_M   "Reading Rail PS EEPROM Cal Factors failed, loading nominals (ltx/pps)"

#define PPS_HA_EEROM_CAL_BOOT_FAILED     (PPS_STS + TM_T_ALARM_SEG + 0x001C)
#define PPS_HA_EEROM_CAL_BOOT_FAILED_M   "Reading Head Amp EEPROM Cal Factors failed, loading nominals (ltx/pps)"

#define PPS_PC_EEROM_CAL_OBS_FAILED      (PPS_STS + TM_T_ALARM_SEG + 0x001D)
#define PPS_PC_EEROM_CAL_OBS_FAILED_M    "Rail PS EEPROM Cal Factors OBSOLETE, loading nominals (ltx/pps)"

#define PPS_HA_EEROM_CAL_OBS_FAILED      (PPS_STS + TM_T_ALARM_SEG + 0x001E)
#define PPS_HA_EEROM_CAL_OBS_FAILED_M    "Head Amp EEPROM Cal Factors OBSOLETE, loading nominals (ltx/pps)"

#define PPS_HW_ALARM                     (PPS_STS + TM_T_ALARM_SEG + 0x001F)
#define PPS_HW_ALARM_M                   "Hardware alarm interrupt received. Details unavailable when sequence is running (ltx/pps)"

#define PPS_UNSUPPORTED_FILTER           (PPS_STS + TM_T_ALARM_SEG + 0x0020)
#define PPS_UNSUPPORTED_FILTER_M         "Filter not supported by PPS below baseline 4 (ltx/pps)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define PPS_MAX_FAULT          0x007A
#define PPS_MAX_P_ALARM        0x000E
#define PPS_MAX_T_ALARM        0x0020

/* end_ignore */
