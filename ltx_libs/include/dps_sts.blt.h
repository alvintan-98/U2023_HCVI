/*
 * include/include/dps_sts.blt.h -- Alarm and fault status codes for the DPS driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:15 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define DPS_BAD_EVENT                    (DPS_STS + TM_FAULT_SEG + 0x0001)
#define DPS_BAD_EVENT_M                  "bad event number (ltx/dps)"

#define DPS_BAD_NORMAL_MODE              (DPS_STS + TM_FAULT_SEG + 0x0002)
#define DPS_BAD_NORMAL_MODE_M            "bad normal mode command (ltx/dps)"

#define DPS_BAD_COMMAND                  (DPS_STS + TM_FAULT_SEG + 0x0003)
#define DPS_BAD_COMMAND_M                "bad command mode command (ltx/dps)"

#define DPS_BAD_COOKIE                   (DPS_STS + TM_FAULT_SEG + 0x0004)
#define DPS_BAD_COOKIE_M                 "bad cookie mode command (ltx/dps)"

#define DPS_BAD_OPCODE_FOUND             (DPS_STS + TM_FAULT_SEG + 0x0005)
#define DPS_BAD_OPCODE_FOUND_M           "illegal operation requested (intern/dps)"

#define DPS_BAD_HANDSHAKE                (DPS_STS + TM_FAULT_SEG + 0x0006)
#define DPS_BAD_HANDSHAKE_M              "bad tc-tm communication handshake (intern/dps)"

#define DPS_PANIC                        (DPS_STS + TM_FAULT_SEG + 0x0007)
#define DPS_PANIC_M                      "software panic - oops (intern/dps)"

#define DPS_BAD_BANK                     (DPS_STS + TM_FAULT_SEG + 0x0008)
#define DPS_BAD_BANK_M                   "illegal controller number (ltx/dps)"

#define DPS_PM_EVENT_FAIL                (DPS_STS + TM_FAULT_SEG + 0x0009)
#define DPS_PM_EVENT_FAIL_M              "failed pm ram - event test (intern/dps)"

#define DPS_BAD_LCL_VAR                  (DPS_STS + TM_FAULT_SEG + 0x000A)
#define DPS_BAD_LCL_VAR_M                "illegal tm variable id (intern/dps)"

#define DPS_BAD_LCL_LST                  (DPS_STS + TM_FAULT_SEG + 0x000B)
#define DPS_BAD_LCL_LST_M                "illegal local list id (intern/dps)"

#define DPS_BAD_STORED_STATE             (DPS_STS + TM_FAULT_SEG + 0x000C)
#define DPS_BAD_STORED_STATE_M           "illegal stored state id (intern/dps)"

#define DPS_ALARMED_STATE                (DPS_STS + TM_FAULT_SEG + 0x000D)
#define DPS_ALARMED_STATE_M              "attempt to store a state with active alarms (ltx/dps)"

#define DPS_BAD_ADDRESS                  (DPS_STS + TM_FAULT_SEG + 0x000E)
#define DPS_BAD_ADDRESS_M                "illegal read or write address (intern/dps)"

#define DPS_BAD_LIST2                    (DPS_STS + TM_FAULT_SEG + 0x000F)
#define DPS_BAD_LIST2_M                  "local list id too big (intern/dps)"

#define DPS_ILLEGAL_TIMER_READ           (DPS_STS + TM_FAULT_SEG + 0x0010)
#define DPS_ILLEGAL_TIMER_READ_M         "timer must be stopped to be read (intern/dps)"

#define DPS_OUT_OF_MEMORY                (DPS_STS + TM_FAULT_SEG + 0x0011)
#define DPS_OUT_OF_MEMORY_M              "out of allocatable processor memory (intern/dps)"

#define DPS_BUS_ERROR                    (DPS_STS + TM_FAULT_SEG + 0x0012)
#define DPS_BUS_ERROR_M                  "Received a Processor BUS ERROR (ltx/dps)"

#define DPS_ADR_ERROR                    (DPS_STS + TM_FAULT_SEG + 0x0013)
#define DPS_ADR_ERROR_M                  "Received a Processor ADDRESS ERROR (ltx/dps)"

#define DPS_NO_ACTIVE_HEAD               (DPS_STS + TM_FAULT_SEG + 0x0014)
#define DPS_NO_ACTIVE_HEAD_M             "No active head received (ltx/dps)"

#define DPS_BAD_USE_STATES               (DPS_STS + TM_FAULT_SEG + 0x0015)
#define DPS_BAD_USE_STATES_M             "Stored states number exceeded allowed total (ltx/dps)"

#define DPS_BAD_USE_DYN_MEM              (DPS_STS + TM_FAULT_SEG + 0x0016)
#define DPS_BAD_USE_DYN_MEM_M            "Amount of dynamic memory exceeded allowed total (ltx/dps)"

#define DPS_MATH_OVERFLOW                (DPS_STS + TM_FAULT_SEG + 0x0017)
#define DPS_MATH_OVERFLOW_M              "math overflow (intern/dps)"

#define DPS_MATH_UNDERFLOW               (DPS_STS + TM_FAULT_SEG + 0x0018)
#define DPS_MATH_UNDERFLOW_M             "math underflow (intern/dps)"

#define DPS_LOGIC_ERR                    (DPS_STS + TM_FAULT_SEG + 0x0019)
#define DPS_LOGIC_ERR_M                  "Error detected in driver's internal logic (intern/dps)"

#define DPS_FAST_FFT_NO_SINE_TABLES      (DPS_STS + TM_FAULT_SEG + 0x001A)
#define DPS_FAST_FFT_NO_SINE_TABLES_M    "Optimized FFT routine requires sine table initialization (intern/dps)"

#define DPS_FFT_BAD_LENGTH               (DPS_STS + TM_FAULT_SEG + 0x001B)
#define DPS_FFT_BAD_LENGTH_M             "FFT length must be a power of 2 (intern/dps)"

#define DPS_BAD_HEAD_NUMBER              (DPS_STS + TM_FAULT_SEG + 0x001C)
#define DPS_BAD_HEAD_NUMBER_M            "The head number specified is not valid (ltx/dps)"

#define DPS_BAD_IU_NAME                  (DPS_STS + TM_FAULT_SEG + 0x001D)
#define DPS_BAD_IU_NAME_M                "The IU name specified is not valid (ltx/dps)"

#define DPS_STRING_TOO_LONG              (DPS_STS + TM_FAULT_SEG + 0x001E)
#define DPS_STRING_TOO_LONG_M            "The string input is too long (ltx/dps)"

#define DPS_BASELINE_OVERFLOW            (DPS_STS + TM_FAULT_SEG + 0x001F)
#define DPS_BASELINE_OVERFLOW_M          "This baseline entry exceeds baseline table memory (ltx/dps)"

/* DPS driver defined faults */

#define DPS_ONLY_CTRL1                   (DPS_STS + TM_FAULT_SEG + 0x0020)
#define DPS_ONLY_CTRL1_M                 "illegal operation for chans > 24 (ltx/dps)"

#define DPS_DC100_BAD_CHAN               (DPS_STS + TM_FAULT_SEG + 0x0021)
#define DPS_DC100_BAD_CHAN_M             "illegal dc100 channel > 4 (ltx/dc100)"

#define DPS_BAD_AVERAGE                  (DPS_STS + TM_FAULT_SEG + 0x0022)
#define DPS_BAD_AVERAGE_M                "attempt to average 0 times (ltx/dps)"

#define DPS_ILL_CMD_F_MODE               (DPS_STS + TM_FAULT_SEG + 0x0023)
#define DPS_ILL_CMD_F_MODE_M             "illegal command in fast mode, expecting clear dps (ltx/dps)"

#define DPS_BAD_F_ARRAY_SIZE             (DPS_STS + TM_FAULT_SEG + 0x0024)
#define DPS_BAD_F_ARRAY_SIZE_M           "number of channels > size of float array (ltx/dps)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define DPS_ILLEGAL_TIMER_PERIOD         (DPS_STS + TM_P_ALARM_SEG + 0x0001)
#define DPS_ILLEGAL_TIMER_PERIOD_M       "illegal timer period (ltx/dps)"

#define DPS_ILLEGAL_ALARM_STS_CODE       (DPS_STS + TM_P_ALARM_SEG + 0x0002)
#define DPS_ILLEGAL_ALARM_STS_CODE_M     "illegal alarm status code (ltx/dps)"

/* DPS driver defined permanent alarms */

#define DPS_BAD_M_RANGE                  (DPS_STS + TM_P_ALARM_SEG + 0x0003)
#define DPS_BAD_M_RANGE_M                "attempt to set illegal measure range (ltx/dps)"

#define DPS_BAD_RANGE_CH                 (DPS_STS + TM_P_ALARM_SEG + 0x0004)
#define DPS_BAD_RANGE_CH_M               "attempt to change forcing range with measure max (ltx/dps)"

#define DPS_BAD_F_RANGE                  (DPS_STS + TM_P_ALARM_SEG + 0x0005)
#define DPS_BAD_F_RANGE_M                "attempt to set illegal force range (ltx/dps)"

#define DPS_VALUE_OVERRANGE              (DPS_STS + TM_P_ALARM_SEG + 0x0006)
#define DPS_VALUE_OVERRANGE_M            "force value out of range (intern/dps)"

#define DPS_BAD_CLAMP                    (DPS_STS + TM_P_ALARM_SEG + 0x0007)
#define DPS_BAD_CLAMP_M                  "illegal clamp value requested (ltx/dps)"

#define DPS_BAD_RAIL_VHI                 (DPS_STS + TM_P_ALARM_SEG + 0x0008)
#define DPS_BAD_RAIL_VHI_M               "illegal vhi rail voltage (ltx/dps)"

#define DPS_BAD_RAIL_VLO                 (DPS_STS + TM_P_ALARM_SEG + 0x0009)
#define DPS_BAD_RAIL_VLO_M               "illegal vlo rail voltage (ltx/dps)"

#define DPS_BAD_LIMITS                   (DPS_STS + TM_P_ALARM_SEG + 0x000A)
#define DPS_BAD_LIMITS_M                 "illegal limits requested (ltx/dps)"

#define DPS_BAD_GAIN                     (DPS_STS + TM_P_ALARM_SEG + 0x000B)
#define DPS_BAD_GAIN_M                   "illegal gain value requested (ltx/dps)"

#define DPS_DC100_BAD_CAL_RANGE          (DPS_STS + TM_P_ALARM_SEG + 0x000C)
#define DPS_DC100_BAD_CAL_RANGE_M        "calibration value out of measure range (intern/dc100)"

#define DPS_DC100_BAD_CAL_VAL            (DPS_STS + TM_P_ALARM_SEG + 0x000D)
#define DPS_DC100_BAD_CAL_VAL_M          "illegal calibration value requested (intern/dc100)"

#define DPS_DC100_BAD_CMRR_VAL           (DPS_STS + TM_P_ALARM_SEG + 0x000E)
#define DPS_DC100_BAD_CMRR_VAL_M         "illegal cal cmrr value requested (intern/dc100)"

#define DPS_DC100_MAX_DEV_OB             (DPS_STS + TM_P_ALARM_SEG + 0x000F)
#define DPS_DC100_MAX_DEV_OB_M           "max deviation is out of bounds (ltx/dc100)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define DPS_NESTED_EVENTS                (DPS_STS + TM_T_ALARM_SEG + 0x0001)
#define DPS_NESTED_EVENTS_M              "nested events have occurred (ltx/dps)"

#define DPS_INTR_HANDLER_NOT_INIT        (DPS_STS + TM_T_ALARM_SEG + 0x0002)
#define DPS_INTR_HANDLER_NOT_INIT_M      "interrupt handler not initialized (ltx/dps)"

#define DPS_WATCHDOG_TIMEOUT             (DPS_STS + TM_T_ALARM_SEG + 0x0003)
#define DPS_WATCHDOG_TIMEOUT_M           "watchdog timer timed out (ltx/dps)"

#define DPS_MANY_USE_STATES              (DPS_STS + TM_T_ALARM_SEG + 0x0004)
#define DPS_MANY_USE_STATES_M            "stored states number exceeded half of total (ltx/dps)"

#define DPS_LARGE_USE_MEM                (DPS_STS + TM_T_ALARM_SEG + 0x0005)
#define DPS_LARGE_USE_MEM_M              "desired dynamic memory exceeded half of total (ltx/dps)"

/* DPS driver defined transient alarms */

#define DPS_BAD_MEASURE                  (DPS_STS + TM_T_ALARM_SEG + 0x0006)
#define DPS_BAD_MEASURE_M                "value too large for measurement range (ltx/dps)"

#define DPS_DUP_CHAN_ID                  (DPS_STS + TM_T_ALARM_SEG + 0x0007)
#define DPS_DUP_CHAN_ID_M                "duplicate channel in list (intern/dps)"

#define DPS_BAD_COMPARE                  (DPS_STS + TM_T_ALARM_SEG + 0x0008)
#define DPS_BAD_COMPARE_M                "limits & measure range mismatch (ltx/dps)"

#define DPS_CBIT_ALARM                   (DPS_STS + TM_T_ALARM_SEG + 0x0009)
#define DPS_CBIT_ALARM_M                 "cbit short detected (ltx/dps)"

#define DPS_DC100_NO_NULL                (DPS_STS + TM_T_ALARM_SEG + 0x000A)
#define DPS_DC100_NO_NULL_M              "difference measurement without null (ltx/dc100)"

#define DPS_DC100_BAD_NULL               (DPS_STS + TM_T_ALARM_SEG + 0x000B)
#define DPS_DC100_BAD_NULL_M             "null not performed (ltx/dc100)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define DPS_MAX_FAULT          0x0024
#define DPS_MAX_P_ALARM        0x000F
#define DPS_MAX_T_ALARM        0x000B

/* end_ignore */
