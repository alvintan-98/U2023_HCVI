/*
 * include/include/ap_sts.blt.h -- Alarm and fault status codes for the AP driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:10 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define AP_BAD_EVENT                     (AP_STS + TM_FAULT_SEG + 0x0001)
#define AP_BAD_EVENT_M                   "bad event number (ltx/ap)"

#define AP_BAD_NORMAL_MODE               (AP_STS + TM_FAULT_SEG + 0x0002)
#define AP_BAD_NORMAL_MODE_M             "bad normal mode command (ltx/ap)"

#define AP_BAD_COMMAND                   (AP_STS + TM_FAULT_SEG + 0x0003)
#define AP_BAD_COMMAND_M                 "bad command mode command (ltx/ap)"

#define AP_BAD_COOKIE                    (AP_STS + TM_FAULT_SEG + 0x0004)
#define AP_BAD_COOKIE_M                  "bad cookie mode command (ltx/ap)"

#define AP_BAD_OPCODE_FOUND              (AP_STS + TM_FAULT_SEG + 0x0005)
#define AP_BAD_OPCODE_FOUND_M            "illegal operation requested (intern/ap)"

#define AP_BAD_HANDSHAKE                 (AP_STS + TM_FAULT_SEG + 0x0006)
#define AP_BAD_HANDSHAKE_M               "bad tc-tm communication handshake (intern/ap)"

#define AP_PANIC                         (AP_STS + TM_FAULT_SEG + 0x0007)
#define AP_PANIC_M                       "software panic - oops (intern/ap)"

#define AP_BAD_BANK                      (AP_STS + TM_FAULT_SEG + 0x0008)
#define AP_BAD_BANK_M                    "illegal controller number (ltx/ap)"

#define AP_PM_EVENT_FAIL                 (AP_STS + TM_FAULT_SEG + 0x0009)
#define AP_PM_EVENT_FAIL_M               "failed pm ram - event test (intern/ap)"

#define AP_BAD_LCL_VAR                   (AP_STS + TM_FAULT_SEG + 0x000A)
#define AP_BAD_LCL_VAR_M                 "illegal tm variable id (intern/ap)"

#define AP_BAD_LCL_LST                   (AP_STS + TM_FAULT_SEG + 0x000B)
#define AP_BAD_LCL_LST_M                 "illegal local list id (intern/ap)"

#define AP_BAD_STORED_STATE              (AP_STS + TM_FAULT_SEG + 0x000C)
#define AP_BAD_STORED_STATE_M            "illegal stored state id (intern/ap)"

#define AP_ALARMED_STATE                 (AP_STS + TM_FAULT_SEG + 0x000D)
#define AP_ALARMED_STATE_M               "attempt to store a state with active alarms (ltx/ap)"

#define AP_BAD_ADDRESS                   (AP_STS + TM_FAULT_SEG + 0x000E)
#define AP_BAD_ADDRESS_M                 "illegal read or write address (intern/ap)"

#define AP_BAD_LIST2                     (AP_STS + TM_FAULT_SEG + 0x000F)
#define AP_BAD_LIST2_M                   "local list id too big (intern/ap)"

#define AP_ILLEGAL_TIMER_READ            (AP_STS + TM_FAULT_SEG + 0x0010)
#define AP_ILLEGAL_TIMER_READ_M          "timer must be stopped to be read (intern/ap)"

#define AP_OUT_OF_MEMORY                 (AP_STS + TM_FAULT_SEG + 0x0011)
#define AP_OUT_OF_MEMORY_M               "out of allocatable processor memory (intern/ap)"

#define AP_BUS_ERROR                     (AP_STS + TM_FAULT_SEG + 0x0012)
#define AP_BUS_ERROR_M                   "Received a Processor BUS ERROR (ltx/ap)"

#define AP_ADR_ERROR                     (AP_STS + TM_FAULT_SEG + 0x0013)
#define AP_ADR_ERROR_M                   "Received a Processor ADDRESS ERROR (ltx/ap)"

#define AP_NO_ACTIVE_HEAD                (AP_STS + TM_FAULT_SEG + 0x0014)
#define AP_NO_ACTIVE_HEAD_M              "No active head received (ltx/ap)"

#define AP_BAD_USE_STATES                (AP_STS + TM_FAULT_SEG + 0x0015)
#define AP_BAD_USE_STATES_M              "Stored states number exceeded allowed total (ltx/ap)"

#define AP_BAD_USE_DYN_MEM               (AP_STS + TM_FAULT_SEG + 0x0016)
#define AP_BAD_USE_DYN_MEM_M             "Amount of dynamic memory exceeded allowed total (ltx/ap)"

#define AP_MATH_OVERFLOW                 (AP_STS + TM_FAULT_SEG + 0x0017)
#define AP_MATH_OVERFLOW_M               "math overflow (intern/ap)"

#define AP_MATH_UNDERFLOW                (AP_STS + TM_FAULT_SEG + 0x0018)
#define AP_MATH_UNDERFLOW_M              "math underflow (intern/ap)"

#define AP_LOGIC_ERR                     (AP_STS + TM_FAULT_SEG + 0x0019)
#define AP_LOGIC_ERR_M                   "Error detected in driver's internal logic (intern/ap)"

#define AP_FAST_FFT_NO_SINE_TABLES       (AP_STS + TM_FAULT_SEG + 0x001A)
#define AP_FAST_FFT_NO_SINE_TABLES_M     "Optimized FFT routine requires sine table initialization (intern/ap)"

#define AP_FFT_BAD_LENGTH                (AP_STS + TM_FAULT_SEG + 0x001B)
#define AP_FFT_BAD_LENGTH_M              "FFT length must be a power of 2 (intern/ap)"

#define AP_BAD_HEAD_NUMBER               (AP_STS + TM_FAULT_SEG + 0x001C)
#define AP_BAD_HEAD_NUMBER_M             "The head number specified is not valid (ltx/ap)"

#define AP_BAD_IU_NAME                   (AP_STS + TM_FAULT_SEG + 0x001D)
#define AP_BAD_IU_NAME_M                 "The IU name specified is not valid (ltx/ap)"

#define AP_STRING_TOO_LONG               (AP_STS + TM_FAULT_SEG + 0x001E)
#define AP_STRING_TOO_LONG_M             "The string input is too long (ltx/ap)"

#define AP_BASELINE_OVERFLOW             (AP_STS + TM_FAULT_SEG + 0x001F)
#define AP_BASELINE_OVERFLOW_M           "This baseline entry exceeds baseline table memory (ltx/ap)"

/* AP driver defined faults */

#define AP_BAD_GB_DATA                   (AP_STS + TM_FAULT_SEG + 0x0020)
#define AP_BAD_GB_DATA_M                 "bad global mode command (ltx/ap)"

#define AP_ONLY_CTRL1                    (AP_STS + TM_FAULT_SEG + 0x0021)
#define AP_ONLY_CTRL1_M                  "illegal operation for chans > 24 (intern/ap)"

#define AP_BAD_AVERAGE                   (AP_STS + TM_FAULT_SEG + 0x0022)
#define AP_BAD_AVERAGE_M                 "attempt to average 0 times (ltx/ap)"

#define AP_PINCARD_FAULT                 (AP_STS + TM_FAULT_SEG + 0x0023)
#define AP_PINCARD_FAULT_M               "mixed old/new pincards in system (ltx/ap)"

#define AP_BAD_DPAT_LEN                  (AP_STS + TM_FAULT_SEG + 0x0024)
#define AP_BAD_DPAT_LEN_M                "illegal ap digital pattern length (ltx/ap)"

#define AP_UNEXPECTED_CMD                (AP_STS + TM_FAULT_SEG + 0x0025)
#define AP_UNEXPECTED_CMD_M              "bad ap digital protocol, expecting timeline (ltx/ap)"

#define AP_ILL_CMD_F_MODE                (AP_STS + TM_FAULT_SEG + 0x0026)
#define AP_ILL_CMD_F_MODE_M              "illegal command in fast mode,expecting clear ap (ltx/ap)"

#define AP_HA_ZERO_AVER                  (AP_STS + TM_FAULT_SEG + 0x0027)
#define AP_HA_ZERO_AVER_M                "zero averages is illegal (ltx/ap)"

#define AP_HA_ZERO_SEC_PASSES            (AP_STS + TM_FAULT_SEG + 0x0028)
#define AP_HA_ZERO_SEC_PASSES_M          "zero second passes is illegal (ltx/ap)"

#define AP_BAD_F_ARRAY_SIZE              (AP_STS + TM_FAULT_SEG + 0x0029)
#define AP_BAD_F_ARRAY_SIZE_M            "number of channels > size of float array (ltx/ap)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define AP_ILLEGAL_TIMER_PERIOD          (AP_STS + TM_P_ALARM_SEG + 0x0001)
#define AP_ILLEGAL_TIMER_PERIOD_M        "illegal timer period (ltx/ap)"

#define AP_ILLEGAL_ALARM_STS_CODE        (AP_STS + TM_P_ALARM_SEG + 0x0002)
#define AP_ILLEGAL_ALARM_STS_CODE_M      "illegal alarm status code (ltx/ap)"

/* AP driver defined permanent alarms */

#define AP_BAD_M_RANGE                   (AP_STS + TM_P_ALARM_SEG + 0x0003)
#define AP_BAD_M_RANGE_M                 "attempt to set illegal measure range (ltx/ap)"

#define AP_BAD_RANGE_CH                  (AP_STS + TM_P_ALARM_SEG + 0x0004)
#define AP_BAD_RANGE_CH_M                "attempt to change forcing range with measure max (ltx/ap)"

#define AP_BAD_F_RANGE                   (AP_STS + TM_P_ALARM_SEG + 0x0005)
#define AP_BAD_F_RANGE_M                 "attempt to set illegal force range (ltx/ap)"

#define AP_VALUE_OVERRANGE               (AP_STS + TM_P_ALARM_SEG + 0x0006)
#define AP_VALUE_OVERRANGE_M             "force value out of range (intern/ap)"

#define AP_BAD_CLAMP                     (AP_STS + TM_P_ALARM_SEG + 0x0007)
#define AP_BAD_CLAMP_M                   "illegal clamp value requested (ltx/ap)"

#define AP_BAD_RAIL_VHI                  (AP_STS + TM_P_ALARM_SEG + 0x0008)
#define AP_BAD_RAIL_VHI_M                "illegal vhi rail voltage (ltx/ap)"

#define AP_BAD_RAIL_VLO                  (AP_STS + TM_P_ALARM_SEG + 0x0009)
#define AP_BAD_RAIL_VLO_M                "illegal vlo rail voltage (ltx/ap)"

#define AP_BAD_LIMITS                    (AP_STS + TM_P_ALARM_SEG + 0x000A)
#define AP_BAD_LIMITS_M                  "illegal limits requested (ltx/ap)"

#define AP_BAD_MTX_RLY                   (AP_STS + TM_P_ALARM_SEG + 0x000B)
#define AP_BAD_MTX_RLY_M                 "attempt to close non-existing matrix relay(ltx/ap)"

#define AP_BAD_SNS_RLY                   (AP_STS + TM_P_ALARM_SEG + 0x000C)
#define AP_BAD_SNS_RLY_M                 "attempt to close non-existing sense relay(ltx/ap)"

#define AP_BAD_GRD_RLY                   (AP_STS + TM_P_ALARM_SEG + 0x000D)
#define AP_BAD_GRD_RLY_M                 "attempt to open non-existing guard relay(ltx/ap)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define AP_NESTED_EVENTS                 (AP_STS + TM_T_ALARM_SEG + 0x0001)
#define AP_NESTED_EVENTS_M               "nested events have occurred (ltx/ap)"

#define AP_INTR_HANDLER_NOT_INIT         (AP_STS + TM_T_ALARM_SEG + 0x0002)
#define AP_INTR_HANDLER_NOT_INIT_M       "interrupt handler not initialized (ltx/ap)"

#define AP_WATCHDOG_TIMEOUT              (AP_STS + TM_T_ALARM_SEG + 0x0003)
#define AP_WATCHDOG_TIMEOUT_M            "watchdog timer timed out (ltx/ap)"

#define AP_MANY_USE_STATES               (AP_STS + TM_T_ALARM_SEG + 0x0004)
#define AP_MANY_USE_STATES_M             "stored states number exceeded half of total (ltx/ap)"

#define AP_LARGE_USE_MEM                 (AP_STS + TM_T_ALARM_SEG + 0x0005)
#define AP_LARGE_USE_MEM_M               "desired dynamic memory exceeded half of total (ltx/ap)"

/* AP driver defined transient alarms */

#define AP_BAD_MEASURE                   (AP_STS + TM_T_ALARM_SEG + 0x0006)
#define AP_BAD_MEASURE_M                 "value too large for measurement range (ltx/ap)"

#define AP_DUP_CHAN_ID                   (AP_STS + TM_T_ALARM_SEG + 0x0007)
#define AP_DUP_CHAN_ID_M                 "duplicate channel in list (intern/ap)"

#define AP_BAD_COMPARE                   (AP_STS + TM_T_ALARM_SEG + 0x0008)
#define AP_BAD_COMPARE_M                 "limits & measure range mismatch (ltx/ap)"

#define AP_CBIT_ALARM                    (AP_STS + TM_T_ALARM_SEG + 0x0009)
#define AP_CBIT_ALARM_M                  "cbit short detected (ltx/ap)"

#define AP_HA_RANGE                      (AP_STS + TM_T_ALARM_SEG + 0x000A)
#define AP_HA_RANGE_M                    "high accuracy measurement out of range (ltx/ap)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define AP_MAX_FAULT          0x0029
#define AP_MAX_P_ALARM        0x000D
#define AP_MAX_T_ALARM        0x000A

/* end_ignore */
