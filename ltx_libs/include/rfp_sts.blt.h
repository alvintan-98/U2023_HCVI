/*
 * include/include/rfp_sts.blt.h -- Alarm and fault status codes for the RFP driver
 *
 *   This file generated automatically by: create_status_file.
 *      DO NOT EDIT!
 *
 *   CREATED Wed Jun 11 03:52:25 +08 2025    *
 */


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++++++  FAULTS  +++++++++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined faults */

#define RFP_BAD_EVENT                    (RFP_STS + TM_FAULT_SEG + 0x0001)
#define RFP_BAD_EVENT_M                  "bad event number (ltx/rfp)"

#define RFP_BAD_NORMAL_MODE              (RFP_STS + TM_FAULT_SEG + 0x0002)
#define RFP_BAD_NORMAL_MODE_M            "bad normal mode command (ltx/rfp)"

#define RFP_BAD_COMMAND                  (RFP_STS + TM_FAULT_SEG + 0x0003)
#define RFP_BAD_COMMAND_M                "bad command mode command (ltx/rfp)"

#define RFP_BAD_COOKIE                   (RFP_STS + TM_FAULT_SEG + 0x0004)
#define RFP_BAD_COOKIE_M                 "bad cookie mode command (ltx/rfp)"

#define RFP_BAD_OPCODE_FOUND             (RFP_STS + TM_FAULT_SEG + 0x0005)
#define RFP_BAD_OPCODE_FOUND_M           "illegal operation requested (intern/rfp)"

#define RFP_BAD_HANDSHAKE                (RFP_STS + TM_FAULT_SEG + 0x0006)
#define RFP_BAD_HANDSHAKE_M              "bad tc-tm communication handshake (intern/rfp)"

#define RFP_PANIC                        (RFP_STS + TM_FAULT_SEG + 0x0007)
#define RFP_PANIC_M                      "software panic - oops (intern/rfp)"

#define RFP_BAD_BANK                     (RFP_STS + TM_FAULT_SEG + 0x0008)
#define RFP_BAD_BANK_M                   "illegal controller number (ltx/rfp)"

#define RFP_PM_EVENT_FAIL                (RFP_STS + TM_FAULT_SEG + 0x0009)
#define RFP_PM_EVENT_FAIL_M              "failed pm ram - event test (intern/rfp)"

#define RFP_BAD_LCL_VAR                  (RFP_STS + TM_FAULT_SEG + 0x000A)
#define RFP_BAD_LCL_VAR_M                "illegal tm variable id (intern/rfp)"

#define RFP_BAD_LCL_LST                  (RFP_STS + TM_FAULT_SEG + 0x000B)
#define RFP_BAD_LCL_LST_M                "illegal local list id (intern/rfp)"

#define RFP_BAD_STORED_STATE             (RFP_STS + TM_FAULT_SEG + 0x000C)
#define RFP_BAD_STORED_STATE_M           "illegal stored state id (intern/rfp)"

#define RFP_ALARMED_STATE                (RFP_STS + TM_FAULT_SEG + 0x000D)
#define RFP_ALARMED_STATE_M              "attempt to store a state with active alarms (ltx/rfp)"

#define RFP_BAD_ADDRESS                  (RFP_STS + TM_FAULT_SEG + 0x000E)
#define RFP_BAD_ADDRESS_M                "illegal read or write address (intern/rfp)"

#define RFP_BAD_LIST2                    (RFP_STS + TM_FAULT_SEG + 0x000F)
#define RFP_BAD_LIST2_M                  "local list id too big (intern/rfp)"

#define RFP_ILLEGAL_TIMER_READ           (RFP_STS + TM_FAULT_SEG + 0x0010)
#define RFP_ILLEGAL_TIMER_READ_M         "timer must be stopped to be read (intern/rfp)"

#define RFP_OUT_OF_MEMORY                (RFP_STS + TM_FAULT_SEG + 0x0011)
#define RFP_OUT_OF_MEMORY_M              "out of allocatable processor memory (intern/rfp)"

#define RFP_BUS_ERROR                    (RFP_STS + TM_FAULT_SEG + 0x0012)
#define RFP_BUS_ERROR_M                  "Received a Processor BUS ERROR (ltx/rfp)"

#define RFP_ADR_ERROR                    (RFP_STS + TM_FAULT_SEG + 0x0013)
#define RFP_ADR_ERROR_M                  "Received a Processor ADDRESS ERROR (ltx/rfp)"

#define RFP_NO_ACTIVE_HEAD               (RFP_STS + TM_FAULT_SEG + 0x0014)
#define RFP_NO_ACTIVE_HEAD_M             "No active head received (ltx/rfp)"

#define RFP_BAD_USE_STATES               (RFP_STS + TM_FAULT_SEG + 0x0015)
#define RFP_BAD_USE_STATES_M             "Stored states number exceeded allowed total (ltx/rfp)"

#define RFP_BAD_USE_DYN_MEM              (RFP_STS + TM_FAULT_SEG + 0x0016)
#define RFP_BAD_USE_DYN_MEM_M            "Amount of dynamic memory exceeded allowed total (ltx/rfp)"

#define RFP_MATH_OVERFLOW                (RFP_STS + TM_FAULT_SEG + 0x0017)
#define RFP_MATH_OVERFLOW_M              "math overflow (intern/rfp)"

#define RFP_MATH_UNDERFLOW               (RFP_STS + TM_FAULT_SEG + 0x0018)
#define RFP_MATH_UNDERFLOW_M             "math underflow (intern/rfp)"

#define RFP_LOGIC_ERR                    (RFP_STS + TM_FAULT_SEG + 0x0019)
#define RFP_LOGIC_ERR_M                  "Error detected in driver's internal logic (intern/rfp)"

#define RFP_FAST_FFT_NO_SINE_TABLES      (RFP_STS + TM_FAULT_SEG + 0x001A)
#define RFP_FAST_FFT_NO_SINE_TABLES_M    "Optimized FFT routine requires sine table initialization (intern/rfp)"

#define RFP_FFT_BAD_LENGTH               (RFP_STS + TM_FAULT_SEG + 0x001B)
#define RFP_FFT_BAD_LENGTH_M             "FFT length must be a power of 2 (intern/rfp)"

#define RFP_BAD_HEAD_NUMBER              (RFP_STS + TM_FAULT_SEG + 0x001C)
#define RFP_BAD_HEAD_NUMBER_M            "The head number specified is not valid (ltx/rfp)"

#define RFP_BAD_IU_NAME                  (RFP_STS + TM_FAULT_SEG + 0x001D)
#define RFP_BAD_IU_NAME_M                "The IU name specified is not valid (ltx/rfp)"

#define RFP_STRING_TOO_LONG              (RFP_STS + TM_FAULT_SEG + 0x001E)
#define RFP_STRING_TOO_LONG_M            "The string input is too long (ltx/rfp)"

#define RFP_BASELINE_OVERFLOW            (RFP_STS + TM_FAULT_SEG + 0x001F)
#define RFP_BASELINE_OVERFLOW_M          "This baseline entry exceeds baseline table memory (ltx/rfp)"

/* RFP driver defined faults */

#define RFP_BAD_GB_DATA                  (RFP_STS + TM_FAULT_SEG + 0x0020)
#define RFP_BAD_GB_DATA_M                "Bad global mode command (ltx/rfp)"

#define RFP_BAD_LCL_VAR_MAX              (RFP_STS + TM_FAULT_SEG + 0x0021)
#define RFP_BAD_LCL_VAR_MAX_M            "Illegal max local var specified (ltx/rfp)"

#define RFP_INVALID_LCL_VAR              (RFP_STS + TM_FAULT_SEG + 0x0022)
#define RFP_INVALID_LCL_VAR_M            "Invalid local variable number specified (ltx/rfp)"

#define RFP_BAD_CAL_FACTOR_OFFSET        (RFP_STS + TM_FAULT_SEG + 0x0023)
#define RFP_BAD_CAL_FACTOR_OFFSET_M      "Cal Factor Offset < 0 || > MAX (ltx/rfp)"

#define RFP_MATH_BAD_FP_OPER             (RFP_STS + TM_FAULT_SEG + 0x0024)
#define RFP_MATH_BAD_FP_OPER_M           "FPU floating-point operand error (ltx/rfp)"

#define RFP_MATH_DIV_BY_ZERO             (RFP_STS + TM_FAULT_SEG + 0x0025)
#define RFP_MATH_DIV_BY_ZERO_M           "FPU divide by zero detected (ltx/rfp)"

#define RFP_MATH_BAD_LOG_RNG             (RFP_STS + TM_FAULT_SEG + 0x0026)
#define RFP_MATH_BAD_LOG_RNG_M           "Bad log range (ltx/rfp)"

#define RFP_LCL_VAR_DEPTH_EXCEEDED       (RFP_STS + TM_FAULT_SEG + 0x0027)
#define RFP_LCL_VAR_DEPTH_EXCEEDED_M     "Indexed local variable depth exceeded (ltx/rfp)"

#define RFP_UNEXPECTED_ERROR             (RFP_STS + TM_FAULT_SEG + 0x0028)
#define RFP_UNEXPECTED_ERROR_M           "Fatal software error while handling alarms (ltx/rfp)"

#define RFP_NUM_SRC_FREQ_DATA            (RFP_STS + TM_FAULT_SEG + 0x0029)
#define RFP_NUM_SRC_FREQ_DATA_M          "Invalid # of frequency values in set rfp source stmt (ltx/rfp)"

#define RFP_NUM_SRC_LVL_DATA             (RFP_STS + TM_FAULT_SEG + 0x002A)
#define RFP_NUM_SRC_LVL_DATA_M           "Invalid # of level values in set rfp source stmt (ltx/rfp)"

#define RFP_NUM_SRC_MAX_LVL_DATA         (RFP_STS + TM_FAULT_SEG + 0x002B)
#define RFP_NUM_SRC_MAX_LVL_DATA_M       "Invalid # of max level values in set rfp source stmt (ltx/rfp)"

#define RFP_BAD_FREQ_VALUE               (RFP_STS + TM_FAULT_SEG + 0x002C)
#define RFP_BAD_FREQ_VALUE_M             "Invalid frequency specified, max is 3Ghz, min is 5Khz (ltx/rfp)"

#define RFP_BAD_LVL_VALUE                (RFP_STS + TM_FAULT_SEG + 0x002D)
#define RFP_BAD_LVL_VALUE_M              "Invalid level specified (ltx/rfp)"

#define RFP_BAD_MAX_LVL_VALUE            (RFP_STS + TM_FAULT_SEG + 0x002E)
#define RFP_BAD_MAX_LVL_VALUE_M          "Invalid SMIQ max level specified, max is +13dBm, min is -143.9dBm (ltx/rfp)"

#define RFP_GPIB_WRITE_ERROR             (RFP_STS + TM_FAULT_SEG + 0x002F)
#define RFP_GPIB_WRITE_ERROR_M           "Error Writing Data to GPIB Bus (ltx/rfp)"

#define RFP_GPIB_READ_ERROR              (RFP_STS + TM_FAULT_SEG + 0x0030)
#define RFP_GPIB_READ_ERROR_M            "Error Reading Data from GPIB Bus (ltx/rfp)"

#define RFP_GPIB_INIT_ERROR              (RFP_STS + TM_FAULT_SEG + 0x0031)
#define RFP_GPIB_INIT_ERROR_M            "Error Initializing GPIB Bus (ltx/rfp)"

#define RFP_BAD_RESBW_VALUE              (RFP_STS + TM_FAULT_SEG + 0x0032)
#define RFP_BAD_RESBW_VALUE_M            "Invalid Resolution Bandwidth value detected (ltx/rfp)"

#define RFP_MEAS_TIMING_ERROR            (RFP_STS + TM_FAULT_SEG + 0x0033)
#define RFP_MEAS_TIMING_ERROR_M          "Timing Error occurred during measurement (ltx/rfp)"

#define RFP_INV_MEAS_RANGE               (RFP_STS + TM_FAULT_SEG + 0x0034)
#define RFP_INV_MEAS_RANGE_M             "Specified level can't be converted to valid measure range (ltx/rfp)"

#define RFP_MEAS_CW_MISMATCH             (RFP_STS + TM_FAULT_SEG + 0x0035)
#define RFP_MEAS_CW_MISMATCH_M           "Current measure port mode prevents CW measurement (ltx/rfp)"

#define RFP_MEAS_RMS_MISMATCH            (RFP_STS + TM_FAULT_SEG + 0x0036)
#define RFP_MEAS_RMS_MISMATCH_M          "Current measure port mode prevents RMS measurement (ltx/rfp)"

#define RFP_MEAS_FREQ_MISMATCH           (RFP_STS + TM_FAULT_SEG + 0x0037)
#define RFP_MEAS_FREQ_MISMATCH_M         "Current measure port mode prevents FREQ measurement (ltx/rfp)"

#define RFP_MEAS_MAG_MISMATCH            (RFP_STS + TM_FAULT_SEG + 0x0038)
#define RFP_MEAS_MAG_MISMATCH_M          "Current measure port mode prevents MAG SPECTRUM measurement (ltx/rfp)"

#define RFP_MEAS_COMPLEX_MISMATCH        (RFP_STS + TM_FAULT_SEG + 0x0039)
#define RFP_MEAS_COMPLEX_MISMATCH_M      "Current measure port mode prevents COMPLEX SPECTRUM measurement (ltx/rfp)"

#define RFP_MEAS_DOMAIN_MISMATCH         (RFP_STS + TM_FAULT_SEG + 0x003A)
#define RFP_MEAS_DOMAIN_MISMATCH_M       "Current measure port mode prevents TIME DOMAIN measurement (ltx/rfp)"

#define RFP_MEAS_RATIO_MISMATCH          (RFP_STS + TM_FAULT_SEG + 0x003B)
#define RFP_MEAS_RATIO_MISMATCH_M        "Current measure port mode prevents RATIO measurement (ltx/rfp)"

#define RFP_MEAS_NOISE_MISMATCH          (RFP_STS + TM_FAULT_SEG + 0x003C)
#define RFP_MEAS_NOISE_MISMATCH_M        "Current measure port mode prevents NOISE measurement (ltx/rfp)"

#define RFP_MEAS_FIFO_NOT_EMPTY          (RFP_STS + TM_FAULT_SEG + 0x003D)
#define RFP_MEAS_FIFO_NOT_EMPTY_M        "Measure Fifo is not empty at start of measurement (ltx/rfp)"

#define RFP_MEAS_DATA_LOST               (RFP_STS + TM_FAULT_SEG + 0x003E)
#define RFP_MEAS_DATA_LOST_M             "Measure Fifo Empty detected before all data retrieved (ltx/rfp)"

#define RFP_INV_SAVE_RAW_DATA            (RFP_STS + TM_FAULT_SEG + 0x003F)
#define RFP_INV_SAVE_RAW_DATA_M          "Need a word or lword array for raw data (ltx/rfp)"

#define RFP_INV_SAVE_CONV_DATA           (RFP_STS + TM_FAULT_SEG + 0x0040)
#define RFP_INV_SAVE_CONV_DATA_M         "Need a float array for converted data (ltx/rfp)"

#define RFP_READ_SAVE_DEBUG_ONLY         (RFP_STS + TM_FAULT_SEG + 0x0041)
#define RFP_READ_SAVE_DEBUG_ONLY_M       "Read measure buffers available only with debug driver (ltx/rfp)"

#define RFP_BAD_REGISTER_NUMBER          (RFP_STS + TM_FAULT_SEG + 0x0042)
#define RFP_BAD_REGISTER_NUMBER_M        "Invalid register number specified (ltx/rfp)"

#define RFP_BAD_GENERATOR_NUMBER         (RFP_STS + TM_FAULT_SEG + 0x0043)
#define RFP_BAD_GENERATOR_NUMBER_M       "Invalid generator number specified (ltx/rfp)"

#define RFP_SRC_PORT1_FREQ               (RFP_STS + TM_FAULT_SEG + 0x0044)
#define RFP_SRC_PORT1_FREQ_M             "Invalid Source Port 1 Frequency specified (ltx/rfp)"

#define RFP_SRC_PORT1_LVL                (RFP_STS + TM_FAULT_SEG + 0x0045)
#define RFP_SRC_PORT1_LVL_M              "Invalid Source Port 1 level specified (ltx/rfp)"

#define RFP_SRC_PORT1_MAX_LVL            (RFP_STS + TM_FAULT_SEG + 0x0046)
#define RFP_SRC_PORT1_MAX_LVL_M          "Invalid Source Port 1 max level specified (ltx/rfp)"

#define RFP_SRC_PORT1_TT_FREQ            (RFP_STS + TM_FAULT_SEG + 0x0047)
#define RFP_SRC_PORT1_TT_FREQ_M          "Invalid Source Port 1 Two tone Frequency specified (ltx/rfp)"

#define RFP_SRC_PORT1_TT_LVL             (RFP_STS + TM_FAULT_SEG + 0x0048)
#define RFP_SRC_PORT1_TT_LVL_M           "Invalid Source Port 1 Two tone level specified (ltx/rfp)"

#define RFP_SRC_PORT1_TT_MAX_LVL         (RFP_STS + TM_FAULT_SEG + 0x0049)
#define RFP_SRC_PORT1_TT_MAX_LVL_M       "Invalid Source Port 1 Tow tone max level specified (ltx/rfp)"

#define RFP_SRC_PORT234_FREQ             (RFP_STS + TM_FAULT_SEG + 0x004A)
#define RFP_SRC_PORT234_FREQ_M           "Invalid Source Port 2-4 Frequency specified (ltx/rfp)"

#define RFP_SRC_PORT234_LVL              (RFP_STS + TM_FAULT_SEG + 0x004B)
#define RFP_SRC_PORT234_LVL_M            "Invalid Source Port 2-4 level specified (ltx/rfp)"

#define RFP_SRC_PORT234_MAX_LVL          (RFP_STS + TM_FAULT_SEG + 0x004C)
#define RFP_SRC_PORT234_MAX_LVL_M        "Invalid Source port 2-4 max level specified (ltx/rfp)"

#define RFP_SRC_PORT234_TT_FREQ          (RFP_STS + TM_FAULT_SEG + 0x004D)
#define RFP_SRC_PORT234_TT_FREQ_M        "Invalid Source Port 2-4 Two tone Frequency specified (ltx/rfp)"

#define RFP_SRC_PORT234_TT_LVL           (RFP_STS + TM_FAULT_SEG + 0x004E)
#define RFP_SRC_PORT234_TT_LVL_M         "Invalid Source Port 2-4 Two tone level specified (ltx/rfp)"

#define RFP_SRC_PORT234_TT_MAX_LVL       (RFP_STS + TM_FAULT_SEG + 0x004F)
#define RFP_SRC_PORT234_TT_MAX_LVL_M     "Invalid Source Port 2-4 Tow tone max level specified (ltx/rfp)"

#define RFP_AUX_SRC_PORT_FREQ            (RFP_STS + TM_FAULT_SEG + 0x0050)
#define RFP_AUX_SRC_PORT_FREQ_M          "Invalid Aux Source Frequency specified (ltx/rfp)"

#define RFP_AUX_SRC_PORT_LVL             (RFP_STS + TM_FAULT_SEG + 0x0051)
#define RFP_AUX_SRC_PORT_LVL_M           "Invalid Aux Source level specified (ltx/rfp)"

#define RFP_AUX_SRC_PORT_MAX_LVL         (RFP_STS + TM_FAULT_SEG + 0x0052)
#define RFP_AUX_SRC_PORT_MAX_LVL_M       "Invalid Aux Source max level specified (ltx/rfp)"

#define RFP_MEASURE_PORT_LO_FREQ         (RFP_STS + TM_FAULT_SEG + 0x0053)
#define RFP_MEASURE_PORT_LO_FREQ_M       "Invalid Measure Port Frequency specified (ltx/rfp)"

#define RFP_MEASURE_PORT_LO_LVL          (RFP_STS + TM_FAULT_SEG + 0x0054)
#define RFP_MEASURE_PORT_LO_LVL_M        "Invalid Measure Port level specified for requested frequency (ltx/rfp)"

#define RFP_MEASURE_PORT_LO_MAX_LVL      (RFP_STS + TM_FAULT_SEG + 0x0055)
#define RFP_MEASURE_PORT_LO_MAX_LVL_M    "Invalid Measure Port max level specified for requested frequency (ltx/rfp)"

#define RFP_MEASURE_PORT_HI_FREQ         (RFP_STS + TM_FAULT_SEG + 0x0056)
#define RFP_MEASURE_PORT_HI_FREQ_M       "Invalid Measure Port Frequency specified (ltx/rfp)"

#define RFP_MEASURE_PORT_HI_LVL          (RFP_STS + TM_FAULT_SEG + 0x0057)
#define RFP_MEASURE_PORT_HI_LVL_M        "Invalid Measure Port level specified for requested frequency (ltx/rfp)"

#define RFP_MEASURE_PORT_HI_MAX_LVL      (RFP_STS + TM_FAULT_SEG + 0x0058)
#define RFP_MEASURE_PORT_HI_MAX_LVL_M    "Invalid Measure Port max level specified for requested frequency (ltx/rfp)"

#define RFP_MEASURE_HI_ULTIMATE_LVL      (RFP_STS + TM_FAULT_SEG + 0x0059)
#define RFP_MEASURE_HI_ULTIMATE_LVL_M    "Invalid Measure Port max level specified (ltx/rfp)"

#define RFP_FREQ_OUTSIDE_CAL_RANGE       (RFP_STS + TM_FAULT_SEG + 0x005A)
#define RFP_FREQ_OUTSIDE_CAL_RANGE_M     "Frequency is outside of calibration range (ltx/rfp)"

#define RFP_SW_FAULT                     (RFP_STS + TM_FAULT_SEG + 0x005B)
#define RFP_SW_FAULT_M                   "Software Detected Illogical condition (Notify LTX) (ltx/rfp)"

#define RFP_INVALID_PORT_DATA            (RFP_STS + TM_FAULT_SEG + 0x005C)
#define RFP_INVALID_PORT_DATA_M          "Some or all of the specified ports do not exist (ltx/rfp)"

#define RFP_GPIB_ERROR_BIT               (RFP_STS + TM_FAULT_SEG + 0x005D)
#define RFP_GPIB_ERROR_BIT_M             "Detected error bit set in GPIB status (ltx/rfp)"

#define RFP_GPIB_TIMEOUT                 (RFP_STS + TM_FAULT_SEG + 0x005E)
#define RFP_GPIB_TIMEOUT_M               "GPIB timed out (ltx/rfp)"

#define RFP_GPIB_RD_STATUS0_ERR          (RFP_STS + TM_FAULT_SEG + 0x005F)
#define RFP_GPIB_RD_STATUS0_ERR_M        "GPIB error while reading status 0 (ltx/rfp)"

#define RFP_GPIB_ILLEGAL_CHANNEL         (RFP_STS + TM_FAULT_SEG + 0x0060)
#define RFP_GPIB_ILLEGAL_CHANNEL_M       "SW detected illegal GPIB channel (ltx/rfp)"

#define RFP_RF_GENERATOR_NOT_AVAIL       (RFP_STS + TM_FAULT_SEG + 0x0061)
#define RFP_RF_GENERATOR_NOT_AVAIL_M     "The required RF generator is not in the system (ltx/rfp)"

#define RFP_RF_GENERATOR_BUSY            (RFP_STS + TM_FAULT_SEG + 0x0062)
#define RFP_RF_GENERATOR_BUSY_M          "The required RF generator is in use on another port (ltx/rfp)"

#define RFP_PORT_BUSY                    (RFP_STS + TM_FAULT_SEG + 0x0063)
#define RFP_PORT_BUSY_M                  "The port must be disconnected before new connection can be made (ltx/rfp)"

#define RFP_LO_IN_USE                    (RFP_STS + TM_FAULT_SEG + 0x0064)
#define RFP_LO_IN_USE_M                  "LO in use. Must disconnect before changing mode (ltx/rfp)"

#define RFP_LO_IS_MEASURE                (RFP_STS + TM_FAULT_SEG + 0x0065)
#define RFP_LO_IS_MEASURE_M              "LO is programmed as Measure. Cannot be used for source (ltx/rfp)"

#define RFP_LO_IS_SOURCE                 (RFP_STS + TM_FAULT_SEG + 0x0066)
#define RFP_LO_IS_SOURCE_M               "LO is programmed as Source. Cannot be used for measure (ltx/rfp)"

#define RFP_CANT_FIND_VALID_ATTEN_PATH   (RFP_STS + TM_FAULT_SEG + 0x0067)
#define RFP_CANT_FIND_VALID_ATTEN_PATH_M "Requested levels or frequencies are outside rfp capability (ltx/rfp)"

#define RFP_LEVEL_HIGHER_THAN_LIMIT      (RFP_STS + TM_FAULT_SEG + 0x0068)
#define RFP_LEVEL_HIGHER_THAN_LIMIT_M    "Level set higher than previously set limit (ltx/rfp)"

#define RFP_FREQ_TOO_HIGH_FOR_PATH       (RFP_STS + TM_FAULT_SEG + 0x0069)
#define RFP_FREQ_TOO_HIGH_FOR_PATH_M     "Frequency is too high for this attenuator path (ltx/rfp)"

#define RFP_FREQ_TOO_LOW_FOR_PATH        (RFP_STS + TM_FAULT_SEG + 0x006A)
#define RFP_FREQ_TOO_LOW_FOR_PATH_M      "Frequency is too low for this attenuator path (ltx/rfp)"

#define RFP_FREQ_TOO_LOW_FOR_GEN         (RFP_STS + TM_FAULT_SEG + 0x006B)
#define RFP_FREQ_TOO_LOW_FOR_GEN_M       "Frequency is too low for this generator (ltx/rfp)"

#define RFP_FREQ_TOO_HIGH_FOR_GEN        (RFP_STS + TM_FAULT_SEG + 0x006C)
#define RFP_FREQ_TOO_HIGH_FOR_GEN_M      "Frequency is too high for this generator (ltx/rfp)"

#define RFP_LEVEL_TOO_LOW_FOR_GEN        (RFP_STS + TM_FAULT_SEG + 0x006D)
#define RFP_LEVEL_TOO_LOW_FOR_GEN_M      "Power Level is too low for this generator (ltx/rfp)"

#define RFP_LEVEL_TOO_HIGH_FOR_GEN       (RFP_STS + TM_FAULT_SEG + 0x006E)
#define RFP_LEVEL_TOO_HIGH_FOR_GEN_M     "Power Level is too high for this generator (ltx/rfp)"

#define RFP_MEAS_AND_MEAS_SETUP_DISAGREE (RFP_STS + TM_FAULT_SEG + 0x006F)
#define RFP_MEAS_AND_MEAS_SETUP_DISAGREE_M "Bad measurement type for this measure setup (ltx/rfp)"

#define RFP_MEAS_AND_MEAS_PORT_DISAGREE  (RFP_STS + TM_FAULT_SEG + 0x0070)
#define RFP_MEAS_AND_MEAS_PORT_DISAGREE_M "Bad port number for this measure setup (ltx/rfp)"

#define RFP_TOO_MANY_DATA_PTS_REQUESTED  (RFP_STS + TM_FAULT_SEG + 0x0071)
#define RFP_TOO_MANY_DATA_PTS_REQUESTED_M "Too many data points requested (ltx/rfp)"

#define RFP_INVALID_ATTEN_PATH_SPECIFIED (RFP_STS + TM_FAULT_SEG + 0x0072)
#define RFP_INVALID_ATTEN_PATH_SPECIFIED_M "Invalid attenuator path specified for this setup (ltx/rfp)"

#define RFP_FVM_ILLEGAL_FOR_THIS_RESBW   (RFP_STS + TM_FAULT_SEG + 0x0073)
#define RFP_FVM_ILLEGAL_FOR_THIS_RESBW_M "Total rms is the only legal level calculation for this resbw value (ltx/rfp)"

#define RFP_NOT_ENOUGH_ROOM_TO_WRITE_TAB (RFP_STS + TM_FAULT_SEG + 0x0074)
#define RFP_NOT_ENOUGH_ROOM_TO_WRITE_TAB_M "Not enough room in flash for calfactors (ltx/rfp)"

#define RFP_NOT_ENOUGH_ROOM_TO_READ_TAB  (RFP_STS + TM_FAULT_SEG + 0x0075)
#define RFP_NOT_ENOUGH_ROOM_TO_READ_TAB_M "Not enough room for calfactors to be read in (ltx/rfp)"

#define RFP_NO_CALFACTORS_TO_SEARCH      (RFP_STS + TM_FAULT_SEG + 0x0076)
#define RFP_NO_CALFACTORS_TO_SEARCH_M    "No calfactors entered on this head,port,path,etc. (ltx/rfp)"

#define RFP_NO_GEN_CALFACTORS_TO_SEARCH  (RFP_STS + TM_FAULT_SEG + 0x0077)
#define RFP_NO_GEN_CALFACTORS_TO_SEARCH_M "No calfactors entered on this head,gen,mode,etc. (ltx/rfp)"

#define RFP_DUPLICATE_CAL_FREQ           (RFP_STS + TM_FAULT_SEG + 0x0078)
#define RFP_DUPLICATE_CAL_FREQ_M         "There are 2 calfactors at this frequency! (ltx/rfp)"

#define RFP_MEMORY_ERROR                 (RFP_STS + TM_FAULT_SEG + 0x0079)
#define RFP_MEMORY_ERROR_M               "Out of TM memory (ltx/rfp)"

#define RFP_CAN_ONLY_DO_ONE_TAB          (RFP_STS + TM_FAULT_SEG + 0x007A)
#define RFP_CAN_ONLY_DO_ONE_TAB_M        "Can only do one cal table at a time (ltx/rfp)"

#define RFP_INVALID_PIN_DATA             (RFP_STS + TM_FAULT_SEG + 0x007B)
#define RFP_INVALID_PIN_DATA_M           "Invalid pin number or pin map contents (ltx/rfp)"

#define RFP_BAD_FLASH_CHECKSUM           (RFP_STS + TM_FAULT_SEG + 0x007C)
#define RFP_BAD_FLASH_CHECKSUM_M         "Calfactor memory corrupted, rerun calibration (ltx/rfp)"

#define RFP_MEAS_PATH_MISMATCH           (RFP_STS + TM_FAULT_SEG + 0x007D)
#define RFP_MEAS_PATH_MISMATCH_M         "Measure path does not match connection state(ltx/rfp)"

#define RFP_PORT_NOT_CONNECTED           (RFP_STS + TM_FAULT_SEG + 0x007E)
#define RFP_PORT_NOT_CONNECTED_M         "Some or all of the specified ports are not connected (ltx/rfp)"

#define RFP_SQA_SELF_TEST_FAILURE        (RFP_STS + TM_FAULT_SEG + 0x007F)
#define RFP_SQA_SELF_TEST_FAILURE_M      "Failed SQA self-test on this statement (ltx/rfp)"

#define RFP_THIS_FREQ_NOT_CALIBRATED     (RFP_STS + TM_FAULT_SEG + 0x0080)
#define RFP_THIS_FREQ_NOT_CALIBRATED_M   "This frequency is not calibrated (ltx/rfp)"

#define RFP_BAD_ERROR_INDEX              (RFP_STS + TM_FAULT_SEG + 0x0081)
#define RFP_BAD_ERROR_INDEX_M            "Illegal entry for Error Index (ltx/rfp)"

#define RFP_BAD_SRC_PATH_TYPE            (RFP_STS + TM_FAULT_SEG + 0x0082)
#define RFP_BAD_SRC_PATH_TYPE_M          "Illegal entry for src path type (ltx/rfp)"

#define RFP_BAD_REAL_IMAG_TYPE           (RFP_STS + TM_FAULT_SEG + 0x0083)
#define RFP_BAD_REAL_IMAG_TYPE_M         "Illegal entry for real/imag type (ltx/rfp)"

#define RFP_BAD_FAST_MODE_LEVEL_RANGE    (RFP_STS + TM_FAULT_SEG + 0x0084)
#define RFP_BAD_FAST_MODE_LEVEL_RANGE_M  "Illegal Fast Mode range (max-min) > 100.0 dBm (ltx/rfp)"

#define RFP_BAD_FAST_MODE_LEVEL_VALUE    (RFP_STS + TM_FAULT_SEG + 0x0085)
#define RFP_BAD_FAST_MODE_LEVEL_VALUE_M  "Error: Min l1/l2 value must be less than max l1/l2 value (ltx/rfp)"

#define RFP_GENS_HAVE_DIFFERENT_MODES    (RFP_STS + TM_FAULT_SEG + 0x0086)
#define RFP_GENS_HAVE_DIFFERENT_MODES_M  "Execute 'set rfp source to fast/standard range' to sync gens on same mode(ltx/rfp)"

#define RFP_MODULE_0_STILL_CONNECTED     (RFP_STS + TM_FAULT_SEG + 0x0087)
#define RFP_MODULE_0_STILL_CONNECTED_M   "Error: Testhead module 0 (ports 1,3,5,7) is still connected. (ltx/rfp)"

#define RFP_MODULE_1_STILL_CONNECTED     (RFP_STS + TM_FAULT_SEG + 0x0088)
#define RFP_MODULE_1_STILL_CONNECTED_M   "Error: Testhead module 1 (ports 2,4,6,8) is still connected. (ltx/rfp)"

#define RFP_MODULE_2_STILL_CONNECTED     (RFP_STS + TM_FAULT_SEG + 0x0089)
#define RFP_MODULE_2_STILL_CONNECTED_M   "Error: Testhead module 2 (ports 9,11,13,15) is still connected. (ltx/rfp)"

#define RFP_MODULE_3_STILL_CONNECTED     (RFP_STS + TM_FAULT_SEG + 0x008A)
#define RFP_MODULE_3_STILL_CONNECTED_M   "Error: Testhead module 3 (ports 10,12,14,16) is still connected. (ltx/rfp)"

#define RFP_GENERATOR_STATUS_ERROR       (RFP_STS + TM_FAULT_SEG + 0x008B)
#define RFP_GENERATOR_STATUS_ERROR_M     "Error in generator status (ltx/rfp)"

#define RFP_BASELINE_0_HW_REQD           (RFP_STS + TM_FAULT_SEG + 0x008C)
#define RFP_BASELINE_0_HW_REQD_M         "Baseline 0 hardware required on this channel for this functionality (ltx/rfp)"

#define RFP_BASELINE_1_HW_REQD           (RFP_STS + TM_FAULT_SEG + 0x008D)
#define RFP_BASELINE_1_HW_REQD_M         "Baseline 1 hardware required on this channel for this functionality (ltx/rfp)"

#define RFP_BASELINE_2_HW_REQD           (RFP_STS + TM_FAULT_SEG + 0x008E)
#define RFP_BASELINE_2_HW_REQD_M         "Baseline 2 hardware required on this channel for this functionality (ltx/rfp)"

#define RFP_BASELINE_3_HW_REQD           (RFP_STS + TM_FAULT_SEG + 0x008F)
#define RFP_BASELINE_3_HW_REQD_M         "Baseline 3 hardware required on this channel for this functionality (ltx/rfp)"

#define RFP_BASELINE_4_HW_REQD           (RFP_STS + TM_FAULT_SEG + 0x0090)
#define RFP_BASELINE_4_HW_REQD_M         "Baseline 4 hardware required on this channel for this functionality (ltx/rfp)"

#define RFP_BASELINE_5_HW_REQD           (RFP_STS + TM_FAULT_SEG + 0x0091)
#define RFP_BASELINE_5_HW_REQD_M         "Baseline 5 hardware required on this channel for this functionality (ltx/rfp)"

#define RFP_MOD_DEPTH_OUT_OF_RANGE       (RFP_STS + TM_FAULT_SEG + 0x0092)
#define RFP_MOD_DEPTH_OUT_OF_RANGE_M     "The modulation depth value is out of range (ltx/rfp)"

#define RFP_MOD_FREQ_OUT_OF_RANGE        (RFP_STS + TM_FAULT_SEG + 0x0093)
#define RFP_MOD_FREQ_OUT_OF_RANGE_M      "The modulation frequency value is out of range (ltx/rfp)"

#define RFP_MOD_UNSUPPORTED_CONNECTION   (RFP_STS + TM_FAULT_SEG + 0x0094)
#define RFP_MOD_UNSUPPORTED_CONNECTION_M "This modulation connection is not supported (ltx/rfp)"

#define RFP_TWOPORT_CALFACTOR_REQD       (RFP_STS + TM_FAULT_SEG + 0x0095)
#define RFP_TWOPORT_CALFACTOR_REQD_M     "A twoport vector calfactor type is required here (ltx/rfp)"

#define RFP_BAD_CALFACTOR_TYPE           (RFP_STS + TM_FAULT_SEG + 0x0096)
#define RFP_BAD_CALFACTOR_TYPE_M         "Bad calfactor type specified (ltx/rfp)"

#define RFP_BAD_IF_FREQ                  (RFP_STS + TM_FAULT_SEG + 0x0097)
#define RFP_BAD_IF_FREQ_M                "The IF frequency is out of range (ltx/rfp)"

#define RFP_BAD_DIVIDER                  (RFP_STS + TM_FAULT_SEG + 0x0098)
#define RFP_BAD_DIVIDER_M                "The divider setting is out of range (ltx/rfp)"

#define RFP_BAD_SAMPLES                  (RFP_STS + TM_FAULT_SEG + 0x0099)
#define RFP_BAD_SAMPLES_M                "The number of samples is out of range (ltx/rfp)"

#define RFP_OFF_MOD_IS_NOT_ADDABLE       (RFP_STS + TM_FAULT_SEG + 0x009A)
#define RFP_OFF_MOD_IS_NOT_ADDABLE_M     "Off modulation can not be added to the modulaton state (ltx/rfp)"

#define RFP_MOD_ALREADY_SET_ON_A_GEN     (RFP_STS + TM_FAULT_SEG + 0x009B)
#define RFP_MOD_ALREADY_SET_ON_A_GEN_M   "Modulation of this type is already set on one of the generators (ltx/rfp)"

#define RFP_AM_MOD_ALREADY_SET_ON_A_GEN  (RFP_STS + TM_FAULT_SEG + 0x009C)
#define RFP_AM_MOD_ALREADY_SET_ON_A_GEN_M "AM modulation is already set on one of the generators (ltx/rfp)"

#define RFP_CANT_FIND_VALID_MOD_RULE     (RFP_STS + TM_FAULT_SEG + 0x009D)
#define RFP_CANT_FIND_VALID_MOD_RULE_M   "A valid modulation setup for the ports specified can not be found (ltx/rfp)"

#define RFP_PORT_IS_NOT_SOURCE           (RFP_STS + TM_FAULT_SEG + 0x009E)
#define RFP_PORT_IS_NOT_SOURCE_M         "This port has not been declared as a source port (ltx/rfp)"

#define RFP_PORT_IS_NOT_AM_INTERNAL      (RFP_STS + TM_FAULT_SEG + 0x009F)
#define RFP_PORT_IS_NOT_AM_INTERNAL_M    "This port is not set to 'am internal' (ltx/rfp)"

#define RFP_PORT_IS_NOT_AM_EXTERNAL      (RFP_STS + TM_FAULT_SEG + 0x00A0)
#define RFP_PORT_IS_NOT_AM_EXTERNAL_M    "This port is not set to 'am external' (ltx/rfp)"

#define RFP_PORT_IS_NOT_TWOTONE          (RFP_STS + TM_FAULT_SEG + 0x00A1)
#define RFP_PORT_IS_NOT_TWOTONE_M        "This port is not connected to twotone (ltx/rfp)"

#define RFP_PORT_IS_NOT_ONETONE          (RFP_STS + TM_FAULT_SEG + 0x00A2)
#define RFP_PORT_IS_NOT_ONETONE_M        "This port is not connected to onetone rf or aux (ltx/rfp)"

#define RFP_LOCAL_DATA_MISMATCH          (RFP_STS + TM_FAULT_SEG + 0x00A3)
#define RFP_LOCAL_DATA_MISMATCH_M        "The local data type requested does not match the stored data type (ltx/rfp)"

#define RFP_INVALID_LCL_MEAS_VAR         (RFP_STS + TM_FAULT_SEG + 0x00A4)
#define RFP_INVALID_LCL_MEAS_VAR_M       "The local measure variable is out of range (ltx/rfp)"

#define RFP_NOT_CONNECTED_TO_INCI        (RFP_STS + TM_FAULT_SEG + 0x00A5)
#define RFP_NOT_CONNECTED_TO_INCI_M      "This port is not connected to incident (ltx/rfp)"

#define RFP_NOT_CONNECTED_TO_REFL        (RFP_STS + TM_FAULT_SEG + 0x00A6)
#define RFP_NOT_CONNECTED_TO_REFL_M      "This port is not connected to reflected (ltx/rfp)"

#define RFP_NOT_CONNECTED_TO_SCALAR      (RFP_STS + TM_FAULT_SEG + 0x00A7)
#define RFP_NOT_CONNECTED_TO_SCALAR_M    "This port is not connected to scalar (ltx/rfp)"

#define RFP_TWOPORT_CALS_NEED_12_TERMS   (RFP_STS + TM_FAULT_SEG + 0x00A8)
#define RFP_TWOPORT_CALS_NEED_12_TERMS_M "Twoport Vector measurements are strictly 12-term (ltx/rfp)"

#define RFP_BAD_CALFACTOR_NAME           (RFP_STS + TM_FAULT_SEG + 0x00A9)
#define RFP_BAD_CALFACTOR_NAME_M         "Invalid calfactor type name (ltx/rfp)"

#define RFP_BAD_NUM_CALFACTOR_PARAMS     (RFP_STS + TM_FAULT_SEG + 0x00AA)
#define RFP_BAD_NUM_CALFACTOR_PARAMS_M   "Invalid number of calfactor parameters (ltx/rfp)"

#define RFP_BAD_TYPE_CALFACTOR_PARAM     (RFP_STS + TM_FAULT_SEG + 0x00AB)
#define RFP_BAD_TYPE_CALFACTOR_PARAM_M   "Bad type of calfactor parameter (ltx/rfp)"

#define RFP_TWOPORT_PORTS_ON_DIFF_MODS   (RFP_STS + TM_FAULT_SEG + 0x00AC)
#define RFP_TWOPORT_PORTS_ON_DIFF_MODS_M "Twoport vector ports must be on the same testhead module (ltx/rfp)"

#define RFP_CANT_SRC_LO_WITHOUT_AUX      (RFP_STS + TM_FAULT_SEG + 0x00AD)
#define RFP_CANT_SRC_LO_WITHOUT_AUX_M    "Can not source on LO if there is no AUX GEN (ltx/rfp)"

#define RFP_RF_GEN_CANT_CONTROL_PHASE    (RFP_STS + TM_FAULT_SEG + 0x00AE)
#define RFP_RF_GEN_CANT_CONTROL_PHASE_M  "The RF generator type can not control phase (ltx/rfp)"

#define RFP_AUX_GEN_CANT_CONTROL_PHASE   (RFP_STS + TM_FAULT_SEG + 0x00AF)
#define RFP_AUX_GEN_CANT_CONTROL_PHASE_M "The AUX generator type can not control phase (ltx/rfp)"

#define RFP_GEN_IS_NOT_CONNECTED         (RFP_STS + TM_FAULT_SEG + 0x00B0)
#define RFP_GEN_IS_NOT_CONNECTED_M       "A source generator is not connected on this port (ltx/rfp)"

#define RFP_RF_GEN_IS_NOT_CONNECTED      (RFP_STS + TM_FAULT_SEG + 0x00B1)
#define RFP_RF_GEN_IS_NOT_CONNECTED_M    "The RF generator is not connected on this port (ltx/rfp)"

#define RFP_AUX_GEN_IS_NOT_CONNECTED     (RFP_STS + TM_FAULT_SEG + 0x00B2)
#define RFP_AUX_GEN_IS_NOT_CONNECTED_M   "The AUX generator is not connected on this port (ltx/rfp)"

#define RFP_PA_UNSUPPORTED_MODE          (RFP_STS + TM_FAULT_SEG + 0x00B3)
#define RFP_PA_UNSUPPORTED_MODE_M        "This PA mode is not supported (ltx/rfp)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  PERMAMENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined permanent alarms */

#define RFP_ILLEGAL_TIMER_PERIOD         (RFP_STS + TM_P_ALARM_SEG + 0x0001)
#define RFP_ILLEGAL_TIMER_PERIOD_M       "illegal timer period (ltx/rfp)"

#define RFP_ILLEGAL_ALARM_STS_CODE       (RFP_STS + TM_P_ALARM_SEG + 0x0002)
#define RFP_ILLEGAL_ALARM_STS_CODE_M     "illegal alarm status code (ltx/rfp)"

/* RFP driver defined permanent alarms */

#define RFP_BAD_TIMEOUT_VAL              (RFP_STS + TM_P_ALARM_SEG + 0x0003)
#define RFP_BAD_TIMEOUT_VAL_M            "bad generator (ltx/rfp)"

#define RFP_SINGLE_PORT_ONLY             (RFP_STS + TM_P_ALARM_SEG + 0x0004)
#define RFP_SINGLE_PORT_ONLY_M           "single port usage only (ltx/rfp)"

#define RFP_TWOTONE_LEVELS               (RFP_STS + TM_P_ALARM_SEG + 0x0005)
#define RFP_TWOTONE_LEVELS_M             "insufficient levels specified on twotone (ltx/rfp)"

#define RFP_TWOTONE_FREQS                (RFP_STS + TM_P_ALARM_SEG + 0x0006)
#define RFP_TWOTONE_FREQS_M              "insufficient frequencies specified on twotone (ltx/rfp)"

#define RFP_TWOTONE_MAXLEVELS            (RFP_STS + TM_P_ALARM_SEG + 0x0007)
#define RFP_TWOTONE_MAXLEVELS_M          "insufficient maxlevels specified on twotone (ltx/rfp)"

#define RFP_MAX_LEVEL_CANT_BE_USED       (RFP_STS + TM_P_ALARM_SEG + 0x0008)
#define RFP_MAX_LEVEL_CANT_BE_USED_M     "max level range doesn't include level, using level (ltx/rfp)"

#define RFP_GEN_LEVEL_TOO_LOW            (RFP_STS + TM_P_ALARM_SEG + 0x0009)
#define RFP_GEN_LEVEL_TOO_LOW_M          "Gen output lower than gen spec (ltx/rfp)"

#define RFP_OUTPUT_NEAR_1DB_COMP         (RFP_STS + TM_P_ALARM_SEG + 0x000A)
#define RFP_OUTPUT_NEAR_1DB_COMP_M       "Port output is outside specification limits (ltx/rfp)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++++++++  TRANSIENT ALARMS  +++++++++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* TM Library defined transient alarms */

#define RFP_NESTED_EVENTS                (RFP_STS + TM_T_ALARM_SEG + 0x0001)
#define RFP_NESTED_EVENTS_M              "nested events have occurred (ltx/rfp)"

#define RFP_INTR_HANDLER_NOT_INIT        (RFP_STS + TM_T_ALARM_SEG + 0x0002)
#define RFP_INTR_HANDLER_NOT_INIT_M      "interrupt handler not initialized (ltx/rfp)"

#define RFP_WATCHDOG_TIMEOUT             (RFP_STS + TM_T_ALARM_SEG + 0x0003)
#define RFP_WATCHDOG_TIMEOUT_M           "watchdog timer timed out (ltx/rfp)"

#define RFP_MANY_USE_STATES              (RFP_STS + TM_T_ALARM_SEG + 0x0004)
#define RFP_MANY_USE_STATES_M            "stored states number exceeded half of total (ltx/rfp)"

#define RFP_LARGE_USE_MEM                (RFP_STS + TM_T_ALARM_SEG + 0x0005)
#define RFP_LARGE_USE_MEM_M              "desired dynamic memory exceeded half of total (ltx/rfp)"

/* RFP driver defined transient alarms */

#define RFP_MEAS_INT_ALARM               (RFP_STS + TM_T_ALARM_SEG + 0x0006)
#define RFP_MEAS_INT_ALARM_M             "timeout occurred in interval mode (ltx/rfp)"

#define RFP_BAD_MEAS_MODE                (RFP_STS + TM_T_ALARM_SEG + 0x0007)
#define RFP_BAD_MEAS_MODE_M              "Channel not set up for requested measure mode (ltx/rfp)"

#define RFP_BAD_LCL_VAR_NUM              (RFP_STS + TM_T_ALARM_SEG + 0x0008)
#define RFP_BAD_LCL_VAR_NUM_M            "Local var num < 1 or > maximum allowed (ltx/rfp)"

#define RFP_EEROM_CAL_LOAD_FAILED        (RFP_STS + TM_T_ALARM_SEG + 0x0009)
#define RFP_EEROM_CAL_LOAD_FAILED_M      "Cal Factors Invalid, loading nominals (ltx/rfp)"

#define RFP_NO_MORE_STORED_STATES        (RFP_STS + TM_T_ALARM_SEG + 0x000A)
#define RFP_NO_MORE_STORED_STATES_M      "Out of stored states, state not stored (ltx/rfp)"

#define RFP_NO_STATE_STORED              (RFP_STS + TM_T_ALARM_SEG + 0x000B)
#define RFP_NO_STATE_STORED_M            "No state was stored for this state number (ltx/rfp)"

#define RFP_INTERNAL_GPIB_FAILURE        (RFP_STS + TM_T_ALARM_SEG + 0x000C)
#define RFP_INTERNAL_GPIB_FAILURE_M      "Internal GPIB bus failure (ltx/rfp)"


/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/*++++++++++++++++++ MAX FAULT & ALARM DEFINITIONS  +++++++++++++++++*/
/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/* ignore */

#define RFP_MAX_FAULT          0x00B3
#define RFP_MAX_P_ALARM        0x000A
#define RFP_MAX_T_ALARM        0x000C

/* end_ignore */
