/*
 * include/include/sms_sts.blt.h -- Alarm and fault status codes for the SMS driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:29 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define SMS_BAD_EVENT                    (SMS_STS + TM_FAULT_SEG + 0x0001)
#define SMS_BAD_EVENT_M                  "bad event number (ltx/sms)"

#define SMS_BAD_NORMAL_MODE              (SMS_STS + TM_FAULT_SEG + 0x0002)
#define SMS_BAD_NORMAL_MODE_M            "bad normal mode command (ltx/sms)"

#define SMS_BAD_COMMAND                  (SMS_STS + TM_FAULT_SEG + 0x0003)
#define SMS_BAD_COMMAND_M                "bad command mode command (ltx/sms)"

#define SMS_BAD_COOKIE                   (SMS_STS + TM_FAULT_SEG + 0x0004)
#define SMS_BAD_COOKIE_M                 "bad cookie mode command (ltx/sms)"

#define SMS_BAD_OPCODE_FOUND             (SMS_STS + TM_FAULT_SEG + 0x0005)
#define SMS_BAD_OPCODE_FOUND_M           "illegal operation requested (intern/sms)"

#define SMS_BAD_HANDSHAKE                (SMS_STS + TM_FAULT_SEG + 0x0006)
#define SMS_BAD_HANDSHAKE_M              "bad tc-tm communication handshake (intern/sms)"

#define SMS_PANIC                        (SMS_STS + TM_FAULT_SEG + 0x0007)
#define SMS_PANIC_M                      "software panic - oops (intern/sms)"

#define SMS_BAD_BANK                     (SMS_STS + TM_FAULT_SEG + 0x0008)
#define SMS_BAD_BANK_M                   "illegal controller number (ltx/sms)"

#define SMS_PM_EVENT_FAIL                (SMS_STS + TM_FAULT_SEG + 0x0009)
#define SMS_PM_EVENT_FAIL_M              "failed pm ram - event test (intern/sms)"

#define SMS_BAD_LCL_VAR                  (SMS_STS + TM_FAULT_SEG + 0x000A)
#define SMS_BAD_LCL_VAR_M                "illegal tm variable id (intern/sms)"

#define SMS_BAD_LCL_LST                  (SMS_STS + TM_FAULT_SEG + 0x000B)
#define SMS_BAD_LCL_LST_M                "illegal local list id (intern/sms)"

#define SMS_BAD_STORED_STATE             (SMS_STS + TM_FAULT_SEG + 0x000C)
#define SMS_BAD_STORED_STATE_M           "illegal stored state id (intern/sms)"

#define SMS_ALARMED_STATE                (SMS_STS + TM_FAULT_SEG + 0x000D)
#define SMS_ALARMED_STATE_M              "attempt to store a state with active alarms (ltx/sms)"

#define SMS_BAD_ADDRESS                  (SMS_STS + TM_FAULT_SEG + 0x000E)
#define SMS_BAD_ADDRESS_M                "illegal read or write address (intern/sms)"

#define SMS_BAD_LIST2                    (SMS_STS + TM_FAULT_SEG + 0x000F)
#define SMS_BAD_LIST2_M                  "local list id too big (intern/sms)"

#define SMS_ILLEGAL_TIMER_READ           (SMS_STS + TM_FAULT_SEG + 0x0010)
#define SMS_ILLEGAL_TIMER_READ_M         "timer must be stopped to be read (intern/sms)"

#define SMS_OUT_OF_MEMORY                (SMS_STS + TM_FAULT_SEG + 0x0011)
#define SMS_OUT_OF_MEMORY_M              "out of allocatable processor memory (intern/sms)"

#define SMS_BUS_ERROR                    (SMS_STS + TM_FAULT_SEG + 0x0012)
#define SMS_BUS_ERROR_M                  "Received a Processor BUS ERROR (ltx/sms)"

#define SMS_ADR_ERROR                    (SMS_STS + TM_FAULT_SEG + 0x0013)
#define SMS_ADR_ERROR_M                  "Received a Processor ADDRESS ERROR (ltx/sms)"

#define SMS_NO_ACTIVE_HEAD               (SMS_STS + TM_FAULT_SEG + 0x0014)
#define SMS_NO_ACTIVE_HEAD_M             "No active head received (ltx/sms)"

#define SMS_BAD_USE_STATES               (SMS_STS + TM_FAULT_SEG + 0x0015)
#define SMS_BAD_USE_STATES_M             "Stored states number exceeded allowed total (ltx/sms)"

#define SMS_BAD_USE_DYN_MEM              (SMS_STS + TM_FAULT_SEG + 0x0016)
#define SMS_BAD_USE_DYN_MEM_M            "Amount of dynamic memory exceeded allowed total (ltx/sms)"

#define SMS_MATH_OVERFLOW                (SMS_STS + TM_FAULT_SEG + 0x0017)
#define SMS_MATH_OVERFLOW_M              "math overflow (intern/sms)"

#define SMS_MATH_UNDERFLOW               (SMS_STS + TM_FAULT_SEG + 0x0018)
#define SMS_MATH_UNDERFLOW_M             "math underflow (intern/sms)"

#define SMS_LOGIC_ERR                    (SMS_STS + TM_FAULT_SEG + 0x0019)
#define SMS_LOGIC_ERR_M                  "Error detected in driver's internal logic (intern/sms)"

#define SMS_FAST_FFT_NO_SINE_TABLES      (SMS_STS + TM_FAULT_SEG + 0x001A)
#define SMS_FAST_FFT_NO_SINE_TABLES_M    "Optimized FFT routine requires sine table initialization (intern/sms)"

#define SMS_FFT_BAD_LENGTH               (SMS_STS + TM_FAULT_SEG + 0x001B)
#define SMS_FFT_BAD_LENGTH_M             "FFT length must be a power of 2 (intern/sms)"

#define SMS_BAD_HEAD_NUMBER              (SMS_STS + TM_FAULT_SEG + 0x001C)
#define SMS_BAD_HEAD_NUMBER_M            "The head number specified is not valid (ltx/sms)"

#define SMS_BAD_IU_NAME                  (SMS_STS + TM_FAULT_SEG + 0x001D)
#define SMS_BAD_IU_NAME_M                "The IU name specified is not valid (ltx/sms)"

#define SMS_STRING_TOO_LONG              (SMS_STS + TM_FAULT_SEG + 0x001E)
#define SMS_STRING_TOO_LONG_M            "The string input is too long (ltx/sms)"

#define SMS_BASELINE_OVERFLOW            (SMS_STS + TM_FAULT_SEG + 0x001F)
#define SMS_BASELINE_OVERFLOW_M          "This baseline entry exceeds baseline table memory (ltx/sms)"

/* SMS driver defined faults */

#define SMS_UNKNOWN_CALC                 (SMS_STS + TM_FAULT_SEG + 0x0020)
#define SMS_UNKNOWN_CALC_M               "unrecognized calc name (ltx/sms)"

#define SMS_INV_EXEC_FUNC                (SMS_STS + TM_FAULT_SEG + 0x0021)
#define SMS_INV_EXEC_FUNC_M              "ltx_function syntax error (ltx/sms)"

#define SMS_OUT_OF_MEM                   (SMS_STS + TM_FAULT_SEG + 0x0022)
#define SMS_OUT_OF_MEM_M                 "not enough memory for requested operation (ltx/sms)"

#define SMS_VAR_EXISTS                   (SMS_STS + TM_FAULT_SEG + 0x0023)
#define SMS_VAR_EXISTS_M                 "variable already exists (ltx/sms)"

#define SMS_UNKNOWN_VAR                  (SMS_STS + TM_FAULT_SEG + 0x0024)
#define SMS_UNKNOWN_VAR_M                "unrecognized variable name (ltx/sms)"

#define SMS_SMALL_ARRAY                  (SMS_STS + TM_FAULT_SEG + 0x0025)
#define SMS_SMALL_ARRAY_M                "destination array too small to hold all data (ltx/sms)"

#define SMS_BAD_VAR_NAME                 (SMS_STS + TM_FAULT_SEG + 0x0026)
#define SMS_BAD_VAR_NAME_M               "invalid variable name (ltx/sms)"

#define SMS_BAD_MOD_NAME                 (SMS_STS + TM_FAULT_SEG + 0x0027)
#define SMS_BAD_MOD_NAME_M               "invalid module name (ltx/sms)"

#define SMS_ALREADY_BEGAN                (SMS_STS + TM_FAULT_SEG + 0x0028)
#define SMS_ALREADY_BEGAN_M              "already creating new module (ltx/sms)"

#define SMS_BEGIN_REQD                   (SMS_STS + TM_FAULT_SEG + 0x0029)
#define SMS_BEGIN_REQD_M                 "begin stmt required before module can be added (ltx/sms)"

#define SMS_UNKNOWN_PAT                  (SMS_STS + TM_FAULT_SEG + 0x002A)
#define SMS_UNKNOWN_PAT_M                "unrecognized pattern name (ltx/sms)"

#define SMS_BAD_APK                      (SMS_STS + TM_FAULT_SEG + 0x002B)
#define SMS_BAD_APK_M                    "bad data in action packet (internal ltx/sms)"

#define SMS_NO_SELECT                    (SMS_STS + TM_FAULT_SEG + 0x002C)
#define SMS_NO_SELECT_M                  "unable to prepare because no waveforms are selected (ltx/sms)"

#define SMS_UNKNOWN_REG                  (SMS_STS + TM_FAULT_SEG + 0x002D)
#define SMS_UNKNOWN_REG_M                "unrecognized register name (ltx/sms)"

#define SMS_COMPILER_ERR                 (SMS_STS + TM_FAULT_SEG + 0x002E)
#define SMS_COMPILER_ERR_M               "error detected by pattern compiler - see status page (ltx/sms)"

#define SMS_COMP_API_ERR                 (SMS_STS + TM_FAULT_SEG + 0x002F)
#define SMS_COMP_API_ERR_M               "error during pattern operation - see status page (ltx/sms)"

#define SMS_SRC_CLK_OVERCONSTRAINT       (SMS_STS + TM_FAULT_SEG + 0x0030)
#define SMS_SRC_CLK_OVERCONSTRAINT_M     "unable to satisfy src clocking requirements (ltx/sms)"

#define SMS_MSR_CLK_OVERCONSTRAINT       (SMS_STS + TM_FAULT_SEG + 0x0031)
#define SMS_MSR_CLK_OVERCONSTRAINT_M     "unable to satisfy msr clocking requirements (ltx/sms)"

#define SMS_BAD_SRC_CLK                  (SMS_STS + TM_FAULT_SEG + 0x0032)
#define SMS_BAD_SRC_CLK_M                "bad source clock selection (ltx/sms)"

#define SMS_BAD_MSR_CLK                  (SMS_STS + TM_FAULT_SEG + 0x0033)
#define SMS_BAD_MSR_CLK_M                "bad measure clock selection (ltx/sms)"

#define SMS_MSR_UNPREPARED               (SMS_STS + TM_FAULT_SEG + 0x0034)
#define SMS_MSR_UNPREPARED_M             "no measure pattern is currently prepared (ltx/sms)"

#define SMS_SRC_UNPREPARED               (SMS_STS + TM_FAULT_SEG + 0x0035)
#define SMS_SRC_UNPREPARED_M             "no source pattern is currently prepared (ltx/sms)"

#define SMS_DATA_UNAVAIL                 (SMS_STS + TM_FAULT_SEG + 0x0036)
#define SMS_DATA_UNAVAIL_M               "measurement data not available (ltx/sms)"

#define SMS_INVALID_FORCED_V             (SMS_STS + TM_FAULT_SEG + 0x0037)
#define SMS_INVALID_FORCED_V_M           "invalid forced voltage specified (ltx/sms)"

#define SMS_INVALID_SRC_CMODE            (SMS_STS + TM_FAULT_SEG + 0x0038)
#define SMS_INVALID_SRC_CMODE_M          "invalid source common mode offset specified (ltx/sms)"

#define SMS_INVALID_MSR_CMODE            (SMS_STS + TM_FAULT_SEG + 0x0039)
#define SMS_INVALID_MSR_CMODE_M          "invalid measure common mode offset specified (ltx/sms)"

#define SMS_INVALID_ATTEN_VAL            (SMS_STS + TM_FAULT_SEG + 0x003A)
#define SMS_INVALID_ATTEN_VAL_M          "invalid source attenuation specified (ltx/sms)"

#define SMS_FAILED_FLASH_ACCESS          (SMS_STS + TM_FAULT_SEG + 0x003B)
#define SMS_FAILED_FLASH_ACCESS_M        "write to analog board flash memory failed (ltx/sms)"

#define SMS_NOT_APPLICABLE_TO_HS         (SMS_STS + TM_FAULT_SEG + 0x003C)
#define SMS_NOT_APPLICABLE_TO_HS_M       "requested action not applicable to HS hardware (ltx/sms)"

#define SMS_NOT_APPLICABLE_TO_HR         (SMS_STS + TM_FAULT_SEG + 0x003D)
#define SMS_NOT_APPLICABLE_TO_HR_M       "requested action not applicable to HR hardware (ltx/sms)"

#define SMS_BAD_CHAN_LIST                (SMS_STS + TM_FAULT_SEG + 0x003E)
#define SMS_BAD_CHAN_LIST_M              "channel list to small for number of pins (internal ltx/sms)"

#define SMS_ILLEGAL_PAT                  (SMS_STS + TM_FAULT_SEG + 0x003F)
#define SMS_ILLEGAL_PAT_M                "pattern selected not allowed (ltx/sms)"

#define SMS_UNKNOWN_LABEL                (SMS_STS + TM_FAULT_SEG + 0x0040)
#define SMS_UNKNOWN_LABEL_M              "label not found in current pattern (ltx/sms)"

#define SMS_VAR_NAME_MISSING             (SMS_STS + TM_FAULT_SEG + 0x0041)
#define SMS_VAR_NAME_MISSING_M           "variable name missing (ltx/sms)"

#define SMS_MOD_NOT_FOUND                (SMS_STS + TM_FAULT_SEG + 0x0042)
#define SMS_MOD_NOT_FOUND_M              "module name has not been found (ltx/sms)"

#define SMS_VAR_NOT_FOUND                (SMS_STS + TM_FAULT_SEG + 0x0043)
#define SMS_VAR_NOT_FOUND_M              "variable has not been found (ltx/sms)"

#define SMS_INVALID_DATA_TYPE            (SMS_STS + TM_FAULT_SEG + 0x0044)
#define SMS_INVALID_DATA_TYPE_M          "invalid data type (ltx/sms)"

#define SMS_BAD_COMMAND_SYNTAX           (SMS_STS + TM_FAULT_SEG + 0x0045)
#define SMS_BAD_COMMAND_SYNTAX_M         "bad command syntax (ltx/sms)"

#define SMS_BAD_FIRST_IDX                (SMS_STS + TM_FAULT_SEG + 0x0046)
#define SMS_BAD_FIRST_IDX_M              "bad first index (ltx/sms)"

#define SMS_FIRST_IDX_OUT_BOUNDS         (SMS_STS + TM_FAULT_SEG + 0x0047)
#define SMS_FIRST_IDX_OUT_BOUNDS_M       "first index out of bounds (ltx/sms)"

#define SMS_BAD_SECOND_IDX               (SMS_STS + TM_FAULT_SEG + 0x0048)
#define SMS_BAD_SECOND_IDX_M             "bad second index (ltx/sms)"

#define SMS_SECOND_IDX_OUT_BOUNDS        (SMS_STS + TM_FAULT_SEG + 0x0049)
#define SMS_SECOND_IDX_OUT_BOUNDS_M      "second index out of bounds (ltx/sms)"

#define SMS_R_BRACKET_EXPECTED           (SMS_STS + TM_FAULT_SEG + 0x004A)
#define SMS_R_BRACKET_EXPECTED_M         "right bracket ']' expected (ltx/sms)"

#define SMS_MATH_BAD_FP_OPER             (SMS_STS + TM_FAULT_SEG + 0x004B)
#define SMS_MATH_BAD_FP_OPER_M           "FPU floating-point operand error (ltx/ppc603)"

#define SMS_MATH_DIV_BY_ZERO             (SMS_STS + TM_FAULT_SEG + 0x004C)
#define SMS_MATH_DIV_BY_ZERO_M           "FPU divide by zero detected (ltx/ppc603)"

#define SMS_OTHER_PROG_EXCEPT            (SMS_STS + TM_FAULT_SEG + 0x004D)
#define SMS_OTHER_PROG_EXCEPT_M          "PPC Program exception detected (ltx/ppc603)"

#define SMS_ANY_OTHER_EXCEPT             (SMS_STS + TM_FAULT_SEG + 0x004E)
#define SMS_ANY_OTHER_EXCEPT_M           "PPC Usupported Exception (ltx/ppc603)"

#define SMS_SIM_SIG_RCVD                 (SMS_STS + TM_FAULT_SEG + 0x004F)
#define SMS_SIM_SIG_RCVD_M               "internal error - simulator has been terminated (ltx/sms)"

#define SMS_RUNTIME_SEQ_ERROR            (SMS_STS + TM_FAULT_SEG + 0x0050)
#define SMS_RUNTIME_SEQ_ERROR_M          "sequence run-time error detected (ltx/sms)"

#define SMS_HS_TH_INVALID_MSR            (SMS_STS + TM_FAULT_SEG + 0x0051)
#define SMS_HS_TH_INVALID_MSR_M          "invalid Measure - Out of range for the Sampler (ltx/sms)"

#define SMS_HS_TH_INVALID_SRC            (SMS_STS + TM_FAULT_SEG + 0x0052)
#define SMS_HS_TH_INVALID_SRC_M          "invalid Source - Out of range for the Sampler (ltx/sms)"

#define SMS_INVALID_LABEL                (SMS_STS + TM_FAULT_SEG + 0x0053)
#define SMS_INVALID_LABEL_M              "invalid or incorrectly formatted label specified (ltx/sms)"

#define SMS_MS_NEEDS_PINS                (SMS_STS + TM_FAULT_SEG + 0x0054)
#define SMS_MS_NEEDS_PINS_M              "multisite date requires a pin/pin list channel argument (ltx/sms)"

#define SMS_INVALID_ACTION_LINE          (SMS_STS + TM_FAULT_SEG + 0x0055)
#define SMS_INVALID_ACTION_LINE_M        "invalid action line specified : valid range 1 - 8 (ltx/sms)"

#define SMS_MISMATCHED_DATA_TYPE         (SMS_STS + TM_FAULT_SEG + 0x0056)
#define SMS_MISMATCHED_DATA_TYPE_M       "wrong data type for this variable (ltx/sms)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define SMS_ILLEGAL_TIMER_PERIOD         (SMS_STS + TM_P_ALARM_SEG + 0x0001)
#define SMS_ILLEGAL_TIMER_PERIOD_M       "illegal timer period (ltx/sms)"

#define SMS_ILLEGAL_ALARM_STS_CODE       (SMS_STS + TM_P_ALARM_SEG + 0x0002)
#define SMS_ILLEGAL_ALARM_STS_CODE_M     "illegal alarm status code (ltx/sms)"

/* SMS driver defined permanent alarms */

#define SMS_VOLTAGE_OUT_OF_RANGE         (SMS_STS + TM_P_ALARM_SEG + 0x0003)
#define SMS_VOLTAGE_OUT_OF_RANGE_M       "force voltage out of operating range (ltx/sms)"

#define SMS_ATTEN_OUT_OF_RANGE           (SMS_STS + TM_P_ALARM_SEG + 0x0004)
#define SMS_ATTEN_OUT_OF_RANGE_M         "source attenuator out of operating range (ltx/sms)"

#define SMS_SRC_CMODE_OUT_OF_RANGE       (SMS_STS + TM_P_ALARM_SEG + 0x0005)
#define SMS_SRC_CMODE_OUT_OF_RANGE_M     "common mode out of operating range (ltx/sms)"

#define SMS_MEAS_CMODE_OUT_OF_RANGE      (SMS_STS + TM_P_ALARM_SEG + 0x0006)
#define SMS_MEAS_CMODE_OUT_OF_RANGE_M    "common mode out of operating range (ltx/sms)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define SMS_NESTED_EVENTS                (SMS_STS + TM_T_ALARM_SEG + 0x0001)
#define SMS_NESTED_EVENTS_M              "nested events have occurred (ltx/sms)"

#define SMS_INTR_HANDLER_NOT_INIT        (SMS_STS + TM_T_ALARM_SEG + 0x0002)
#define SMS_INTR_HANDLER_NOT_INIT_M      "interrupt handler not initialized (ltx/sms)"

#define SMS_WATCHDOG_TIMEOUT             (SMS_STS + TM_T_ALARM_SEG + 0x0003)
#define SMS_WATCHDOG_TIMEOUT_M           "watchdog timer timed out (ltx/sms)"

#define SMS_MANY_USE_STATES              (SMS_STS + TM_T_ALARM_SEG + 0x0004)
#define SMS_MANY_USE_STATES_M            "stored states number exceeded half of total (ltx/sms)"

#define SMS_LARGE_USE_MEM                (SMS_STS + TM_T_ALARM_SEG + 0x0005)
#define SMS_LARGE_USE_MEM_M              "desired dynamic memory exceeded half of total (ltx/sms)"

/* SMS driver defined transient alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define SMS_MAX_FAULT          0x0056
#define SMS_MAX_P_ALARM        0x0006
#define SMS_MAX_T_ALARM        0x0005

/* end_ignore */
