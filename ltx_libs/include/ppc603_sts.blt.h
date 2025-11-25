/*
 * include/include/ppc603_sts.blt.h -- Alarm and fault status codes for the PPC603 driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:16 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define PPC603_BAD_EVENT                 (PPC603_STS + TM_FAULT_SEG + 0x0001)
#define PPC603_BAD_EVENT_M               "bad event number (ltx/ppc603)"

#define PPC603_BAD_NORMAL_MODE           (PPC603_STS + TM_FAULT_SEG + 0x0002)
#define PPC603_BAD_NORMAL_MODE_M         "bad normal mode command (ltx/ppc603)"

#define PPC603_BAD_COMMAND               (PPC603_STS + TM_FAULT_SEG + 0x0003)
#define PPC603_BAD_COMMAND_M             "bad command mode command (ltx/ppc603)"

#define PPC603_BAD_COOKIE                (PPC603_STS + TM_FAULT_SEG + 0x0004)
#define PPC603_BAD_COOKIE_M              "bad cookie mode command (ltx/ppc603)"

#define PPC603_BAD_OPCODE_FOUND          (PPC603_STS + TM_FAULT_SEG + 0x0005)
#define PPC603_BAD_OPCODE_FOUND_M        "illegal operation requested (intern/ppc603)"

#define PPC603_BAD_HANDSHAKE             (PPC603_STS + TM_FAULT_SEG + 0x0006)
#define PPC603_BAD_HANDSHAKE_M           "bad tc-tm communication handshake (intern/ppc603)"

#define PPC603_PANIC                     (PPC603_STS + TM_FAULT_SEG + 0x0007)
#define PPC603_PANIC_M                   "software panic - oops (intern/ppc603)"

#define PPC603_BAD_BANK                  (PPC603_STS + TM_FAULT_SEG + 0x0008)
#define PPC603_BAD_BANK_M                "illegal controller number (ltx/ppc603)"

#define PPC603_PM_EVENT_FAIL             (PPC603_STS + TM_FAULT_SEG + 0x0009)
#define PPC603_PM_EVENT_FAIL_M           "failed pm ram - event test (intern/ppc603)"

#define PPC603_BAD_LCL_VAR               (PPC603_STS + TM_FAULT_SEG + 0x000A)
#define PPC603_BAD_LCL_VAR_M             "illegal tm variable id (intern/ppc603)"

#define PPC603_BAD_LCL_LST               (PPC603_STS + TM_FAULT_SEG + 0x000B)
#define PPC603_BAD_LCL_LST_M             "illegal local list id (intern/ppc603)"

#define PPC603_BAD_STORED_STATE          (PPC603_STS + TM_FAULT_SEG + 0x000C)
#define PPC603_BAD_STORED_STATE_M        "illegal stored state id (intern/ppc603)"

#define PPC603_ALARMED_STATE             (PPC603_STS + TM_FAULT_SEG + 0x000D)
#define PPC603_ALARMED_STATE_M           "attempt to store a state with active alarms (ltx/ppc603)"

#define PPC603_BAD_ADDRESS               (PPC603_STS + TM_FAULT_SEG + 0x000E)
#define PPC603_BAD_ADDRESS_M             "illegal read or write address (intern/ppc603)"

#define PPC603_BAD_LIST2                 (PPC603_STS + TM_FAULT_SEG + 0x000F)
#define PPC603_BAD_LIST2_M               "local list id too big (intern/ppc603)"

#define PPC603_ILLEGAL_TIMER_READ        (PPC603_STS + TM_FAULT_SEG + 0x0010)
#define PPC603_ILLEGAL_TIMER_READ_M      "timer must be stopped to be read (intern/ppc603)"

#define PPC603_OUT_OF_MEMORY             (PPC603_STS + TM_FAULT_SEG + 0x0011)
#define PPC603_OUT_OF_MEMORY_M           "out of allocatable processor memory (intern/ppc603)"

#define PPC603_BUS_ERROR                 (PPC603_STS + TM_FAULT_SEG + 0x0012)
#define PPC603_BUS_ERROR_M               "Received a Processor BUS ERROR (ltx/ppc603)"

#define PPC603_ADR_ERROR                 (PPC603_STS + TM_FAULT_SEG + 0x0013)
#define PPC603_ADR_ERROR_M               "Received a Processor ADDRESS ERROR (ltx/ppc603)"

#define PPC603_NO_ACTIVE_HEAD            (PPC603_STS + TM_FAULT_SEG + 0x0014)
#define PPC603_NO_ACTIVE_HEAD_M          "No active head received (ltx/ppc603)"

#define PPC603_BAD_USE_STATES            (PPC603_STS + TM_FAULT_SEG + 0x0015)
#define PPC603_BAD_USE_STATES_M          "Stored states number exceeded allowed total (ltx/ppc603)"

#define PPC603_BAD_USE_DYN_MEM           (PPC603_STS + TM_FAULT_SEG + 0x0016)
#define PPC603_BAD_USE_DYN_MEM_M         "Amount of dynamic memory exceeded allowed total (ltx/ppc603)"

#define PPC603_MATH_OVERFLOW             (PPC603_STS + TM_FAULT_SEG + 0x0017)
#define PPC603_MATH_OVERFLOW_M           "math overflow (intern/ppc603)"

#define PPC603_MATH_UNDERFLOW            (PPC603_STS + TM_FAULT_SEG + 0x0018)
#define PPC603_MATH_UNDERFLOW_M          "math underflow (intern/ppc603)"

#define PPC603_LOGIC_ERR                 (PPC603_STS + TM_FAULT_SEG + 0x0019)
#define PPC603_LOGIC_ERR_M               "Error detected in driver's internal logic (intern/ppc603)"

#define PPC603_FAST_FFT_NO_SINE_TABLES   (PPC603_STS + TM_FAULT_SEG + 0x001A)
#define PPC603_FAST_FFT_NO_SINE_TABLES_M "Optimized FFT routine requires sine table initialization (intern/ppc603)"

#define PPC603_FFT_BAD_LENGTH            (PPC603_STS + TM_FAULT_SEG + 0x001B)
#define PPC603_FFT_BAD_LENGTH_M          "FFT length must be a power of 2 (intern/ppc603)"

#define PPC603_BAD_HEAD_NUMBER           (PPC603_STS + TM_FAULT_SEG + 0x001C)
#define PPC603_BAD_HEAD_NUMBER_M         "The head number specified is not valid (ltx/ppc603)"

#define PPC603_BAD_IU_NAME               (PPC603_STS + TM_FAULT_SEG + 0x001D)
#define PPC603_BAD_IU_NAME_M             "The IU name specified is not valid (ltx/ppc603)"

#define PPC603_STRING_TOO_LONG           (PPC603_STS + TM_FAULT_SEG + 0x001E)
#define PPC603_STRING_TOO_LONG_M         "The string input is too long (ltx/ppc603)"

#define PPC603_BASELINE_OVERFLOW         (PPC603_STS + TM_FAULT_SEG + 0x001F)
#define PPC603_BASELINE_OVERFLOW_M       "This baseline entry exceeds baseline table memory (ltx/ppc603)"

/* PPC603 driver defined faults */

#define PPC603_BAD_GB_DATA               (PPC603_STS + TM_FAULT_SEG + 0x0020)
#define PPC603_BAD_GB_DATA_M             "bad global mode command (ltx/ppc603)"

#define PPC603_BAD_LCL_VAR_MAX           (PPC603_STS + TM_FAULT_SEG + 0x0021)
#define PPC603_BAD_LCL_VAR_MAX_M         "illegal max local var specified (ltx/ppc603)"

#define PPC603_INVALID_LCL_VAR           (PPC603_STS + TM_FAULT_SEG + 0x0022)
#define PPC603_INVALID_LCL_VAR_M         "invalid local variable number specified (ltx/ppc603)"

#define PPC603_BAD_CAL_FACTOR_OFFSET     (PPC603_STS + TM_FAULT_SEG + 0x0023)
#define PPC603_BAD_CAL_FACTOR_OFFSET_M   "Cal Factor Offset < 0 || > MAX (ltx/ppc603)"

#define PPC603_MATH_BAD_FP_OPER          (PPC603_STS + TM_FAULT_SEG + 0x0024)
#define PPC603_MATH_BAD_FP_OPER_M        "FPU floating-point operand error (ltx/ppc603)"

#define PPC603_MATH_DIV_BY_ZERO          (PPC603_STS + TM_FAULT_SEG + 0x0025)
#define PPC603_MATH_DIV_BY_ZERO_M        "FPU divide by zero detected (ltx/ppc603)"

#define PPC603_MATH_BAD_LOG_RNG          (PPC603_STS + TM_FAULT_SEG + 0x0026)
#define PPC603_MATH_BAD_LOG_RNG_M        "bad log range (ltx/ppc603)"

#define PPC603_LCL_VAR_DEPTH_EXCEEDED    (PPC603_STS + TM_FAULT_SEG + 0x0027)
#define PPC603_LCL_VAR_DEPTH_EXCEEDED_M  "indexed local variable depth exceeded (ltx/ppc603)"

#define PPC603_UNEXPECTED_ERROR          (PPC603_STS + TM_FAULT_SEG + 0x0028)
#define PPC603_UNEXPECTED_ERROR_M        "fatal software error while handling alarms (ltx/ppc603)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define PPC603_ILLEGAL_TIMER_PERIOD      (PPC603_STS + TM_P_ALARM_SEG + 0x0001)
#define PPC603_ILLEGAL_TIMER_PERIOD_M    "illegal timer period (ltx/ppc603)"

#define PPC603_ILLEGAL_ALARM_STS_CODE    (PPC603_STS + TM_P_ALARM_SEG + 0x0002)
#define PPC603_ILLEGAL_ALARM_STS_CODE_M  "illegal alarm status code (ltx/ppc603)"

/* PPC603 driver defined permanent alarms */

#define PPC603_BAD_TIMEOUT_VAL           (PPC603_STS + TM_P_ALARM_SEG + 0x0003)
#define PPC603_BAD_TIMEOUT_VAL_M         "bad generator (ltx/ppc603)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define PPC603_NESTED_EVENTS             (PPC603_STS + TM_T_ALARM_SEG + 0x0001)
#define PPC603_NESTED_EVENTS_M           "nested events have occurred (ltx/ppc603)"

#define PPC603_INTR_HANDLER_NOT_INIT     (PPC603_STS + TM_T_ALARM_SEG + 0x0002)
#define PPC603_INTR_HANDLER_NOT_INIT_M   "interrupt handler not initialized (ltx/ppc603)"

#define PPC603_WATCHDOG_TIMEOUT          (PPC603_STS + TM_T_ALARM_SEG + 0x0003)
#define PPC603_WATCHDOG_TIMEOUT_M        "watchdog timer timed out (ltx/ppc603)"

#define PPC603_MANY_USE_STATES           (PPC603_STS + TM_T_ALARM_SEG + 0x0004)
#define PPC603_MANY_USE_STATES_M         "stored states number exceeded half of total (ltx/ppc603)"

#define PPC603_LARGE_USE_MEM             (PPC603_STS + TM_T_ALARM_SEG + 0x0005)
#define PPC603_LARGE_USE_MEM_M           "desired dynamic memory exceeded half of total (ltx/ppc603)"

/* PPC603 driver defined transient alarms */

#define PPC603_MEAS_INT_ALARM            (PPC603_STS + TM_T_ALARM_SEG + 0x0006)
#define PPC603_MEAS_INT_ALARM_M          "timeout occurred in interval mode (ltx/ppc603)"

#define PPC603_BAD_MEAS_MODE             (PPC603_STS + TM_T_ALARM_SEG + 0x0007)
#define PPC603_BAD_MEAS_MODE_M           "Channel not set up for requested measure mode (ltx/ppc603)"

#define PPC603_BAD_LCL_VAR_NUM           (PPC603_STS + TM_T_ALARM_SEG + 0x0008)
#define PPC603_BAD_LCL_VAR_NUM_M         "Local var num < 1 or > maximum allowed (ltx/ppc603)"

#define PPC603_EEROM_CAL_LOAD_FAILED     (PPC603_STS + TM_T_ALARM_SEG + 0x0009)
#define PPC603_EEROM_CAL_LOAD_FAILED_M   "Cal Factors Invalid, loading nominals (ltx/ppc603)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define PPC603_MAX_FAULT          0x0028
#define PPC603_MAX_P_ALARM        0x0003
#define PPC603_MAX_T_ALARM        0x0009

/* end_ignore */
