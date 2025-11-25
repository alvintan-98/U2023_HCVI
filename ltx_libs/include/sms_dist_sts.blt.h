/*
 * include/include/sms_dist_sts.blt.h -- Alarm and fault status codes for the SMS_DIST driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:28 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define SMS_DIST_BAD_EVENT               (SMS_DIST_STS + TM_FAULT_SEG + 0x0001)
#define SMS_DIST_BAD_EVENT_M             "bad event number (ltx/sms_dist)"

#define SMS_DIST_BAD_NORMAL_MODE         (SMS_DIST_STS + TM_FAULT_SEG + 0x0002)
#define SMS_DIST_BAD_NORMAL_MODE_M       "bad normal mode command (ltx/sms_dist)"

#define SMS_DIST_BAD_COMMAND             (SMS_DIST_STS + TM_FAULT_SEG + 0x0003)
#define SMS_DIST_BAD_COMMAND_M           "bad command mode command (ltx/sms_dist)"

#define SMS_DIST_BAD_COOKIE              (SMS_DIST_STS + TM_FAULT_SEG + 0x0004)
#define SMS_DIST_BAD_COOKIE_M            "bad cookie mode command (ltx/sms_dist)"

#define SMS_DIST_BAD_OPCODE_FOUND        (SMS_DIST_STS + TM_FAULT_SEG + 0x0005)
#define SMS_DIST_BAD_OPCODE_FOUND_M      "illegal operation requested (intern/sms_dist)"

#define SMS_DIST_BAD_HANDSHAKE           (SMS_DIST_STS + TM_FAULT_SEG + 0x0006)
#define SMS_DIST_BAD_HANDSHAKE_M         "bad tc-tm communication handshake (intern/sms_dist)"

#define SMS_DIST_PANIC                   (SMS_DIST_STS + TM_FAULT_SEG + 0x0007)
#define SMS_DIST_PANIC_M                 "software panic - oops (intern/sms_dist)"

#define SMS_DIST_BAD_BANK                (SMS_DIST_STS + TM_FAULT_SEG + 0x0008)
#define SMS_DIST_BAD_BANK_M              "illegal controller number (ltx/sms_dist)"

#define SMS_DIST_PM_EVENT_FAIL           (SMS_DIST_STS + TM_FAULT_SEG + 0x0009)
#define SMS_DIST_PM_EVENT_FAIL_M         "failed pm ram - event test (intern/sms_dist)"

#define SMS_DIST_BAD_LCL_VAR             (SMS_DIST_STS + TM_FAULT_SEG + 0x000A)
#define SMS_DIST_BAD_LCL_VAR_M           "illegal tm variable id (intern/sms_dist)"

#define SMS_DIST_BAD_LCL_LST             (SMS_DIST_STS + TM_FAULT_SEG + 0x000B)
#define SMS_DIST_BAD_LCL_LST_M           "illegal local list id (intern/sms_dist)"

#define SMS_DIST_BAD_STORED_STATE        (SMS_DIST_STS + TM_FAULT_SEG + 0x000C)
#define SMS_DIST_BAD_STORED_STATE_M      "illegal stored state id (intern/sms_dist)"

#define SMS_DIST_ALARMED_STATE           (SMS_DIST_STS + TM_FAULT_SEG + 0x000D)
#define SMS_DIST_ALARMED_STATE_M         "attempt to store a state with active alarms (ltx/sms_dist)"

#define SMS_DIST_BAD_ADDRESS             (SMS_DIST_STS + TM_FAULT_SEG + 0x000E)
#define SMS_DIST_BAD_ADDRESS_M           "illegal read or write address (intern/sms_dist)"

#define SMS_DIST_BAD_LIST2               (SMS_DIST_STS + TM_FAULT_SEG + 0x000F)
#define SMS_DIST_BAD_LIST2_M             "local list id too big (intern/sms_dist)"

#define SMS_DIST_ILLEGAL_TIMER_READ      (SMS_DIST_STS + TM_FAULT_SEG + 0x0010)
#define SMS_DIST_ILLEGAL_TIMER_READ_M    "timer must be stopped to be read (intern/sms_dist)"

#define SMS_DIST_OUT_OF_MEMORY           (SMS_DIST_STS + TM_FAULT_SEG + 0x0011)
#define SMS_DIST_OUT_OF_MEMORY_M         "out of allocatable processor memory (intern/sms_dist)"

#define SMS_DIST_BUS_ERROR               (SMS_DIST_STS + TM_FAULT_SEG + 0x0012)
#define SMS_DIST_BUS_ERROR_M             "Received a Processor BUS ERROR (ltx/sms_dist)"

#define SMS_DIST_ADR_ERROR               (SMS_DIST_STS + TM_FAULT_SEG + 0x0013)
#define SMS_DIST_ADR_ERROR_M             "Received a Processor ADDRESS ERROR (ltx/sms_dist)"

#define SMS_DIST_NO_ACTIVE_HEAD          (SMS_DIST_STS + TM_FAULT_SEG + 0x0014)
#define SMS_DIST_NO_ACTIVE_HEAD_M        "No active head received (ltx/sms_dist)"

#define SMS_DIST_BAD_USE_STATES          (SMS_DIST_STS + TM_FAULT_SEG + 0x0015)
#define SMS_DIST_BAD_USE_STATES_M        "Stored states number exceeded allowed total (ltx/sms_dist)"

#define SMS_DIST_BAD_USE_DYN_MEM         (SMS_DIST_STS + TM_FAULT_SEG + 0x0016)
#define SMS_DIST_BAD_USE_DYN_MEM_M       "Amount of dynamic memory exceeded allowed total (ltx/sms_dist)"

#define SMS_DIST_MATH_OVERFLOW           (SMS_DIST_STS + TM_FAULT_SEG + 0x0017)
#define SMS_DIST_MATH_OVERFLOW_M         "math overflow (intern/sms_dist)"

#define SMS_DIST_MATH_UNDERFLOW          (SMS_DIST_STS + TM_FAULT_SEG + 0x0018)
#define SMS_DIST_MATH_UNDERFLOW_M        "math underflow (intern/sms_dist)"

#define SMS_DIST_LOGIC_ERR               (SMS_DIST_STS + TM_FAULT_SEG + 0x0019)
#define SMS_DIST_LOGIC_ERR_M             "Error detected in driver's internal logic (intern/sms_dist)"

#define SMS_DIST_FAST_FFT_NO_SINE_TABLES (SMS_DIST_STS + TM_FAULT_SEG + 0x001A)
#define SMS_DIST_FAST_FFT_NO_SINE_TABLES_M "Optimized FFT routine requires sine table initialization (intern/sms_dist)"

#define SMS_DIST_FFT_BAD_LENGTH          (SMS_DIST_STS + TM_FAULT_SEG + 0x001B)
#define SMS_DIST_FFT_BAD_LENGTH_M        "FFT length must be a power of 2 (intern/sms_dist)"

#define SMS_DIST_BAD_HEAD_NUMBER         (SMS_DIST_STS + TM_FAULT_SEG + 0x001C)
#define SMS_DIST_BAD_HEAD_NUMBER_M       "The head number specified is not valid (ltx/sms_dist)"

#define SMS_DIST_BAD_IU_NAME             (SMS_DIST_STS + TM_FAULT_SEG + 0x001D)
#define SMS_DIST_BAD_IU_NAME_M           "The IU name specified is not valid (ltx/sms_dist)"

#define SMS_DIST_STRING_TOO_LONG         (SMS_DIST_STS + TM_FAULT_SEG + 0x001E)
#define SMS_DIST_STRING_TOO_LONG_M       "The string input is too long (ltx/sms_dist)"

#define SMS_DIST_BASELINE_OVERFLOW       (SMS_DIST_STS + TM_FAULT_SEG + 0x001F)
#define SMS_DIST_BASELINE_OVERFLOW_M     "This baseline entry exceeds baseline table memory (ltx/sms_dist)"

/* SMS_DIST driver defined faults */

#define SMS_DIST_SMS_NOT_PRESENT         (SMS_DIST_STS + TM_FAULT_SEG + 0x0020)
#define SMS_DIST_SMS_NOT_PRESENT_M       "SMS is required to execute this instruction (ltx/sms_dist)"

#define SMS_DIST_BAD_PM_LINE             (SMS_DIST_STS + TM_FAULT_SEG + 0x0021)
#define SMS_DIST_BAD_PM_LINE_M           "invalid PM line (ltx/sms_dist)"

#define SMS_DIST_CLK_OVERCONSTRAINT      (SMS_DIST_STS + TM_FAULT_SEG + 0x0022)
#define SMS_DIST_CLK_OVERCONSTRAINT_M    "unable to satisfy all clocking requirements (ltx/sms_dist)"

#define SMS_DIST_BAD_FREQ                (SMS_DIST_STS + TM_FAULT_SEG + 0x0023)
#define SMS_DIST_BAD_FREQ_M              "invalid sms local clock frequency (ltx/sms_dist)"

#define SMS_DIST_BAD_APK                 (SMS_DIST_STS + TM_FAULT_SEG + 0x0024)
#define SMS_DIST_BAD_APK_M               "bad data in action packet (internal ltx/sms_dist)"

#define SMS_DIST_UNKNOWN_REG             (SMS_DIST_STS + TM_FAULT_SEG + 0x0025)
#define SMS_DIST_UNKNOWN_REG_M           "unrecognized register name (ltx/sms_dist)"

#define SMS_DIST_TIMEOUT                 (SMS_DIST_STS + TM_FAULT_SEG + 0x0026)
#define SMS_DIST_TIMEOUT_M               "timeout waiting for SMS completion (ltx/sms_dist)"

#define SMS_DIST_INV_EXEC_FUNC           (SMS_DIST_STS + TM_FAULT_SEG + 0x0027)
#define SMS_DIST_INV_EXEC_FUNC_M         "ltx_function syntax error (ltx/sms_dist)"

#define SMS_DIST_NO_MASTER_CLKDIST       (SMS_DIST_STS + TM_FAULT_SEG + 0x0028)
#define SMS_DIST_NO_MASTER_CLKDIST_M     "master SMS clock distribution board not present"

#define SMS_DIST_BAD_SYNC_PORT           (SMS_DIST_STS + TM_FAULT_SEG + 0x0029)
#define SMS_DIST_BAD_SYNC_PORT_M         "invalid sync port number (ltx/sms_dist)"

#define SMS_DIST_INVALID_ACTION          (SMS_DIST_STS + TM_FAULT_SEG + 0x002A)
#define SMS_DIST_INVALID_ACTION_M        "invalid action number specified : valid range 1 - 8 (ltx/sms_dist)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define SMS_DIST_ILLEGAL_TIMER_PERIOD    (SMS_DIST_STS + TM_P_ALARM_SEG + 0x0001)
#define SMS_DIST_ILLEGAL_TIMER_PERIOD_M  "illegal timer period (ltx/sms_dist)"

#define SMS_DIST_ILLEGAL_ALARM_STS_CODE  (SMS_DIST_STS + TM_P_ALARM_SEG + 0x0002)
#define SMS_DIST_ILLEGAL_ALARM_STS_CODE_M "illegal alarm status code (ltx/sms_dist)"

/* SMS_DIST driver defined permanent alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define SMS_DIST_NESTED_EVENTS           (SMS_DIST_STS + TM_T_ALARM_SEG + 0x0001)
#define SMS_DIST_NESTED_EVENTS_M         "nested events have occurred (ltx/sms_dist)"

#define SMS_DIST_INTR_HANDLER_NOT_INIT   (SMS_DIST_STS + TM_T_ALARM_SEG + 0x0002)
#define SMS_DIST_INTR_HANDLER_NOT_INIT_M "interrupt handler not initialized (ltx/sms_dist)"

#define SMS_DIST_WATCHDOG_TIMEOUT        (SMS_DIST_STS + TM_T_ALARM_SEG + 0x0003)
#define SMS_DIST_WATCHDOG_TIMEOUT_M      "watchdog timer timed out (ltx/sms_dist)"

#define SMS_DIST_MANY_USE_STATES         (SMS_DIST_STS + TM_T_ALARM_SEG + 0x0004)
#define SMS_DIST_MANY_USE_STATES_M       "stored states number exceeded half of total (ltx/sms_dist)"

#define SMS_DIST_LARGE_USE_MEM           (SMS_DIST_STS + TM_T_ALARM_SEG + 0x0005)
#define SMS_DIST_LARGE_USE_MEM_M         "desired dynamic memory exceeded half of total (ltx/sms_dist)"

/* SMS_DIST driver defined transient alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define SMS_DIST_MAX_FAULT          0x002A
#define SMS_DIST_MAX_P_ALARM        0x0002
#define SMS_DIST_MAX_T_ALARM        0x0005

/* end_ignore */
