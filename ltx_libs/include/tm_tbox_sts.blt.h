/*
 * include/include/tm_tbox_sts.blt.h -- Alarm and fault status codes for the tm tbox
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:31 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define TM_BAD_EVENT                     (TM_FAULT_SEG + 0x0001)
#define TM_BAD_EVENT_M                   "bad event number (ltx/tm)"

#define TM_BAD_NORMAL_MODE               (TM_FAULT_SEG + 0x0002)
#define TM_BAD_NORMAL_MODE_M             "bad normal mode command (ltx/tm)"

#define TM_BAD_COMMAND                   (TM_FAULT_SEG + 0x0003)
#define TM_BAD_COMMAND_M                 "bad command mode command (ltx/tm)"

#define TM_BAD_COOKIE                    (TM_FAULT_SEG + 0x0004)
#define TM_BAD_COOKIE_M                  "bad cookie mode command (ltx/tm)"

#define TM_BAD_OPCODE_FOUND              (TM_FAULT_SEG + 0x0005)
#define TM_BAD_OPCODE_FOUND_M            "illegal operation requested (intern/tm)"

#define TM_BAD_HANDSHAKE                 (TM_FAULT_SEG + 0x0006)
#define TM_BAD_HANDSHAKE_M               "bad tc-tm communication handshake (intern/tm)"

#define TM_PANIC                         (TM_FAULT_SEG + 0x0007)
#define TM_PANIC_M                       "software panic - oops (intern/tm)"

#define TM_BAD_BANK                      (TM_FAULT_SEG + 0x0008)
#define TM_BAD_BANK_M                    "illegal controller number (ltx/tm)"

#define TM_PM_EVENT_FAIL                 (TM_FAULT_SEG + 0x0009)
#define TM_PM_EVENT_FAIL_M               "failed pm ram - event test (intern/tm)"

#define TM_BAD_LCL_VAR                   (TM_FAULT_SEG + 0x000A)
#define TM_BAD_LCL_VAR_M                 "illegal tm variable id (intern/tm)"

#define TM_BAD_LCL_LST                   (TM_FAULT_SEG + 0x000B)
#define TM_BAD_LCL_LST_M                 "illegal local list id (intern/tm)"

#define TM_BAD_STORED_STATE              (TM_FAULT_SEG + 0x000C)
#define TM_BAD_STORED_STATE_M            "illegal stored state id (intern/tm)"

#define TM_ALARMED_STATE                 (TM_FAULT_SEG + 0x000D)
#define TM_ALARMED_STATE_M               "attempt to store a state with active alarms (ltx/tm)"

#define TM_BAD_ADDRESS                   (TM_FAULT_SEG + 0x000E)
#define TM_BAD_ADDRESS_M                 "illegal read or write address (intern/tm)"

#define TM_BAD_LIST2                     (TM_FAULT_SEG + 0x000F)
#define TM_BAD_LIST2_M                   "local list id too big (intern/tm)"

#define TM_ILLEGAL_TIMER_READ            (TM_FAULT_SEG + 0x0010)
#define TM_ILLEGAL_TIMER_READ_M          "timer must be stopped to be read (intern/tm)"

#define TM_OUT_OF_MEMORY                 (TM_FAULT_SEG + 0x0011)
#define TM_OUT_OF_MEMORY_M               "out of allocatable processor memory (intern/tm)"

#define TM_BUS_ERROR                     (TM_FAULT_SEG + 0x0012)
#define TM_BUS_ERROR_M                   "Received a Processor BUS ERROR (ltx/tm)"

#define TM_ADR_ERROR                     (TM_FAULT_SEG + 0x0013)
#define TM_ADR_ERROR_M                   "Received a Processor ADDRESS ERROR (ltx/tm)"

#define TM_NO_ACTIVE_HEAD                (TM_FAULT_SEG + 0x0014)
#define TM_NO_ACTIVE_HEAD_M              "No active head received (ltx/tm)"

#define TM_BAD_USE_STATES                (TM_FAULT_SEG + 0x0015)
#define TM_BAD_USE_STATES_M              "Stored states number exceeded allowed total (ltx/tm)"

#define TM_BAD_USE_DYN_MEM               (TM_FAULT_SEG + 0x0016)
#define TM_BAD_USE_DYN_MEM_M             "Amount of dynamic memory exceeded allowed total (ltx/tm)"

#define TM_MATH_OVERFLOW                 (TM_FAULT_SEG + 0x0017)
#define TM_MATH_OVERFLOW_M               "math overflow (intern/tm)"

#define TM_MATH_UNDERFLOW                (TM_FAULT_SEG + 0x0018)
#define TM_MATH_UNDERFLOW_M              "math underflow (intern/tm)"

#define TM_LOGIC_ERR                     (TM_FAULT_SEG + 0x0019)
#define TM_LOGIC_ERR_M                   "Error detected in driver's internal logic (intern/tm)"

#define TM_FAST_FFT_NO_SINE_TABLES       (TM_FAULT_SEG + 0x001A)
#define TM_FAST_FFT_NO_SINE_TABLES_M     "Optimized FFT routine requires sine table initialization (intern/tm)"

#define TM_FFT_BAD_LENGTH                (TM_FAULT_SEG + 0x001B)
#define TM_FFT_BAD_LENGTH_M              "FFT length must be a power of 2 (intern/tm)"

#define TM_BAD_HEAD_NUMBER               (TM_FAULT_SEG + 0x001C)
#define TM_BAD_HEAD_NUMBER_M             "The head number specified is not valid (ltx/tm)"

#define TM_BAD_IU_NAME                   (TM_FAULT_SEG + 0x001D)
#define TM_BAD_IU_NAME_M                 "The IU name specified is not valid (ltx/tm)"

#define TM_STRING_TOO_LONG               (TM_FAULT_SEG + 0x001E)
#define TM_STRING_TOO_LONG_M             "The string input is too long (ltx/tm)"

#define TM_BASELINE_OVERFLOW             (TM_FAULT_SEG + 0x001F)
#define TM_BASELINE_OVERFLOW_M           "This baseline entry exceeds baseline table memory (ltx/tm)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define TM_ILLEGAL_TIMER_PERIOD          (TM_P_ALARM_SEG + 0x0001)
#define TM_ILLEGAL_TIMER_PERIOD_M        "illegal timer period (ltx/tm)"

#define TM_ILLEGAL_ALARM_STS_CODE        (TM_P_ALARM_SEG + 0x0002)
#define TM_ILLEGAL_ALARM_STS_CODE_M      "illegal alarm status code (ltx/tm)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define TM_NESTED_EVENTS                 (TM_T_ALARM_SEG + 0x0001)
#define TM_NESTED_EVENTS_M               "nested events have occurred (ltx/tm)"

#define TM_INTR_HANDLER_NOT_INIT         (TM_T_ALARM_SEG + 0x0002)
#define TM_INTR_HANDLER_NOT_INIT_M       "interrupt handler not initialized (ltx/tm)"

#define TM_WATCHDOG_TIMEOUT              (TM_T_ALARM_SEG + 0x0003)
#define TM_WATCHDOG_TIMEOUT_M            "watchdog timer timed out (ltx/tm)"

#define TM_MANY_USE_STATES               (TM_T_ALARM_SEG + 0x0004)
#define TM_MANY_USE_STATES_M             "stored states number exceeded half of total (ltx/tm)"

#define TM_LARGE_USE_MEM                 (TM_T_ALARM_SEG + 0x0005)
#define TM_LARGE_USE_MEM_M               "desired dynamic memory exceeded half of total (ltx/tm)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define TM_MAX_FAULT          0x001F
#define TM_MAX_P_ALARM        0x0002
#define TM_MAX_T_ALARM        0x0005

/* end_ignore */
