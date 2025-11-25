/*
 * include/include/cbits_sts.blt.h -- Alarm and fault status codes for the CBITS driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:14 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define CBITS_BAD_EVENT                  (CBITS_STS + TM_FAULT_SEG + 0x0001)
#define CBITS_BAD_EVENT_M                "bad event number (ltx/cbits)"

#define CBITS_BAD_NORMAL_MODE            (CBITS_STS + TM_FAULT_SEG + 0x0002)
#define CBITS_BAD_NORMAL_MODE_M          "bad normal mode command (ltx/cbits)"

#define CBITS_BAD_COMMAND                (CBITS_STS + TM_FAULT_SEG + 0x0003)
#define CBITS_BAD_COMMAND_M              "bad command mode command (ltx/cbits)"

#define CBITS_BAD_COOKIE                 (CBITS_STS + TM_FAULT_SEG + 0x0004)
#define CBITS_BAD_COOKIE_M               "bad cookie mode command (ltx/cbits)"

#define CBITS_BAD_OPCODE_FOUND           (CBITS_STS + TM_FAULT_SEG + 0x0005)
#define CBITS_BAD_OPCODE_FOUND_M         "illegal operation requested (intern/cbits)"

#define CBITS_BAD_HANDSHAKE              (CBITS_STS + TM_FAULT_SEG + 0x0006)
#define CBITS_BAD_HANDSHAKE_M            "bad tc-tm communication handshake (intern/cbits)"

#define CBITS_PANIC                      (CBITS_STS + TM_FAULT_SEG + 0x0007)
#define CBITS_PANIC_M                    "software panic - oops (intern/cbits)"

#define CBITS_BAD_BANK                   (CBITS_STS + TM_FAULT_SEG + 0x0008)
#define CBITS_BAD_BANK_M                 "illegal controller number (ltx/cbits)"

#define CBITS_PM_EVENT_FAIL              (CBITS_STS + TM_FAULT_SEG + 0x0009)
#define CBITS_PM_EVENT_FAIL_M            "failed pm ram - event test (intern/cbits)"

#define CBITS_BAD_LCL_VAR                (CBITS_STS + TM_FAULT_SEG + 0x000A)
#define CBITS_BAD_LCL_VAR_M              "illegal tm variable id (intern/cbits)"

#define CBITS_BAD_LCL_LST                (CBITS_STS + TM_FAULT_SEG + 0x000B)
#define CBITS_BAD_LCL_LST_M              "illegal local list id (intern/cbits)"

#define CBITS_BAD_STORED_STATE           (CBITS_STS + TM_FAULT_SEG + 0x000C)
#define CBITS_BAD_STORED_STATE_M         "illegal stored state id (intern/cbits)"

#define CBITS_ALARMED_STATE              (CBITS_STS + TM_FAULT_SEG + 0x000D)
#define CBITS_ALARMED_STATE_M            "attempt to store a state with active alarms (ltx/cbits)"

#define CBITS_BAD_ADDRESS                (CBITS_STS + TM_FAULT_SEG + 0x000E)
#define CBITS_BAD_ADDRESS_M              "illegal read or write address (intern/cbits)"

#define CBITS_BAD_LIST2                  (CBITS_STS + TM_FAULT_SEG + 0x000F)
#define CBITS_BAD_LIST2_M                "local list id too big (intern/cbits)"

#define CBITS_ILLEGAL_TIMER_READ         (CBITS_STS + TM_FAULT_SEG + 0x0010)
#define CBITS_ILLEGAL_TIMER_READ_M       "timer must be stopped to be read (intern/cbits)"

#define CBITS_OUT_OF_MEMORY              (CBITS_STS + TM_FAULT_SEG + 0x0011)
#define CBITS_OUT_OF_MEMORY_M            "out of allocatable processor memory (intern/cbits)"

#define CBITS_BUS_ERROR                  (CBITS_STS + TM_FAULT_SEG + 0x0012)
#define CBITS_BUS_ERROR_M                "Received a Processor BUS ERROR (ltx/cbits)"

#define CBITS_ADR_ERROR                  (CBITS_STS + TM_FAULT_SEG + 0x0013)
#define CBITS_ADR_ERROR_M                "Received a Processor ADDRESS ERROR (ltx/cbits)"

#define CBITS_NO_ACTIVE_HEAD             (CBITS_STS + TM_FAULT_SEG + 0x0014)
#define CBITS_NO_ACTIVE_HEAD_M           "No active head received (ltx/cbits)"

#define CBITS_BAD_USE_STATES             (CBITS_STS + TM_FAULT_SEG + 0x0015)
#define CBITS_BAD_USE_STATES_M           "Stored states number exceeded allowed total (ltx/cbits)"

#define CBITS_BAD_USE_DYN_MEM            (CBITS_STS + TM_FAULT_SEG + 0x0016)
#define CBITS_BAD_USE_DYN_MEM_M          "Amount of dynamic memory exceeded allowed total (ltx/cbits)"

#define CBITS_MATH_OVERFLOW              (CBITS_STS + TM_FAULT_SEG + 0x0017)
#define CBITS_MATH_OVERFLOW_M            "math overflow (intern/cbits)"

#define CBITS_MATH_UNDERFLOW             (CBITS_STS + TM_FAULT_SEG + 0x0018)
#define CBITS_MATH_UNDERFLOW_M           "math underflow (intern/cbits)"

#define CBITS_LOGIC_ERR                  (CBITS_STS + TM_FAULT_SEG + 0x0019)
#define CBITS_LOGIC_ERR_M                "Error detected in driver's internal logic (intern/cbits)"

#define CBITS_FAST_FFT_NO_SINE_TABLES    (CBITS_STS + TM_FAULT_SEG + 0x001A)
#define CBITS_FAST_FFT_NO_SINE_TABLES_M  "Optimized FFT routine requires sine table initialization (intern/cbits)"

#define CBITS_FFT_BAD_LENGTH             (CBITS_STS + TM_FAULT_SEG + 0x001B)
#define CBITS_FFT_BAD_LENGTH_M           "FFT length must be a power of 2 (intern/cbits)"

#define CBITS_BAD_HEAD_NUMBER            (CBITS_STS + TM_FAULT_SEG + 0x001C)
#define CBITS_BAD_HEAD_NUMBER_M          "The head number specified is not valid (ltx/cbits)"

#define CBITS_BAD_IU_NAME                (CBITS_STS + TM_FAULT_SEG + 0x001D)
#define CBITS_BAD_IU_NAME_M              "The IU name specified is not valid (ltx/cbits)"

#define CBITS_STRING_TOO_LONG            (CBITS_STS + TM_FAULT_SEG + 0x001E)
#define CBITS_STRING_TOO_LONG_M          "The string input is too long (ltx/cbits)"

#define CBITS_BASELINE_OVERFLOW          (CBITS_STS + TM_FAULT_SEG + 0x001F)
#define CBITS_BASELINE_OVERFLOW_M        "This baseline entry exceeds baseline table memory (ltx/cbits)"

/* CBITS driver defined faults */

#define CBITS_BAD_DATA_FLAG              (CBITS_STS + TM_FAULT_SEG + 0x0020)
#define CBITS_BAD_DATA_FLAG_M            "bad data flag in action packet (intl ltx/cbits)"

#define CBITS_BAD_BIT_IN_LIST            (CBITS_STS + TM_FAULT_SEG + 0x0021)
#define CBITS_BAD_BIT_IN_LIST_M          "illegal cbits indicated in list (ltx/cbits)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define CBITS_ILLEGAL_TIMER_PERIOD       (CBITS_STS + TM_P_ALARM_SEG + 0x0001)
#define CBITS_ILLEGAL_TIMER_PERIOD_M     "illegal timer period (ltx/cbits)"

#define CBITS_ILLEGAL_ALARM_STS_CODE     (CBITS_STS + TM_P_ALARM_SEG + 0x0002)
#define CBITS_ILLEGAL_ALARM_STS_CODE_M   "illegal alarm status code (ltx/cbits)"

/* CBITS driver defined permanent alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define CBITS_NESTED_EVENTS              (CBITS_STS + TM_T_ALARM_SEG + 0x0001)
#define CBITS_NESTED_EVENTS_M            "nested events have occurred (ltx/cbits)"

#define CBITS_INTR_HANDLER_NOT_INIT      (CBITS_STS + TM_T_ALARM_SEG + 0x0002)
#define CBITS_INTR_HANDLER_NOT_INIT_M    "interrupt handler not initialized (ltx/cbits)"

#define CBITS_WATCHDOG_TIMEOUT           (CBITS_STS + TM_T_ALARM_SEG + 0x0003)
#define CBITS_WATCHDOG_TIMEOUT_M         "watchdog timer timed out (ltx/cbits)"

#define CBITS_MANY_USE_STATES            (CBITS_STS + TM_T_ALARM_SEG + 0x0004)
#define CBITS_MANY_USE_STATES_M          "stored states number exceeded half of total (ltx/cbits)"

#define CBITS_LARGE_USE_MEM              (CBITS_STS + TM_T_ALARM_SEG + 0x0005)
#define CBITS_LARGE_USE_MEM_M            "desired dynamic memory exceeded half of total (ltx/cbits)"

/* CBITS driver defined transient alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define CBITS_MAX_FAULT          0x0021
#define CBITS_MAX_P_ALARM        0x0002
#define CBITS_MAX_T_ALARM        0x0005

/* end_ignore */
