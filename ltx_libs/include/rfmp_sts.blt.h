/*
 * include/include/rfmp_sts.blt.h -- Alarm and fault status codes for the RFMP driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:21 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define RFMP_BAD_EVENT                   (RFMP_STS + TM_FAULT_SEG + 0x0001)
#define RFMP_BAD_EVENT_M                 "bad event number (ltx/rfmp)"

#define RFMP_BAD_NORMAL_MODE             (RFMP_STS + TM_FAULT_SEG + 0x0002)
#define RFMP_BAD_NORMAL_MODE_M           "bad normal mode command (ltx/rfmp)"

#define RFMP_BAD_COMMAND                 (RFMP_STS + TM_FAULT_SEG + 0x0003)
#define RFMP_BAD_COMMAND_M               "bad command mode command (ltx/rfmp)"

#define RFMP_BAD_COOKIE                  (RFMP_STS + TM_FAULT_SEG + 0x0004)
#define RFMP_BAD_COOKIE_M                "bad cookie mode command (ltx/rfmp)"

#define RFMP_BAD_OPCODE_FOUND            (RFMP_STS + TM_FAULT_SEG + 0x0005)
#define RFMP_BAD_OPCODE_FOUND_M          "illegal operation requested (intern/rfmp)"

#define RFMP_BAD_HANDSHAKE               (RFMP_STS + TM_FAULT_SEG + 0x0006)
#define RFMP_BAD_HANDSHAKE_M             "bad tc-tm communication handshake (intern/rfmp)"

#define RFMP_PANIC                       (RFMP_STS + TM_FAULT_SEG + 0x0007)
#define RFMP_PANIC_M                     "software panic - oops (intern/rfmp)"

#define RFMP_BAD_BANK                    (RFMP_STS + TM_FAULT_SEG + 0x0008)
#define RFMP_BAD_BANK_M                  "illegal controller number (ltx/rfmp)"

#define RFMP_PM_EVENT_FAIL               (RFMP_STS + TM_FAULT_SEG + 0x0009)
#define RFMP_PM_EVENT_FAIL_M             "failed pm ram - event test (intern/rfmp)"

#define RFMP_BAD_LCL_VAR                 (RFMP_STS + TM_FAULT_SEG + 0x000A)
#define RFMP_BAD_LCL_VAR_M               "illegal tm variable id (intern/rfmp)"

#define RFMP_BAD_LCL_LST                 (RFMP_STS + TM_FAULT_SEG + 0x000B)
#define RFMP_BAD_LCL_LST_M               "illegal local list id (intern/rfmp)"

#define RFMP_BAD_STORED_STATE            (RFMP_STS + TM_FAULT_SEG + 0x000C)
#define RFMP_BAD_STORED_STATE_M          "illegal stored state id (intern/rfmp)"

#define RFMP_ALARMED_STATE               (RFMP_STS + TM_FAULT_SEG + 0x000D)
#define RFMP_ALARMED_STATE_M             "attempt to store a state with active alarms (ltx/rfmp)"

#define RFMP_BAD_ADDRESS                 (RFMP_STS + TM_FAULT_SEG + 0x000E)
#define RFMP_BAD_ADDRESS_M               "illegal read or write address (intern/rfmp)"

#define RFMP_BAD_LIST2                   (RFMP_STS + TM_FAULT_SEG + 0x000F)
#define RFMP_BAD_LIST2_M                 "local list id too big (intern/rfmp)"

#define RFMP_ILLEGAL_TIMER_READ          (RFMP_STS + TM_FAULT_SEG + 0x0010)
#define RFMP_ILLEGAL_TIMER_READ_M        "timer must be stopped to be read (intern/rfmp)"

#define RFMP_OUT_OF_MEMORY               (RFMP_STS + TM_FAULT_SEG + 0x0011)
#define RFMP_OUT_OF_MEMORY_M             "out of allocatable processor memory (intern/rfmp)"

#define RFMP_BUS_ERROR                   (RFMP_STS + TM_FAULT_SEG + 0x0012)
#define RFMP_BUS_ERROR_M                 "Received a Processor BUS ERROR (ltx/rfmp)"

#define RFMP_ADR_ERROR                   (RFMP_STS + TM_FAULT_SEG + 0x0013)
#define RFMP_ADR_ERROR_M                 "Received a Processor ADDRESS ERROR (ltx/rfmp)"

#define RFMP_NO_ACTIVE_HEAD              (RFMP_STS + TM_FAULT_SEG + 0x0014)
#define RFMP_NO_ACTIVE_HEAD_M            "No active head received (ltx/rfmp)"

#define RFMP_BAD_USE_STATES              (RFMP_STS + TM_FAULT_SEG + 0x0015)
#define RFMP_BAD_USE_STATES_M            "Stored states number exceeded allowed total (ltx/rfmp)"

#define RFMP_BAD_USE_DYN_MEM             (RFMP_STS + TM_FAULT_SEG + 0x0016)
#define RFMP_BAD_USE_DYN_MEM_M           "Amount of dynamic memory exceeded allowed total (ltx/rfmp)"

#define RFMP_MATH_OVERFLOW               (RFMP_STS + TM_FAULT_SEG + 0x0017)
#define RFMP_MATH_OVERFLOW_M             "math overflow (intern/rfmp)"

#define RFMP_MATH_UNDERFLOW              (RFMP_STS + TM_FAULT_SEG + 0x0018)
#define RFMP_MATH_UNDERFLOW_M            "math underflow (intern/rfmp)"

#define RFMP_LOGIC_ERR                   (RFMP_STS + TM_FAULT_SEG + 0x0019)
#define RFMP_LOGIC_ERR_M                 "Error detected in driver's internal logic (intern/rfmp)"

#define RFMP_FAST_FFT_NO_SINE_TABLES     (RFMP_STS + TM_FAULT_SEG + 0x001A)
#define RFMP_FAST_FFT_NO_SINE_TABLES_M   "Optimized FFT routine requires sine table initialization (intern/rfmp)"

#define RFMP_FFT_BAD_LENGTH              (RFMP_STS + TM_FAULT_SEG + 0x001B)
#define RFMP_FFT_BAD_LENGTH_M            "FFT length must be a power of 2 (intern/rfmp)"

#define RFMP_BAD_HEAD_NUMBER             (RFMP_STS + TM_FAULT_SEG + 0x001C)
#define RFMP_BAD_HEAD_NUMBER_M           "The head number specified is not valid (ltx/rfmp)"

#define RFMP_BAD_IU_NAME                 (RFMP_STS + TM_FAULT_SEG + 0x001D)
#define RFMP_BAD_IU_NAME_M               "The IU name specified is not valid (ltx/rfmp)"

#define RFMP_STRING_TOO_LONG             (RFMP_STS + TM_FAULT_SEG + 0x001E)
#define RFMP_STRING_TOO_LONG_M           "The string input is too long (ltx/rfmp)"

#define RFMP_BASELINE_OVERFLOW           (RFMP_STS + TM_FAULT_SEG + 0x001F)
#define RFMP_BASELINE_OVERFLOW_M         "This baseline entry exceeds baseline table memory (ltx/rfmp)"

/* RFMP driver defined faults */

#define RFMP_BAD_GB_DATA                 (RFMP_STS + TM_FAULT_SEG + 0x0020)
#define RFMP_BAD_GB_DATA_M               "Bad global mode command (ltx/rfmp)"

#define RFMP_BAD_LCL_VAR_MAX             (RFMP_STS + TM_FAULT_SEG + 0x0021)
#define RFMP_BAD_LCL_VAR_MAX_M           "Illegal max local var specified (ltx/rfmp)"

#define RFMP_INVALID_LCL_VAR             (RFMP_STS + TM_FAULT_SEG + 0x0022)
#define RFMP_INVALID_LCL_VAR_M           "Invalid local variable number specified (ltx/rfmp)"

#define RFMP_BAD_CAL_FACTOR_OFFSET       (RFMP_STS + TM_FAULT_SEG + 0x0023)
#define RFMP_BAD_CAL_FACTOR_OFFSET_M     "Calfactor quad port offset out of range (ltx/rfmp)"

#define RFMP_MATH_BAD_FP_OPER            (RFMP_STS + TM_FAULT_SEG + 0x0024)
#define RFMP_MATH_BAD_FP_OPER_M          "FPU floating-point operand error (ltx/rfmp)"

#define RFMP_MATH_DIV_BY_ZERO            (RFMP_STS + TM_FAULT_SEG + 0x0025)
#define RFMP_MATH_DIV_BY_ZERO_M          "FPU divide by zero detected (ltx/rfmp)"

#define RFMP_MATH_BAD_LOG_RNG            (RFMP_STS + TM_FAULT_SEG + 0x0026)
#define RFMP_MATH_BAD_LOG_RNG_M          "Bad log range (ltx/rfmp)"

#define RFMP_LCL_VAR_DEPTH_EXCEEDED      (RFMP_STS + TM_FAULT_SEG + 0x0027)
#define RFMP_LCL_VAR_DEPTH_EXCEEDED_M    "Indexed local variable depth exceeded (ltx/rfmp)"

#define RFMP_UNEXPECTED_ERROR            (RFMP_STS + TM_FAULT_SEG + 0x0028)
#define RFMP_UNEXPECTED_ERROR_M          "Fatal software error while handling alarms (ltx/rfmp)"

#define RFMP_NUM_SRC_FREQ_DATA           (RFMP_STS + TM_FAULT_SEG + 0x0029)
#define RFMP_NUM_SRC_FREQ_DATA_M         "Invalid # of frequency values in set rfmp source stmt (ltx/rfmp)"

#define RFMP_NUM_SRC_LVL_DATA            (RFMP_STS + TM_FAULT_SEG + 0x002A)
#define RFMP_NUM_SRC_LVL_DATA_M          "Invalid # of level values in set rfmp source stmt (ltx/rfmp)"

#define RFMP_NUM_SRC_MAX_LVL_DATA        (RFMP_STS + TM_FAULT_SEG + 0x002B)
#define RFMP_NUM_SRC_MAX_LVL_DATA_M      "Invalid # of max level values in set rfmp source stmt (ltx/rfmp)"

#define RFMP_BAD_FREQ_VALUE              (RFMP_STS + TM_FAULT_SEG + 0x002C)
#define RFMP_BAD_FREQ_VALUE_M            "Invalid frequency specified, max is 3Ghz, min is 5Khz (ltx/rfmp)"

#define RFMP_BAD_LVL_VALUE               (RFMP_STS + TM_FAULT_SEG + 0x002D)
#define RFMP_BAD_LVL_VALUE_M             "Invalid level specified (ltx/rfmp)"

#define RFMP_BAD_MAX_LVL_VALUE           (RFMP_STS + TM_FAULT_SEG + 0x002E)
#define RFMP_BAD_MAX_LVL_VALUE_M         "Invalid SMIQ max level specified, max is +13dBm, min is -143.9dBm (ltx/rfmp)"

#define RFMP_GPIB_WRITE_ERROR            (RFMP_STS + TM_FAULT_SEG + 0x002F)
#define RFMP_GPIB_WRITE_ERROR_M          "Error Writing Data to GPIB Bus (ltx/rfmp)"

#define RFMP_GPIB_READ_ERROR             (RFMP_STS + TM_FAULT_SEG + 0x0030)
#define RFMP_GPIB_READ_ERROR_M           "Error Reading Data from GPIB Bus (ltx/rfmp)"

#define RFMP_GPIB_INIT_ERROR             (RFMP_STS + TM_FAULT_SEG + 0x0031)
#define RFMP_GPIB_INIT_ERROR_M           "Error Initializing GPIB Bus (ltx/rfmp)"

#define RFMP_BAD_RESBW_VALUE             (RFMP_STS + TM_FAULT_SEG + 0x0032)
#define RFMP_BAD_RESBW_VALUE_M           "Invalid Resolution Bandwidth value detected (ltx/rfmp)"

#define RFMP_MEAS_TIMING_ERROR           (RFMP_STS + TM_FAULT_SEG + 0x0033)
#define RFMP_MEAS_TIMING_ERROR_M         "Timing Error occurred during measurement (ltx/rfmp)"

#define RFMP_INV_MEAS_RANGE              (RFMP_STS + TM_FAULT_SEG + 0x0034)
#define RFMP_INV_MEAS_RANGE_M            "Specified level can't be converted to valid measure range (ltx/rfmp)"

#define RFMP_MEAS_CW_MISMATCH            (RFMP_STS + TM_FAULT_SEG + 0x0035)
#define RFMP_MEAS_CW_MISMATCH_M          "Current measure port mode prevents CW measurement (ltx/rfmp)"

#define RFMP_MEAS_RMS_MISMATCH           (RFMP_STS + TM_FAULT_SEG + 0x0036)
#define RFMP_MEAS_RMS_MISMATCH_M         "Current measure port mode prevents RMS measurement (ltx/rfmp)"

#define RFMP_MEAS_FREQ_MISMATCH          (RFMP_STS + TM_FAULT_SEG + 0x0037)
#define RFMP_MEAS_FREQ_MISMATCH_M        "Current measure port mode prevents FREQ measurement (ltx/rfmp)"

#define RFMP_MEAS_MAG_MISMATCH           (RFMP_STS + TM_FAULT_SEG + 0x0038)
#define RFMP_MEAS_MAG_MISMATCH_M         "Current measure port mode prevents MAG SPECTRUM measurement (ltx/rfmp)"

#define RFMP_MEAS_COMPLEX_MISMATCH       (RFMP_STS + TM_FAULT_SEG + 0x0039)
#define RFMP_MEAS_COMPLEX_MISMATCH_M     "Current measure port mode prevents COMPLEX SPECTRUM measurement (ltx/rfmp)"

#define RFMP_MEAS_DOMAIN_MISMATCH        (RFMP_STS + TM_FAULT_SEG + 0x003A)
#define RFMP_MEAS_DOMAIN_MISMATCH_M      "Current measure port mode prevents TIME DOMAIN measurement (ltx/rfmp)"

#define RFMP_MEAS_RATIO_MISMATCH         (RFMP_STS + TM_FAULT_SEG + 0x003B)
#define RFMP_MEAS_RATIO_MISMATCH_M       "Current measure port mode prevents RATIO measurement (ltx/rfmp)"

#define RFMP_MEAS_NOISE_MISMATCH         (RFMP_STS + TM_FAULT_SEG + 0x003C)
#define RFMP_MEAS_NOISE_MISMATCH_M       "Current measure port mode prevents NOISE measurement (ltx/rfmp)"

#define RFMP_MEAS_FIFO_NOT_EMPTY         (RFMP_STS + TM_FAULT_SEG + 0x003D)
#define RFMP_MEAS_FIFO_NOT_EMPTY_M       "Measure Fifo is not empty at start of measurement (ltx/rfmp)"

#define RFMP_MEAS_DATA_LOST              (RFMP_STS + TM_FAULT_SEG + 0x003E)
#define RFMP_MEAS_DATA_LOST_M            "Measure Fifo Empty detected before all data retrieved (ltx/rfmp)"

#define RFMP_INV_SAVE_RAW_DATA           (RFMP_STS + TM_FAULT_SEG + 0x003F)
#define RFMP_INV_SAVE_RAW_DATA_M         "Need a word or lword array for raw data (ltx/rfmp)"

#define RFMP_INV_SAVE_CONV_DATA          (RFMP_STS + TM_FAULT_SEG + 0x0040)
#define RFMP_INV_SAVE_CONV_DATA_M        "Need a float array for converted data (ltx/rfmp)"

#define RFMP_READ_SAVE_DEBUG_ONLY        (RFMP_STS + TM_FAULT_SEG + 0x0041)
#define RFMP_READ_SAVE_DEBUG_ONLY_M      "Read measure buffers available only with debug driver (ltx/rfmp)"

#define RFMP_BAD_REGISTER_NUMBER         (RFMP_STS + TM_FAULT_SEG + 0x0042)
#define RFMP_BAD_REGISTER_NUMBER_M       "Invalid register number specified (ltx/rfmp)"

#define RFMP_BAD_GENERATOR_NUMBER        (RFMP_STS + TM_FAULT_SEG + 0x0043)
#define RFMP_BAD_GENERATOR_NUMBER_M      "Invalid generator number specified (ltx/rfmp)"

#define RFMP_SRC_PORT1_FREQ              (RFMP_STS + TM_FAULT_SEG + 0x0044)
#define RFMP_SRC_PORT1_FREQ_M            "Invalid Source Port 1 Frequency specified (ltx/rfmp)"

#define RFMP_SRC_PORT1_LVL               (RFMP_STS + TM_FAULT_SEG + 0x0045)
#define RFMP_SRC_PORT1_LVL_M             "Invalid Source Port 1 level specified (ltx/rfmp)"

#define RFMP_SRC_PORT1_MAX_LVL           (RFMP_STS + TM_FAULT_SEG + 0x0046)
#define RFMP_SRC_PORT1_MAX_LVL_M         "Invalid Source Port 1 max level specified (ltx/rfmp)"

#define RFMP_SRC_PORT1_TT_FREQ           (RFMP_STS + TM_FAULT_SEG + 0x0047)
#define RFMP_SRC_PORT1_TT_FREQ_M         "Invalid Source Port 1 Two tone Frequency specified (ltx/rfmp)"

#define RFMP_SRC_PORT1_TT_LVL            (RFMP_STS + TM_FAULT_SEG + 0x0048)
#define RFMP_SRC_PORT1_TT_LVL_M          "Invalid Source Port 1 Two tone level specified (ltx/rfmp)"

#define RFMP_SRC_PORT1_TT_MAX_LVL        (RFMP_STS + TM_FAULT_SEG + 0x0049)
#define RFMP_SRC_PORT1_TT_MAX_LVL_M      "Invalid Source Port 1 Tow tone max level specified (ltx/rfmp)"

#define RFMP_SRC_PORT234_FREQ            (RFMP_STS + TM_FAULT_SEG + 0x004A)
#define RFMP_SRC_PORT234_FREQ_M          "Invalid Source Port 2-4 Frequency specified (ltx/rfmp)"

#define RFMP_SRC_PORT234_LVL             (RFMP_STS + TM_FAULT_SEG + 0x004B)
#define RFMP_SRC_PORT234_LVL_M           "Invalid Source Port 2-4 level specified (ltx/rfmp)"

#define RFMP_SRC_PORT234_MAX_LVL         (RFMP_STS + TM_FAULT_SEG + 0x004C)
#define RFMP_SRC_PORT234_MAX_LVL_M       "Invalid Source port 2-4 max level specified (ltx/rfmp)"

#define RFMP_SRC_PORT234_TT_FREQ         (RFMP_STS + TM_FAULT_SEG + 0x004D)
#define RFMP_SRC_PORT234_TT_FREQ_M       "Invalid Source Port 2-4 Two tone Frequency specified (ltx/rfmp)"

#define RFMP_SRC_PORT234_TT_LVL          (RFMP_STS + TM_FAULT_SEG + 0x004E)
#define RFMP_SRC_PORT234_TT_LVL_M        "Invalid Source Port 2-4 Two tone level specified (ltx/rfmp)"

#define RFMP_SRC_PORT234_TT_MAX_LVL      (RFMP_STS + TM_FAULT_SEG + 0x004F)
#define RFMP_SRC_PORT234_TT_MAX_LVL_M    "Invalid Source Port 2-4 Tow tone max level specified (ltx/rfmp)"

#define RFMP_AUX_SRC_PORT_FREQ           (RFMP_STS + TM_FAULT_SEG + 0x0050)
#define RFMP_AUX_SRC_PORT_FREQ_M         "Invalid Aux Source Frequency specified (ltx/rfmp)"

#define RFMP_AUX_SRC_PORT_LVL            (RFMP_STS + TM_FAULT_SEG + 0x0051)
#define RFMP_AUX_SRC_PORT_LVL_M          "Invalid Aux Source level specified (ltx/rfmp)"

#define RFMP_AUX_SRC_PORT_MAX_LVL        (RFMP_STS + TM_FAULT_SEG + 0x0052)
#define RFMP_AUX_SRC_PORT_MAX_LVL_M      "Invalid Aux Source max level specified (ltx/rfmp)"

#define RFMP_MEASURE_PORT_LO_FREQ        (RFMP_STS + TM_FAULT_SEG + 0x0053)
#define RFMP_MEASURE_PORT_LO_FREQ_M      "Invalid Measure Port Frequency specified (ltx/rfmp)"

#define RFMP_MEASURE_PORT_LO_LVL         (RFMP_STS + TM_FAULT_SEG + 0x0054)
#define RFMP_MEASURE_PORT_LO_LVL_M       "Invalid Measure Port level specified for requested frequency (ltx/rfmp)"

#define RFMP_MEASURE_PORT_LO_MAX_LVL     (RFMP_STS + TM_FAULT_SEG + 0x0055)
#define RFMP_MEASURE_PORT_LO_MAX_LVL_M   "Invalid Measure Port max level specified for requested frequency (ltx/rfmp)"

#define RFMP_MEASURE_PORT_HI_FREQ        (RFMP_STS + TM_FAULT_SEG + 0x0056)
#define RFMP_MEASURE_PORT_HI_FREQ_M      "Invalid Measure Port Frequency specified (ltx/rfmp)"

#define RFMP_MEASURE_PORT_HI_LVL         (RFMP_STS + TM_FAULT_SEG + 0x0057)
#define RFMP_MEASURE_PORT_HI_LVL_M       "Invalid Measure Port level specified for requested frequency (ltx/rfmp)"

#define RFMP_MEASURE_PORT_HI_MAX_LVL     (RFMP_STS + TM_FAULT_SEG + 0x0058)
#define RFMP_MEASURE_PORT_HI_MAX_LVL_M   "Invalid Measure Port max level specified for requested frequency (ltx/rfmp)"

#define RFMP_MEASURE_HI_ULTIMATE_LVL     (RFMP_STS + TM_FAULT_SEG + 0x0059)
#define RFMP_MEASURE_HI_ULTIMATE_LVL_M   "Invalid Measure Port max level specified (ltx/rfmp)"

#define RFMP_FREQ_OUTSIDE_CAL_RANGE      (RFMP_STS + TM_FAULT_SEG + 0x005A)
#define RFMP_FREQ_OUTSIDE_CAL_RANGE_M    "Frequency is outside of calibration range (ltx/rfmp)"

#define RFMP_SW_FAULT                    (RFMP_STS + TM_FAULT_SEG + 0x005B)
#define RFMP_SW_FAULT_M                  "Software Detected Illogical condition (Notify LTX) (ltx/rfmp)"

#define RFMP_INVALID_PORT_DATA           (RFMP_STS + TM_FAULT_SEG + 0x005C)
#define RFMP_INVALID_PORT_DATA_M         "Some or all of the specified ports do not exist (ltx/rfmp)"

#define RFMP_GPIB_ERROR_BIT              (RFMP_STS + TM_FAULT_SEG + 0x005D)
#define RFMP_GPIB_ERROR_BIT_M            "Detected error bit set in GPIB status (ltx/rfmp)"

#define RFMP_GPIB_TIMEOUT                (RFMP_STS + TM_FAULT_SEG + 0x005E)
#define RFMP_GPIB_TIMEOUT_M              "GPIB timed out (ltx/rfmp)"

#define RFMP_GPIB_RD_STATUS0_ERR         (RFMP_STS + TM_FAULT_SEG + 0x005F)
#define RFMP_GPIB_RD_STATUS0_ERR_M       "GPIB error while reading status 0 (ltx/rfmp)"

#define RFMP_GPIB_ILLEGAL_CHANNEL        (RFMP_STS + TM_FAULT_SEG + 0x0060)
#define RFMP_GPIB_ILLEGAL_CHANNEL_M      "SW detected illegal GPIB channel (ltx/rfmp)"

#define RFMP_RF_GENERATOR_NOT_AVAIL      (RFMP_STS + TM_FAULT_SEG + 0x0061)
#define RFMP_RF_GENERATOR_NOT_AVAIL_M    "The required RF generator is not in the system (ltx/rfmp)"

#define RFMP_RF_GENERATOR_BUSY           (RFMP_STS + TM_FAULT_SEG + 0x0062)
#define RFMP_RF_GENERATOR_BUSY_M         "The required RF generator is in use on another port (ltx/rfmp)"

#define RFMP_PORT_BUSY                   (RFMP_STS + TM_FAULT_SEG + 0x0063)
#define RFMP_PORT_BUSY_M                 "The port must be disconnected before new connection can be made (ltx/rfmp)"

#define RFMP_LO_IN_USE                   (RFMP_STS + TM_FAULT_SEG + 0x0064)
#define RFMP_LO_IN_USE_M                 "LO in use. Must disconnect before changing mode (ltx/rfmp)"

#define RFMP_LO_IS_MEASURE               (RFMP_STS + TM_FAULT_SEG + 0x0065)
#define RFMP_LO_IS_MEASURE_M             "LO is programmed as Measure. Cannot be used for source (ltx/rfmp)"

#define RFMP_LO_IS_SOURCE                (RFMP_STS + TM_FAULT_SEG + 0x0066)
#define RFMP_LO_IS_SOURCE_M              "LO is programmed as Source. Cannot be used for measure (ltx/rfmp)"

#define RFMP_CANT_FIND_VALID_ATTEN_PATH  (RFMP_STS + TM_FAULT_SEG + 0x0067)
#define RFMP_CANT_FIND_VALID_ATTEN_PATH_M "Requested levels or frequencies are outside rfmp capability (ltx/rfmp)"

#define RFMP_LEVEL_HIGHER_THAN_LIMIT     (RFMP_STS + TM_FAULT_SEG + 0x0068)
#define RFMP_LEVEL_HIGHER_THAN_LIMIT_M   "Level set higher than previously set limit (ltx/rfmp)"

#define RFMP_FREQ_TOO_HIGH_FOR_PATH      (RFMP_STS + TM_FAULT_SEG + 0x0069)
#define RFMP_FREQ_TOO_HIGH_FOR_PATH_M    "Frequency is too high for this attenuator path (ltx/rfmp)"

#define RFMP_FREQ_TOO_LOW_FOR_PATH       (RFMP_STS + TM_FAULT_SEG + 0x006A)
#define RFMP_FREQ_TOO_LOW_FOR_PATH_M     "Frequency is too low for this attenuator path (ltx/rfmp)"

#define RFMP_FREQ_TOO_LOW_FOR_GEN        (RFMP_STS + TM_FAULT_SEG + 0x006B)
#define RFMP_FREQ_TOO_LOW_FOR_GEN_M      "Frequency is too low for this generator (ltx/rfmp)"

#define RFMP_FREQ_TOO_HIGH_FOR_GEN       (RFMP_STS + TM_FAULT_SEG + 0x006C)
#define RFMP_FREQ_TOO_HIGH_FOR_GEN_M     "Frequency is too high for this generator (ltx/rfmp)"

#define RFMP_LEVEL_TOO_LOW_FOR_GEN       (RFMP_STS + TM_FAULT_SEG + 0x006D)
#define RFMP_LEVEL_TOO_LOW_FOR_GEN_M     "Power Level is too low for this generator (ltx/rfmp)"

#define RFMP_LEVEL_TOO_HIGH_FOR_GEN      (RFMP_STS + TM_FAULT_SEG + 0x006E)
#define RFMP_LEVEL_TOO_HIGH_FOR_GEN_M    "Power Level is too high for this generator (ltx/rfmp)"

#define RFMP_MEAS_AND_MEAS_SETUP_DISAGREE (RFMP_STS + TM_FAULT_SEG + 0x006F)
#define RFMP_MEAS_AND_MEAS_SETUP_DISAGREE_M "Bad measurement type for this measure setup (ltx/rfmp)"

#define RFMP_MEAS_AND_MEAS_PORT_DISAGREE (RFMP_STS + TM_FAULT_SEG + 0x0070)
#define RFMP_MEAS_AND_MEAS_PORT_DISAGREE_M "Bad port number for this measure setup (ltx/rfmp)"

#define RFMP_TOO_MANY_DATA_PTS_REQUESTED (RFMP_STS + TM_FAULT_SEG + 0x0071)
#define RFMP_TOO_MANY_DATA_PTS_REQUESTED_M "Too many data points requested (ltx/rfmp)"

#define RFMP_INVALID_ATTEN_PATH_SPECIFIED (RFMP_STS + TM_FAULT_SEG + 0x0072)
#define RFMP_INVALID_ATTEN_PATH_SPECIFIED_M "Invalid attenuator path specified for this setup (ltx/rfmp)"

#define RFMP_FVM_ILLEGAL_FOR_THIS_RESBW  (RFMP_STS + TM_FAULT_SEG + 0x0073)
#define RFMP_FVM_ILLEGAL_FOR_THIS_RESBW_M "Total rms is the only legal level calculation for this resbw value (ltx/rfmp)"

#define RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB (RFMP_STS + TM_FAULT_SEG + 0x0074)
#define RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB_M "Not enough room in flash for calfactors (ltx/rfmp)"

#define RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB (RFMP_STS + TM_FAULT_SEG + 0x0075)
#define RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB_M "Not enough room for calfactors to be read in (ltx/rfmp)"

#define RFMP_NO_CALFACTORS_TO_SEARCH     (RFMP_STS + TM_FAULT_SEG + 0x0076)
#define RFMP_NO_CALFACTORS_TO_SEARCH_M   "No calfactors entered on this head,port,path,etc. (ltx/rfmp)"

#define RFMP_NO_GEN_CALFACTORS_TO_SEARCH (RFMP_STS + TM_FAULT_SEG + 0x0077)
#define RFMP_NO_GEN_CALFACTORS_TO_SEARCH_M "No calfactors entered on this head,gen,mode,etc. (ltx/rfmp)"

#define RFMP_DUPLICATE_CAL_FREQ          (RFMP_STS + TM_FAULT_SEG + 0x0078)
#define RFMP_DUPLICATE_CAL_FREQ_M        "There are 2 calfactors at this frequency! (ltx/rfmp)"

#define RFMP_MEMORY_ERROR                (RFMP_STS + TM_FAULT_SEG + 0x0079)
#define RFMP_MEMORY_ERROR_M              "Out of TM memory (ltx/rfmp)"

#define RFMP_CAN_ONLY_DO_ONE_TAB         (RFMP_STS + TM_FAULT_SEG + 0x007A)
#define RFMP_CAN_ONLY_DO_ONE_TAB_M       "Can only do one cal table at a time (ltx/rfmp)"

#define RFMP_INVALID_PIN_DATA            (RFMP_STS + TM_FAULT_SEG + 0x007B)
#define RFMP_INVALID_PIN_DATA_M          "Invalid pin number or pin map contents (ltx/rfmp)"

#define RFMP_BAD_FLASH_CHECKSUM          (RFMP_STS + TM_FAULT_SEG + 0x007C)
#define RFMP_BAD_FLASH_CHECKSUM_M        "Calfactor memory corrupted, rerun calibration (ltx/rfmp)"

#define RFMP_MEAS_PATH_MISMATCH          (RFMP_STS + TM_FAULT_SEG + 0x007D)
#define RFMP_MEAS_PATH_MISMATCH_M        "Measure path does not match connection state(ltx/rfmp)"

#define RFMP_PORT_NOT_CONNECTED          (RFMP_STS + TM_FAULT_SEG + 0x007E)
#define RFMP_PORT_NOT_CONNECTED_M        "Some or all of the specified ports are not connected (ltx/rfmp)"

#define RFMP_SQA_SELF_TEST_FAILURE       (RFMP_STS + TM_FAULT_SEG + 0x007F)
#define RFMP_SQA_SELF_TEST_FAILURE_M     "Failed SQA self-test on this statement (ltx/rfmp)"

#define RFMP_THIS_FREQ_NOT_CALIBRATED    (RFMP_STS + TM_FAULT_SEG + 0x0080)
#define RFMP_THIS_FREQ_NOT_CALIBRATED_M  "This frequency is not calibrated (ltx/rfmp)"

#define RFMP_BAD_ERROR_INDEX             (RFMP_STS + TM_FAULT_SEG + 0x0081)
#define RFMP_BAD_ERROR_INDEX_M           "Illegal entry for Error Index (ltx/rfmp)"

#define RFMP_BAD_SRC_PATH_TYPE           (RFMP_STS + TM_FAULT_SEG + 0x0082)
#define RFMP_BAD_SRC_PATH_TYPE_M         "Illegal entry for src path type (ltx/rfmp)"

#define RFMP_BAD_REAL_IMAG_TYPE          (RFMP_STS + TM_FAULT_SEG + 0x0083)
#define RFMP_BAD_REAL_IMAG_TYPE_M        "Illegal entry for real/imag type (ltx/rfmp)"

#define RFMP_BAD_FAST_MODE_LEVEL_RANGE   (RFMP_STS + TM_FAULT_SEG + 0x0084)
#define RFMP_BAD_FAST_MODE_LEVEL_RANGE_M "Illegal Fast Mode range (max-min) > 100.0 dBm (ltx/rfmp)"

#define RFMP_BAD_FAST_MODE_LEVEL_VALUE   (RFMP_STS + TM_FAULT_SEG + 0x0085)
#define RFMP_BAD_FAST_MODE_LEVEL_VALUE_M "Error: Min l1/l2 value must be less than max l1/l2 value (ltx/rfmp)"

#define RFMP_GENS_HAVE_DIFFERENT_MODES   (RFMP_STS + TM_FAULT_SEG + 0x0086)
#define RFMP_GENS_HAVE_DIFFERENT_MODES_M "Execute 'set rfmp source to fast/standard range' to sync gens on same mode(ltx/rfmp)"

#define RFMP_MODULE_0_STILL_CONNECTED    (RFMP_STS + TM_FAULT_SEG + 0x0087)
#define RFMP_MODULE_0_STILL_CONNECTED_M  "Error: Testhead module 0 (ports 1,3,5,7) is still connected. (ltx/rfmp)"

#define RFMP_MODULE_1_STILL_CONNECTED    (RFMP_STS + TM_FAULT_SEG + 0x0088)
#define RFMP_MODULE_1_STILL_CONNECTED_M  "Error: Testhead module 1 (ports 2,4,6,8) is still connected. (ltx/rfmp)"

#define RFMP_MODULE_2_STILL_CONNECTED    (RFMP_STS + TM_FAULT_SEG + 0x0089)
#define RFMP_MODULE_2_STILL_CONNECTED_M  "Error: Testhead module 2 (ports 9,11,13,15) is still connected. (ltx/rfmp)"

#define RFMP_MODULE_3_STILL_CONNECTED    (RFMP_STS + TM_FAULT_SEG + 0x008A)
#define RFMP_MODULE_3_STILL_CONNECTED_M  "Error: Testhead module 3 (ports 10,12,14,16) is still connected. (ltx/rfmp)"

#define RFMP_GENERATOR_STATUS_ERROR      (RFMP_STS + TM_FAULT_SEG + 0x008B)
#define RFMP_GENERATOR_STATUS_ERROR_M    "Error in generator status (ltx/rfmp)"

#define RFMP_BASELINE_0_HW_REQD          (RFMP_STS + TM_FAULT_SEG + 0x008C)
#define RFMP_BASELINE_0_HW_REQD_M        "Baseline 0 hardware required on this channel for this functionality (ltx/rfmp)"

#define RFMP_BASELINE_1_HW_REQD          (RFMP_STS + TM_FAULT_SEG + 0x008D)
#define RFMP_BASELINE_1_HW_REQD_M        "Baseline 1 hardware required on this channel for this functionality (ltx/rfmp)"

#define RFMP_BASELINE_2_HW_REQD          (RFMP_STS + TM_FAULT_SEG + 0x008E)
#define RFMP_BASELINE_2_HW_REQD_M        "Baseline 2 hardware required on this channel for this functionality (ltx/rfmp)"

#define RFMP_BASELINE_3_HW_REQD          (RFMP_STS + TM_FAULT_SEG + 0x008F)
#define RFMP_BASELINE_3_HW_REQD_M        "Baseline 3 hardware required on this channel for this functionality (ltx/rfmp)"

#define RFMP_BASELINE_4_HW_REQD          (RFMP_STS + TM_FAULT_SEG + 0x0090)
#define RFMP_BASELINE_4_HW_REQD_M        "Baseline 4 hardware required on this channel for this functionality (ltx/rfmp)"

#define RFMP_BASELINE_5_HW_REQD          (RFMP_STS + TM_FAULT_SEG + 0x0091)
#define RFMP_BASELINE_5_HW_REQD_M        "Baseline 5 hardware required on this channel for this functionality (ltx/rfmp)"

#define RFMP_MOD_DEPTH_OUT_OF_RANGE      (RFMP_STS + TM_FAULT_SEG + 0x0092)
#define RFMP_MOD_DEPTH_OUT_OF_RANGE_M    "The modulation depth value is out of range (ltx/rfmp)"

#define RFMP_MOD_FREQ_OUT_OF_RANGE       (RFMP_STS + TM_FAULT_SEG + 0x0093)
#define RFMP_MOD_FREQ_OUT_OF_RANGE_M     "The modulation frequency value is out of range (ltx/rfmp)"

#define RFMP_MOD_UNSUPPORTED_CONNECTION  (RFMP_STS + TM_FAULT_SEG + 0x0094)
#define RFMP_MOD_UNSUPPORTED_CONNECTION_M "This modulation connection is not supported (ltx/rfmp)"

#define RFMP_TWOPORT_CALFACTOR_REQD      (RFMP_STS + TM_FAULT_SEG + 0x0095)
#define RFMP_TWOPORT_CALFACTOR_REQD_M    "A twoport vector calfactor type is required here (ltx/rfmp)"

#define RFMP_BAD_CALFACTOR_TYPE          (RFMP_STS + TM_FAULT_SEG + 0x0096)
#define RFMP_BAD_CALFACTOR_TYPE_M        "Bad calfactor type specified (ltx/rfmp)"

#define RFMP_BAD_IF_FREQ                 (RFMP_STS + TM_FAULT_SEG + 0x0097)
#define RFMP_BAD_IF_FREQ_M               "The IF frequency is out of range (ltx/rfmp)"

#define RFMP_BAD_DIVIDER                 (RFMP_STS + TM_FAULT_SEG + 0x0098)
#define RFMP_BAD_DIVIDER_M               "The divider setting is out of range (ltx/rfmp)"

#define RFMP_BAD_SAMPLES                 (RFMP_STS + TM_FAULT_SEG + 0x0099)
#define RFMP_BAD_SAMPLES_M               "The number of samples is out of range (ltx/rfmp)"

#define RFMP_OFF_MOD_IS_NOT_ADDABLE      (RFMP_STS + TM_FAULT_SEG + 0x009A)
#define RFMP_OFF_MOD_IS_NOT_ADDABLE_M    "Off modulation can not be added to the modulaton state (ltx/rfmp)"

#define RFMP_MOD_ALREADY_SET_ON_A_GEN    (RFMP_STS + TM_FAULT_SEG + 0x009B)
#define RFMP_MOD_ALREADY_SET_ON_A_GEN_M  "Modulation of this type is already set on one of the generators (ltx/rfmp)"

#define RFMP_AM_MOD_ALREADY_SET_ON_A_GEN (RFMP_STS + TM_FAULT_SEG + 0x009C)
#define RFMP_AM_MOD_ALREADY_SET_ON_A_GEN_M "AM modulation is already set on one of the generators (ltx/rfmp)"

#define RFMP_CANT_FIND_VALID_MOD_RULE    (RFMP_STS + TM_FAULT_SEG + 0x009D)
#define RFMP_CANT_FIND_VALID_MOD_RULE_M  "A valid modulation setup for the ports specified can not be found (ltx/rfmp)"

#define RFMP_PORT_IS_NOT_SOURCE          (RFMP_STS + TM_FAULT_SEG + 0x009E)
#define RFMP_PORT_IS_NOT_SOURCE_M        "This port has not been declared as a source port (ltx/rfmp)"

#define RFMP_PORT_IS_NOT_AM_INTERNAL     (RFMP_STS + TM_FAULT_SEG + 0x009F)
#define RFMP_PORT_IS_NOT_AM_INTERNAL_M   "This port is not set to 'am internal' (ltx/rfmp)"

#define RFMP_PORT_IS_NOT_AM_EXTERNAL     (RFMP_STS + TM_FAULT_SEG + 0x00A0)
#define RFMP_PORT_IS_NOT_AM_EXTERNAL_M   "This port is not set to 'am external' (ltx/rfmp)"

#define RFMP_PORT_IS_NOT_TWOTONE         (RFMP_STS + TM_FAULT_SEG + 0x00A1)
#define RFMP_PORT_IS_NOT_TWOTONE_M       "This port is not connected to twotone (ltx/rfmp)"

#define RFMP_PORT_IS_NOT_ONETONE         (RFMP_STS + TM_FAULT_SEG + 0x00A2)
#define RFMP_PORT_IS_NOT_ONETONE_M       "This port is not connected to onetone rf or aux (ltx/rfmp)"

#define RFMP_LOCAL_DATA_MISMATCH         (RFMP_STS + TM_FAULT_SEG + 0x00A3)
#define RFMP_LOCAL_DATA_MISMATCH_M       "The local data type requested does not match the stored data type (ltx/rfmp)"

#define RFMP_INVALID_LCL_MEAS_VAR        (RFMP_STS + TM_FAULT_SEG + 0x00A4)
#define RFMP_INVALID_LCL_MEAS_VAR_M      "The local measure variable is out of range (ltx/rfmp)"

#define RFMP_NOT_CONNECTED_TO_INCI       (RFMP_STS + TM_FAULT_SEG + 0x00A5)
#define RFMP_NOT_CONNECTED_TO_INCI_M     "This port is not connected to incident (ltx/rfmp)"

#define RFMP_NOT_CONNECTED_TO_REFL       (RFMP_STS + TM_FAULT_SEG + 0x00A6)
#define RFMP_NOT_CONNECTED_TO_REFL_M     "This port is not connected to reflected (ltx/rfmp)"

#define RFMP_NOT_CONNECTED_TO_SCALAR     (RFMP_STS + TM_FAULT_SEG + 0x00A7)
#define RFMP_NOT_CONNECTED_TO_SCALAR_M   "This port is not connected to scalar (ltx/rfmp)"

#define RFMP_TWOPORT_CALS_NEED_12_TERMS  (RFMP_STS + TM_FAULT_SEG + 0x00A8)
#define RFMP_TWOPORT_CALS_NEED_12_TERMS_M "Twoport Vector measurements are strictly 12-term (ltx/rfmp)"

#define RFMP_MISMATCHED_NUMBER_OF_PORTS  (RFMP_STS + TM_FAULT_SEG + 0x00A9)
#define RFMP_MISMATCHED_NUMBER_OF_PORTS_M "Twoport Vector portA,portB must have the same number of ports (ltx/rfmp)"

#define RFMP_CANT_USE_LOCAL_VAR_HERE     (RFMP_STS + TM_FAULT_SEG + 0x00AA)
#define RFMP_CANT_USE_LOCAL_VAR_HERE_M   "Unable to use local variable here (ltx/rfmp)"

#define RFMP_QUAD_SITE_ILLEGAL_VALUE     (RFMP_STS + TM_FAULT_SEG + 0x00AB)
#define RFMP_QUAD_SITE_ILLEGAL_VALUE_M   "Illegal value for site (ltx/rfmp)"

#define RFMP_FIFO_IS_EMPTY               (RFMP_STS + TM_FAULT_SEG + 0x00AC)
#define RFMP_FIFO_IS_EMPTY_M             "The fifo is empty, it cannot be read (ltx/rfmp)"

#define RFMP_FIFO_MEASURE_NOT_COMPLETE   (RFMP_STS + TM_FAULT_SEG + 0x00AD)
#define RFMP_FIFO_MEASURE_NOT_COMPLETE_M "The measurement is not complete,fifo can't be read (ltx/rfmp)"

#define RFMP_BAD_CALFACTOR_NAME          (RFMP_STS + TM_FAULT_SEG + 0x00AE)
#define RFMP_BAD_CALFACTOR_NAME_M        "Invalid calfactor type name (ltx/rfmp)"

#define RFMP_BAD_NUM_CALFACTOR_PARAMS    (RFMP_STS + TM_FAULT_SEG + 0x00AF)
#define RFMP_BAD_NUM_CALFACTOR_PARAMS_M  "Invalid number of calfactor parameters (ltx/rfmp)"

#define RFMP_BAD_TYPE_CALFACTOR_PARAM    (RFMP_STS + TM_FAULT_SEG + 0x00B0)
#define RFMP_BAD_TYPE_CALFACTOR_PARAM_M  "Bad type of calfactor parameter (ltx/rfmp)"

#define RFMP_TWOPORT_PORTS_ON_DIFF_MODS  (RFMP_STS + TM_FAULT_SEG + 0x00B1)
#define RFMP_TWOPORT_PORTS_ON_DIFF_MODS_M "Twoport vector ports must be on the same testhead module (ltx/rfmp)"

#define RFMP_RF_GEN_CANT_CONTROL_PHASE   (RFMP_STS + TM_FAULT_SEG + 0x00B2)
#define RFMP_RF_GEN_CANT_CONTROL_PHASE_M "The RF generator type can not control phase (ltx/rfmp)"

#define RFMP_AUX_GEN_CANT_CONTROL_PHASE  (RFMP_STS + TM_FAULT_SEG + 0x00B3)
#define RFMP_AUX_GEN_CANT_CONTROL_PHASE_M "The AUX generator type can not control phase (ltx/rfmp)"

#define RFMP_GEN_IS_NOT_CONNECTED        (RFMP_STS + TM_FAULT_SEG + 0x00B4)
#define RFMP_GEN_IS_NOT_CONNECTED_M      "A source generator is not connected on this port (ltx/rfmp)"

#define RFMP_RF_GEN_IS_NOT_CONNECTED     (RFMP_STS + TM_FAULT_SEG + 0x00B5)
#define RFMP_RF_GEN_IS_NOT_CONNECTED_M   "The RF generator is not connected on this port (ltx/rfmp)"

#define RFMP_AUX_GEN_IS_NOT_CONNECTED    (RFMP_STS + TM_FAULT_SEG + 0x00B6)
#define RFMP_AUX_GEN_IS_NOT_CONNECTED_M  "The AUX generator is not connected on this port (ltx/rfmp)"

#define RFMP_PA_UNSUPPORTED_MODE         (RFMP_STS + TM_FAULT_SEG + 0x00B7)
#define RFMP_PA_UNSUPPORTED_MODE_M       "This PA mode is not supported (ltx/rfmp)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define RFMP_ILLEGAL_TIMER_PERIOD        (RFMP_STS + TM_P_ALARM_SEG + 0x0001)
#define RFMP_ILLEGAL_TIMER_PERIOD_M      "illegal timer period (ltx/rfmp)"

#define RFMP_ILLEGAL_ALARM_STS_CODE      (RFMP_STS + TM_P_ALARM_SEG + 0x0002)
#define RFMP_ILLEGAL_ALARM_STS_CODE_M    "illegal alarm status code (ltx/rfmp)"

/* RFMP driver defined permanent alarms */

#define RFMP_BAD_TIMEOUT_VAL             (RFMP_STS + TM_P_ALARM_SEG + 0x0003)
#define RFMP_BAD_TIMEOUT_VAL_M           "bad generator (ltx/rfmp)"

#define RFMP_SINGLE_PORT_ONLY            (RFMP_STS + TM_P_ALARM_SEG + 0x0004)
#define RFMP_SINGLE_PORT_ONLY_M          "single port usage only (ltx/rfmp)"

#define RFMP_TWOTONE_LEVELS              (RFMP_STS + TM_P_ALARM_SEG + 0x0005)
#define RFMP_TWOTONE_LEVELS_M            "insufficient levels specified on twotone (ltx/rfmp)"

#define RFMP_TWOTONE_FREQS               (RFMP_STS + TM_P_ALARM_SEG + 0x0006)
#define RFMP_TWOTONE_FREQS_M             "insufficient frequencies specified on twotone (ltx/rfmp)"

#define RFMP_TWOTONE_MAXLEVELS           (RFMP_STS + TM_P_ALARM_SEG + 0x0007)
#define RFMP_TWOTONE_MAXLEVELS_M         "insufficient maxlevels specified on twotone (ltx/rfmp)"

#define RFMP_MAX_LEVEL_CANT_BE_USED      (RFMP_STS + TM_P_ALARM_SEG + 0x0008)
#define RFMP_MAX_LEVEL_CANT_BE_USED_M    "max level range doesn't include level, using level (ltx/rfmp)"

#define RFMP_GEN_LEVEL_TOO_LOW           (RFMP_STS + TM_P_ALARM_SEG + 0x0009)
#define RFMP_GEN_LEVEL_TOO_LOW_M         "Gen output lower than gen spec (ltx/rfmp)"

#define RFMP_OUTPUT_NEAR_1DB_COMP        (RFMP_STS + TM_P_ALARM_SEG + 0x000A)
#define RFMP_OUTPUT_NEAR_1DB_COMP_M      "Port output is outside specification limits (ltx/rfmp)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define RFMP_NESTED_EVENTS               (RFMP_STS + TM_T_ALARM_SEG + 0x0001)
#define RFMP_NESTED_EVENTS_M             "nested events have occurred (ltx/rfmp)"

#define RFMP_INTR_HANDLER_NOT_INIT       (RFMP_STS + TM_T_ALARM_SEG + 0x0002)
#define RFMP_INTR_HANDLER_NOT_INIT_M     "interrupt handler not initialized (ltx/rfmp)"

#define RFMP_WATCHDOG_TIMEOUT            (RFMP_STS + TM_T_ALARM_SEG + 0x0003)
#define RFMP_WATCHDOG_TIMEOUT_M          "watchdog timer timed out (ltx/rfmp)"

#define RFMP_MANY_USE_STATES             (RFMP_STS + TM_T_ALARM_SEG + 0x0004)
#define RFMP_MANY_USE_STATES_M           "stored states number exceeded half of total (ltx/rfmp)"

#define RFMP_LARGE_USE_MEM               (RFMP_STS + TM_T_ALARM_SEG + 0x0005)
#define RFMP_LARGE_USE_MEM_M             "desired dynamic memory exceeded half of total (ltx/rfmp)"

/* RFMP driver defined transient alarms */

#define RFMP_MEAS_INT_ALARM              (RFMP_STS + TM_T_ALARM_SEG + 0x0006)
#define RFMP_MEAS_INT_ALARM_M            "timeout occurred in interval mode (ltx/rfmp)"

#define RFMP_BAD_MEAS_MODE               (RFMP_STS + TM_T_ALARM_SEG + 0x0007)
#define RFMP_BAD_MEAS_MODE_M             "Channel not set up for requested measure mode (ltx/rfmp)"

#define RFMP_BAD_LCL_VAR_NUM             (RFMP_STS + TM_T_ALARM_SEG + 0x0008)
#define RFMP_BAD_LCL_VAR_NUM_M           "Local var num < 1 or > maximum allowed (ltx/rfmp)"

#define RFMP_EEROM_CAL_LOAD_FAILED       (RFMP_STS + TM_T_ALARM_SEG + 0x0009)
#define RFMP_EEROM_CAL_LOAD_FAILED_M     "Cal Factors Invalid, loading nominals (ltx/rfmp)"

#define RFMP_NO_MORE_STORED_STATES       (RFMP_STS + TM_T_ALARM_SEG + 0x000A)
#define RFMP_NO_MORE_STORED_STATES_M     "Out of stored states, state not stored (ltx/rfmp)"

#define RFMP_NO_STATE_STORED             (RFMP_STS + TM_T_ALARM_SEG + 0x000B)
#define RFMP_NO_STATE_STORED_M           "No state was stored for this state number (ltx/rfmp)"

#define RFMP_INTERNAL_GPIB_FAILURE       (RFMP_STS + TM_T_ALARM_SEG + 0x000C)
#define RFMP_INTERNAL_GPIB_FAILURE_M     "Internal GPIB bus failure (ltx/rfmp)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define RFMP_MAX_FAULT          0x00B7
#define RFMP_MAX_P_ALARM        0x000A
#define RFMP_MAX_T_ALARM        0x000C

/* end_ignore */
