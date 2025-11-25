#ifndef RFMP_FAULTS_H
#define RFMP_FAULTS_H

/*
 *                 rfmp_faults.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997, LTX Corporation
 *
 *
 * rfmp_faults.h -- Contains fault codes index's to the fault_table for tm's.
 *                Must be included when using 'tm_alarms.h' or
 *                tm_sys_alarms.h
 *
 *  Revision:
 * 
 *       03-02-28   jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *       00-08-07   dlr     Created from rfp_faults.h
 */

/*  Status code name    -- FAULT_INFO = <tc_flag value> */
/*                                       (see tm_flt.h) */


/* These were converted from rfp directly */
RFMP_BAD_GB_DATA                 -- FAULT_INFO = FLT_NO_RELOAD  
RFMP_BAD_LCL_VAR_MAX             -- FAULT_INFO = FLT_NO_RELOAD  
RFMP_INVALID_LCL_VAR             -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_CAL_FACTOR_OFFSET       -- FAULT_INFO = FLT_NO_RELOAD  
RFMP_MATH_BAD_FP_OPER            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MATH_DIV_BY_ZERO            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MATH_BAD_LOG_RNG            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_LCL_VAR_DEPTH_EXCEEDED      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_UNEXPECTED_ERROR            -- FAULT_INFO = FLT_RELOAD_DRVR
RFMP_NUM_SRC_FREQ_DATA		 -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NUM_SRC_LVL_DATA		 -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NUM_SRC_MAX_LVL_DATA	 -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_FREQ_VALUE              -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_LVL_VALUE               -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_MAX_LVL_VALUE           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GPIB_WRITE_ERROR            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GPIB_READ_ERROR             -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GPIB_INIT_ERROR             -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_RESBW_VALUE             -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_TIMING_ERROR           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_INV_MEAS_RANGE              -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_CW_MISMATCH            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_RMS_MISMATCH           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_FREQ_MISMATCH          -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_MAG_MISMATCH           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_COMPLEX_MISMATCH       -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_DOMAIN_MISMATCH        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_RATIO_MISMATCH         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_NOISE_MISMATCH         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_FIFO_NOT_EMPTY         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_DATA_LOST              -- FAULT_INFO = FLT_NO_RELOAD
RFMP_INV_SAVE_RAW_DATA           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_INV_SAVE_CONV_DATA          -- FAULT_INFO = FLT_NO_RELOAD
RFMP_READ_SAVE_DEBUG_ONLY        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_REGISTER_NUMBER         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_GENERATOR_NUMBER        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT1_FREQ              -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT1_LVL               -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT1_MAX_LVL           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT1_TT_FREQ           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT1_TT_LVL            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT1_TT_MAX_LVL        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT234_FREQ            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT234_LVL             -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT234_MAX_LVL         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT234_TT_FREQ         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT234_TT_LVL          -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SRC_PORT234_TT_MAX_LVL      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_AUX_SRC_PORT_FREQ           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_AUX_SRC_PORT_LVL            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_AUX_SRC_PORT_MAX_LVL        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEASURE_PORT_LO_FREQ        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEASURE_PORT_LO_LVL         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEASURE_PORT_LO_MAX_LVL     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEASURE_PORT_HI_FREQ        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEASURE_PORT_HI_LVL         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEASURE_PORT_HI_MAX_LVL     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEASURE_HI_ULTIMATE_LVL     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FREQ_OUTSIDE_CAL_RANGE      -- FAULT_INFO = FLT_NO_RELOAD

/* These are uniquely RFMP */
RFMP_SW_FAULT                     -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_INVALID_PORT_DATA            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GPIB_ERROR_BIT               -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GPIB_TIMEOUT                 -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GPIB_RD_STATUS0_ERR          -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GPIB_ILLEGAL_CHANNEL         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_RF_GENERATOR_NOT_AVAIL       -- FAULT_INFO = FLT_NO_RELOAD
RFMP_RF_GENERATOR_BUSY            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_PORT_BUSY                    -- FAULT_INFO = FLT_NO_RELOAD
RFMP_LO_IN_USE                    -- FAULT_INFO = FLT_NO_RELOAD
RFMP_LO_IS_MEASURE                -- FAULT_INFO = FLT_NO_RELOAD
RFMP_LO_IS_SOURCE                 -- FAULT_INFO = FLT_NO_RELOAD
RFMP_CANT_FIND_VALID_ATTEN_PATH   -- FAULT_INFO = FLT_NO_RELOAD
RFMP_LEVEL_HIGHER_THAN_LIMIT      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FREQ_TOO_HIGH_FOR_PATH       -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FREQ_TOO_LOW_FOR_PATH        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FREQ_TOO_LOW_FOR_GEN         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FREQ_TOO_HIGH_FOR_GEN        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_LEVEL_TOO_LOW_FOR_GEN        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_LEVEL_TOO_HIGH_FOR_GEN       -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_AND_MEAS_SETUP_DISAGREE -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_AND_MEAS_PORT_DISAGREE  -- FAULT_INFO = FLT_NO_RELOAD
RFMP_TOO_MANY_DATA_PTS_REQUESTED  -- FAULT_INFO = FLT_NO_RELOAD
RFMP_INVALID_ATTEN_PATH_SPECIFIED -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FVM_ILLEGAL_FOR_THIS_RESBW   -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB  -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NO_CALFACTORS_TO_SEARCH      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NO_GEN_CALFACTORS_TO_SEARCH  -- FAULT_INFO = FLT_NO_RELOAD
RFMP_DUPLICATE_CAL_FREQ           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEMORY_ERROR                 -- FAULT_INFO = FLT_NO_RELOAD
RFMP_CAN_ONLY_DO_ONE_TAB          -- FAULT_INFO = FLT_NO_RELOAD
RFMP_INVALID_PIN_DATA             -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_FLASH_CHECKSUM           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MEAS_PATH_MISMATCH           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_PORT_NOT_CONNECTED           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_SQA_SELF_TEST_FAILURE        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_THIS_FREQ_NOT_CALIBRATED     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_ERROR_INDEX              -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_SRC_PATH_TYPE            -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_REAL_IMAG_TYPE           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_FAST_MODE_LEVEL_RANGE    -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_FAST_MODE_LEVEL_VALUE    -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GENS_HAVE_DIFFERENT_MODES    -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MODULE_0_STILL_CONNECTED     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MODULE_1_STILL_CONNECTED     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MODULE_2_STILL_CONNECTED     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MODULE_3_STILL_CONNECTED     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GENERATOR_STATUS_ERROR       -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BASELINE_0_HW_REQD           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BASELINE_1_HW_REQD           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BASELINE_2_HW_REQD           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BASELINE_3_HW_REQD           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BASELINE_4_HW_REQD           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BASELINE_5_HW_REQD           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MOD_DEPTH_OUT_OF_RANGE       -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MOD_FREQ_OUT_OF_RANGE        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MOD_UNSUPPORTED_CONNECTION   -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_TWOPORT_CALFACTOR_REQD       -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_BAD_CALFACTOR_TYPE           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_IF_FREQ                  -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_BAD_DIVIDER                  -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_BAD_SAMPLES                  -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_OFF_MOD_IS_NOT_ADDABLE       -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_MOD_ALREADY_SET_ON_A_GEN     -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_AM_MOD_ALREADY_SET_ON_A_GEN  -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_CANT_FIND_VALID_MOD_RULE     -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_PORT_IS_NOT_SOURCE           -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_PORT_IS_NOT_AM_INTERNAL      -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_PORT_IS_NOT_AM_EXTERNAL      -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_PORT_IS_NOT_TWOTONE          -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_PORT_IS_NOT_ONETONE          -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_LOCAL_DATA_MISMATCH          -- FAULT_INFO = FLT_NO_RELOAD 
RFMP_INVALID_LCL_MEAS_VAR         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NOT_CONNECTED_TO_INCI        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NOT_CONNECTED_TO_REFL        -- FAULT_INFO = FLT_NO_RELOAD
RFMP_NOT_CONNECTED_TO_SCALAR      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_TWOPORT_CALS_NEED_12_TERMS   -- FAULT_INFO = FLT_NO_RELOAD
RFMP_MISMATCHED_NUMBER_OF_PORTS   -- FAULT_INFO = FLT_NO_RELOAD
RFMP_CANT_USE_LOCAL_VAR_HERE      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_QUAD_SITE_ILLEGAL_VALUE      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FIFO_IS_EMPTY                -- FAULT_INFO = FLT_NO_RELOAD
RFMP_FIFO_MEASURE_NOT_COMPLETE    -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_CALFACTOR_NAME           -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_NUM_CALFACTOR_PARAMS     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_BAD_TYPE_CALFACTOR_PARAM     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_TWOPORT_PORTS_ON_DIFF_MODS   -- FAULT_INFO = FLT_NO_RELOAD
RFMP_RF_GEN_CANT_CONTROL_PHASE    -- FAULT_INFO = FLT_NO_RELOAD
RFMP_AUX_GEN_CANT_CONTROL_PHASE   -- FAULT_INFO = FLT_NO_RELOAD
RFMP_GEN_IS_NOT_CONNECTED         -- FAULT_INFO = FLT_NO_RELOAD
RFMP_RF_GEN_IS_NOT_CONNECTED      -- FAULT_INFO = FLT_NO_RELOAD
RFMP_AUX_GEN_IS_NOT_CONNECTED     -- FAULT_INFO = FLT_NO_RELOAD
RFMP_PA_UNSUPPORTED_MODE          -- FAULT_INFO = FLT_NO_RELOAD 

/* These were converted from rf3g directly */
RFMP_BAD_GB_DATA_M                "Bad global mode command (ltx/rfmp)"
RFMP_BAD_LCL_VAR_MAX_M            "Illegal max local var specified (ltx/rfmp)"
RFMP_INVALID_LCL_VAR_M            "Invalid local variable number specified (ltx/rfmp)"
RFMP_BAD_CAL_FACTOR_OFFSET_M      "Calfactor quad port offset out of range (ltx/rfmp)"
RFMP_MATH_BAD_FP_OPER_M           "FPU floating-point operand error (ltx/rfmp)"
RFMP_MATH_DIV_BY_ZERO_M           "FPU divide by zero detected (ltx/rfmp)"
RFMP_MATH_BAD_LOG_RNG_M           "Bad log range (ltx/rfmp)"
RFMP_LCL_VAR_DEPTH_EXCEEDED_M     "Indexed local variable depth exceeded (ltx/rfmp)"
RFMP_UNEXPECTED_ERROR_M           "Fatal software error while handling alarms (ltx/rfmp)"
RFMP_NUM_SRC_FREQ_DATA_M          "Invalid # of frequency values in set rfmp source stmt (ltx/rfmp)"
RFMP_NUM_SRC_LVL_DATA_M           "Invalid # of level values in set rfmp source stmt (ltx/rfmp)"
RFMP_NUM_SRC_MAX_LVL_DATA_M       "Invalid # of max level  values in set rfmp source stmt (ltx/rfmp)"
RFMP_BAD_FREQ_VALUE_M             "Invalid frequency specified, max is 3Ghz, min is 5Khz (ltx/rfmp)"             
RFMP_BAD_LVL_VALUE_M              "Invalid level specified (ltx/rfmp)"
RFMP_BAD_MAX_LVL_VALUE_M          "Invalid SMIQ max level specified, max is +13dBm, min is -143.9dBm (ltx/rfmp)"
RFMP_GPIB_WRITE_ERROR_M           "Error Writing Data to GPIB Bus (ltx/rfmp)"
RFMP_GPIB_READ_ERROR_M            "Error Reading Data from GPIB Bus (ltx/rfmp)"
RFMP_GPIB_INIT_ERROR_M            "Error Initializing GPIB Bus (ltx/rfmp)"
RFMP_BAD_RESBW_VALUE_M            "Invalid Resolution Bandwidth value detected (ltx/rfmp)"
RFMP_MEAS_TIMING_ERROR_M          "Timing Error occurred during measurement (ltx/rfmp)"
RFMP_INV_MEAS_RANGE_M             "Specified level can't be converted to valid measure range (ltx/rfmp)"
RFMP_MEAS_CW_MISMATCH_M           "Current measure port mode prevents CW measurement (ltx/rfmp)"
RFMP_MEAS_RMS_MISMATCH_M          "Current measure port mode prevents RMS measurement (ltx/rfmp)"
RFMP_MEAS_FREQ_MISMATCH_M         "Current measure port mode prevents FREQ measurement (ltx/rfmp)"
RFMP_MEAS_MAG_MISMATCH_M          "Current measure port mode prevents MAG SPECTRUM measurement (ltx/rfmp)"
RFMP_MEAS_COMPLEX_MISMATCH_M      "Current measure port mode prevents COMPLEX SPECTRUM measurement (ltx/rfmp)"
RFMP_MEAS_DOMAIN_MISMATCH_M       "Current measure port mode prevents TIME DOMAIN measurement (ltx/rfmp)"
RFMP_MEAS_RATIO_MISMATCH_M        "Current measure port mode prevents RATIO measurement (ltx/rfmp)"
RFMP_MEAS_NOISE_MISMATCH_M        "Current measure port mode prevents NOISE measurement (ltx/rfmp)"
RFMP_MEAS_FIFO_NOT_EMPTY_M        "Measure Fifo is not empty at start of measurement (ltx/rfmp)"
RFMP_MEAS_DATA_LOST_M             "Measure Fifo Empty detected before all data retrieved (ltx/rfmp)"
RFMP_INV_SAVE_RAW_DATA_M          "Need a word or lword array for raw data (ltx/rfmp)"
RFMP_INV_SAVE_CONV_DATA_M         "Need a float array for converted  data (ltx/rfmp)"
RFMP_READ_SAVE_DEBUG_ONLY_M       "Read measure buffers available only with debug driver (ltx/rfmp)"
RFMP_BAD_REGISTER_NUMBER_M        "Invalid register number specified (ltx/rfmp)"
RFMP_BAD_GENERATOR_NUMBER_M       "Invalid generator number specified (ltx/rfmp)"
RFMP_SRC_PORT1_FREQ_M             "Invalid Source Port 1 Frequency specified (ltx/rfmp)"
RFMP_SRC_PORT1_LVL_M              "Invalid Source Port 1 level specified (ltx/rfmp)"
RFMP_SRC_PORT1_MAX_LVL_M          "Invalid Source Port 1 max level specified (ltx/rfmp)"
RFMP_SRC_PORT1_TT_FREQ_M          "Invalid Source Port 1 Two tone Frequency specified (ltx/rfmp)"
RFMP_SRC_PORT1_TT_LVL_M           "Invalid Source Port 1 Two tone level specified (ltx/rfmp)"
RFMP_SRC_PORT1_TT_MAX_LVL_M       "Invalid Source Port 1 Tow tone max level specified (ltx/rfmp)"
RFMP_SRC_PORT234_FREQ_M           "Invalid Source Port 2-4 Frequency specified (ltx/rfmp)"
RFMP_SRC_PORT234_LVL_M            "Invalid Source Port 2-4 level specified (ltx/rfmp)"
RFMP_SRC_PORT234_MAX_LVL_M        "Invalid Source port 2-4 max level specified (ltx/rfmp)"
RFMP_SRC_PORT234_TT_FREQ_M        "Invalid Source Port 2-4 Two tone Frequency specified (ltx/rfmp)"
RFMP_SRC_PORT234_TT_LVL_M         "Invalid Source Port 2-4 Two tone level specified (ltx/rfmp)"
RFMP_SRC_PORT234_TT_MAX_LVL_M     "Invalid Source Port 2-4 Tow tone max level specified (ltx/rfmp)"
RFMP_AUX_SRC_PORT_FREQ_M          "Invalid Aux Source Frequency specified (ltx/rfmp)"
RFMP_AUX_SRC_PORT_LVL_M           "Invalid Aux Source level specified (ltx/rfmp)"
RFMP_AUX_SRC_PORT_MAX_LVL_M       "Invalid Aux Source max level specified (ltx/rfmp)"
RFMP_MEASURE_PORT_LO_FREQ_M       "Invalid Measure Port Frequency specified (ltx/rfmp)"
RFMP_MEASURE_PORT_LO_LVL_M        "Invalid Measure Port level specified for requested frequency (ltx/rfmp)"
RFMP_MEASURE_PORT_LO_MAX_LVL_M    "Invalid Measure Port max level specified  for requested frequency (ltx/rfmp)"
RFMP_MEASURE_PORT_HI_FREQ_M       "Invalid Measure Port Frequency specified (ltx/rfmp)"
RFMP_MEASURE_PORT_HI_LVL_M        "Invalid Measure Port level specified for requested frequency (ltx/rfmp)"
RFMP_MEASURE_PORT_HI_MAX_LVL_M    "Invalid Measure Port max level specified  for requested frequency (ltx/rfmp)"
RFMP_MEASURE_HI_ULTIMATE_LVL_M    "Invalid Measure Port max level specified (ltx/rfmp)"
RFMP_FREQ_OUTSIDE_CAL_RANGE_M     "Frequency is outside of calibration range (ltx/rfmp)"

/* These are uniquely RFMP */
RFMP_SW_FAULT_M                     "Software Detected Illogical condition (Notify LTX) (ltx/rfmp)"
RFMP_INVALID_PORT_DATA_M            "Some or all of the specified ports do not exist (ltx/rfmp)"
RFMP_GPIB_ERROR_BIT_M               "Detected error bit set in GPIB status (ltx/rfmp)"
RFMP_GPIB_TIMEOUT_M                 "GPIB timed out (ltx/rfmp)"
RFMP_GPIB_RD_STATUS0_ERR_M          "GPIB error while reading status 0 (ltx/rfmp)"
RFMP_GPIB_ILLEGAL_CHANNEL_M         "SW detected illegal GPIB channel (ltx/rfmp)"
RFMP_RF_GENERATOR_NOT_AVAIL_M       "The required RF generator is not in the system (ltx/rfmp)"
RFMP_RF_GENERATOR_BUSY_M            "The required RF generator is in use on another port (ltx/rfmp)"
RFMP_PORT_BUSY_M                    "The port must be disconnected before new connection can be made (ltx/rfmp)"
RFMP_LO_IN_USE_M                    "LO in use. Must disconnect before changing mode (ltx/rfmp)"
RFMP_LO_IS_MEASURE_M                "LO is programmed as Measure. Cannot be used for source (ltx/rfmp)"
RFMP_LO_IS_SOURCE_M                 "LO is programmed as Source. Cannot be used for measure (ltx/rfmp)"
RFMP_CANT_FIND_VALID_ATTEN_PATH_M   "Requested levels or frequencies are outside rfmp capability (ltx/rfmp)"
RFMP_LEVEL_HIGHER_THAN_LIMIT_M      "Level set higher than previously set limit (ltx/rfmp)"
RFMP_FREQ_TOO_HIGH_FOR_PATH_M       "Frequency is too high for this attenuator path (ltx/rfmp)"
RFMP_FREQ_TOO_LOW_FOR_PATH_M        "Frequency is too low for this attenuator path (ltx/rfmp)"
RFMP_FREQ_TOO_LOW_FOR_GEN_M         "Frequency is too low for this generator (ltx/rfmp)"
RFMP_FREQ_TOO_HIGH_FOR_GEN_M        "Frequency is too high for this generator (ltx/rfmp)"
RFMP_LEVEL_TOO_LOW_FOR_GEN_M        "Power Level is too low for this generator (ltx/rfmp)"
RFMP_LEVEL_TOO_HIGH_FOR_GEN_M       "Power Level is too high for this generator (ltx/rfmp)"
RFMP_MEAS_AND_MEAS_SETUP_DISAGREE_M "Bad measurement type for this measure setup (ltx/rfmp)"
RFMP_MEAS_AND_MEAS_PORT_DISAGREE_M  "Bad port number for this measure setup (ltx/rfmp)"
RFMP_TOO_MANY_DATA_PTS_REQUESTED_M  "Too many data points requested (ltx/rfmp)"
RFMP_INVALID_ATTEN_PATH_SPECIFIED_M "Invalid attenuator path specified for this setup (ltx/rfmp)"
RFMP_FVM_ILLEGAL_FOR_THIS_RESBW_M   "Total rms is the only legal level calculation for this resbw value (ltx/rfmp)"
RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB_M "Not enough room in flash for calfactors (ltx/rfmp)"
RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB_M  "Not enough room for calfactors to be read in (ltx/rfmp)"
RFMP_NO_CALFACTORS_TO_SEARCH_M      "No calfactors entered on this head,port,path,etc. (ltx/rfmp)"
RFMP_NO_GEN_CALFACTORS_TO_SEARCH_M  "No calfactors entered on this head,gen,mode,etc. (ltx/rfmp)"
RFMP_DUPLICATE_CAL_FREQ_M           "There are 2 calfactors at this frequency! (ltx/rfmp)"
RFMP_MEMORY_ERROR_M                 "Out of TM memory (ltx/rfmp)"
RFMP_CAN_ONLY_DO_ONE_TAB_M          "Can only do one cal table at a time (ltx/rfmp)"
RFMP_INVALID_PIN_DATA_M             "Invalid pin number or pin map contents (ltx/rfmp)"
RFMP_BAD_FLASH_CHECKSUM_M           "Calfactor memory corrupted, rerun calibration (ltx/rfmp)"
RFMP_MEAS_PATH_MISMATCH_M           "Measure path does not match connection state(ltx/rfmp)"
RFMP_PORT_NOT_CONNECTED_M           "Some or all of the specified ports are not connected (ltx/rfmp)"
RFMP_SQA_SELF_TEST_FAILURE_M        "Failed SQA self-test on this statement (ltx/rfmp)"
RFMP_THIS_FREQ_NOT_CALIBRATED_M     "This frequency is not calibrated (ltx/rfmp)"
RFMP_BAD_ERROR_INDEX_M              "Illegal entry for Error Index (ltx/rfmp)"
RFMP_BAD_SRC_PATH_TYPE_M            "Illegal entry for src path type (ltx/rfmp)"
RFMP_BAD_REAL_IMAG_TYPE_M           "Illegal entry for real/imag type (ltx/rfmp)"
RFMP_BAD_FAST_MODE_LEVEL_RANGE_M    "Illegal Fast Mode range (max-min) > 100.0 dBm (ltx/rfmp)"
RFMP_BAD_FAST_MODE_LEVEL_VALUE_M    "Error: Min l1/l2 value must be less than max l1/l2 value (ltx/rfmp)"
RFMP_GENS_HAVE_DIFFERENT_MODES_M    "Execute 'set rfmp source to fast/standard range' to sync gens on same mode(ltx/rfmp)"
RFMP_MODULE_0_STILL_CONNECTED_M     "Error: Testhead module 0 (ports 1,3,5,7) is still connected. (ltx/rfmp)"
RFMP_MODULE_1_STILL_CONNECTED_M     "Error: Testhead module 1 (ports 2,4,6,8) is still connected. (ltx/rfmp)"
RFMP_MODULE_2_STILL_CONNECTED_M     "Error: Testhead module 2 (ports 9,11,13,15) is still connected. (ltx/rfmp)"
RFMP_MODULE_3_STILL_CONNECTED_M     "Error: Testhead module 3 (ports 10,12,14,16) is still connected. (ltx/rfmp)"
RFMP_GENERATOR_STATUS_ERROR_M       "Error in generator status (ltx/rfmp)"
RFMP_BASELINE_0_HW_REQD_M           "Baseline 0 hardware required on this channel for this functionality (ltx/rfmp)"
RFMP_BASELINE_1_HW_REQD_M           "Baseline 1 hardware required on this channel for this functionality (ltx/rfmp)"
RFMP_BASELINE_2_HW_REQD_M           "Baseline 2 hardware required on this channel for this functionality (ltx/rfmp)"
RFMP_BASELINE_3_HW_REQD_M           "Baseline 3 hardware required on this channel for this functionality (ltx/rfmp)"
RFMP_BASELINE_4_HW_REQD_M           "Baseline 4 hardware required on this channel for this functionality (ltx/rfmp)"
RFMP_BASELINE_5_HW_REQD_M           "Baseline 5 hardware required on this channel for this functionality (ltx/rfmp)"
RFMP_MOD_DEPTH_OUT_OF_RANGE_M       "The modulation depth value is out of range (ltx/rfmp)" 
RFMP_MOD_FREQ_OUT_OF_RANGE_M        "The modulation frequency value is out of range (ltx/rfmp)" 
RFMP_MOD_UNSUPPORTED_CONNECTION_M   "This modulation connection is not supported (ltx/rfmp)"
RFMP_TWOPORT_CALFACTOR_REQD_M       "A twoport vector calfactor type is required here (ltx/rfmp)"
RFMP_BAD_CALFACTOR_TYPE_M           "Bad calfactor type specified (ltx/rfmp)"
RFMP_BAD_IF_FREQ_M                  "The IF frequency is out of range (ltx/rfmp)"
RFMP_BAD_DIVIDER_M                  "The divider setting is out of range (ltx/rfmp)"
RFMP_BAD_SAMPLES_M                  "The number of samples is out of range (ltx/rfmp)"
RFMP_OFF_MOD_IS_NOT_ADDABLE_M       "Off modulation can not be added to the modulaton state (ltx/rfmp)"
RFMP_MOD_ALREADY_SET_ON_A_GEN_M     "Modulation of this type is already set on one of the generators (ltx/rfmp)"
RFMP_AM_MOD_ALREADY_SET_ON_A_GEN_M  "AM modulation is already set on one of the generators (ltx/rfmp)"
RFMP_CANT_FIND_VALID_MOD_RULE_M     "A valid modulation setup for the ports specified can not be found (ltx/rfmp)"
RFMP_PORT_IS_NOT_SOURCE_M           "This port has not been declared as a source port (ltx/rfmp)"
RFMP_PORT_IS_NOT_AM_INTERNAL_M      "This port is not set to 'am internal' (ltx/rfmp)"
RFMP_PORT_IS_NOT_AM_EXTERNAL_M      "This port is not set to 'am external' (ltx/rfmp)"
RFMP_PORT_IS_NOT_TWOTONE_M          "This port is not connected to twotone (ltx/rfmp)"
RFMP_PORT_IS_NOT_ONETONE_M          "This port is not connected to onetone rf or aux (ltx/rfmp)"
RFMP_LOCAL_DATA_MISMATCH_M          "The local data type requested does not match the stored data type (ltx/rfmp)"
RFMP_INVALID_LCL_MEAS_VAR_M         "The local measure variable is out of range (ltx/rfmp)"
RFMP_NOT_CONNECTED_TO_INCI_M        "This port is not connected to incident (ltx/rfmp)"
RFMP_NOT_CONNECTED_TO_REFL_M        "This port is not connected to reflected (ltx/rfmp)"
RFMP_NOT_CONNECTED_TO_SCALAR_M      "This port is not connected to scalar (ltx/rfmp)"
RFMP_TWOPORT_CALS_NEED_12_TERMS_M   "Twoport Vector measurements are strictly 12-term (ltx/rfmp)"
RFMP_MISMATCHED_NUMBER_OF_PORTS_M   "Twoport Vector portA,portB must have the same number of ports (ltx/rfmp)"
RFMP_CANT_USE_LOCAL_VAR_HERE_M      "Unable to use local variable here (ltx/rfmp)"
RFMP_QUAD_SITE_ILLEGAL_VALUE_M      "Illegal value for site (ltx/rfmp)"
RFMP_FIFO_IS_EMPTY_M                "The fifo is empty, it cannot be read (ltx/rfmp)"
RFMP_FIFO_MEASURE_NOT_COMPLETE_M    "The measurement is not complete,fifo can't be read (ltx/rfmp)"  
RFMP_BAD_CALFACTOR_NAME_M           "Invalid calfactor type name (ltx/rfmp)"
RFMP_BAD_NUM_CALFACTOR_PARAMS_M     "Invalid number of calfactor parameters (ltx/rfmp)"
RFMP_BAD_TYPE_CALFACTOR_PARAM_M     "Bad type of calfactor parameter  (ltx/rfmp)"
RFMP_TWOPORT_PORTS_ON_DIFF_MODS_M   "Twoport vector ports must be on the same testhead module (ltx/rfmp)"
RFMP_RF_GEN_CANT_CONTROL_PHASE_M    "The RF generator type can not control phase (ltx/rfmp)"
RFMP_AUX_GEN_CANT_CONTROL_PHASE_M   "The AUX generator type can not control phase (ltx/rfmp)"
RFMP_GEN_IS_NOT_CONNECTED_M         "A source generator is not connected on this port  (ltx/rfmp)"
RFMP_RF_GEN_IS_NOT_CONNECTED_M      "The RF generator is not connected on this port  (ltx/rfmp)"
RFMP_AUX_GEN_IS_NOT_CONNECTED_M     "The AUX generator is not connected on this port  (ltx/rfmp)"
RFMP_PA_UNSUPPORTED_MODE_M          "This PA mode is not supported (ltx/rfmp)"

#endif 
/* RFMP_FAULTS_H */




