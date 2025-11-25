/*
 * include/include/aws_sts.blt.h -- Alarm and fault status codes for the AWS driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:12 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define AWS_BAD_EVENT                    (AWS_STS + TM_FAULT_SEG + 0x0001)
#define AWS_BAD_EVENT_M                  "bad event number (ltx/aws)"

#define AWS_BAD_NORMAL_MODE              (AWS_STS + TM_FAULT_SEG + 0x0002)
#define AWS_BAD_NORMAL_MODE_M            "bad normal mode command (ltx/aws)"

#define AWS_BAD_COMMAND                  (AWS_STS + TM_FAULT_SEG + 0x0003)
#define AWS_BAD_COMMAND_M                "bad command mode command (ltx/aws)"

#define AWS_BAD_COOKIE                   (AWS_STS + TM_FAULT_SEG + 0x0004)
#define AWS_BAD_COOKIE_M                 "bad cookie mode command (ltx/aws)"

#define AWS_BAD_OPCODE_FOUND             (AWS_STS + TM_FAULT_SEG + 0x0005)
#define AWS_BAD_OPCODE_FOUND_M           "illegal operation requested (intern/aws)"

#define AWS_BAD_HANDSHAKE                (AWS_STS + TM_FAULT_SEG + 0x0006)
#define AWS_BAD_HANDSHAKE_M              "bad tc-tm communication handshake (intern/aws)"

#define AWS_PANIC                        (AWS_STS + TM_FAULT_SEG + 0x0007)
#define AWS_PANIC_M                      "software panic - oops (intern/aws)"

#define AWS_BAD_BANK                     (AWS_STS + TM_FAULT_SEG + 0x0008)
#define AWS_BAD_BANK_M                   "illegal controller number (ltx/aws)"

#define AWS_PM_EVENT_FAIL                (AWS_STS + TM_FAULT_SEG + 0x0009)
#define AWS_PM_EVENT_FAIL_M              "failed pm ram - event test (intern/aws)"

#define AWS_BAD_LCL_VAR                  (AWS_STS + TM_FAULT_SEG + 0x000A)
#define AWS_BAD_LCL_VAR_M                "illegal tm variable id (intern/aws)"

#define AWS_BAD_LCL_LST                  (AWS_STS + TM_FAULT_SEG + 0x000B)
#define AWS_BAD_LCL_LST_M                "illegal local list id (intern/aws)"

#define AWS_BAD_STORED_STATE             (AWS_STS + TM_FAULT_SEG + 0x000C)
#define AWS_BAD_STORED_STATE_M           "illegal stored state id (intern/aws)"

#define AWS_ALARMED_STATE                (AWS_STS + TM_FAULT_SEG + 0x000D)
#define AWS_ALARMED_STATE_M              "attempt to store a state with active alarms (ltx/aws)"

#define AWS_BAD_ADDRESS                  (AWS_STS + TM_FAULT_SEG + 0x000E)
#define AWS_BAD_ADDRESS_M                "illegal read or write address (intern/aws)"

#define AWS_BAD_LIST2                    (AWS_STS + TM_FAULT_SEG + 0x000F)
#define AWS_BAD_LIST2_M                  "local list id too big (intern/aws)"

#define AWS_ILLEGAL_TIMER_READ           (AWS_STS + TM_FAULT_SEG + 0x0010)
#define AWS_ILLEGAL_TIMER_READ_M         "timer must be stopped to be read (intern/aws)"

#define AWS_OUT_OF_MEMORY                (AWS_STS + TM_FAULT_SEG + 0x0011)
#define AWS_OUT_OF_MEMORY_M              "out of allocatable processor memory (intern/aws)"

#define AWS_BUS_ERROR                    (AWS_STS + TM_FAULT_SEG + 0x0012)
#define AWS_BUS_ERROR_M                  "Received a Processor BUS ERROR (ltx/aws)"

#define AWS_ADR_ERROR                    (AWS_STS + TM_FAULT_SEG + 0x0013)
#define AWS_ADR_ERROR_M                  "Received a Processor ADDRESS ERROR (ltx/aws)"

#define AWS_NO_ACTIVE_HEAD               (AWS_STS + TM_FAULT_SEG + 0x0014)
#define AWS_NO_ACTIVE_HEAD_M             "No active head received (ltx/aws)"

#define AWS_BAD_USE_STATES               (AWS_STS + TM_FAULT_SEG + 0x0015)
#define AWS_BAD_USE_STATES_M             "Stored states number exceeded allowed total (ltx/aws)"

#define AWS_BAD_USE_DYN_MEM              (AWS_STS + TM_FAULT_SEG + 0x0016)
#define AWS_BAD_USE_DYN_MEM_M            "Amount of dynamic memory exceeded allowed total (ltx/aws)"

#define AWS_MATH_OVERFLOW                (AWS_STS + TM_FAULT_SEG + 0x0017)
#define AWS_MATH_OVERFLOW_M              "math overflow (intern/aws)"

#define AWS_MATH_UNDERFLOW               (AWS_STS + TM_FAULT_SEG + 0x0018)
#define AWS_MATH_UNDERFLOW_M             "math underflow (intern/aws)"

#define AWS_LOGIC_ERR                    (AWS_STS + TM_FAULT_SEG + 0x0019)
#define AWS_LOGIC_ERR_M                  "Error detected in driver's internal logic (intern/aws)"

#define AWS_FAST_FFT_NO_SINE_TABLES      (AWS_STS + TM_FAULT_SEG + 0x001A)
#define AWS_FAST_FFT_NO_SINE_TABLES_M    "Optimized FFT routine requires sine table initialization (intern/aws)"

#define AWS_FFT_BAD_LENGTH               (AWS_STS + TM_FAULT_SEG + 0x001B)
#define AWS_FFT_BAD_LENGTH_M             "FFT length must be a power of 2 (intern/aws)"

#define AWS_BAD_HEAD_NUMBER              (AWS_STS + TM_FAULT_SEG + 0x001C)
#define AWS_BAD_HEAD_NUMBER_M            "The head number specified is not valid (ltx/aws)"

#define AWS_BAD_IU_NAME                  (AWS_STS + TM_FAULT_SEG + 0x001D)
#define AWS_BAD_IU_NAME_M                "The IU name specified is not valid (ltx/aws)"

#define AWS_STRING_TOO_LONG              (AWS_STS + TM_FAULT_SEG + 0x001E)
#define AWS_STRING_TOO_LONG_M            "The string input is too long (ltx/aws)"

#define AWS_BASELINE_OVERFLOW            (AWS_STS + TM_FAULT_SEG + 0x001F)
#define AWS_BASELINE_OVERFLOW_M          "This baseline entry exceeds baseline table memory (ltx/aws)"

/* AWS driver defined faults */

#define AWS_INTERNAL_ERROR               (AWS_STS + TM_FAULT_SEG + 0x0020)
#define AWS_INTERNAL_ERROR_M             "aws internal error (aws)"

#define AWS_GPIB_WRITE_TO                (AWS_STS + TM_FAULT_SEG + 0x0021)
#define AWS_GPIB_WRITE_TO_M              "time out writing to gpib bus (aws)"

#define AWS_GPIB_READ_TO                 (AWS_STS + TM_FAULT_SEG + 0x0022)
#define AWS_GPIB_READ_TO_M               "time out reading from gpib bus (aws)"

#define AWS_NOT_INITALIZED               (AWS_STS + TM_FAULT_SEG + 0x0023)
#define AWS_NOT_INITALIZED_M             "aws has not been initialized (aws)"

#define AWS_UNAME_NOT_FOUND              (AWS_STS + TM_FAULT_SEG + 0x0024)
#define AWS_UNAME_NOT_FOUND_M            "user waveform name not found (aws)"

#define AWS_NAME_TABLE_FULL              (AWS_STS + TM_FAULT_SEG + 0x0025)
#define AWS_NAME_TABLE_FULL_M            "user waveform name table full (aws)"

#define AWS_BAD_HW                       (AWS_STS + TM_FAULT_SEG + 0x0026)
#define AWS_BAD_HW_M                     "aws bad hardware type (aws)"

#define AWS_BAD_OUTPUT                   (AWS_STS + TM_FAULT_SEG + 0x0027)
#define AWS_BAD_OUTPUT_M                 "aws bad output type (aws)"

#define AWS_BAD_W_MODE                   (AWS_STS + TM_FAULT_SEG + 0x0028)
#define AWS_BAD_W_MODE_M                 "aws bad waveform mode (aws)"

#define AWS_800_B_BAD_AMP                (AWS_STS + TM_FAULT_SEG + 0x0029)
#define AWS_800_B_BAD_AMP_M              "AWS800: output B: amplitude out of range (ltx/aws)"

#define AWS_800_A_BAD_AMP                (AWS_STS + TM_FAULT_SEG + 0x002A)
#define AWS_800_A_BAD_AMP_M              "AWS800: output A: amplitude out of range (ltx/aws)"

#define AWS_1000_B_BAD_AMP               (AWS_STS + TM_FAULT_SEG + 0x002B)
#define AWS_1000_B_BAD_AMP_M             "AWS1000: output B: amplitude out of range (ltx/aws)"

#define AWS_1000_A_BAD_AMP               (AWS_STS + TM_FAULT_SEG + 0x002C)
#define AWS_1000_A_BAD_AMP_M             "AWS1000: output A: amplitude out of range (ltx/aws)"

#define AWS_800_B_BAD_OFF                (AWS_STS + TM_FAULT_SEG + 0x002D)
#define AWS_800_B_BAD_OFF_M              "AWS800: output B: offset out of range (ltx/aws)"

#define AWS_800_A_BAD_OFF                (AWS_STS + TM_FAULT_SEG + 0x002E)
#define AWS_800_A_BAD_OFF_M              "AWS800: output A: offset out of range (ltx/aws)"

#define AWS_1000_B_BAD_OFF               (AWS_STS + TM_FAULT_SEG + 0x002F)
#define AWS_1000_B_BAD_OFF_M             "AWS1000: output B: offset out of range (ltx/aws)"

#define AWS_1000_A_BAD_OFF               (AWS_STS + TM_FAULT_SEG + 0x0030)
#define AWS_1000_A_BAD_OFF_M             "AWS1000: output A: offset out of range (ltx/aws)"

#define AWS_STORE_SS_ERR                 (AWS_STS + TM_FAULT_SEG + 0x0031)
#define AWS_STORE_SS_ERR_M               "error storing aws state (aws)"

#define AWS_LOAD_SS_ERR                  (AWS_STS + TM_FAULT_SEG + 0x0032)
#define AWS_LOAD_SS_ERR_M                "error loading state (aws)"

#define AWS_ALLOT_SS_ERR                 (AWS_STS + TM_FAULT_SEG + 0x0033)
#define AWS_ALLOT_SS_ERR_M               "error allocating state (aws)"

#define AWS_SET_INT_CLK_IN_STD_MODE      (AWS_STS + TM_FAULT_SEG + 0x0034)
#define AWS_SET_INT_CLK_IN_STD_MODE_M    "internal clock can not be used with std waveforms (aws)"

#define AWS_SET_FREQ_IN_POLY_MODE        (AWS_STS + TM_FAULT_SEG + 0x0035)
#define AWS_SET_FREQ_IN_POLY_MODE_M      "set frequency can only be used with std waveforms (aws)"

#define AWS_1000_BAD_TRIG                (AWS_STS + TM_FAULT_SEG + 0x0036)
#define AWS_1000_BAD_TRIG_M              "AWS1000: bad trigger mode (aws)"

#define AWS_800_BAD_TRIG                 (AWS_STS + TM_FAULT_SEG + 0x0037)
#define AWS_800_BAD_TRIG_M               "AWS800: bad trigger mode (aws)"

#define AWS_1000_BAD_CLOCK               (AWS_STS + TM_FAULT_SEG + 0x0038)
#define AWS_1000_BAD_CLOCK_M             "AWS1000: bad clock source (aws)"

#define AWS_800_BAD_CLOCK                (AWS_STS + TM_FAULT_SEG + 0x0039)
#define AWS_800_BAD_CLOCK_M              "AWS800: bad clock source (aws)"

#define AWS_BAD_STD_WAVE                 (AWS_STS + TM_FAULT_SEG + 0x003A)
#define AWS_BAD_STD_WAVE_M               "bad standard waveform (aws)"

#define AWS_SDCL_ERROR                   (AWS_STS + TM_FAULT_SEG + 0x003B)
#define AWS_SDCL_ERROR_M                 "error sending device clear to aws (aws)"

#define AWS_SPOLL_GPIB_ERROR             (AWS_STS + TM_FAULT_SEG + 0x003C)
#define AWS_SPOLL_GPIB_ERROR_M           "error polling aws (aws)"

#define AWS_UNKNOWN_GLOBAL_OP            (AWS_STS + TM_FAULT_SEG + 0x003D)
#define AWS_UNKNOWN_GLOBAL_OP_M          "global opcode not implemented (aws)"

#define AWS_PRESCALE_ARRAY_BAD_DIM       (AWS_STS + TM_FAULT_SEG + 0x003E)
#define AWS_PRESCALE_ARRAY_BAD_DIM_M     "prescale array must be 20 elements larger than float array (aws)"

#define AWS_BAD_WAVEFORM_NAME            (AWS_STS + TM_FAULT_SEG + 0x003F)
#define AWS_BAD_WAVEFORM_NAME_M          "bad waveform name (aws)"

#define AWS_DUPLICATE_WAVEFORM_NAME      (AWS_STS + TM_FAULT_SEG + 0x0040)
#define AWS_DUPLICATE_WAVEFORM_NAME_M    "duplicate waveform name (aws)"

#define AWS_2K_NOT_ENUF_PTS              (AWS_STS + TM_FAULT_SEG + 0x0041)
#define AWS_2K_NOT_ENUF_PTS_M            "AWS2000: not enough waveform data points, the minimum is 512 (aws)"

#define AWS_2K_MOD32_PTS                 (AWS_STS + TM_FAULT_SEG + 0x0042)
#define AWS_2K_MOD32_PTS_M               "AWS2000: bad number of waveform data points, must be a multiple of 32 (aws)"

#define AWS_STS_2K_WARN                  (AWS_STS + TM_FAULT_SEG + 0x0043)
#define AWS_STS_2K_WARN_M                "AWS2000: <Warning:> was received in reply string from aws2000 (ltx/aws)"

#define AWS_STS_2K_ERR                   (AWS_STS + TM_FAULT_SEG + 0x0044)
#define AWS_STS_2K_ERR_M                 "AWS2000: <Error:> was received in reply string from aws2000 (ltx/aws)"

#define AWS_STS_2K_UNKN                  (AWS_STS + TM_FAULT_SEG + 0x0045)
#define AWS_STS_2K_UNKN_M                "AWS2000: <Unknown:> Error was received in reply string from aws2000 (ltx/aws)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define AWS_ILLEGAL_TIMER_PERIOD         (AWS_STS + TM_P_ALARM_SEG + 0x0001)
#define AWS_ILLEGAL_TIMER_PERIOD_M       "illegal timer period (ltx/aws)"

#define AWS_ILLEGAL_ALARM_STS_CODE       (AWS_STS + TM_P_ALARM_SEG + 0x0002)
#define AWS_ILLEGAL_ALARM_STS_CODE_M     "illegal alarm status code (ltx/aws)"

/* AWS driver defined permanent alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define AWS_NESTED_EVENTS                (AWS_STS + TM_T_ALARM_SEG + 0x0001)
#define AWS_NESTED_EVENTS_M              "nested events have occurred (ltx/aws)"

#define AWS_INTR_HANDLER_NOT_INIT        (AWS_STS + TM_T_ALARM_SEG + 0x0002)
#define AWS_INTR_HANDLER_NOT_INIT_M      "interrupt handler not initialized (ltx/aws)"

#define AWS_WATCHDOG_TIMEOUT             (AWS_STS + TM_T_ALARM_SEG + 0x0003)
#define AWS_WATCHDOG_TIMEOUT_M           "watchdog timer timed out (ltx/aws)"

#define AWS_MANY_USE_STATES              (AWS_STS + TM_T_ALARM_SEG + 0x0004)
#define AWS_MANY_USE_STATES_M            "stored states number exceeded half of total (ltx/aws)"

#define AWS_LARGE_USE_MEM                (AWS_STS + TM_T_ALARM_SEG + 0x0005)
#define AWS_LARGE_USE_MEM_M              "desired dynamic memory exceeded half of total (ltx/aws)"

/* AWS driver defined transient alarms */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define AWS_MAX_FAULT          0x0045
#define AWS_MAX_P_ALARM        0x0002
#define AWS_MAX_T_ALARM        0x0005

/* end_ignore */
