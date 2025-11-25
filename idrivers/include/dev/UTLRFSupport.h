/*************************************************************************\
* (c) Copyright 2009-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "UTLProperty.h"
#include "dev/UnisonGDTSupport.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond INTERNAL

#include "UTLRFCommon.h"

const  char   *const RF_NAME       =   "rf";
const  char   *const RF_GDT_NAME   =   "RF";

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{
    class UTL_DSP_WAVEFORM;

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // PROPERTIES
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  enum UTL_RF_PR
  {
    UTL_RF_PR_INVALID = -1,
    // atomic
    UTL_RF_PR_AVERAGE_MODE,
    UTL_RF_PR_AVERAGES,
    UTL_RF_PR_BIN,
    UTL_RF_PR_CARRIER,
    UTL_RF_PR_CONNECTION,
    UTL_RF_PR_CONVERTER_RATE,
    UTL_RF_PR_DECIMATION_RATIO,
		UTL_RF_PR_DECIMATION_RATIO_READ,
		UTL_RF_PR_DIG_DELTA_HI,
		UTL_RF_PR_DIG_DELTA_LO,
    UTL_RF_PR_DIG_FILTER_FREQUENCY,
    UTL_RF_PR_DIG_IF_FREQUENCY,
    UTL_RF_PR_DIG_LO_FREQUENCY,
    UTL_RF_PR_DIG_MODE,
    UTL_RF_PR_DIPLEXER_FREQUENCY,
    UTL_RF_PR_DOWN_CONVERSION,
		UTL_RF_PR_DOWN_CONVERSION_READ,
    UTL_RF_PR_DUT_GAIN,
    UTL_RF_PR_FILTER_FREQUENCY,
    UTL_RF_PR_FILTER_TYPE,
    UTL_RF_PR_FREQUENCY_TONE_1,
    UTL_RF_PR_FREQUENCY_TONE_2,
    UTL_RF_PR_DSA1_TONE_1,
    UTL_RF_PR_DSA1_TONE_2,
    UTL_RF_PR_DSA2_TONE_1,
    UTL_RF_PR_DSA2_TONE_2,
    UTL_RF_PR_DSA3_TONE_1,
    UTL_RF_PR_DSA3_TONE_2,												  
    UTL_RF_PR_FREQUENCY_TYPE,
    UTL_RF_PR_GENERATOR_ID_TONE_1,
    UTL_RF_PR_GENERATOR_ID_TONE_2,
    UTL_RF_PR_GENERATOR_LEVEL_TONE_1,
    UTL_RF_PR_GENERATOR_LEVEL_TONE_2,
    UTL_RF_PR_HARMONIC,
    UTL_RF_PR_IF_FREQUENCY,
    UTL_RF_PR_IF_GAIN,
    UTL_RF_PR_IF_DET_TO_DIG_SLOPE,
		UTL_RF_PR_IF_DET_TO_DIG_OFFSET,
    UTL_RF_PR_IF_OUTPUT,
    UTL_RF_PR_IF_OUTPUT_PATH,
    UTL_RF_PR_LOG_AMP,
    UTL_RF_PR_LOG_AMP_PATH,
    UTL_RF_PR_IF_RESPONSE,
    UTL_RF_PR_INVALID_MEASURE_VALUE,
    UTL_RF_PR_LEVEL_TONE_1,
    UTL_RF_PR_LEVEL_TONE_2,
    UTL_RF_PR_LO_FREQUENCY,
    UTL_RF_PR_LO_OFFSET,
    UTL_RF_PR_LOOPS,
    UTL_RF_PR_LOW_SAMPLING,
    UTL_RF_PR_MEASURE_FREQUENCY,
    UTL_RF_PR_MEASURE_FREQUENCY_STEP,
    UTL_RF_PR_MEASURE_LEVEL,
    UTL_RF_PR_MEASURE_LEVEL_OFFSET,
    UTL_RF_PR_MEASURE_MODE,
	  UTL_RF_PR_MEASURE_PERFORMANCE,
    UTL_RF_PR_MODULATION,
    UTL_RF_PR_NOISE_POWER_COLD,
    UTL_RF_PR_NOISE_POWER_HOT,
    UTL_RF_PR_NOISE_SOURCE,
    UTL_RF_PR_NOISE_SOURCE_CONNECTION,
    UTL_RF_PR_NOISE_SOURCE_FREQUENCY,
    UTL_RF_PR_OCCUPIED_BANDWIDTH,
    UTL_RF_PR_PATH_MODE,
    UTL_RF_PR_POWER,
    UTL_RF_PR_PRECISION,
    UTL_RF_PR_QUIET_MODE,
    UTL_RF_PR_RECEIVE_PATH,
		UTL_RF_PR_RECEIVE_PATH_FILTER,
		UTL_RF_PR_RECEIVE_PATH_NO_FILTER,
    UTL_RF_PR_RESOLUTION_BANDWIDTH,
    UTL_RF_PR_RF_GAIN,
    UTL_RF_PR_RF_CALFACTOR,
    UTL_RF_PR_SAMPLE_RATE,
    UTL_RF_PR_SAMPLES,
    UTL_RF_PR_SAMPLING_MODE,
    UTL_RF_PR_SELECT_MEASURE,
    UTL_RF_PR_SEQUENCE_MODE,
    UTL_RF_PR_SEQUENCER_JUMP,
    UTL_RF_PR_SLICE_SAMPLES,
    UTL_RF_PR_SOURCE_LEVEL_OFFSET,
    UTL_RF_PR_SOURCE_PATH,
	UTL_RF_PR_SOURCE_PERFORMANCE,
	UTL_RF_PR_SYNC_MODE,
		UTL_RF_PR_UNDERSAMPLING_FACTOR,
    UTL_RF_PR_VECTOR_WAIT,
    UTL_RF_PR_VECTOR_DIRECTION,
    UTL_RF_PR_VECTOR_RATIO_AVERAGES,
    UTL_RF_PR_WAIT,
    UTL_RF_PR_WAVEFORM_LOAD,
		UTL_RF_PR_IF_GAIN_HI,
		UTL_RF_PR_IF_GAIN_LO,
		UTL_RF_PR_IF_DSA_GAIN,
		UTL_RF_PR_IF_DSA_GAIN_HI,
		UTL_RF_PR_IF_DSA_GAIN_LO,
		UTL_RF_PR_IF_RESPONSE_HI,
		UTL_RF_PR_IF_RESPONSE_LO,
	UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES,
    UTL_RF_PR_FIR_FILTER,       
		UTL_RF_PR_FIR_FILTER_COPY,       
    UTL_RF_PR_SOURCE_ALC_MODE_TONE_1,
    UTL_RF_PR_SOURCE_ALC_MODE_TONE_2,

    // setup
    UTL_RF_PR_DIG_MEASURE_SETUP,
    UTL_RF_PR_ENVELOPE_POWER,
    UTL_RF_PR_GENERATOR_COMMAND,
    UTL_RF_PR_HARMONICS_MEASURE_SETUP,
    UTL_RF_PR_INITIALIZE,
    UTL_RF_PR_MEASURE_GAIN,
    UTL_RF_PR_MEASURE_LO_FREQUENCY,
    UTL_RF_PR_MEASURE_SETUP,
    UTL_RF_PR_MEASURE_START,
    UTL_RF_PR_NOISE_MEASURE_SETUP,
    UTL_RF_PR_PREPARE,
    UTL_RF_PR_START,
    UTL_RF_PR_SETUP,
		UTL_RF_PR_SOURCE_NOISE_SETUP,
    UTL_RF_PR_SOURCE_SETUP,
    UTL_RF_PR_TERMINATION,
    UTL_RF_PR_USER_MEASURE_SETUP,
    UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP,
    UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,
    UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP,
    UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP,
    UTL_RF_PR_IF_OUTPUT_SETUP,
    UTL_RF_PR_LOG_AMP_SETUP,
    UTL_RF_PR_DUT_CLK_SETUP,
	UTL_RF_PR_PHASE_NOISE_OPTIMIZATION,

    // read properties
    UTL_RF_PR_ENVELOPE_POWER_READ,
    UTL_RF_PR_FREQUENCY_DOMAIN_READ,
    UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA,
    UTL_RF_PR_HARMONICS_MEASURE_READ,
    UTL_RF_PR_HARMONICS_MEASURE_READ_DATA,
    UTL_RF_PR_MEASURE_READ,
    UTL_RF_PR_NOISE_MEASURE_READ,
    UTL_RF_PR_TIME_DOMAIN_READ,
    UTL_RF_PR_TIME_DOMAIN_READ_DATA,
    UTL_RF_PR_USER_MEASURE_READ,
    UTL_RF_PR_USER_MEASURE_READ_DATA,
    UTL_RF_PR_VECTOR_1PORT_MEASURE_READ,
    UTL_RF_PR_VECTOR_2PORT_MEASURE_READ,
    UTL_RF_PR_VECTOR_MEASURE_READ_DATA,
    UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,
    UTL_RF_PR_SWEPT_2PORT_MEASURE_READ,
    UTL_RF_PR_SWEPT_MEASURE_READ_DATA,
		UTL_RF_PR_READ_SETUP,

    // autocal
    UTL_RF_PR_AUTOCAL_CONNECT,
    UTL_RF_PR_AUTOCAL_CONNECT_MODE,
    UTL_RF_PR_AUTOCAL_CLOSE,
    UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA,
    UTL_RF_PR_AUTOCAL_FACTORS_READ,
    UTL_RF_PR_AUTOCAL_FILEINFO,
    UTL_RF_PR_AUTOCAL_OPEN,
    UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF,
    UTL_RF_PR_AUTOCAL_NOISE,
    UTL_RF_PR_AUTOCAL_POWER_READ_DATA,
    UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER,
    UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER,
    UTL_RF_PR_AUTOCAL_POWER_READ,
    UTL_RF_PR_AUTOCAL_RELAY_COUNT,
    UTL_RF_PR_AUTOCAL_SERIAL,
    UTL_RF_PR_AUTOCAL_TYPE,
    UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS,

	UTL_RF_PR_READ_CALFACTORS,
    UTL_RF_PR_READ_IF_CALFACTORS,
	UTL_RF_PR_READ_NOISE_CALFACTORS, 
	UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS, 
	UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS,
    UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS, 
    UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS,

    // cal file manipulation
    UTL_RF_PR_MODIFY_CAL_FILE,
	  UTL_RF_PR_SET_USERCAL,

    // diagnostics
    UTL_RF_PR_CONFIGURATION,
    UTL_RF_PR_DEBUG,
    UTL_RF_PR_GENERATOR,
    UTL_RF_PR_IF_MATRIX,
    UTL_RF_PR_LO,
    UTL_RF_PR_MEASURE_INFO,
    UTL_RF_PR_MODULE_FLASH,
    UTL_RF_PR_MODULE_SWITCHES,
    UTL_RF_PR_MONITOR,
    UTL_RF_PR_MUX_DSA_CAL,
    UTL_RF_PR_MUX_INPUT_DSA,
    UTL_RF_PR_MUX_OUTPUT_DSA,
    UTL_RF_PR_MUX_SETUP,
    UTL_RF_PR_NOMINAL_CAL_FACTOR,
    UTL_RF_PR_PORT_DIG_POT,
    UTL_RF_PR_PORT_DISCRIMINATOR,
    UTL_RF_PR_PORT_INPUT_DSA,
    UTL_RF_PR_PORT_OUTPUT_DSA,
    UTL_RF_PR_PORT_SETUP_RCV,
    UTL_RF_PR_PORT_SETUP_SRC,
    UTL_RF_PR_HMM_MONITOR,
    UTL_RF_PR_HMM_SETUP,
    UTL_RF_PR_HMM_DIG_POT,
    UTL_RF_PR_MSB_CONTROL,
    UTL_RF_PR_MODULE_SETUP,
    UTL_RF_PR_REGISTER,
    UTL_RF_PR_REVISION,
    UTL_RF_PR_SOURCE_INFO,
    UTL_RF_PR_SOURCE_MUX,
    UTL_RF_PR_SOURCE_PORT,
    UTL_RF_PR_DIGITIZER_LO_FREQUENCY,
    UTL_RF_PR_DCV_DISPATCH,

    //For rfnh
    UTL_RF_PR_NIGHTHAWK_MODULE,
    UTL_RF_PR_NIGHTHAWK_IO,
    UTL_RF_PR_NH_SRC_DSA_ONE,
    UTL_RF_PR_NH_SRC_DSA_TWO,
    UTL_RF_PR_NH_RECV_SRC_DSA,
    UTL_RF_PR_RECV_RX_DSA,
    UTL_RF_PR_RECV_IF_DSA,
	UTL_RF_PR_NIGHTHAWK_UTIL,
    UTL_RF_PR_DRIVER,        //Nighthawk "hook" 
    UTL_RF_PR_NH_AWG_DIAG_CONTROL,
    UTL_RF_PR_NIGHTHAWK_CAL_SUPPORT,
    UTL_RF_PR_DSP_CALFACTOR_DATA,
    UTL_RF_PR_TO_DSP_GAIN_OFFSET,
    UTL_RF_PR_SOURCE_FILTER_FREQUENCY,
    UTL_RF_PR_INTEGER_TIME_DOMAIN_READ,
    UTL_RF_PR_RECV_RX_DSA_WRITE,
    UTL_RF_PR_PORT_VECTOR_DSA,
    UTL_RF_PR_MEASURE_DIGITIZER,

    UTL_RF_PR_RF_AWG_EXTERNAL,

    UTL_RF_PR_EXTRN_DSP_DOWRITE, // PinML Write Maps const UTL_TOKENVAL_NEST to DSP driver
    UTL_RF_PR_EXTRN_DSP_DOREAD,  // PinML Generic read data into UTL_TOKENVAL_NEST to DSP driver
    UTL_RF_PR_EXTRN_DSP_READM1D, // Read M1D property:  PinML Read Maps to DSP driver
    UTL_RF_PR_EXTRN_DSP_READM2D, // Read M2D property:  PinML Read Maps to DSP driver

    UTL_RF_PR_FIR_FILTER_SCALE, // FIR Filter Scale Calfactor
    UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS,
    UTL_RF_PR_OVERLAY_CONTROL,   // Updates the insertion loss due to overlay signal path - internal only
    UTL_RF_PR_TIMEDOMAIN_TO_DATABUFF, // Same as UTL_RF_PR_TIME_DOMAIN_READ, but using the Named Buffer instead


    UTL_RF_PR_NOISE_MODE,      //Noise measure Setup Modes 1..4
    UTL_RF_PR_MODULATION_CAL_MODE,
    
    UTL_RF_PR_FIR_FILTER_LOADED, //has FIR Filter been built/loaded onto the Dig? Bool

    UTL_RF_PR_READ_TEMPERATURE,
    
    UTL_RF_PR_SOURCE_PAPR_TONE_1,
    UTL_RF_PR_SOURCE_PAPR_TONE_2,
    
    UTL_RF_PR_SOURCE_LEVEL_RANGE_MIN, // cache property for min level in the current Source Setup
    UTL_RF_PR_SOURCE_LEVEL_RANGE_MAX, // cache property for max level in the current Source Setup
    
    UTL_RF_PR_READ_RF_CALFACTORS,
    
    UTL_RF_PR_WIDEBAND_IQ_MODE_WRITE,
    UTL_RF_PR_WIDEBAND_IQ_MODE_READ,
    UTL_RF_PR_LEVEL_CONSTRAINTS,
    UTL_RF_PR_ATTEN_USER_DSA, //controllable user DSA via RF.SetAttenUser()
    
    UTL_RF_PR_SETUP_CACHEDATA,

    UTL_RF_PR_SETUP_INIT, // initialization when switching to a different setup

    UTL_RF_PR_NUM    
  };
  
  


  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TASKS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // source setup tasks
  enum UTL_RF_SOURCE_TASK_ENUM
  {
    UTL_RF_SOURCE_TASK,
    UTL_RF_SOURCE_PATH_TASK,
    UTL_RF_SOURCE_DSA_TASK,
    UTL_RF_SOURCE_TASK_NUM
  };

  // generator command tasks
  enum UTL_RF_GENERATOR_COMMAND_TASK_ENUM
  {
    UTL_RF_GENERATOR_COMMAND_TASK,
    UTL_RF_GENERATOR_RESPONSE_TASK,
    UTL_RF_GENERATOR_COMMAND_TASK_NUM,
  };

  // rf measure tasks
  enum UTL_RF_MEASURE_TASK_ENUM
  {
    UTL_RF_FREQUENCY_DOMAIN_READ_TASK,
    UTL_RF_HARMONICS_MEASURE_READ_TASK,
    UTL_RF_HARMONICS_MEASURE_SETUP_TASK,
    UTL_RF_MEASURE_SETUP_TASK,
    UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK,
    UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK,
    UTL_RF_TIME_DOMAIN_READ_TASK,
    UTL_RF_TIME_DOMAIN_READ_SLICE_TASK,
    UTL_RF_USER_MEASURE_READ_TASK,
    UTL_RF_USER_MEASURE_SETUP_TASK,
    UTL_RF_VECTOR_1PORT_MEASURE_READ_TASK,
    UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK,
    UTL_RF_VECTOR_2PORT_MEASURE_READ_TASK,
    UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK,
    UTL_RF_MEASURE_DSA_TASK,
    UTL_RF_SWEPT_1PORT_MEASURE_READ_TASK,
    UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK,
    UTL_RF_SWEPT_2PORT_MEASURE_READ_TASK,
    UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK,
    UTL_RF_MEASURE_TASK_NUM
  };

  // digitizer measure setup tasks
  enum UTL_RF_DIG_MEASURE_TASK_ENUM
  {
    UTL_RF_DIG_MEASURE_TASK,
    UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK,
    UTL_RF_DIG_MEASURE_TASK_NUM
  };

  // measure gain tasks
  enum UTL_RF_MEASURE_GAIN_TASK_ENUM
  {
    UTL_RF_MEASURE_GAIN_TASK,
    UTL_RF_MEASURE_GAIN_TASK_NUM
  };

  // measure lo frequency structure
  enum UTL_RF_MEASURE_LO_FREQUENCY_TASK_ENUM
  {
    UTL_RF_MEASURE_LO_FREQUENCY_TASK,
    UTL_RF_MEASURE_LO_FREQUENCY_TASK_NUM
  };

  // autocal tasks
  enum UTL_RF_AUTOCAL_TASK_ENUM
  {
    UTL_RF_AUTOCAL_CONNECT_TASK,
    UTL_RF_AUTOCAL_FACTORS_TASK,
    UTL_RF_AUTOCAL_POWER_TASK,
    UTL_RF_AUTOCAL_EXTERNAL_TASK,
    UTL_RF_AUTOCAL_TASK_NUM
  };

  // connection tasks
  enum UTL_RF_CONNECTION_TASK_ENUM
  {
    UTL_RF_DISCONNECT_TASK,
    UTL_RF_CONNECT_TASK,
    UTL_RF_CONNECT_TASK_NUM
  };

  enum UTL_RF_MODIFY_CAL_FILE_TASK_ENUM
  {
    UTL_RF_MODIFY_CAL_FILE_ADDFREQ_TASK,
    UTL_RF_MODIFY_CAL_FILE_TASK_NUM
  };
    
    
  // read cal tasks
  enum UTL_RF_CALFACTOR_TASK_ENUM
  {
	UTL_RF_PR_READ_NOISE_CALFACTOR_TASK,
	UTL_RF_PR_READ_1PORTVECTOR_CALFACTOR_TASK,
	UTL_RF_PR_READ_IF_CALFACTOR_TASK,
	UTL_RF_PR_READ_2PORTVECTOR_CALFACTOR_TASK,
    UTL_RF_PR_READ_1PORTSWEPT_CALFACTOR_TASK,
    UTL_RF_PR_READ_2PORTSWEPT_CALFACTOR_TASK,
    UTL_RF_PR_READ_RF_CALFACTOR_TASK,
    UTL_RF_CALFACTOR_TASK_NUM
  };

  // dut clk setup enum  
  enum UTL_RF_DUT_CLK_TASK_ENUM
  {
	UTL_RF_DUT_CLK_TASK,
    UTL_RF_DUT_CLK_ON_TASK, 
	UTL_RF_DUT_CLK_OFF_TASK,      
    UTL_RF_DUT_CLK_TASK_NUM
  };

  enum UTL_RF_DRIVER_TASK_ENUM
  {
    UTL_RF_DRIVER_EX_COMMAND
  };

  enum UTL_RF_DSP_CALFACTOR_DATA_TASK_ENUM
  {
    UTL_RF_DSP_CALFACTOR_DATA_GET_AWG_CAL_TASK,
    UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_IF_CAL_TASK,
    UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_BB_CAL_TASK
  };
      
  enum UTL_DSP_GAIN_OFFSET_TASK_ENUM
  {
    UTL_RF_TO_DSP_GAIN_ANALOG_TASK,
    UTL_RF_TO_DSP_GAIN_DIGITAL_TASK,
    UTL_RF_TO_DSP_GAIN_OFFSET_TASK
  };        
      
	enum UTL_RF_ENVELOPE_POWER_TASK_ENUM      
	{
		UTL_RF_ENVELOPE_POWER_SETUP_TASK
	};

  enum UTL_RF_RECV_RX_DSA_TASK_ENUM
  {
    UTL_RF_RECV_RX_DSA_TASK
  };


  enum UTL_RF_OVERLAY_CONTROL_TASK_ENUM
  {
    UTL_RF_OVERLAY_INSERTION_LOSS_TASK,
    UTL_RF_OVERLAY_LO_PASS_THRU_TASK,
    UTL_RF_OVERLAY_CAL_CHECK_TASK
  };        

  enum UTL_RF_WAIT_TASK_ENUM
  {
    UTL_RF_WAIT_FOR_THREADS
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // STRUCTURES
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // source setup structure
  struct UTL_RF_SOURCE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_SOURCE_TASK_ENUM Task;
    const FloatM1D&         Level1;
    const FloatM1D&         Frequency1;
    const FloatM1D&         Level2;
    const FloatM1D&         Frequency2;
    const RFPerformanceS&   Performance;
    const RFSrcPathS&       Path;
    const FloatM1D&         DSA1;
    const FloatM1D&         DSA2;
    const FloatM1D&         DSA3;
    const RFPathS&          usrPath;    
    const FloatS&           MaxLevel;
    const BoolS&            SkipRedundantPins;
    const FloatM1D&         OverlayPorts;
    BoolS&                  CheckForInterpolation;
    const RFSourceModeS&    SourceLevelMode;

    UTL_RF_SOURCE_STRUCT (UTL_RF_SOURCE_TASK_ENUM task, const FloatM1D& level1, const FloatM1D& frequency1, const FloatM1D& level2, const FloatM1D& frequency2, const RFPerformanceS& performance, 
													const RFSrcPathS& path) :
      Task(task), Level1(level1), Frequency1(frequency1), Level2(level2), Frequency2(frequency2), Performance(performance), Path(path), DSA1(UTL_VOID), DSA2(UTL_VOID), DSA3(UTL_VOID),
        usrPath(UTL_VOID), MaxLevel(UTL_VOID), SkipRedundantPins(UTL_VOID),OverlayPorts(UTL_VOID), CheckForInterpolation(UTL_VOID), SourceLevelMode(UTL_VOID)
    {
    }

    //version with MaxLevel
    UTL_RF_SOURCE_STRUCT (UTL_RF_SOURCE_TASK_ENUM task, const FloatM1D& level1, const FloatM1D& frequency1, const FloatM1D& level2, const FloatM1D& frequency2, const RFPerformanceS& performance, 
													const RFSrcPathS& path, const FloatS& max_level) :
      Task(task), Level1(level1), Frequency1(frequency1), Level2(level2), Frequency2(frequency2), Performance(performance), Path(path), DSA1(UTL_VOID), DSA2(UTL_VOID), DSA3(UTL_VOID),
        usrPath(UTL_VOID), MaxLevel(max_level), SkipRedundantPins(UTL_VOID), OverlayPorts(UTL_VOID), CheckForInterpolation(UTL_VOID), SourceLevelMode(UTL_VOID) 
    {
    }
    UTL_RF_SOURCE_STRUCT (UTL_RF_SOURCE_TASK_ENUM task, const FloatM1D& level1, const FloatM1D& frequency1, const FloatM1D& level2, const FloatM1D& frequency2, const RFPerformanceS& performance, 
													const RFSrcPathS& path, const FloatS& max_level, const RFSourceModeS& source_level_mode) :
      Task(task), Level1(level1), Frequency1(frequency1), Level2(level2), Frequency2(frequency2), Performance(performance), Path(path), DSA1(UTL_VOID), DSA2(UTL_VOID), DSA3(UTL_VOID),
        usrPath(UTL_VOID), MaxLevel(max_level), SkipRedundantPins(UTL_VOID), OverlayPorts(UTL_VOID), CheckForInterpolation(UTL_VOID), SourceLevelMode(source_level_mode)
    {
    }
    
    //version with MaxLevel + CheckForInterpolation
    UTL_RF_SOURCE_STRUCT (UTL_RF_SOURCE_TASK_ENUM task, const FloatM1D& level1, const FloatM1D& frequency1, const FloatM1D& level2, const FloatM1D& frequency2, const RFPerformanceS& performance, 
													const RFSrcPathS& path, const FloatS& max_level, BoolS& checkForInterpolation) :
      Task(task), Level1(level1), Frequency1(frequency1), Level2(level2), Frequency2(frequency2), Performance(performance), Path(path), DSA1(UTL_VOID), DSA2(UTL_VOID), DSA3(UTL_VOID),
        usrPath(UTL_VOID), MaxLevel(max_level), SkipRedundantPins(UTL_VOID), OverlayPorts(UTL_VOID), CheckForInterpolation(checkForInterpolation), SourceLevelMode(UTL_VOID)
    {
    }

    //version with MaxLevel + SkipRedundant +  OverlayPorts + UsingInterpolation + SourceLevelMode
    UTL_RF_SOURCE_STRUCT (UTL_RF_SOURCE_TASK_ENUM task, const FloatM1D& level1, const FloatM1D& frequency1, const FloatM1D& level2, const FloatM1D& frequency2, const RFPerformanceS& performance, 
													const RFSrcPathS& path, const FloatS& max_level, const BoolS& skipRedundant, const FloatM1D& overlayPorts, BoolS& usingInterpolation, const RFSourceModeS& sourceLevelMode) :
      Task(task), Level1(level1), Frequency1(frequency1), Level2(level2), Frequency2(frequency2), Performance(performance), Path(path), DSA1(UTL_VOID), DSA2(UTL_VOID), DSA3(UTL_VOID),
        usrPath(UTL_VOID), MaxLevel(max_level), SkipRedundantPins(skipRedundant), OverlayPorts(overlayPorts), CheckForInterpolation(usingInterpolation), SourceLevelMode(sourceLevelMode)
    {
    }
    
    // Version with 3 DSAs
    UTL_RF_SOURCE_STRUCT (UTL_RF_SOURCE_TASK_ENUM task, const FloatM1D& frequency, const RFPathS& path, const FloatM1D& DSA1, const FloatM1D& DSA2, const FloatM1D& DSA3) :
      Task(task), Level1(UTL_VOID), DSA1(DSA1), DSA2(DSA2), DSA3(DSA3), Level2(UTL_VOID), Frequency1(frequency),
        Frequency2(UTL_VOID), Performance(UTL_VOID), usrPath(path), Path(UTL_VOID), MaxLevel(UTL_VOID), SkipRedundantPins(UTL_VOID), OverlayPorts(UTL_VOID), CheckForInterpolation(UTL_VOID), SourceLevelMode(UTL_VOID)
    {
    }
  };

  // generator command structure
  struct UTL_RF_GENERATOR_COMMAND_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_GENERATOR_COMMAND_TASK_ENUM  Task;
    const RFToneS&                      Tone;
    const StringS&                      Command;
    StringM1D&                          Response;
	const RFSourceTypeS&				External;

    UTL_RF_GENERATOR_COMMAND_STRUCT (UTL_RF_GENERATOR_COMMAND_TASK_ENUM task, const RFToneS& tone, const StringS& command, const RFSourceTypeS& external = RFSourceTypeS(RF_SOURCE_INTERNAL)) :
      Task(task), Tone(tone), Command(command), Response(UTL_VOID), External(external)
    {
    }
    UTL_RF_GENERATOR_COMMAND_STRUCT (UTL_RF_GENERATOR_COMMAND_TASK_ENUM task, const RFToneS& tone, const StringS& command, StringM1D& response, const RFSourceTypeS& external = RFSourceTypeS(RF_SOURCE_INTERNAL)) :
      Task(task), Tone(tone), Command(command), Response(response), External(external)
    {
    }
  };

  // load waveform structure 
  struct UTL_RF_WAVEFORM_LOAD_STRUCT : public UTL_GENERIC_STRUCT
  {
    const UTL_DSP_WAVEFORM*	WaveI;		
    const FloatM1D&	DataI;			
    const UTL_DSP_WAVEFORM*	WaveQ;	
    const FloatM1D&	DataQ;	
    FloatM1D DataICal;
    FloatM1D DataQCal;

    UTL_RF_WAVEFORM_LOAD_STRUCT(const UTL_DSP_WAVEFORM*	waveI, const FloatM1D&		dataI, const UTL_DSP_WAVEFORM*	waveQ, const FloatM1D&	dataQ,FloatM1D&	dataICal, FloatM1D&	dataQCal)  :
        WaveI(waveI), DataI(dataI), WaveQ(waveQ), DataQ(dataQ), DataICal(UTL_VOID),  DataQCal(UTL_VOID) 
    {
    }
  };

  // read temperature structure 
  struct UTL_RF_TEMPERATURE_READ_STRUCT : public UTL_GENERIC_STRUCT
  {
    const   IntM& Location;
    FloatM& Temperature;
    const FloatM& TemperatureSim;

    UTL_RF_TEMPERATURE_READ_STRUCT(const IntM&		location, FloatM& temperature, const FloatM& temperatureSim)  :
        Location(location), Temperature(temperature), TemperatureSim(temperatureSim) 
    {
    }
  };

  // measure setup structure
  struct UTL_RF_MEASURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM  Task;
    const RFMeasureModeS&     Mode;
    const FloatM1D&           Level;
    const FloatM1D&           Frequency;
    const UnsignedS&          Harmonic;
    const FloatM1D&           ResolutionBandwidth;
    const UnsignedS&          Averages;
    const RFAverageModeS&     AverageMode;
    const RFSyncModeS&        SyncMode;
    const BoolS&              SyncDDC;
    const BoolS&              UTPSync;


    UTL_RF_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const RFMeasureModeS& mode, const FloatM1D& level, const FloatM1D& frequency, const UnsignedS& harmonic, const FloatM1D& resolution_bandwidth, 
                           const UnsignedS& averages, const RFAverageModeS& average_mode, const RFSyncModeS& sync_mode, const BoolS& syncDDC, const BoolS& utpSync) :
	Task(task), Mode(mode), Level(level), Frequency(frequency), Harmonic(harmonic), ResolutionBandwidth(resolution_bandwidth), Averages(averages), AverageMode(average_mode), SyncMode(sync_mode), SyncDDC(syncDDC), UTPSync(utpSync)
    {
    }
  };

  // user measure setup structure
  struct UTL_RF_USER_MEASURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM  Task;
    const RFMeasureModeS&     Mode;
    const FloatM1D&           Level;
    const FloatM1D&           Frequency;
    const UnsignedM1D&        Harmonic;
    const FloatM1D&           LOOffset;
    const RFFilterTypeS&      FilterType;
    const FloatM1D&           FilterFrequency;
    const FloatM1D&           DiplexerFrequency;
    const FloatM1D&           OccupiedBandwidth;
    const RFPerformanceS&     Performance;
    const RFSyncModeS&        SyncMode;
    const RFIFPathS&          IFPath;
    const RFRcvPathS&         Path;
    const bool                Scalar;
    const FloatM1D&           RXDSA;
    const FloatM1D&           IFDSA;
    const RFPathS&            PathRF;
    const bool                ResetLO;
    BoolS&                    CheckForInterpolation;

    UTL_RF_USER_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const RFMeasureModeS& mode, const FloatM1D& level,  const FloatM1D& frequency, const UnsignedM1D& harmonic, const FloatM1D& lo_offset,
                                const RFFilterTypeS& filter_type, const FloatM1D& filter_frequency, const FloatM1D& diplexer_frequency, const FloatM1D& occupied_bandwidth, 
                                const RFPerformanceS& performance, const RFSyncModeS& sync_mode, const RFIFPathS& if_path, const RFRcvPathS& path, const bool scalar, const bool reset_lo = true, BoolS& checkForInterpolation = UTL_VOID) :
      Task(task), Mode(mode), Level(level), Frequency(frequency), Harmonic(harmonic), LOOffset(lo_offset), FilterType(filter_type), FilterFrequency(filter_frequency),
      DiplexerFrequency(diplexer_frequency), OccupiedBandwidth(occupied_bandwidth), Performance(performance), SyncMode(sync_mode), IFPath(if_path), Path(path), Scalar(scalar), 
      PathRF(UTL_VOID), RXDSA(UTL_VOID), IFDSA(UTL_VOID), ResetLO(reset_lo), CheckForInterpolation(checkForInterpolation)
    {
    }
    UTL_RF_USER_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const RFMeasureModeS& mode, const FloatM1D& frequency, const UnsignedM1D& harmonic, const FloatM1D& lo_offset,
                                const RFFilterTypeS& filter_type, const FloatM1D& filter_frequency, const FloatM1D& diplexer_frequency, const FloatM1D& occupied_bandwidth, 
                                const RFSyncModeS& sync_mode, const RFIFPathS& if_path, const RFRcvPathS& path, const bool scalar, 
                                const RFPathS& rfpath, const FloatM1D&  rxdsa, const FloatM1D& ifdsa) :
      Task(task), Mode(mode), Level(UTL_VOID), Frequency(frequency), Harmonic(harmonic), LOOffset(lo_offset), FilterType(filter_type), FilterFrequency(filter_frequency),
      DiplexerFrequency(diplexer_frequency), OccupiedBandwidth(occupied_bandwidth), Performance(UTL_VOID), SyncMode(sync_mode), IFPath(if_path), Path(path), Scalar(scalar), 
      PathRF(rfpath), RXDSA(rxdsa), IFDSA(ifdsa), ResetLO(false), CheckForInterpolation(UTL_VOID)
    {
    }
  };

  // noise measure setup structure
  struct UTL_RF_NOISE_MEASURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM  Task;
    const FloatM1D&           Frequency;
    const FloatM1D&           SrcFrequency;
    const PinML&              SrcPins;
    const FloatM1D&           DUTGain;
    const FloatM2D&           DUTSparameters;
    const UnsignedS&          Averages;
    const RF_LO_MODE          LOMode;
    const RF_NOISE_BW       NoiseMode;   

    UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const FloatM1D& frequency, const FloatM1D& src_frequency, const PinML& src_pins, const FloatM1D& dut_gain,
                                 const UnsignedS& averages) :
    Task(task), Frequency(frequency), SrcFrequency(src_frequency), SrcPins(src_pins), DUTGain(dut_gain), DUTSparameters(UTL_VOID), Averages(averages), LOMode(RF_HIGH_SIDE_LO), NoiseMode(RF_NOISE_BW_1)
    {
    }

    UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const FloatM1D& frequency, const FloatM1D& src_frequency, const PinML& src_pins, const FloatM1D& dut_gain, const FloatM2D& dut_spar,
                                 const UnsignedS& averages) :
      Task(task), Frequency(frequency), SrcFrequency(src_frequency), SrcPins(src_pins), DUTGain(dut_gain), DUTSparameters(dut_spar), Averages(averages), LOMode(RF_HIGH_SIDE_LO), NoiseMode(RF_NOISE_BW_1)
    {
    }

    UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const FloatM1D& frequency, const FloatM1D& src_frequency, const PinML& src_pins, const FloatM1D& dut_gain,
                                 const UnsignedS& averages,const RF_LO_MODE lo_mode ) :
    Task(task), Frequency(frequency), SrcFrequency(src_frequency), SrcPins(src_pins), DUTGain(dut_gain), DUTSparameters(UTL_VOID), Averages(averages), LOMode(lo_mode), NoiseMode(RF_NOISE_BW_1)
    {
    }

    UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const FloatM1D& frequency, const FloatM1D& src_frequency, const PinML& src_pins, const FloatM1D& dut_gain,
                                 const UnsignedS& averages,const RF_LO_MODE lo_mode, const RF_NOISE_BW noise_mode ) :
    Task(task), Frequency(frequency), SrcFrequency(src_frequency), SrcPins(src_pins), DUTGain(dut_gain), DUTSparameters(UTL_VOID), Averages(averages), LOMode(lo_mode), NoiseMode(noise_mode)
    {
    }
  };

  // vector measure setup structure
  struct UTL_RF_VECTOR_MEASURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM  Task;
    const PinML&              ForwardPins;
    const FloatM&             Level;
    const FloatS1D&           Frequency;
    const FloatS              DUTGain;
    const FloatS&             ResolutionBandwidth;
    const UnsignedS&          Averages;
    const FloatS&             Wait;
    const UnsignedS&          RatioAverages;
    const RFRcvPathS&         Path1;
    const RFRcvPathS&         Path2;
    UTL_RF_VECTOR_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const PinML& forward_pins, const FloatM& level, const FloatS1D& frequency, const FloatS& dutGain, const FloatS& resolution_bandwidth,
                                  const UnsignedS& averages, const FloatS& wait, const UnsignedS& ratioAverages, const RFRcvPathS& path1, const RFRcvPathS& path2) :
	Task(task), ForwardPins(forward_pins), Level(level), Frequency(frequency), DUTGain(dutGain), ResolutionBandwidth(resolution_bandwidth), Averages(averages), Wait(wait), RatioAverages(ratioAverages), Path1(path1), Path2(path2)
    {
    }
  };

  // vector measure read structure
  struct UTL_RF_VECTOR_MEASURE_READ_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM    Task;
    const RFVectorResultTypeS&  ResultType;
    const RFDataModeS&          DataMode;

    UTL_RF_VECTOR_MEASURE_READ_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const RFVectorResultTypeS& result_type, const RFDataModeS& data_mode) :
      Task(task), ResultType(result_type), DataMode(data_mode)
    {
    }
  };


  // swept S-Parameter measure setup structure
  struct UTL_RF_SWEPT_MEASURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM  Task;
    const PinML&              ForwardPins;
    const FloatM&             Level;
    const FloatS&             StartFrequency;
    const FloatS&             StopFrequency;
    const FloatS&             FrequencyStep;
    const FloatS&             DUTGain;
    const UnsignedS&          Averages;
    const FloatS&             Wait;
    const RFRcvPathS&         Path1;
    const RFRcvPathS&         Path2;
    const RFSweptFreqGridModeS&  GridMode;
    
    UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const PinML& forward_pins, const FloatM& level, 
                                 const FloatS& start_freq, const FloatS& stop_freq, const FloatS& freq_step,
                                 const FloatS& dutGain, const UnsignedS& averages, const FloatS& wait, const RFRcvPathS& path1, const RFRcvPathS& path2) :
      Task(task), ForwardPins(forward_pins), Level(level), StartFrequency(start_freq), StopFrequency(stop_freq), FrequencyStep(freq_step),
      DUTGain(dutGain), Averages(averages), Wait(wait), Path1(path1), Path2(path2), GridMode(UTL_VOID)
    {
    }

    UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const PinML& forward_pins, const FloatM& level, 
                                 const FloatS& start_freq, const FloatS& stop_freq, const FloatS& freq_step,
                                 const FloatS& dutGain, const UnsignedS& averages, const FloatS& wait, const RFRcvPathS& path1, const RFRcvPathS& path2, const RFSweptFreqGridModeS&  grid_mode) :
      Task(task), ForwardPins(forward_pins), Level(level), StartFrequency(start_freq), StopFrequency(stop_freq), FrequencyStep(freq_step),
      DUTGain(dutGain), Averages(averages), Wait(wait), Path1(path1), Path2(path2), GridMode(grid_mode)
    {
    }
  };

  // swept S-Parameter measure read structure
  struct UTL_RF_SWEPT_MEASURE_READ_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM    Task;
    const RFVectorResultTypeS&  ResultType;
    const RFDataModeS&          DataMode;

    UTL_RF_SWEPT_MEASURE_READ_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const RFVectorResultTypeS& result_type, const RFDataModeS& data_mode) :
      Task(task), ResultType(result_type), DataMode(data_mode)
    {
    }
  };

  // user measure read structure
  struct UTL_RF_USER_MEASURE_READ_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM  Task;
    const FloatS1D&           Frequencies;
    const FloatS1D&           Bandwidths;

    UTL_RF_USER_MEASURE_READ_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const FloatS1D& frequencies,  const FloatS1D& bandwidths) :
      Frequencies(frequencies), Bandwidths(bandwidths)
    {
    }
  };

  // time domain read structure
  struct UTL_RF_TIME_DOMAIN_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM  Task;
    const UnsignedM&          Offset;
    const UnsignedS&          Samples;
    const RFDataModeS&        DataMode;
    const IntS&               ScaleFactor;
    const FloatM1D&           MultFactor;
    

    UTL_RF_TIME_DOMAIN_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const UnsignedM& offset, const UnsignedS& samples, const RFDataModeS& data_mode) :
      Task(task), Offset(offset), Samples(samples), DataMode(data_mode), ScaleFactor(UTL_VOID), MultFactor(UTL_VOID)
    {
    }

    UTL_RF_TIME_DOMAIN_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const UnsignedM& offset, const UnsignedS& samples, const RFDataModeS& data_mode, const FloatM1D& multFactor) :
      Task(task), Offset(offset), Samples(samples), DataMode(data_mode), ScaleFactor(UTL_VOID), MultFactor(multFactor)
    {
    }

        
    UTL_RF_TIME_DOMAIN_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const UnsignedM& offset, const UnsignedS& samples, const IntS& scale_factor) :
      Task(task), Offset(offset), Samples(samples), DataMode(UTL_VOID), ScaleFactor(scale_factor), MultFactor(UTL_VOID)
    {
    }
  };

  // time domain databuff read structure
  struct UTL_RF_TIMEDOMAIN_DATABUFF_STRUCT : public UTL_RF_TIME_DOMAIN_STRUCT 
  {
    const StringS&            BuffName;
    const FloatM1D&           multFactor;
    const IntM2D&             ISimData;
    const FloatM2D&           DSimData;

    UTL_RF_TIMEDOMAIN_DATABUFF_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const UnsignedM& offset, const UnsignedS& samples, const RFDataModeS& data_mode, 
                                       const FloatM1D& mfac, const StringS& buffName, const FloatM2D &simData) :
        UTL_RF_TIME_DOMAIN_STRUCT(task, offset, samples, data_mode),
        BuffName(buffName), multFactor(mfac), ISimData(UTL_VOID), DSimData(simData)
    {
    }

    UTL_RF_TIMEDOMAIN_DATABUFF_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const UnsignedM& offset, const UnsignedS& samples, const IntS& scaleFactor, 
                                       const StringS& buffName, const IntM2D &simData) :
        UTL_RF_TIME_DOMAIN_STRUCT(task, offset, samples, scaleFactor),
        BuffName(buffName), multFactor(UTL_VOID), ISimData(simData), DSimData(UTL_VOID)
    {
    }
  };

  // frequency domain read structure
  struct UTL_RF_FREQUENCY_DOMAIN_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_TASK_ENUM      Task;
    const RFFrequencyDomainModeS& Mode;
    const RFDataModeS&            DataMode;

    UTL_RF_FREQUENCY_DOMAIN_STRUCT (UTL_RF_MEASURE_TASK_ENUM task, const RFFrequencyDomainModeS& mode, const RFDataModeS& data_mode) :
      Task(task), Mode(mode), DataMode(data_mode)
    {
    }
  };

  // digitizer measure setup structure
  struct UTL_RF_DIG_MEASURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_DIG_MEASURE_TASK_ENUM  Task;
    const UnsignedS&              Samples;
    const FloatS&                 SampleRate;
    const UnsignedS&              DecimationRatio;
		const DSPFilterTypeS&					FilterType;
    const FloatS&                 FilterFrequency;
    const UnsignedS&              Averages;
    const RFAverageModeS&         AverageMode;
    const RFPrecisionS&           Precision;
    const UnsignedS&              Loops;
    const BoolS&                  LowSampling;
    const FloatM&                 Carrier;
    const RFFrequencyTypeS&       FrequencyType;
    const FloatM&                 Frequency;
    const BoolS&                  SyncDDC;
    const BoolS&                  UTPSync;
    const BoolS&                  UseInternalTrigger;
    const DSPConverterSelectionS& ConverterSelection;
    const PinML                   Pins;
    const Sites                   Active;
    const DSPSyncModeS&           SyncMode;

    UTL_RF_DIG_MEASURE_STRUCT (UTL_RF_DIG_MEASURE_TASK_ENUM task, const UnsignedS& samples, const FloatS& sample_rate, const UnsignedS& decimation_ratio, const DSPFilterTypeS&	filter_type, 
															 const FloatS& filter_frequency, const UnsignedS& averages, const RFAverageModeS& average_mode, const RFPrecisionS& precision, const UnsignedS& loops, 
															 const BoolS& low_sampling, const FloatM& carrier, const RFFrequencyTypeS& frequency_type, const FloatM& frequency, const BoolS& sync_ddc, const BoolS& utp_sync, 
															 const BoolS& use_internal_trigger, const DSPConverterSelectionS& converter_selection, const DSPSyncModeS sync_mode) :
      Task(task), Samples(samples), SampleRate(sample_rate), DecimationRatio(decimation_ratio), FilterType(filter_type), FilterFrequency(filter_frequency), Averages(averages), 
      AverageMode(average_mode), Precision(precision), Loops(loops), LowSampling(low_sampling), Carrier(carrier), FrequencyType(frequency_type), Frequency(frequency), SyncDDC(sync_ddc), 
      UTPSync(utp_sync), UseInternalTrigger(use_internal_trigger), ConverterSelection(converter_selection), Active(ActiveSites), SyncMode(sync_mode) 
    {
    }
    UTL_RF_DIG_MEASURE_STRUCT (UTL_RF_DIG_MEASURE_TASK_ENUM task, const UnsignedS& samples, const FloatS& sample_rate, const UnsignedS& decimation_ratio, const DSPFilterTypeS&	filter_type, 
															 const FloatS& filter_frequency, const UnsignedS& averages, const RFAverageModeS& average_mode, const RFPrecisionS& precision, const UnsignedS& loops, 
															 const BoolS& low_sampling, const FloatM& carrier, const RFFrequencyTypeS& frequency_type, const FloatM& frequency, const BoolS& sync_ddc, const BoolS& utp_sync, 
															 const BoolS& use_internal_trigger, const DSPConverterSelectionS& converter_selection) :
      Task(task), Samples(samples), SampleRate(sample_rate), DecimationRatio(decimation_ratio), FilterType(filter_type), FilterFrequency(filter_frequency), Averages(averages), 
      AverageMode(average_mode), Precision(precision), Loops(loops), LowSampling(low_sampling), Carrier(carrier), FrequencyType(frequency_type), Frequency(frequency), SyncDDC(sync_ddc), 
      UTPSync(utp_sync), UseInternalTrigger(use_internal_trigger), ConverterSelection(converter_selection), Active(ActiveSites), SyncMode(UTL_VOID) 
    {
    }
  };

  struct UTL_RF_DIG_MEASURE_COPY_STRUCT
  {
    UTL_RF_DIG_MEASURE_TASK_ENUM Task;
    UnsignedS                    Samples;
    FloatS                       SampleRate;
    UnsignedS                    DecimationRatio;
    DSPFilterTypeS               FilterType;
    FloatS                       FilterFrequency;
    UnsignedS                    Averages;
    RFAverageModeS               AverageMode;
    RFPrecisionS                 Precision;
    UnsignedS                    Loops;
    BoolS                        LowSampling;
    FloatM                       Carrier;
    RFFrequencyTypeS             FrequencyType;
    FloatM                       Frequency;
    BoolS                        SyncDDC;
    BoolS                        UTPSync;
    BoolS                        UseInternalTrigger;
    DSPConverterSelectionS       ConverterSelection;
   PinML                    Pins;
    Sites                        Active;
    DSPSyncModeS                 SyncMode;

    bool CheckRedundant(const UTL_RF_DIG_MEASURE_STRUCT& st)
    {
      return (st.Task==Task && 
              st.Samples==Samples && 
              st.SampleRate==SampleRate && 
              st.DecimationRatio==DecimationRatio && 
              st.FilterType==FilterType && 
              st.FilterFrequency==FilterFrequency && 
              st.AverageMode==AverageMode && 
              st.Precision==Precision && 
              st.Loops==Loops && 
              st.LowSampling==LowSampling && 
              st.Carrier==Carrier && 
              st.FrequencyType==FrequencyType && 
              st.Frequency==Frequency && 
              st.SyncDDC==SyncDDC && 
              st.UTPSync==UTPSync && 
              st.UseInternalTrigger==UseInternalTrigger && 
              st.ConverterSelection==ConverterSelection && 
              st.Active==Active &&
              st.SyncMode==SyncMode);
    }

    bool Redundant(const UTL_RF_DIG_MEASURE_STRUCT& st, PinML pins)
    {
      return CheckRedundant(st) && st.Averages==Averages;
    }
    
    bool RedundantButAverages(const UTL_RF_DIG_MEASURE_STRUCT& st, PinML pins)
    {
      return CheckRedundant(st) && !(st.Averages==Averages);
    }
    
    void Copy(const UTL_RF_DIG_MEASURE_STRUCT& st, PinML pins)
    {
       Task=st.Task; Samples=st.Samples; SampleRate=st.SampleRate; DecimationRatio=st.DecimationRatio; FilterType=st.FilterType; FilterFrequency=st.FilterFrequency; Averages=st.Averages; 
       AverageMode=st.AverageMode; Precision=st.Precision; Loops=st.Loops; LowSampling=st.LowSampling; Carrier=st.Carrier; FrequencyType=st.FrequencyType; Frequency=st.Frequency; 
       SyncDDC=st.SyncDDC; UTPSync=st.UTPSync; UseInternalTrigger=st.UseInternalTrigger; ConverterSelection=st.ConverterSelection; Pins=pins; Active=st.Active; SyncMode=st.SyncMode;
    }
    
    void Clear()
    {
       Task=UTL_RF_DIG_MEASURE_TASK_NUM; Samples=UTL_VOID; SampleRate=UTL_VOID; DecimationRatio=UTL_VOID; FilterType=UTL_VOID; FilterFrequency=UTL_VOID; Averages=UTL_VOID; AverageMode=UTL_VOID; 
       Precision=UTL_VOID; Loops=UTL_VOID; LowSampling=UTL_VOID; Carrier=UTL_VOID; FrequencyType=UTL_VOID; Frequency=UTL_VOID; SyncDDC=UTL_VOID; UTPSync=UTL_VOID; UseInternalTrigger=UTL_VOID;
       ConverterSelection=UTL_VOID; Pins=UTL_VOID; Active=NO_SITES; SyncMode=UTL_VOID;
    }
  };

  // digitizer measure setup structure
	struct UTL_RF_READ_SETUP_STRUCT : public UTL_GENERIC_STRUCT
	{
		const UnsignedS&              DecimationRatio;
		const FloatS&                 Carrier;
		const RFFrequencyTypeS&       FrequencyType;
		const FloatS&                 Frequency;
		const UnsignedS&              UndersamplingFactor;
		const UnsignedS&              ResequenceModulo;
		

		UTL_RF_READ_SETUP_STRUCT (const UnsignedS& decimation_ratio, const FloatS& carrier, const RFFrequencyTypeS& frequency_type, const FloatS& frequency, const UnsignedS& undersampling_factor, 
															const UnsignedS& resequence_modulo) : 
			DecimationRatio(decimation_ratio), Carrier(carrier), FrequencyType(frequency_type), Frequency(frequency), UndersamplingFactor(undersampling_factor), ResequenceModulo(resequence_modulo)
		{
		}
	};

  // measure gain structure
  struct UTL_RF_MEASURE_GAIN_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_GAIN_TASK_ENUM Task;
    const FloatM1D&               RFGain;
    const FloatM1D&               IFGain;

    UTL_RF_MEASURE_GAIN_STRUCT (UTL_RF_MEASURE_GAIN_TASK_ENUM task, const FloatM1D& rf_gain, const FloatM1D& if_gain) :
      Task(task), RFGain(rf_gain), IFGain(if_gain)
    {
    }
  };

  // measure lo frequency structure
  struct UTL_RF_MEASURE_LO_FREQUENCY_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MEASURE_LO_FREQUENCY_TASK_ENUM Task;
    const FloatM1D&               Frequency;
    const FloatM1D&               Offset;

    UTL_RF_MEASURE_LO_FREQUENCY_STRUCT (UTL_RF_MEASURE_LO_FREQUENCY_TASK_ENUM task, const FloatM1D& freq, const FloatM1D& offset) :
      Task(task), Frequency(freq), Offset(offset)
    {
    }
  };

  // recv rx dsa structure
  struct UTL_RF_RECV_RX_DSA_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_RECV_RX_DSA_TASK_ENUM Task;
    const FloatM1D&              DSA;
    const IntS&                  Key; 

    UTL_RF_RECV_RX_DSA_STRUCT (UTL_RF_RECV_RX_DSA_TASK_ENUM task, const FloatM1D& dsa, const IntS& key) :
    Task(task), DSA(dsa), Key(key)
    {
    }
  };


  // connect if output structure
  struct UTL_RF_CONNECT_IF_OUTPUT_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_CONNECTION_TASK_ENUM    Task;
    const RFIFOutputS&            Output;

    UTL_RF_CONNECT_IF_OUTPUT_STRUCT ( UTL_RF_CONNECTION_TASK_ENUM task, const RFIFOutputS& output ) : Task( task ), Output( output )
    {
    }
  };

  // connect log amp structure
  struct UTL_RF_CONNECT_LOG_AMP_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_CONNECTION_TASK_ENUM    Task;

    UTL_RF_CONNECT_LOG_AMP_STRUCT ( UTL_RF_CONNECTION_TASK_ENUM task ) : Task( task )
    {
    }
  };

  // autocal structure
  struct UTL_RF_AUTOCAL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_AUTOCAL_TASK_ENUM      Task;
    const PinML&                  PairedPins;
    const RFAutoCalConnectModeS&  ConnectMode;
    const FloatM1D&               Frequency;
    const FloatM1D&               Frequency2;   // read cal data from Frequency to Frequency2 w/o interpolating
    const FloatM1D&               Level;
    // Note ResultSize1 is NOT constant because it is used in the Read.
    // "int" is the argument type for Resize dimensions. (not IntS)
    int                           ResultSize1;  // Result.Resize(pins.GetNumPins(), ResultSize1);
    const IntS&                   Averages;
    const FloatS&                 Aperture;
    const FloatS&                 DutyCycle;

    UTL_RF_AUTOCAL_STRUCT (UTL_RF_AUTOCAL_TASK_ENUM task, const PinML& pins, const RFAutoCalConnectModeS& connect_mode, const FloatM1D& f1, const FloatM1D& f2, const FloatM1D& level) :
    Task(task), PairedPins(pins), ConnectMode(connect_mode), Frequency(f1), Frequency2(f2), Level(level), Averages(UTL_VOID), Aperture(UTL_VOID), DutyCycle(UTL_VOID)
    {
    }
    
    UTL_RF_AUTOCAL_STRUCT (UTL_RF_AUTOCAL_TASK_ENUM task, const PinML& pins, const RFAutoCalConnectModeS& connect_mode, const FloatM1D& f1, const FloatM1D& f2, const FloatM1D& level, const IntS& averages, const FloatS& aperture, const FloatS& duty_cycle) :
    Task(task), PairedPins(pins), ConnectMode(connect_mode), Frequency(f1), Frequency2(f2), Level(level), Averages(averages), Aperture(aperture), DutyCycle(duty_cycle)
    {
    }
  };
  
  
  // cal file manipulation - add freq
  struct UTL_RF_MODIFY_CAL_FILE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MODIFY_CAL_FILE_TASK_ENUM      Task;
    const StringS&                        FileName;
    const RFCalSetupModeS&                CalSetUpMode;
    const UnsignedS&                      Port1;
    const UnsignedS&                      Port2;
    const FloatS&                         Level;
    const FloatS&                         Frequency;

    UTL_RF_MODIFY_CAL_FILE_STRUCT (UTL_RF_MODIFY_CAL_FILE_TASK_ENUM task, const StringS& fileName, const RFCalSetupModeS& calSetUpMode, const UnsignedS& port1, const UnsignedS& port2, const FloatS& level, const FloatS& frequency) :
	Task(task), FileName(fileName), CalSetUpMode(calSetUpMode), Port1(port1), Port2(port2), Level(level), Frequency(frequency)
	  {
	  }
  };


  
   //Structure for reading calibration factors
  struct UTL_RF_READ_CALFACTOR_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_CALFACTOR_TASK_ENUM     Task;
    const FloatS&                  Frequency;
    const FloatM1D&                Frequencies;
    const FloatM1D&                Bandwidths;
    const RFNoiseCalFactorTypeS&   NoiseCalfactorType;
    const PinM&                    Pin2;
    int*                           Elements;

    UTL_RF_READ_CALFACTOR_STRUCT (UTL_RF_CALFACTOR_TASK_ENUM task, const FloatS& frequency, const FloatM1D& frequencies, const FloatM1D& bandwidths, const RFNoiseCalFactorTypeS& noise_calfactor_type, const PinM& pin2, int* elements = NULL) :
      Task(task), Frequency(frequency), Frequencies(frequencies), Bandwidths(bandwidths), NoiseCalfactorType(noise_calfactor_type),  Pin2(pin2), Elements(elements)

    {
    }
  }; 
  
  // source dut clk structure
  struct UTL_RF_DUT_CLK_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_DUT_CLK_TASK_ENUM Task;
    const FloatM1D&         Level;
    const FloatM1D&         Frequency;

    UTL_RF_DUT_CLK_STRUCT (UTL_RF_DUT_CLK_TASK_ENUM task, const FloatM1D& level, const FloatM1D& frequency) :
      Task(task), Level(level), Frequency(frequency)
    {
    }
    UTL_RF_DUT_CLK_STRUCT (UTL_RF_DUT_CLK_TASK_ENUM task) :
      Task(task), Level(UTL_VOID), Frequency(UTL_VOID)        
    {
    }
  };  
  
	// vector measure setup structure
	struct UTL_RF_ENVELOPE_POWER_STRUCT : public UTL_GENERIC_STRUCT
	{
		UTL_RF_ENVELOPE_POWER_TASK_ENUM Task;
		const UnsignedM1D&                Window;
		const UnsignedM1D&                Hold;
		const UnsignedM1D&                Ratio;

		UTL_RF_ENVELOPE_POWER_STRUCT (UTL_RF_ENVELOPE_POWER_TASK_ENUM task, const UnsignedM1D& window, const UnsignedM1D& hold, const UnsignedM1D& ratio) :
	  Task(task), Window(window), Hold(hold), Ratio(ratio)
    {
    }
  };  

  struct UTL_RF_DRIVER_STRUCT : public UTL_GENERIC_STRUCT
  {
      UTL_RF_DRIVER_TASK_ENUM Task;
      const StringS& Command;

      UTL_RF_DRIVER_STRUCT(UTL_RF_DRIVER_TASK_ENUM task, const StringS& command): Task(task), Command(command)
      {}
    };

  //Nighthawk has only one cal file read by RFNH driver. This property is used to transfer AWG/DIG cal factors
  //from RFNH driver
  struct UTL_RF_DSP_CALFACTOR_DATA_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_DSP_CALFACTOR_DATA_TASK_ENUM   Task;
    const unsigned                        Brick;
    const unsigned                        NumElements;

    bool&                                 Valid;

    double *                              AWGAdcSlope;
    double *                              AWGAdcIntercept;
    double *                              AWGmDacOffsetSlope;
    double *                              AWGmDacOffsetIntercept;
    double *                              AWGmDacAmpSlope;
    double *                              AWGmDacAmpIntercept;
    double *                              AWGoDacSlopez;
    double *                              AWGoDacInterceptz;
    double *                              AWGIQSkew;

    unsigned *                            DIGIfPathDcNull;

    double *                              BBCalFactors; //An array the size of DigBBCalfactors defined in rf/rfnh/DetectorCalfactors.h
    unsigned                              Impedance;
    unsigned                              Gain;
    unsigned                              Channel;
    unsigned *                            CalFileVersion;
    std::vector<double> &                 AWGCurrentDacCoefficientsChan1;
    std::vector<double> &                 AWGCurrentDacCoefficientsChan2;
    std::vector<double> &                 AWGCurrentDacCoefficientsChan3;
    std::vector<double> &                 AWGCurrentDacCoefficientsChan4;
    std::vector<double>                   Dummy;


    UTL_RF_DSP_CALFACTOR_DATA_STRUCT(UTL_RF_DSP_CALFACTOR_DATA_TASK_ENUM task, const unsigned brick, bool & valid, const unsigned elements, unsigned* IfDcNull):
      Task(task), Brick(brick), NumElements(elements), DIGIfPathDcNull(IfDcNull),
      AWGAdcSlope(NULL), AWGAdcIntercept(NULL), AWGmDacOffsetSlope(NULL), AWGmDacOffsetIntercept(NULL),
      AWGmDacAmpSlope(NULL), AWGmDacAmpIntercept(NULL), AWGoDacSlopez(NULL), AWGoDacInterceptz(NULL),
      Valid(valid),BBCalFactors(NULL),Impedance(0),Gain(0), Channel(0), AWGIQSkew(NULL),CalFileVersion(NULL),
      AWGCurrentDacCoefficientsChan1(Dummy), AWGCurrentDacCoefficientsChan2(Dummy), AWGCurrentDacCoefficientsChan3(Dummy), AWGCurrentDacCoefficientsChan4(Dummy)
    {
    }
    UTL_RF_DSP_CALFACTOR_DATA_STRUCT(UTL_RF_DSP_CALFACTOR_DATA_TASK_ENUM task, const unsigned brick, bool & valid, const unsigned elements, 
				     double * adcSlope, double* adsIntercept, double* mDacOffSlope, double* mDacOffIntercept,
				     double* mDacAmpSlope, double* mDacAmpIntercept, double * oDacSlopez, double* oDacInterceptz, 
				     double* IQSkew, unsigned * Version, 
				     std::vector<double> & CoefficientsChan1,std::vector<double> & CoefficientsChan2,  
				     std::vector<double> & CoefficientsChan3, std::vector<double> & CoefficientsChan4):
      Task(task), Brick(brick), NumElements(elements), DIGIfPathDcNull(NULL),
      AWGAdcSlope(adcSlope), AWGAdcIntercept(adsIntercept), AWGmDacOffsetSlope(mDacOffSlope), AWGmDacOffsetIntercept(mDacOffIntercept),
      AWGmDacAmpSlope(mDacAmpSlope),AWGmDacAmpIntercept(mDacAmpIntercept), AWGoDacSlopez(oDacSlopez), AWGoDacInterceptz(oDacInterceptz),
      Valid(valid),BBCalFactors(NULL),Impedance(0),Gain(0), Channel(0), AWGIQSkew(IQSkew), CalFileVersion(Version),
      AWGCurrentDacCoefficientsChan1(CoefficientsChan1),AWGCurrentDacCoefficientsChan2(CoefficientsChan2),
      AWGCurrentDacCoefficientsChan3(CoefficientsChan3),AWGCurrentDacCoefficientsChan4(CoefficientsChan4)
    {
    }
    UTL_RF_DSP_CALFACTOR_DATA_STRUCT(UTL_RF_DSP_CALFACTOR_DATA_TASK_ENUM task, const unsigned brick, unsigned impedance, unsigned gain, unsigned channel,
				     bool & valid, const unsigned elements, double *bbFactors):
      Task(task), Brick(brick), NumElements(elements), DIGIfPathDcNull(NULL),
      AWGAdcSlope(NULL), AWGAdcIntercept(NULL), AWGmDacOffsetSlope(NULL), AWGmDacOffsetIntercept(NULL),
      AWGmDacAmpSlope(NULL), AWGmDacAmpIntercept(NULL), AWGoDacSlopez(NULL), AWGoDacInterceptz(NULL),
      Valid(valid),BBCalFactors(bbFactors),Impedance(impedance),Gain(gain), Channel(channel), AWGIQSkew(NULL), CalFileVersion(NULL),
      AWGCurrentDacCoefficientsChan1(Dummy), AWGCurrentDacCoefficientsChan2(Dummy), AWGCurrentDacCoefficientsChan3(Dummy), AWGCurrentDacCoefficientsChan4(Dummy)
    {
    }
  };

    /// A structure for passing to the UTL_RF_TO_DSP_PR_GAIN_OFFSET property.
    struct UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT : public UTL_GENERIC_STRUCT
    {
        
        /// Gain
        const FloatM1D&          Value;
        const RFModulationModeS& ModulationMode;
        const RFToneS&           Tone;
    	  const DSPGainTypeS&      Type;
      
        /// Constructor - saves the values
       UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT( const DSPGainTypeS& type, const FloatM1D& value, const RFModulationModeS& modulationMode, const RFToneS& tone) 
      : Type(type), Value(value), ModulationMode(modulationMode), Tone(tone)
      {}      
    };   

   
    
  struct UTL_RF_SET_USERCAL_STRUCT : public UTL_GENERIC_STRUCT
  {
	  RFUserCal* data;
	  UTL_RF_SET_USERCAL_STRUCT(RFUserCal* calObj) : data(calObj)
	  {
	  }
	  UTL_RF_SET_USERCAL_STRUCT() : data(NULL)
	  {
	  }

  };

  struct UTL_RF_OVERLAY_CONTROL_STRUCT : public UTL_GENERIC_STRUCT
  {
    const UTL_RF_OVERLAY_CONTROL_TASK_ENUM   Task;
    const bool                                     TaskFlag; //currently for lo pass enable or cal check self based on Task type
    BoolM1D                                        CalIsValid;

    UTL_RF_OVERLAY_CONTROL_STRUCT(const UTL_RF_OVERLAY_CONTROL_TASK_ENUM Task, bool flag = false) : Task(Task), TaskFlag(flag), CalIsValid(UTL_VOID)
    {
    }
  };

  struct UTL_RF_PR_WAIT_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_WAIT_TASK_ENUM  Task;

    UTL_RF_PR_WAIT_STRUCT (UTL_RF_WAIT_TASK_ENUM task) :
      Task(task)
    {
    }
    
  };

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//        GDT Enums
//
//    Define the GDT property, operation, and panel IDs here. We are
//    using the term panel instead of the old term link. Note that
//    the names should NOT be instrument specific (e.g. HCOVI_GDT_PR_VFORCE)
//    because we are looking for reusing this code
//    for multiple instruments with small modifications.
//
enum RF_GDT_PR
{
  RF_GDT_PR_SOURCE_SETUP_NAMES,
  RF_GDT_PR_SOURCE_SETUP_MODE,
  RF_GDT_PR_SOURCE_SETUP_GEN_MODE,

  RF_GDT_PR_MEASURE_SETUP_NAMES,
  RF_GDT_PR_MEASURE_SETUP_MODE,

  RF_GDT_PR_GENERATOR_A_ID,
  RF_GDT_PR_SOURCEA_FREQUENCY,
  RF_GDT_PR_SOURCEA_POWER_LEVEL,
  RF_GDT_PR_SOURCEA_PORT_LEVEL,

  RF_GDT_PR_GENERATOR_B_ID,
  RF_GDT_PR_SOURCEB_FREQUENCY,
  RF_GDT_PR_SOURCEB_POWER_LEVEL,
  RF_GDT_PR_SOURCEB_PORT_LEVEL,

  RF_GDT_PR_ENABLE_MODULATION_A,
  RF_GDT_PR_ENABLE_MODULATION_B,
  RF_GDT_PR_SOURCE_PATH_MODE,

  RF_GDT_PR_AWG_TONE1_CHANNEL_I,
  RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_I,
	RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_I,
  RF_GDT_PR_AWG_TONE1_FILTER_FREQ_I,
  RF_GDT_PR_AWG_TONE1_FILTER_TYPE_I,
  RF_GDT_PR_AWG_TONE1_GAIN_I,
  RF_GDT_PR_AWG_TONE1_INTERP_RATIO_I,
	RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_I,
	RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_I,
  RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I,
  RF_GDT_PR_AWG_TONE1_CMOFFSET_I,

  RF_GDT_PR_AWG_TONE1_CHANNEL_Q,
  RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_Q,
	RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_Q,
  RF_GDT_PR_AWG_TONE1_FILTER_FREQ_Q,
  RF_GDT_PR_AWG_TONE1_FILTER_TYPE_Q,
  RF_GDT_PR_AWG_TONE1_GAIN_Q,
  RF_GDT_PR_AWG_TONE1_INTERP_RATIO_Q,
	RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_Q,
	RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_Q,
  RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q,
  RF_GDT_PR_AWG_TONE1_CMOFFSET_Q,

  RF_GDT_PR_AWG_TONE2_CHANNEL_I,
  RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_I,
	RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_I,
  RF_GDT_PR_AWG_TONE2_FILTER_FREQ_I,
  RF_GDT_PR_AWG_TONE2_FILTER_TYPE_I,
  RF_GDT_PR_AWG_TONE2_GAIN_I,
  RF_GDT_PR_AWG_TONE2_INTERP_RATIO_I,
	RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_I,
	RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_I,
  RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I,
  RF_GDT_PR_AWG_TONE2_CMOFFSET_I,

  RF_GDT_PR_AWG_TONE2_CHANNEL_Q,
  RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_Q,
	RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_Q,
  RF_GDT_PR_AWG_TONE2_FILTER_FREQ_Q,
  RF_GDT_PR_AWG_TONE2_FILTER_TYPE_Q,
  RF_GDT_PR_AWG_TONE2_GAIN_Q,
  RF_GDT_PR_AWG_TONE2_INTERP_RATIO_Q,
	RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_Q,
	RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_Q,
  RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q,
  RF_GDT_PR_AWG_TONE2_CMOFFSET_Q,

  RF_GDT_PR_TONE1_AWG_WAVEFORMS,

  RF_GDT_PR_TONE1_SEQUENCE_NAME,
  RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,
  RF_GDT_PR_TONE1_WAVELET_I_WAVEFORM_NAME,
  RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,
  RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,
  RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT,
  RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,
  RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE,
  RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,
  RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE,
  RF_GDT_PR_TONE1_WAVELET_Q_WAVEFORM_NAME,
  RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,
  RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,
  RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT,
  RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,
  RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE,
  RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,
  RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE,

  RF_GDT_PR_TONE1_WAVEFORM_NAME,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_I,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_I,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_I,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_Q,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_Q,
  RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_Q,
  RF_GDT_PR_TONE1_ENABLE_MARKER1,
  RF_GDT_PR_TONE1_ENABLE_MARKER2,

  RF_GDT_PR_TONE1_AWG_MODULATION_MODE,
  RF_GDT_PR_TONE1_AWG_START_SYNC_REF,
  RF_GDT_PR_TONE1_AWG_STEP_SYNC_REF,
  RF_GDT_PR_TONE1_AWG_STATUS,
  RF_GDT_PR_TONE1_I_AWG_STATUS,
  RF_GDT_PR_TONE1_Q_AWG_STATUS,

  RF_GDT_PR_TONE1_START_TRIGGER_I,
  RF_GDT_PR_TONE1_START_SYNC_REF_I,
  RF_GDT_PR_TONE1_START_TRIGGER_Q,
  RF_GDT_PR_TONE1_START_SYNC_REF_Q,
  RF_GDT_PR_TONE1_NEXT_TRIGGER_I,
  RF_GDT_PR_TONE1_NEXT_SYNC_REF_I,
  RF_GDT_PR_TONE1_NEXT_TRIGGER_Q,
  RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q,

  RF_GDT_PR_TONE2_AWG_WAVEFORMS,

  RF_GDT_PR_TONE2_SEQUENCE_NAME,
  RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,
  RF_GDT_PR_TONE2_WAVELET_I_WAVEFORM_NAME,
  RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,
  RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,
  RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT,
  RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,
  RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE,
  RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,
  RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE,
  RF_GDT_PR_TONE2_WAVELET_Q_WAVEFORM_NAME,
  RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,
  RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,
  RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT,
  RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,
  RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE,
  RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,
  RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE,

  RF_GDT_PR_TONE2_WAVEFORM_NAME,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_I,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_I,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_I,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_QMODE,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_Q,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_Q,
  RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_Q,
  RF_GDT_PR_TONE2_ENABLE_MARKER1,
  RF_GDT_PR_TONE2_ENABLE_MARKER2,

  RF_GDT_PR_TONE2_AWG_MODULATION_MODE,
  RF_GDT_PR_TONE2_AWG_START_SYNC_REF,
  RF_GDT_PR_TONE2_AWG_STEP_SYNC_REF,
  RF_GDT_PR_TONE2_AWG_STATUS,
  RF_GDT_PR_TONE2_I_AWG_STATUS,
  RF_GDT_PR_TONE2_Q_AWG_STATUS,

  RF_GDT_PR_TONE2_START_TRIGGER_I,
  RF_GDT_PR_TONE2_START_SYNC_REF_I,
  RF_GDT_PR_TONE2_START_TRIGGER_Q,
  RF_GDT_PR_TONE2_START_SYNC_REF_Q,
  RF_GDT_PR_TONE2_NEXT_TRIGGER_I,
  RF_GDT_PR_TONE2_NEXT_SYNC_REF_I,
  RF_GDT_PR_TONE2_NEXT_TRIGGER_Q,
  RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q,

  RF_GDT_PR_MEAS_RF_GAIN,
  RF_GDT_PR_PORT_DIPLEXER_FREQUENCY,
  RF_GDT_PR_LO_FREQUENCY,
  RF_GDT_PR_LO_LEVEL,
  RF_GDT_PR_PORT_RF_FILTER_FREQUENCY,
  RF_GDT_PR_PORT_RF_FILTER_TYPE,
  RF_GDT_PR_MEASURE_LEVEL_OFFSET,

  RF_GDT_PR_NOISE_SOURCE_SW,
  RF_GDT_PR_NOISE_SOURCE_ON_OFF,
  RF_GDT_PR_SOURCE_LEVEL_OFFSET,

  RF_GDT_PR_MEAS_IF_GAIN,
  RF_GDT_PR_MEAS_IF_FILTER,
  RF_GDT_PR_MEAS_IF_FILTER_TYPE,
  RF_GDT_PR_MEASURE_PATH_MODE,
  RF_GDT_PR_HIGH_GAIN_DIGITIZER,
  RF_GDT_PR_IF_OUTPUT_DIGITIZER,
  RF_GDT_PR_IF_OUTPUT_EXTERNAL,
  RF_GDT_PR_IF_OUTPUT_MONITOR,
  RF_GDT_PR_LOG_AMP_DIGITIZER,
  RF_GDT_PR_LOG_AMP_ABUS1,
  RF_GDT_PR_LOG_AMP_ABUS3,

  RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO,
  RF_GDT_PR_DIGITIZER_CARRIER_FREQ,
  RF_GDT_PR_DIGITIZER_IF_FREQ,
  RF_GDT_PR_DIGITIZER_LO_FREQ,
  RF_GDT_PR_DIGITIZER_SAMPLES,
  RF_GDT_PR_DIGITIZER_SAMPLE_RATE,
  RF_GDT_PR_DIGITIZER_LOW_SAMPLING,
  RF_GDT_PR_DIGITIZER_SYNC_DDC,
  RF_GDT_PR_DIGITIZER_UTP_SYNC,
  RF_GDT_PR_DIGITIZER_UTP_AVERAGES,
  RF_GDT_PR_DIGITIZER_AVERAGE_MODE,
  RF_GDT_PR_DIGITIZER_PRECISION,
  RF_GDT_PR_DIGITIZER_USE_DOWN_CONVERTER,
  RF_GDT_PR_DIGITIZER_DECIMATION_RATIO,
  RF_GDT_PR_DIGITIZER_DIGITAL_FILTER,
  RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS,
  RF_GDT_PR_DIGITIZER_ADC_RATE,
  RF_GDT_PR_DIGITIZER_FILTER_FREQ,
  RF_GDT_PR_DIGITIZER_FILTER_TYPE,
  RF_GDT_PR_DIGITIZER_CHANNEL,
  RF_GDT_PR_DIGITIZER_OVERRANGE,
  RF_GDT_PR_DIGITIZER_STATUS,
  RF_GDT_PR_DIGITIZER_START_TRIGGER,
  RF_GDT_PR_DIGITIZER_START_SYNC_REF,
  RF_GDT_PR_ENABLE_QUIET_MODE,

  RF_GDT_PR_MEAS_RESBW_USER_MODE,
  RF_GDT_PR_MEAS_MODE,
  RF_GDT_PR_MEAS_FREQUENCY,
  RF_GDT_PR_MEAS_LEVEL,
  RF_GDT_PR_MEAS_AVERAGE_MODE,
  RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE,
  RF_GDT_PR_MEAS_SYNC_MODE,
  RF_GDT_PR_MEAS_SYNC_DDC,
  RF_GDT_PR_MEAS_UTP_SYNC,
  RF_GDT_PR_MEAS_DIG_MODE,
  RF_GDT_PR_MEAS_RESBW,
  RF_GDT_PR_MEAS_SAMPLE_POINTS,
  RF_GDT_PR_MEAS_SAMPLE_FREQUENCY,
  RF_GDT_PR_MEAS_IF_FREQUENCY,
  RF_GDT_PR_MEAS_FOURIER_BIN,
  RF_GDT_PR_MEAS_UTP,
  RF_GDT_PR_MEAS_LO_OFFSET,
  RF_GDT_PR_MEAS_FILTER_TYPE,
  RF_GDT_PR_MEAS_FILTER_FREQUENCY,
  RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY,
  RF_GDT_PR_MEAS_OCCUPIED_BW,
  RF_GDT_PR_MEAS_PERFORMANCE,

  RF_GDT_PR_ONE_PORT_RESULT_TYPE,
  RF_GDT_PR_ONE_PORT_DATA_MODE,
  RF_GDT_PR_MEASURE_RESULT_RE,
  RF_GDT_PR_MEASURE_RESULT_IM,
  RF_GDT_PR_INVALID_MEASURE,
  RF_GDT_PR_MEASURE_TIMEOUT,

  //	RF_GDT_PR_NOISE_RESULT_TYPE,
  RF_GDT_PR_NOISE_RESULT_FACTOR,
  RF_GDT_PR_NOISE_RESULT_FIGURE,
  RF_GDT_PR_NOISE_RESULT_DUT_GAIN,
  RF_GDT_PR_NOISE_FREQUENCY,
  RF_GDT_PR_NOISE_SOURCE_PINS,
  RF_GDT_PR_NOISE_DUT_GAIN,
  RF_GDT_PR_NOISE_NUM_AVERAGES,
  RF_GDT_PR_NOISE_SOURCE_FREQUENCY,

  RF_GDT_PR_PORTA_NUM,
  RF_GDT_PR_PORTA_MODE,
  RF_GDT_PR_PORTA_LEVEL,
  RF_GDT_PR_PORTA_FREQUENCY,

  RF_GDT_PR_PORTB_NUM,
  RF_GDT_PR_PORTB_MODE,
  RF_GDT_PR_PORTB_LEVEL,
  RF_GDT_PR_PORTB_FREQUENCY,

  RF_GDT_PR_PORTC_NUM,
  RF_GDT_PR_PORTC_MODE,
  RF_GDT_PR_PORTC_LEVEL,
  RF_GDT_PR_PORTC_FREQUENCY,

  RF_GDT_PR_PORTD_NUM,
  RF_GDT_PR_PORTD_MODE,
  RF_GDT_PR_PORTD_LEVEL,
  RF_GDT_PR_PORTD_FREQUENCY,

  RF_GDT_PR_GEN1_FREQ,
  RF_GDT_PR_GEN1_LEVEL,
  RF_GDT_PR_GEN1_PM1,
  RF_GDT_PR_GEN1_PM2,
  RF_GDT_PR_GEN1_PM3,
  RF_GDT_PR_GEN1_PM4,
  RF_GDT_PR_GEN2_FREQ,
  RF_GDT_PR_GEN2_LEVEL,
  RF_GDT_PR_GEN2_PM1,
  RF_GDT_PR_GEN2_PM2,
  RF_GDT_PR_GEN2_PM3,
  RF_GDT_PR_GEN2_PM4,
  RF_GDT_PR_GEN3_FREQ,
  RF_GDT_PR_GEN3_LEVEL,
  RF_GDT_PR_GEN3_PM1,
  RF_GDT_PR_GEN3_PM2,
  RF_GDT_PR_GEN3_PM3,
  RF_GDT_PR_GEN3_PM4,
  RF_GDT_PR_GEN4_FREQ,
  RF_GDT_PR_GEN4_LEVEL,
  RF_GDT_PR_GEN4_PM1,
  RF_GDT_PR_GEN4_PM2,
  RF_GDT_PR_GEN4_PM3,
  RF_GDT_PR_GEN4_PM4,

  //
  //	RF32 specific switches
  //
  RF32_GDT_PR_LO_GEN_PM1,
  RF32_GDT_PR_LO_GEN_PM2,
  RF32_GDT_PR_LO_GEN_PM3,
  RF32_GDT_PR_LO_GEN_PM4,
  RF32_GDT_PR_LO_GEN_PM5,
  RF32_GDT_PR_LO_GEN_PM6,
  RF32_GDT_PR_LO_GEN_PM7,
  RF32_GDT_PR_LO_GEN_PM8,

  RF32_GDT_PR_LO_LOW_FREQ,

  RF32_GDT_PR_PORT_DSA1,
  RF32_GDT_PR_PORT_DSA2,
  RF32_GDT_PR_PORT_DSA3,
  RF32_GDT_PR_PORT_DSA4,
  RF32_GDT_PR_PORT_DSA5,
  RF32_GDT_PR_PORT_DSA6,
  RF32_GDT_PR_IF_DSA,

  RF_GDT_PR_PORTA_PINNAME,
  RF_GDT_PR_PORTB_PINNAME,
  RF_GDT_PR_PORTC_PINNAME,
  RF_GDT_PR_PORTD_PINNAME,
  
  //
  //    RF32 Harmonic Measure Module
  //
  RF32_GDT_PR_HMM_IF_FILTER,
  RF32_GDT_PR_HMM_IF_FILTER_TYPE,
  RF32_GDT_PR_HMM_IF_DSA,
  RF32_GDT_PR_HMM_IN_USE,

  //
  //	RF16 specific switches
  //
  RF16_GDT_PR_LO_GEN,

  RF16_GDT_PR_PORT_MODE1,
  RF16_GDT_PR_PORT_MODE2,
  RF16_GDT_PR_PORT_MODE3,
  RF16_GDT_PR_PORT_MODE4,
  RF16_GDT_PR_PORT_MODE5,
  RF16_GDT_PR_PORT_MODE6,
  RF16_GDT_PR_PORT_MODE7,
  RF16_GDT_PR_PORT_MODE8,
  RF16_GDT_PR_PORT_MODE9,
  RF16_GDT_PR_PORT_MODE10,
  RF16_GDT_PR_PORT_MODE11,
  RF16_GDT_PR_PORT_MODE12,
  RF16_GDT_PR_PORT_MODE13,
  RF16_GDT_PR_PORT_MODE14,
  RF16_GDT_PR_PORT_MODE15,
  RF16_GDT_PR_PORT_MODE16,

  RF16_GDT_PR_SRC_MODE1,
  RF16_GDT_PR_SRC_MODE2,
  RF16_GDT_PR_SRC_MODE3,
  RF16_GDT_PR_SRC_MODE4,
  RF16_GDT_PR_SRC_MODE5,
  RF16_GDT_PR_SRC_MODE6,
  RF16_GDT_PR_SRC_MODE7,
  RF16_GDT_PR_SRC_MODE8,
  RF16_GDT_PR_SRC_MODE9,
  RF16_GDT_PR_SRC_MODE10,
  RF16_GDT_PR_SRC_MODE11,
  RF16_GDT_PR_SRC_MODE12,
  RF16_GDT_PR_SRC_MODE13,
  RF16_GDT_PR_SRC_MODE14,
  RF16_GDT_PR_SRC_MODE15,
  RF16_GDT_PR_SRC_MODE16,

  RF16_GDT_PR_MSR_MODE1,
  RF16_GDT_PR_MSR_MODE2,
  RF16_GDT_PR_MSR_MODE3,
  RF16_GDT_PR_MSR_MODE4,
  RF16_GDT_PR_MSR_MODE5,
  RF16_GDT_PR_MSR_MODE6,
  RF16_GDT_PR_MSR_MODE7,
  RF16_GDT_PR_MSR_MODE8,
  RF16_GDT_PR_MSR_MODE9,
  RF16_GDT_PR_MSR_MODE10,
  RF16_GDT_PR_MSR_MODE11,
  RF16_GDT_PR_MSR_MODE12,
  RF16_GDT_PR_MSR_MODE13,
  RF16_GDT_PR_MSR_MODE14,
  RF16_GDT_PR_MSR_MODE15,
  RF16_GDT_PR_MSR_MODE16,

  //	place connections at end of spreadsheet
  //
  RF_GDT_PR_CONNECT_SOURCEA,
  RF_GDT_PR_CONNECT_SOURCEB,
  RF_GDT_PR_TONE1_CONNECT_MOD_I,
  RF_GDT_PR_TONE1_CONNECT_MOD_Q,
  RF_GDT_PR_TONE2_CONNECT_MOD_I,
  RF_GDT_PR_TONE2_CONNECT_MOD_Q,
  RF_GDT_PR_TONE1_AWG_CONNECT_MODE,
  RF_GDT_PR_TONE2_AWG_CONNECT_MODE,

  //
  //	RF Port Module common switches
  //
  RF_GDT_PR_SOURCEA_SWITCH,
  RF_GDT_PR_SOURCEB_SWITCH,
  RF_GDT_PR_SOURCE_2PORT_SWITCH,
  RF_GDT_PR_A_SRC_MSR_SWITCH,
  RF_GDT_PR_C_SRC_MSR_SWITCH,
  RF_GDT_PR_D_SRC_MSR_SWITCH,
  RF_GDT_PR_B_SRC_MSR_SWITCH,
  //
  //	RF32 specific switches
  //
  RF32_GDT_PR_SOURCE_SWITCH,
  RF32_GDT_PR_PORTA_DIRECT_SWITCH,
  RF32_GDT_PR_PORTB_DIRECT_SWITCH,
  RF32_GDT_PR_PORTC_DIRECT_SWITCH,
  RF32_GDT_PR_PORTD_DIRECT_SWITCH,
  RF32_GDT_PR_SOURCE_AC_PORT_SWITCH,
  RF32_GDT_PR_SOURCE_DB_PORT_SWITCH,
  RF32_GDT_PR_PORTA_SELECT_SWITCH,
  RF32_GDT_PR_PORTB_SELECT_SWITCH,
  RF32_GDT_PR_PORTC_SELECT_SWITCH,
  RF32_GDT_PR_PORTD_SELECT_SWITCH,
  RF32_GDT_PR_MEASURE_PORT_SWITCH,
  //
  //	RF16 specific switches
  //
  RF16_GDT_PR_NOISE_SOURCE,
  RF16_GDT_PR_PORTA_GAINSUM_SWITCH,
  RF16_GDT_PR_PORTB_GAINSUM_SWITCH,
  RF16_GDT_PR_PORTA_SUMATTN_IN_SWITCH,
  RF16_GDT_PR_PORTB_SUMATTN_IN_SWITCH,
  RF16_GDT_PR_PORTA_SUMATTN_OUT_SWITCH,
  RF16_GDT_PR_PORTB_SUMATTN_OUT_SWITCH,
  RF16_GDT_PR_PORTA_SRC_NOISESUM_SWITCH,
  RF16_GDT_PR_PORTB_SRC_NOISESUM_SWITCH,
  RF16_GDT_PR_PORTA_SRC_ATTEN_SWITCH,
  RF16_GDT_PR_PORTB_SRC_ATTEN_SWITCH,
  RF16_GDT_PR_PORTA_MSR_MODE_SWITCH,
  RF16_GDT_PR_PORTB_MSR_MODE_SWITCH,
  RF16_GDT_PR_MEASURE_PORT_MODE_SWITCH,


  //
  // Nighthawk
  //
  // AWG Common
  RFNH_GDT_AWG1WAVEFORMNAME,
  RFNH_GDT_AWG_COMMON_STATUS,  //360
  RFNH_GDT_AWG_COMMON_TRIGGER,
  RFNH_GDT_AWG1SAMPLEMODE,
  RFNH_GDT_AWGSAMPLERATE,
  RFNH_GDT_AWGINTERPRATIOHW,
  RFNH_GDT_AWGINTERPRATIOSW,
  RFNH_GDT_LOOPCOUNT,
  RFNH_GDT_AWGDACRATE,
  
  RFNH_GDT_MARKER_MODE,
  RFNH_GDT_MARKER1_LOCATION,
  RFNH_GDT_MARKER2_LOCATION,  //370
  RFNH_GDT_MARKER3_LOCATION,
  RFNH_GDT_MARKER4_LOCATION,
  RFNH_GDT_MARKER1_ENABLE,
  RFNH_GDT_MARKER2_ENABLE,
  RFNH_GDT_MARKER3_ENABLE,
  RFNH_GDT_MARKER4_ENABLE,
  
  // AWG Chan1  -I-
/*   RFNH_GDT_T1WAVEFORMIMAXVOLTAGE, */
/*   RFNH_GDT_T1WAVEFORMIMAXVOLTAGEC, */
  RFNH_GDT_T1WAVEFORMINCOFREQ,
  RFNH_GDT_T1WAVEFORMINCOFREQC, //380
  RFNH_GDT_T1WAVEFORMIANAGAIN,
  RFNH_GDT_T1WAVEFORMIANAGAINC,
  RFNH_GDT_T1WAVEFORMIDIGGAIN,
  RFNH_GDT_T1WAVEFORMIDIGGAINC,
  RFNH_GDT_T1AWGDCOFFSETI,
  RFNH_GDT_AWG1OUTPUTSWITCH,
  
  // AWG Chan2  -Q-
/*   RFNH_GDT_T1WAVEFORMQMAXVOLTAGE, */
/*   RFNH_GDT_T1WAVEFORMQMAXVOLTAGEC, */
  RFNH_GDT_T1WAVEFORMQNCOFREQ,
  RFNH_GDT_T1WAVEFORMQNCOFREQC,  //390
  RFNH_GDT_T1WAVEFORMQANAGAIN,
  RFNH_GDT_T1WAVEFORMQANAGAINC,
  RFNH_GDT_T1WAVEFORMQDIGGAIN,
  RFNH_GDT_T1WAVEFORMQDIGGAINC,
  RFNH_GDT_T1AWGDCOFFSETQ,
  RFNH_GDT_AWG2OUTPUTSWITCH,
  
  // Baseband
  RFNH_GDT_AWG1BASEBANDOUTPUT,
  RFNH_GDT_AWG2BASEBANDOUTPUT,
  RFNH_GDT_AWG1DUTZ,
  RFNH_GDT_AWG2DUTZ, //400
  
  // RF Setup
  RFNH_GDT_SETUPNAMESSOURCE,
  RFNH_GDT_SETUPGENMODESOURCE,
  RFNH_GDT_SOURCEPATHMODE,
  RFNH_GDT_MODULATIONENABLE,
  
  
  RFNH_GDT_NHLOFREQUENCY,
  RFNH_GDT_AWGGENFILTER1,
  RFNH_GDT_RFNH_LP_FILTER,
  RFNH_GDT_RFNH_ATTEN1,
  RFNH_GDT_RFNH_ATTEN2,
  RFNH_GDT_RFNHGAIN1,  //410
  RFNH_GDT_RFNHGAIN2,
  
  RFNH_GDT_DSA3_4VAL,
  RFNH_GDT_DSA3_3VAL,
  RFNH_GDT_DSA3_2VAL,
  RFNH_GDT_DSA3_1VAL,
  
  RFNH_GDT_RFNH4OUTPUTNAME,
  RFNH_GDT_RFNH3OUTPUTNAME,
  RFNH_GDT_RFNH2OUTPUTNAME,
  RFNH_GDT_RFNH1OUTPUTNAME,
  
  RFNH_GDT_RFNH4LOADBOARDLOSS, //420 
  RFNH_GDT_RFNH3LOADBOARDLOSS,
  RFNH_GDT_RFNH2LOADBOARDLOSS,
  RFNH_GDT_RFNH1LOADBOARDLOSS,
  
  RFNH_GDT_SOURCEFREQUENCY,
  
  RFNH_GDT_RFNH4OUTPUTLEVEL,
  RFNH_GDT_RFNH3OUTPUTLEVEL,
  RFNH_GDT_RFNH2OUTPUTLEVEL,
  RFNH_GDT_RFNH1OUTPUTLEVEL,
  
  RFNH_GDT_RFNH4OUTPUTSTATE,
  RFNH_GDT_RFNH3OUTPUTSTATE,
  RFNH_GDT_RFNH2OUTPUTSTATE,
  RFNH_GDT_RFNH1OUTPUTSTATE,
  
  RF_GDT_PR_PORT_DSA8,
  RF_GDT_PR_PORT_DSA9,
  RF_GDT_PR_PORT_DSA10,
  RF_GDT_PR_PORT_DSA11,

  
  //	RF Port Exp Module switches
  //
  
  RF_GDT_PR_PORTEXP_PORTA_NUM,
  RF_GDT_PR_PORTEXP_PORTA_MODE,
  RF_GDT_PR_PORTEXP_PORTA_LEVEL,
  RF_GDT_PR_PORTEXP_PORTA_FREQUENCY, 
  
  RF_GDT_PR_PORTEXP_PORTB_NUM,
  RF_GDT_PR_PORTEXP_PORTB_MODE,
  RF_GDT_PR_PORTEXP_PORTB_LEVEL,
  RF_GDT_PR_PORTEXP_PORTB_FREQUENCY,     
 
  RF_GDT_PR_PORTEXP_PORTC_NUM,
  RF_GDT_PR_PORTEXP_PORTC_MODE,
  RF_GDT_PR_PORTEXP_PORTC_LEVEL,
  RF_GDT_PR_PORTEXP_PORTC_FREQUENCY,  
  
  RF_GDT_PR_PORTEXP_PORTD_NUM,
  RF_GDT_PR_PORTEXP_PORTD_MODE,
  RF_GDT_PR_PORTEXP_PORTD_LEVEL,
  RF_GDT_PR_PORTEXP_PORTD_FREQUENCY,     
 
  RF_GDT_PR_PORTEXP_PORTE_NUM,
  RF_GDT_PR_PORTEXP_PORTE_MODE,
  RF_GDT_PR_PORTEXP_PORTE_LEVEL,
  RF_GDT_PR_PORTEXP_PORTE_FREQUENCY,  
  
  RF_GDT_PR_PORTEXP_PATH_SWITCH,
  RF_GDT_PR_PORTEXP_MUXPATH_SWITCH,
  RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT1,
  RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT2,
  RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT3,
  RF_GDT_PR_PORTEXP_MUX_SPLIT_PORT4,
  
  RF_GDT_PR_PORTEXP_RD_PORT_NUM,
  RF_GDT_PR_PORTEXP_DSA1,
  RF_GDT_PR_PORTEXP_DSA2,
  RF_GDT_PR_PORTEXP_DSA3,
  RF_GDT_PR_PORTEXP_DSA4,
  RF_GDT_PR_PORTEXP_LEVEL_TONE1,  
  RF_GDT_PR_PORTEXP_FREQ_TONE1,  
  RF_GDT_PR_PORTEXP_LEVEL_TONE2,  
  RF_GDT_PR_PORTEXP_FREQ_TONE2,  
  
  NUM_RF_GDT_PROPERTIES
};

enum RF_GDT_OP
{
    //    RF GDT operations
    //
    RF_GDT_OP_INITIALIZE,
    RF_GDT_OP_TERMINATE,

    RF_GDT_OP_SELECT_SEQ_WFRM_A,
    RF_GDT_OP_PREPARE_A,
    RF_GDT_OP_START_IMMEDIATE_A,
    RF_GDT_OP_START_SYNC_A,
    RF_GDT_OP_STOP_AWG_A,

    RF_GDT_OP_SELECT_SEQ_WFRM_B,
    RF_GDT_OP_PREPARE_B,
    RF_GDT_OP_START_IMMEDIATE_B,
    RF_GDT_OP_START_SYNC_B,
    RF_GDT_OP_STOP_AWG_B,

    RF_GDT_OP_READ_POWER,
    RF_GDT_OP_READ_ONE_PORT_VECTOR,
    RF_GDT_OP_NOISE_TERMINATION,
    RF_GDT_OP_NOISE_Y_FACTOR,

    RF_GDT_OP_GPIB_SEND_A,
    RF_GDT_OP_GPIB_SEND_B,

    RFNH_GDT_OP_START_AWG,
    RFNH_GDT_OP_STOP_AWG

};

enum RF_GDT_PANEL
{
    RF_GDT_PANEL_SOURCE_A,
    RF_GDT_PANEL_SOURCE_B,
    RF_GDT_PANEL_PORT_MODULE,
    RF_GDT_PANEL_IF_DIGITIZER,
	RF_GDT_PANEL_HMM_MODULE,    
    RF_GDT_PANEL_RF_SUBSYSTEM,
    RF_GDT_PANEL_RF_DIGITIZER,
    RF_GDT_PANEL_MODES,
	NUM_RF_GDT_PANELS
};

enum RF_GDT_GRAPHIC_TAG
{
    RF_GDT_TAG_TEXT1,
    RF_GDT_TAG_BOX1,
    RF_GDT_TAG_LINE1
};

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//        GDT Class
//
//    Define the GDT class here to be used up by the physical drivers
//
class UTL_RF_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
	public:

		UTL_RF_GDT_Instrument( int hw_type ) : UTL_GDT_INSTRUMENT( RF_GDT_NAME, hw_type )
		{
			//    printf( "\n *****     Created UTL_RF_GDT_INSTRUMENT : name %s : hwType %d\n", RF_GDT_NAME, hw_type );
		}

		~UTL_RF_GDT_Instrument()
		{ }

		int        Initialize        ( void );
		virtual void    GetProperties    ( const PinML& pins );
		void    CheckProperties    ( const PinM&  pin );
		virtual void    ApplyProperties    ( const PinM&  pin );
		void    DoOperation        ( const PinML& pins, int operation );

		virtual    void     InitializeSpecific( void );

		// load enums
		//
		void LoadEnumsChar (const RF_GDT_PR property, const unsigned short elements, const char* text[])
		{
			StringS1D enums(elements);
			for (unsigned short e = 0 ; e < elements ; e++)
			{
				enums[e] = text[e];
			}
			LoadEnums (property, enums);
		}

		//	get generator settings
		//	
		virtual	void	GetGeneratorSettings( RF_GENERATOR genNum, double &frequency, double &level )
		{
			// double locFreq	=    0.0;	
			// double locLevel	= -100.0;	
		}

			virtual	void 	GetSource(  const RF_PORT portNum, 
				RF_PORT &srcPort, RF_PORT_SRC_MODE &srcMode, RF_PORT_SRC_GAIN &srcGain )
		{
			srcPort = RF_PORT_NONE;
			srcMode = RF_PORT_SRC_MODE_ISOLATED;
			srcGain = RF_PORT_SRC_NOISE;
		}
			virtual	void 	GetMeasure( const RF_PORT portNum, 
				RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain )
		{
			msrPort = RF_PORT_NONE;
			msrMode = RF_PORT_RCV_MODE_ISOLATED;
			msrGain = RF_PORT_GAIN_TERMINATED;
		}
			virtual	void 	GetPortMode( const RF_PORT portNum, unsigned int &portMode )
			{
				portMode = 0;
			}
			virtual	void 	GetPortSrcMode( const RF_PORT portNum, unsigned int &srcMode )
			{
				srcMode = 0;
			}
			virtual	void 	GetPortMeasMode( const RF_PORT portNum, unsigned int &measMode )
			{
				measMode = 0;
			}
			virtual	void 	GetPortRange1( const RF_PORT portNum, unsigned int &portRange1 )
			{
				portRange1 = 0;
			}
			virtual	void 	GetPortRange2( const RF_PORT portNum, unsigned int &portRange2 )
			{
				portRange2 = 0;
			}
			virtual	void 	GetNoiseOn( const RF_PORT portNum, bool  &noiseOn )
		{
			noiseOn = false;
		}

		virtual	void 	GetPortModuleDiscriminator( const RF_PORT portNum, RF_PORT_DISCRIMINATOR  &discriminator )
		{
			discriminator = RF_PORT_DISCRIMINATOR_3_2GHZ;
		}

		virtual	void 	GetPortModuleDiplexer( const RF_PORT portNum, RF_PORT_DIPLEXER  &diplexer )
		{
			diplexer = RF_PORT_DIPLEXER_7MHZ;
		}

			virtual	void 	GetIFFilter( const RF_PORT portNum, FloatS  &ifFilter, UnsignedS &filterType )
		{
				//	use the following types :
				//		0 : bypass
				//		1 : bandpass
				//		2 : low pass
				//		3 : high pass

				ifFilter	= 1.0e6;
				filterType	= 1;
			}

            virtual void    GetHmmIFFilter( const RF_PORT portNum, FloatS  &ifFilter, UnsignedS &filterType )
            {
				ifFilter	= 1.0e6;
				filterType	= 1;
            }
            
			virtual	PinML	GetNoiseSourcePins( void )
			{
				return	UTL_VOID;
			}

			virtual	double	GetDSA( int module, const unsigned short index ) 
			{ 
				return 0.0;
			}

		    virtual double	GetHmmIFDSA	  ( const RF_PORT portNum )
            {
				return 0.0;
            }

			virtual	bool 	GetHmmInUse( const RF_PORT portNum )
			{
				return false;
			}

			virtual	bool	GetLOLowFrequency( int port )
			{ 
				return true;
			}

			virtual	bool	IsDigitizerHighGain( int port )
			{ 
				return false;
			}

			//	interrogate the IF output connections
			//	
			virtual	bool	IsDigitizerSet( int port ) 	{ return	true;  }
			virtual	bool	IsExternalSet ( int port ) 	{ return	false; }
			virtual	bool	IsMonitorSet  ( int port ) 	{ return	false; }
			
            void GetMeasureSettings(const PinM&  pin, RFMeasureModeS& measMode, FloatM& resBW, UnsignedS& averages,
                            RFAverageModeS&	measAveMode,RFSyncModeS&		syncMode, BoolS&	syncDDC, BoolS&	utpSync);			
				
            virtual void SetEditable(bool value);
		
};

const int RF32_RXDSA_KEY = 2687658377;
const double ABSOLUTE_ZERO_TEMPERATURE = -273.15;
}

/// @endcond
