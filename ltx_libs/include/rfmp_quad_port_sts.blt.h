/*
 * include/include/rfmp_quad_port_sts.blt.h -- Alarm and fault status codes for the RFMP_QUAD_PORT driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:20 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define RFMP_QUAD_PORT_BAD_EVENT         (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0001)
#define RFMP_QUAD_PORT_BAD_EVENT_M       "bad event number (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_NORMAL_MODE   (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0002)
#define RFMP_QUAD_PORT_BAD_NORMAL_MODE_M "bad normal mode command (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_COMMAND       (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0003)
#define RFMP_QUAD_PORT_BAD_COMMAND_M     "bad command mode command (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_COOKIE        (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0004)
#define RFMP_QUAD_PORT_BAD_COOKIE_M      "bad cookie mode command (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_OPCODE_FOUND  (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0005)
#define RFMP_QUAD_PORT_BAD_OPCODE_FOUND_M "illegal operation requested (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_HANDSHAKE     (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0006)
#define RFMP_QUAD_PORT_BAD_HANDSHAKE_M   "bad tc-tm communication handshake (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_PANIC             (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0007)
#define RFMP_QUAD_PORT_PANIC_M           "software panic - oops (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_BANK          (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0008)
#define RFMP_QUAD_PORT_BAD_BANK_M        "illegal controller number (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_PM_EVENT_FAIL     (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0009)
#define RFMP_QUAD_PORT_PM_EVENT_FAIL_M   "failed pm ram - event test (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_LCL_VAR       (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x000A)
#define RFMP_QUAD_PORT_BAD_LCL_VAR_M     "illegal tm variable id (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_LCL_LST       (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x000B)
#define RFMP_QUAD_PORT_BAD_LCL_LST_M     "illegal local list id (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_STORED_STATE  (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x000C)
#define RFMP_QUAD_PORT_BAD_STORED_STATE_M "illegal stored state id (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_ALARMED_STATE     (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x000D)
#define RFMP_QUAD_PORT_ALARMED_STATE_M   "attempt to store a state with active alarms (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_ADDRESS       (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x000E)
#define RFMP_QUAD_PORT_BAD_ADDRESS_M     "illegal read or write address (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_LIST2         (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x000F)
#define RFMP_QUAD_PORT_BAD_LIST2_M       "local list id too big (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_ILLEGAL_TIMER_READ (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0010)
#define RFMP_QUAD_PORT_ILLEGAL_TIMER_READ_M "timer must be stopped to be read (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_OUT_OF_MEMORY     (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0011)
#define RFMP_QUAD_PORT_OUT_OF_MEMORY_M   "out of allocatable processor memory (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BUS_ERROR         (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0012)
#define RFMP_QUAD_PORT_BUS_ERROR_M       "Received a Processor BUS ERROR (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_ADR_ERROR         (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0013)
#define RFMP_QUAD_PORT_ADR_ERROR_M       "Received a Processor ADDRESS ERROR (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_NO_ACTIVE_HEAD    (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0014)
#define RFMP_QUAD_PORT_NO_ACTIVE_HEAD_M  "No active head received (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_USE_STATES    (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0015)
#define RFMP_QUAD_PORT_BAD_USE_STATES_M  "Stored states number exceeded allowed total (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_USE_DYN_MEM   (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0016)
#define RFMP_QUAD_PORT_BAD_USE_DYN_MEM_M "Amount of dynamic memory exceeded allowed total (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_MATH_OVERFLOW     (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0017)
#define RFMP_QUAD_PORT_MATH_OVERFLOW_M   "math overflow (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_MATH_UNDERFLOW    (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0018)
#define RFMP_QUAD_PORT_MATH_UNDERFLOW_M  "math underflow (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_LOGIC_ERR         (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0019)
#define RFMP_QUAD_PORT_LOGIC_ERR_M       "Error detected in driver's internal logic (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_FAST_FFT_NO_SINE_TABLES (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x001A)
#define RFMP_QUAD_PORT_FAST_FFT_NO_SINE_TABLES_M "Optimized FFT routine requires sine table initialization (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_FFT_BAD_LENGTH    (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x001B)
#define RFMP_QUAD_PORT_FFT_BAD_LENGTH_M  "FFT length must be a power of 2 (intern/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_HEAD_NUMBER   (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x001C)
#define RFMP_QUAD_PORT_BAD_HEAD_NUMBER_M "The head number specified is not valid (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_IU_NAME       (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x001D)
#define RFMP_QUAD_PORT_BAD_IU_NAME_M     "The IU name specified is not valid (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_STRING_TOO_LONG   (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x001E)
#define RFMP_QUAD_PORT_STRING_TOO_LONG_M "The string input is too long (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BASELINE_OVERFLOW (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x001F)
#define RFMP_QUAD_PORT_BASELINE_OVERFLOW_M "This baseline entry exceeds baseline table memory (ltx/rfmp_quad_port)"

/* RFMP_QUAD_PORT driver defined faults */

#define RFMP_QUAD_PORT_RFMP_NOT_PRESENT  (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0020)
#define RFMP_QUAD_PORT_RFMP_NOT_PRESENT_M "RFMP_QUAD_PORT is required to execute this instruction (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_SW_INTERNAL_ERROR (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0021)
#define RFMP_QUAD_PORT_SW_INTERNAL_ERROR_M "Internal Software Error, Notify LTX (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_MODULE_VALUE  (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0022)
#define RFMP_QUAD_PORT_BAD_MODULE_VALUE_M "Bad Value Input for test module (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_SITE_VALUE    (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0023)
#define RFMP_QUAD_PORT_BAD_SITE_VALUE_M  "Bad Value Input for site (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_OFFSET_VALUE  (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0024)
#define RFMP_QUAD_PORT_BAD_OFFSET_VALUE_M "Bad Value Input for voltage offset (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_CHAN_NUMBER   (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0025)
#define RFMP_QUAD_PORT_BAD_CHAN_NUMBER_M "Bad channel number (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_GAIN_VAL      (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0026)
#define RFMP_QUAD_PORT_BAD_GAIN_VAL_M    "Gain can not be <= 0.0 (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL (RFMP_QUAD_PORT_STS + TM_FAULT_SEG + 0x0027)
#define RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL_M "Can not attain this gain at this freq (ltx/rfmp_quad_port)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define RFMP_QUAD_PORT_ILLEGAL_TIMER_PERIOD (RFMP_QUAD_PORT_STS + TM_P_ALARM_SEG + 0x0001)
#define RFMP_QUAD_PORT_ILLEGAL_TIMER_PERIOD_M "illegal timer period (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_ILLEGAL_ALARM_STS_CODE (RFMP_QUAD_PORT_STS + TM_P_ALARM_SEG + 0x0002)
#define RFMP_QUAD_PORT_ILLEGAL_ALARM_STS_CODE_M "illegal alarm status code (ltx/rfmp_quad_port)"

/* RFMP_QUAD_PORT driver defined permanent alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define RFMP_QUAD_PORT_NESTED_EVENTS     (RFMP_QUAD_PORT_STS + TM_T_ALARM_SEG + 0x0001)
#define RFMP_QUAD_PORT_NESTED_EVENTS_M   "nested events have occurred (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_INTR_HANDLER_NOT_INIT (RFMP_QUAD_PORT_STS + TM_T_ALARM_SEG + 0x0002)
#define RFMP_QUAD_PORT_INTR_HANDLER_NOT_INIT_M "interrupt handler not initialized (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_WATCHDOG_TIMEOUT  (RFMP_QUAD_PORT_STS + TM_T_ALARM_SEG + 0x0003)
#define RFMP_QUAD_PORT_WATCHDOG_TIMEOUT_M "watchdog timer timed out (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_MANY_USE_STATES   (RFMP_QUAD_PORT_STS + TM_T_ALARM_SEG + 0x0004)
#define RFMP_QUAD_PORT_MANY_USE_STATES_M "stored states number exceeded half of total (ltx/rfmp_quad_port)"

#define RFMP_QUAD_PORT_LARGE_USE_MEM     (RFMP_QUAD_PORT_STS + TM_T_ALARM_SEG + 0x0005)
#define RFMP_QUAD_PORT_LARGE_USE_MEM_M   "desired dynamic memory exceeded half of total (ltx/rfmp_quad_port)"

/* RFMP_QUAD_PORT driver defined transient alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define RFMP_QUAD_PORT_MAX_FAULT          0x0027
#define RFMP_QUAD_PORT_MAX_P_ALARM        0x0002
#define RFMP_QUAD_PORT_MAX_T_ALARM        0x0005

/* end_ignore */
