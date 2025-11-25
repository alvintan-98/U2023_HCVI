/*************************************************************************\
* (c) Copyright 2002-2023 Cohu, Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "dev/UTLProperty.h"
#include "rf/diag/RFDiag.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond INTERNAL

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TASKS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // configuration tasks
  enum UTL_RF_CONFIGURATION_TASK_ENUM
  {
	UTL_RF_CONFIGURATION_SYSTEM_TASK,
    UTL_RF_CONFIGURATION_BRICKS_TASK,
    UTL_RF_CONFIGURATION_GENERATORS_TASK,
    UTL_RF_CONFIGURATION_GENERATOR_OPTIONS_TASK,
    UTL_RF_CONFIGURATION_LO_GENERATORS_TASK,
    UTL_RF_CONFIGURATION_AWGS_TASK,
    UTL_RF_CONFIGURATION_AWG_SLOT_TASK,
    UTL_RF_CONFIGURATION_DIGS_TASK,
    UTL_RF_CONFIGURATION_DIG_SLOT_TASK,
	UTL_RF_CONFIGURATION_BRICK_SLOT,
	UTL_RF_CONFIGURATION_DIG_TYPE_TASK,
	UTL_RF_CONFIGURATION_MUX_TYPE_TASK,
    UTL_RF_CONFIGURATION_BRICK_NUM_TASK,
    UTL_RF_CONFIGURATION_MODULE_NUM_TASK,
	UTL_RF_CONFIGURATION_PORT_OF_PORT_MODULE_NUM_TASK,
	UTL_RF_CONFIGURATION_MAX_GENERATOR_FREQ_SUPPORTED,
	UTL_RF_CONFIGURATION_MAX_MEASURE_FREQ_SUPPORTED,
	UTL_RF_CONFIGURATION_RF_SYSTEM_VERSION_TASK, // Version Number of RF system
	UTL_RF_CONFIGURATION_MODULES_TASK,  // number of modules present in brick
	  UTL_RF_CONFIGURATION_TASK_NUM   // Maintain as last Configuration Enum 
  };

  // revision tasks
  enum UTL_RF_REVISION_TASK_ENUM
  {
    UTL_RF_REVISION_BRICK_TASK,
    UTL_RF_REVISION_MUX_TASK,
    UTL_RF_REVISION_PORT_TASK,
    UTL_RF_REVISION_PROBE_TASK,
    UTL_RF_REVISION_DUMP_TASK,
    UTL_RF_REVISION_MODULE_TASK,
    UTL_RF_REVISION_HMM_TASK,
    UTL_RF_REVISION_TASK_NUM // Maintain as last Revision enum
  };

  // register tasks
  enum UTL_RF_REGISTER_TASK_ENUM
  {
    UTL_RF_REGISTER_BRICK_WRITE_TASK,
    UTL_RF_REGISTER_BRICK_READ_TASK,
    UTL_RF_REGISTER_MUX_WRITE_TASK,
    UTL_RF_REGISTER_MUX_READ_TASK,
    UTL_RF_REGISTER_PORT_WRITE_TASK,
    UTL_RF_REGISTER_PORT_READ_TASK,
    UTL_RF_REGISTER_HMM_WRITE_TASK,
    UTL_RF_REGISTER_HMM_READ_TASK,
    UTL_RF_REGISTER_MODULE_WRITE_TASK,
    UTL_RF_REGISTER_MODULE_READ_TASK,
    UTL_RF_REGISTER_TASK_NUM // Maintain as last Register enum
  };

  // monitor tasks
  enum UTL_RF_MONITOR_TASK_ENUM
  {
    UTL_RF_MONITOR_BRICK_TASK,
    UTL_RF_MONITOR_MUX_TASK,
    UTL_RF_MONITOR_MUX_DETECTOR_TASK,
    UTL_RF_MONITOR_PORT_TASK,
    UTL_RF_MONITOR_ENABLE_DETECTOR_TASK,
    UTL_RF_MONITOR_DISABLE_DETECTOR_TASK,
    UTL_RF_MONITOR_HMM_TASK,
    UTL_RF_MONITOR_TASK_NUM  // Maintain as last Monitor enum
  };

  // if matrix setup tasks
  enum UTL_RF_IF_MATRIX_TASK_ENUM
  {
    UTL_RF_IF_MATRIX_TASK,
    UTL_RF_IF_MATRIX_INPUT_TASK,
    UTL_RF_IF_MATRIX_OUTPUT_TASK,
    UTL_RF_IF_MATRIX_GAIN_TASK,
    UTL_RF_IF_MATRIX_CONNECT_TASK,
    UTL_RF_IF_MATRIX_DISCONNECT_TASK,
    UTL_RF_IF_MATRIX_GET_OUTPUT_TASK,
    UTL_RF_IF_MATRIX_GET_GAIN_TASK,
    UTL_RF_IF_MATRIX_TASK_NUM
  };

  // module switches tasks
  enum UTL_RF_MODULE_SWITCHES_TASK_ENUM
  {
    UTL_RF_MODULE_SWITCHES_MUX_TASK,
    UTL_RF_MODULE_SWITCHES_PORT_TASK,
    UTL_RF_MODULE_SWITCHES_HMM_TASK,
    UTL_RF_MODULE_SWITCHES_GET_COUNT_TASK,
    UTL_RF_MODULE_SWITCHES_SET_COUNT_TASK,
    UTL_RF_MODULE_SWITCHES_TASK_NUM,
  };

  // module flash tasks
  enum UTL_RF_MODULE_FLASH_TASK_ENUM
  {
    UTL_RF_MODULE_FLASH_ERASE_TASK,
    UTL_RF_MODULE_FLASH_WRITE_TASK,
    UTL_RF_MODULE_FLASH_READ_TASK,
    UTL_RF_MODULE_FLASH_TASK_NUM,
  };

  // source port tasks
  enum UTL_RF_SOURCE_PORT_TASK_ENUM
  {
    UTL_RF_SOURCE_PORT_TASK,
    UTL_RF_SOURCE_PORT_LO_TASK,
    UTL_RF_SOURCE_PORT_TASK_NUM
  };

  // source mux tasks
  enum UTL_RF_SOURCE_MUX_TASK_ENUM
  {
    UTL_RF_SOURCE_MUX_TASK,
    UTL_RF_SOURCE_MUX_2TONE_TASK,
    UTL_RF_SOURCE_MUX_GENERATOR_ID_TASK,
    UTL_RF_SOURCE_MUX_TASK_NUM
  };

  // source tasks
  enum UTL_RF_SOURCE_INFO_TASK_ENUM
  {
    UTL_RF_SOURCE_INFO_MAX_LEVEL_TASK,
    UTL_RF_SOURCE_INFO_TASK_NUM
  };

  // measure tasks
  enum UTL_RF_MEASURE_INFO_TASK_ENUM
  {
    UTL_RF_MEASURE_INFO_MAX_LEVEL_TASK,
		UTL_RF_MEASURE_INFO_POWER_AVERAGE_TASK,
    UTL_RF_MEASURE_INFO_SWEPT_FREQ_PLAN_TASK,
    UTL_RF_MEASURE_INFO_SWEPT_TUNING_WORDS_TASK,
    UTL_RF_MEASURE_INFO_TASK_NUM
  };

  // mux setup tasks
  enum UTL_RF_MUX_SETUP_TASK_ENUM
  {
    UTL_RF_MUX_SETUP_RESET_TASK,
    UTL_RF_MUX_SETUP_RESET_PORT_TASK,
    UTL_RF_MUX_SETUP_TASK,
    UTL_RF_MUX_SETUP_INPUT_TASK,
    UTL_RF_MUX_SETUP_INPUT_DSA_TASK,
    UTL_RF_MUX_SETUP_OUTPUT_TASK,
    UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK,
    UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK,
    UTL_RF_MUX_SETUP_NOISE_TASK,
    UTL_RF_MUX_SETUP_DIG_POT_TASK,
    UTL_RF_MUX_SETUP_CAL_PA_TASK,
    UTL_RF_MUX_SETUP_DUMP_TASK,
    UTL_RF_MUX_SETUP_GET_INPUT_DSA_TASK,
    UTL_RF_MUX_SETUP_GET_OUTPUT_DSA_TASK,
    UTL_RF_MUX_SETUP_TASK_NUM
  };
  
  // port setup source tasks
  enum UTL_RF_PORT_SETUP_SRC_TASK_ENUM
  {
    UTL_RF_PORT_SETUP_SRC_RESET_TASK,
    UTL_RF_PORT_SETUP_SRC_RESET_PORT_TASK,
    UTL_RF_PORT_SETUP_SRC_TASK,
    UTL_RF_PORT_SETUP_SRC_INPUT_TASK,
    UTL_RF_PORT_SETUP_SRC_INPUT_DSA_TASK,
    UTL_RF_PORT_SETUP_SRC_OUTPUT_TASK,
    UTL_RF_PORT_SETUP_SRC_OUTPUT_DSA_TASK,
    UTL_RF_PORT_SETUP_SRC_NOISE_TASK,
    UTL_RF_PORT_SETUP_SRC_DUMP_TASK,
    UTL_RF_PORT_SETUP_SRC_GET_INPUT_DSA_TASK,
    UTL_RF_PORT_SETUP_SRC_GET_OUTPUT_DSA_TASK,
    UTL_RF_PORT_SETUP_SRC_TASK_NUM
  };
  
  // hmm setup tasks
  enum UTL_RF_HMM_SETUP_TASK_ENUM
  {
    UTL_RF_HMM_SETUP_IF_RCV_TASK,
    UTL_RF_HMM_SETUP_IF_DSA_TASK,
    UTL_RF_HMM_SETUP_IF_FILTER_TASK,
    UTL_RF_HMM_SETUP_TASK_NUM
  };
  
  // module setup tasks
  enum UTL_RF_MODULE_SETUP_TASK_ENUM
  {
    UTL_RF_MODULE_SETUP_RESET_TASK,
    UTL_RF_MODULE_SETUP_TASK,
    UTL_RF_MODULE_SETUP_DUMP_TASK,
    UTL_RF_MODULE_SETUP_TASK_NUM
  };
  
  // port setup receive tasks
  enum UTL_RF_PORT_SETUP_RCV_TASK_ENUM
  {
    UTL_RF_PORT_SETUP_RCV_RESET_TASK,
    UTL_RF_PORT_SETUP_RCV_RESET_PORT_TASK,
    UTL_RF_PORT_SETUP_RCV_TASK,
    UTL_RF_PORT_SETUP_RCV_INPUT_TASK,
    UTL_RF_PORT_SETUP_RCV_INPUT_DSA_TASK,
    UTL_RF_PORT_SETUP_RCV_RF_TASK,
    UTL_RF_PORT_SETUP_RCV_DISCRIMINATOR_TASK,
    UTL_RF_PORT_SETUP_RCV_IF_TASK,
    UTL_RF_PORT_SETUP_RCV_GET_IF_DSA_TASK,
    UTL_RF_PORT_SETUP_RCV_OUTPUT_TASK,
    UTL_RF_PORT_SETUP_RCV_OUTPUT_DSA_TASK,
    UTL_RF_PORT_SETUP_RCV_DUMP_TASK,
    UTL_RF_PORT_SETUP_RCV_VECTOR_DSA_TASK,
    UTL_RF_PORT_SETUP_RCV_GET_VECTOR_DSA_TASK,
    UTL_RF_PORT_SETUP_RCV_TASK_NUM
  };

  // port digital potentiometer tasks
  enum UTL_RF_PORT_DIG_POT_TASK_ENUM
  {
    UTL_RF_PORT_DIG_POT_TASK,
    UTL_RF_PORT_DIG_POT_CAL_PA_TASK,
    UTL_RF_PORT_DIG_POT_RESET_PA_TASK,
    UTL_RF_PORT_DIG_POT_GET_TASK,
    UTL_RF_PORT_DIG_POT_TASK_NUM,
  };

  // HMM digital potentiometer tasks
  enum UTL_RF_HMM_DIG_POT_TASK_ENUM
  {
    UTL_RF_HMM_DIG_POT_TASK,
    UTL_RF_HMM_DIG_POT_CAL_LO_TASK,
    UTL_RF_HMM_DIG_POT_TASK_NUM,
  };

  // RedDragon MSB control
    enum UTL_RF_PR_MSB_CONTROL_TASK_ENUM
    {
        UTL_RF_PR_MSB_SET_IF_FILTER_TASK,
        UTL_RF_PR_MSB_SET_IF_DSA_TASK,
        UTL_RF_PR_MSB_CONNECT_IF_OUTPUT,
        UTL_RF_PR_MSB_GET_IF_DSA_TASK,
        UTL_RF_PR_MSB_CONTROL_NUM,
    };

  // mux module dsa calibration tasks
  enum UTL_RF_MUX_DSA_CAL_TASK_ENUM
  {
    UTL_RF_MUX_DSA_CAL_WRITE_TASK,
    UTL_RF_MUX_DSA_CAL_READ_TASK,
    UTL_RF_MUX_DSA_CAL_TASK_NUM,
  };

  // generator command
  enum UTL_RF_GENERATOR_TASK_ENUM
  {
    UTL_RF_GENERATOR_SEND_COMMAND_TASK,
    UTL_RF_GENERATOR_READ_RESPONSE_TASK,
    UTL_RF_GENERATOR_MIN_FREQUENCY_TASK,
    UTL_RF_GENERATOR_MAX_FREQUENCY_TASK,
    UTL_RF_GENERATOR_MIN_LEVEL_TASK,
    UTL_RF_GENERATOR_MAX_LEVEL_TASK
  };

  // NH utilities
  enum UTL_RF_NH_UTIL_TASK_ENUM
  {
    UTL_RF_NH_READ_BOARD_TEMP_TASK,
	  UTL_RF_NH_READ_CPIN_REV_TASK,
	  UTL_RF_NH_READ_CALSTORAGE_SIZE_TASK,
	  UTL_RF_NH_READ_CALSTORAGE_TASK,
	  UTL_RF_NH_WRITE_CALSTORAGE_TASK,
	  UTL_RF_NH_READ_PWR_STATS_TASK,
	  UTL_RF_NH_READ_BOARD_INFO_TASK,
	  UTL_RF_NH_WRITE_BOARD_INFO_TASK,
    UTL_RF_NH_READ_SYN_BOARD_INFO_TASK,
    UTL_RF_NH_READ_SRC_BOARD_INFO_TASK,
    UTL_RF_NH_READ_RECV_BOARD_INFO_TASK,
    UTL_RF_NH_READ_DIG_BOARD_INFO_TASK,
    UTL_RF_NH_WRITE_SRC_BOARD_INFO_TASK,
    UTL_RF_NH_WRITE_RECV_BOARD_INFO_TASK,
    UTL_RF_NH_WRITE_SYN_BOARD_INFO_TASK,
    UTL_RF_NH_WRITE_DIG_BOARD_INFO_TASK,
    UTL_RF_NH_WRITE_CAL_TO_FLASH_TASK,
    UTL_RF_NH_READ_CAL_FROM_FLASH_TASK, 
    UTL_RF_NH_CLEAR_CAL_FROM_FLASH_TASK,
    UTL_RF_NH_WRITE_CAL_TO_CPE_FLASH_TASK,
    UTL_RF_NH_READ_CAL_FROM_CPE_FLASH_TASK, 
    UTL_RF_NH_CLEAR_CAL_FROM_CPE_FLASH_TASK
  };

  enum UTL_RF_NH_AWG_DIAG_TASK_ENUM
    {
      UTL_RF_NH_LOAD_MARKER,
      UTL_RF_NH_CLEAR_MARKER,
      UTL_RF_NH_ENABLE_MARKER,
      UTL_RF_NH_DISABLE_MARKER
    };
  
   //Nighthawk support
  enum UTL_RF_NH_MODULE_TASK_ENUM
  {
    UTL_RF_NH_SOURCE_BB_FILTER_TASK,
    UTL_RF_NH_SOURCE_LO_FILTER_TASK,
    UTL_RF_NH_SOURCE_PATH_TASK,
    UTL_RF_NH_SOURCE_DSA_TASK,

    UTL_RF_NH_DSA_WRITE_TASK,
    UTL_RF_NH_RECV_PATH_TASK,
    UTL_RF_NH_RECV_DSA_TASK,

    UTL_RF_NH_SYNTH_PATH_TASK,
    UTL_RF_NH_SYNTH_SRC_TASK,
    UTL_RF_NH_SYNTH_MSR_TASK,
    UTL_RF_NH_SYNTH_DUT_TASK,
    UTL_RF_NH_SYNTH_DSA_TASK,

    UTL_RF_NH_AWG_PATH_TASK,

    UTL_RF_NH_READ_ADC_TASK,

    UTL_RF_NH_READ_RECV_ADC_TASK,
    UTL_RF_NH_READ_SRC_ADC_TASK,
    UTL_RF_NH_READ_SYNTH_ADC_TASK,
    UTL_RF_NH_READ_AWG_ADC_TASK,
    UTL_RF_NH_AWG_DC_OUTPUT_TASK,
    UTL_RF_NH_AWG_OFFSET_TASK,
    UTL_RF_NH_AWG_GAIN_TASK,
    UTL_RF_NH_AWG_DC_OUTPUT_CODE_TASK,
    UTL_RF_NH_AWG_OFFSET_CODE_TASK,
    UTL_RF_NH_AWG_GAIN_CODE_TASK,
    UTL_RF_NH_AWG_DUMP_DAC_TASK,
    UTL_RF_NH_AWG_SAMPLE_RATE_TASK,
    UTL_RF_NH_AWG_MODE_TASK,
    UTL_RF_NH_AWG_UPCONVERTER_TASK,

    UTL_RF_NH_DIG_PATH_TASK,
    UTL_RF_NH_DIG_DEVICE_TASK,
    UTL_RF_NH_DIG_SET_ADC_TASK,
    UTL_RF_NH_DIG_SAMPLE_RATE_TASK,
    UTL_RF_NH_DIG_WAIT_TASK,
    UTL_RF_NH_DIG_WAIT_CHAN_TASK,

    UTL_RF_NH_CPE_SET_MUX_TASK,
    UTL_RF_NH_CPE_GET_MUX_TASK,
    UTL_RF_NH_CPE_QUERY_TASK,
    
    UTL_RF_NH_DEBUG_TASK,
    UTL_RF_NH_WRITE_REG_TASK,
    UTL_RF_NH_READ_REG_TASK,
    UTL_RF_NH_QUERY_CPIN_TASK,

    UTL_RF_NH_DIG_BB_TASK,
    UTL_RF_NH_DIG_IF_TASK,
    UTL_RF_NH_DIG_CAL_IF_TASK,
    UTL_RF_NH_DIG_CAL_BB_OFF_TASK,
    UTL_RF_NH_DIG_CAL_BB_GAIN_TASK,
    UTL_RF_NH_DIG_BB_CALIBRATION_TASK,
    UTL_RF_NH_DIG_CAL_BB_GAIN_Z_TASK,
    UTL_RF_NH_DIG_GET_BB_GAIN_TASK,
  };

  enum UTL_RF_NH_IO_TASK_ENUM
  {
    UTL_RF_NH_RD_SRC_TASK,
    UTL_RF_NH_WR_SRC_TASK,
    UTL_RF_NH_RD_MEAS_TASK,
    UTL_RF_NH_WR_MEAS_TASK,
    UTL_RF_NH_RD_SYNTH_TASK,
    UTL_RF_NH_WR_SYNTH_TASK,
    UTL_RF_NH_RD_DIG_TASK,
    UTL_RF_NH_WR_DIG_TASK,
    UTL_RF_NH_RD_AWG_TASK,
    UTL_RF_NH_WR_AWG_TASK,
    UTL_RF_NH_RD_CPE_TASK,
    UTL_RF_NH_WR_CPE_TASK,

    UTL_RF_NH_RD_AWG_MEM_TASK,
    UTL_RF_NH_WR_AWG_MEM_TASK,

    UTL_RF_NH_RD_DIG_MEM_TASK,
    UTL_RF_NH_RD_DIG_WAVEFORM_TASK,
    UTL_RF_NH_RD_DIG_WAVEFORM_LOW_PREC_TASK,
    UTL_RF_NH_WR_DIG_MEM_TASK,

    UTL_RF_NH_START_AWG_TASK,
    UTL_RF_NH_STOP_AWG_TASK,

    UTL_RF_NH_START_DIG_TASK,
    UTL_RF_NH_START_DIG_DECIMATION_DOWNCONV_TASK,
    UTL_RF_NH_STOP_DIG_TASK,
    UTL_RF_NH_START_SYNCHRONIZED_TASK,

    UTL_RF_NH_ENABLE_LOG_TASK,
    UTL_RF_NH_DISABLE_LOG_TASK,
    
    UTL_RF_NH_DUMP_MEAS_TASK,
    UTL_RF_NH_DUMP_DIG_CONN_TASK,

    UTL_RF_NH_CLEAR_WAVEFORM_BUFFER,
    
    UTL_RF_NH_CPE_SET_POWER_STATE,
    UTL_RF_NH_CPE_FLASH_RD_CMD_TASK,
    UTL_RF_NH_CPE_FLASH_WR_CMD_TASK,

	UTL_RF_NH_SET_DMDX_HEAD_TYPE_TASK,
	UTL_RF_NH_AUTOCAL_LB_CONNECT_CLOCK_TO_PORT,
	UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_PORT,
	UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_RESOURCE,

  };

 //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // STRUCTURES
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // configuration struct
  struct UTL_RF_CONFIGURATION_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_CONFIGURATION_TASK_ENUM  Task;
    UnsignedS&                      UnsignedValue;
    int*                            IntValue;

    UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_TASK_ENUM task, UnsignedS& unsigned_value, int* int_value = NULL) :
      Task(task), UnsignedValue(unsigned_value), IntValue(int_value)
    {
    }
  };

  // revision struct
  struct UTL_RF_REVISION_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_REVISION_TASK_ENUM Task;
    RFBrickS&                 Brick;
    const RFModuleS&          Module;
    UnsignedS&                Revision;

    UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_TASK_ENUM task, RFBrickS& brick, const RFModuleS& module, UnsignedS& revision) :
      Task(task), Brick(brick), Module(module), Revision(revision)
    {
    }
  };

  // register struct
  struct UTL_RF_REGISTER_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_REGISTER_TASK_ENUM Task;
    const RFBrickS&           Brick;
    const RFModuleS&          Module;
    const UnsignedS&          Address;
    UnsignedS&                Value;

    UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const UnsignedS& address, UnsignedS& value) :
      Task(task), Brick(brick), Module(module), Address(address), Value(value)
    {
    }
  };

  // monitor struct
  struct UTL_RF_MONITOR_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MONITOR_TASK_ENUM  Task;
    const RFBrickS&           Brick;
    const RFModuleS&          Module;
    const RFBrickMonitorS&    BrickMonitor;
    const RFMuxMonitorS&      MuxMonitor;
    const RFPortMonitorS&     PortMonitor;
    const RFMuxModeS&         MuxMode;
    const FloatS&             DetectorWait;
    FloatS&                   Result;

    UTL_RF_MONITOR_STRUCT (UTL_RF_MONITOR_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFBrickMonitorS& brick_monitor, const RFMuxMonitorS& mux_monitor, 
                           const RFPortMonitorS& port_monitor, const RFMuxModeS& mux_mode, const FloatS& detector_wait, FloatS& result) :
      Task(task), Brick(brick), Module(module), BrickMonitor(brick_monitor), MuxMonitor(mux_monitor), PortMonitor(port_monitor), MuxMode(mux_mode), DetectorWait(detector_wait), Result(result)
    {
    }
  };

  // if matrix struct
  struct UTL_RF_IF_MATRIX_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_IF_MATRIX_TASK_ENUM  Task;
    const RFBrickS&             Brick;
    const UnsignedS&            Input;
    UnsignedS&                  Output;
    BoolS&                      Wideband;
    const UnsignedS&            Port;

    UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_TASK_ENUM task, const RFBrickS& brick, const UnsignedS& input, UnsignedS& output, BoolS& wideband, const UnsignedS& port) :
      Task(task), Brick(brick), Input(input), Output(output), Wideband(wideband), Port(port)
    {
    }
  };

  // switches struct
  struct UTL_RF_MODULE_SWITCHES_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MODULE_SWITCHES_TASK_ENUM  Task;
    const RFBrickS&                   Brick;
    const RFModuleS&                  Module;
    const unsigned short              Switch;
    UnsignedS1D&                      SwitchCountData;

    UTL_RF_MODULE_SWITCHES_STRUCT (UTL_RF_MODULE_SWITCHES_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const unsigned short switch_, UnsignedS1D& switchCount) :
      Task(task), Brick(brick), Module(module), Switch(switch_), SwitchCountData(switchCount)
    {
    }
  };

  // flash struct
  struct UTL_RF_MODULE_FLASH_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MODULE_FLASH_TASK_ENUM Task;
    const RFBrickS&               Brick;
    const RFModuleS&              Module;
    const UnsignedS&              Address;
    UnsignedS&                    Value;

    UTL_RF_MODULE_FLASH_STRUCT (UTL_RF_MODULE_FLASH_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const UnsignedS& address, UnsignedS& value) :
      Task(task), Brick(brick), Module(module), Address(address), Value(value)
    {
    }
  };

  // source mux struct
  struct UTL_RF_SOURCE_MUX_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_SOURCE_MUX_TASK_ENUM Task;
    const RFBrickS&             Brick;
    const RFModuleS&            Module;
    const RFMuxModeS&           Mode;
    const FloatS1D&             Frequency;
    const FloatS1D&             Level;
    BoolS&                      Valid;
    RFGeneratorS&              Generator;

    UTL_RF_SOURCE_MUX_STRUCT (UTL_RF_SOURCE_MUX_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFMuxModeS& mode, const FloatS1D& frequency, const FloatS1D& level, 
                              BoolS& valid, RFGeneratorS& generator) : 
      Task(task), Brick(brick), Module(module), Mode(mode), Frequency(frequency), Level(level), Valid(valid), Generator(generator)
    {
    }
  };

  // source port struct
  struct UTL_RF_SOURCE_PORT_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_SOURCE_PORT_TASK_ENUM  Task;
    const RFBrickS&               Brick;
    const RFModuleS&              Module;
    const RFPortSrcModeS&         Mode;
    const FloatS&                 Frequency;
    const FloatS&                 Level;
    BoolS&                        Valid;

    UTL_RF_SOURCE_PORT_STRUCT (UTL_RF_SOURCE_PORT_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortSrcModeS& mode, const FloatS& frequency, const FloatS& level, 
                               BoolS& valid) :
      Task(task), Brick(brick), Module(module), Mode(mode), Frequency(frequency), Level(level), Valid(valid)
    {
    }
  };

  // measure structure
  struct UTL_RF_SOURCE_INFO_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_SOURCE_INFO_TASK_ENUM Task;
    const RF_SRC_PATH&            Path;
    const FloatS&                 Frequency;
    FloatS&                       Level;

    UTL_RF_SOURCE_INFO_STRUCT (UTL_RF_SOURCE_INFO_TASK_ENUM task, const RF_SRC_PATH& path, const FloatS& frequency, FloatS& level) :
      Task(task), Path(path), Frequency(frequency), Level(level)
    {
    }
  };

  // measure structure
  struct UTL_RF_MEASURE_INFO_STRUCT : public UTL_GENERIC_STRUCT
  {
    typedef std::set<double, std::less<double> > DoubleSet;
    DoubleSet nullSet;
    unsigned long long nullTW;

    UTL_RF_MEASURE_INFO_TASK_ENUM Task;
    const RF_RCV_PATH&            Path;
    const FloatS&                 Frequency;
    const FloatS&                 StopFrequency;
    const FloatS&                 FrequencyStep;
	const FloatM1D&               TimeDomain;
	const UnsignedS&              Averages;
    const UnsignedS&              FreqIndex;
    const BoolS&                  UseDetector;
    FloatS&                       Level;
	FloatM&                       PowerAverage;
    UnsignedS&                    NumFrequencies;
    DoubleSet&                    FreqPlan;
    unsigned long long&           SWGTuningWord;
    unsigned long long&           DDCTuningWord;
    

    UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_TASK_ENUM task, const RF_RCV_PATH& path, const FloatS& frequency, const BoolS& useDetector, FloatS& level) :
      Task(task), Path(path), Frequency(frequency), StopFrequency(UTL_VOID), FrequencyStep(UTL_VOID), TimeDomain(UTL_VOID), Averages(UTL_VOID), FreqIndex(UTL_VOID), UseDetector(useDetector), 
      Level(level), PowerAverage(UTL_VOID), NumFrequencies(UTL_VOID), FreqPlan(nullSet), SWGTuningWord(nullTW), DDCTuningWord(nullTW)
    {
    }
		UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_TASK_ENUM task, const FloatM1D& time_domain, const UnsignedS& averages, FloatM& power_average) :
			Task(task), Path((RF_RCV_PATH)0), Frequency(UTL_VOID), StopFrequency(UTL_VOID), FrequencyStep(UTL_VOID), TimeDomain(time_domain), Averages(averages), FreqIndex(UTL_VOID), UseDetector(false), 
      Level(UTL_VOID), PowerAverage(power_average), NumFrequencies(UTL_VOID), FreqPlan(nullSet), SWGTuningWord(nullTW), DDCTuningWord(nullTW)
    {
    }
    UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_TASK_ENUM task, const FloatS& startFreq, const FloatS& stopFreq, const FloatS& freqStep) :
      Task(task), Path((RF_RCV_PATH)0), Frequency(startFreq), StopFrequency(stopFreq), FrequencyStep(freqStep), TimeDomain(UTL_VOID), Averages(UTL_VOID), FreqIndex(UTL_VOID), UseDetector(false), 
      Level(UTL_VOID), PowerAverage(UTL_VOID), NumFrequencies(UTL_VOID), FreqPlan(nullSet), SWGTuningWord(nullTW), DDCTuningWord(nullTW)
    {
    }
    UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_TASK_ENUM task, const FloatS& startFreq, const FloatS& stopFreq, const FloatS& freqStep, UnsignedS& numFreqs, DoubleSet& freqPlan) :
      Task(task), Path((RF_RCV_PATH)0), Frequency(startFreq), StopFrequency(stopFreq), FrequencyStep(freqStep), TimeDomain(UTL_VOID), Averages(UTL_VOID), FreqIndex(UTL_VOID), UseDetector(false), 
      Level(UTL_VOID), PowerAverage(UTL_VOID), NumFrequencies(numFreqs), FreqPlan(freqPlan), SWGTuningWord(nullTW), DDCTuningWord(nullTW)
    {
    }
    UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_TASK_ENUM task, const UnsignedS freqIndex, unsigned long long& swgTuningWord, unsigned long long& ddcTuningWord) :
      Task(task), Path((RF_RCV_PATH)0), Frequency(UTL_VOID), StopFrequency(UTL_VOID), FrequencyStep(UTL_VOID), TimeDomain(UTL_VOID), Averages(UTL_VOID), FreqIndex(freqIndex), UseDetector(false), 
      Level(UTL_VOID), PowerAverage(UTL_VOID), NumFrequencies(UTL_VOID), FreqPlan(nullSet), SWGTuningWord(swgTuningWord), DDCTuningWord(ddcTuningWord)
    {
    }
  };

  // mux module setup struct
  struct UTL_RF_MUX_SETUP_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MUX_SETUP_TASK_ENUM Task;
    const RFBrickS&             Brick;
    const RFModuleS&            Module;
    const RFMuxModeS&           Mode;
    const FloatS&               DSAIn;
    const RFPortS&              Port;
    const BoolS1D&              Ports;
    const FloatS&               DSAOut;
    const FloatS1D&             DSAsOut;
    const BoolS&                Gain;
    const BoolS&                Noise;
    const UnsignedS&            DigPot;
          FloatS&               FloatReadback;
  
    UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFMuxModeS& mode, const FloatS& dsa_in, const RFPortS& port, 
                             const BoolS1D& ports, const FloatS& dsa_out, const FloatS1D& dsas_out, const BoolS& gain, const BoolS& noise = false, const UnsignedS& dig_pot = 0x00) : 
      Task(task), Brick(brick), Module(module), Mode(mode), DSAIn(dsa_in), Port(port), Ports(ports), DSAOut(dsa_out), DSAsOut(dsas_out), Gain(gain), Noise(noise), DigPot(dig_pot), FloatReadback(UTL_VOID)
    {
    }
    UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFMuxModeS& mode, const RFPortS& port, FloatS& floatReadback) :
      Task(task), Brick(brick), Module(module), Mode(mode), DSAIn(UTL_VOID), Port(port), Ports(UTL_VOID), DSAOut(UTL_VOID), DSAsOut(UTL_VOID), Gain(UTL_VOID), Noise(UTL_VOID), DigPot(UTL_VOID), FloatReadback(floatReadback)
    {
    }
  };

  // port module source setup structure
  struct UTL_RF_PORT_SETUP_SRC_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_PORT_SETUP_SRC_TASK_ENUM Task;
    const RFBrickS&                 Brick;
    const RFModuleS&                Module;
    const RFPortSrcModeS&           Mode;
    const FloatS&                   DSAIn;
    const BoolS&                    Noise;
    const BoolS&                    Gain;
    const RFPortS&                  Port;
    const FloatS&                   DSAOut;
          FloatS&                   FloatReadback;
          BoolS&                    BoolReadback;

    UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortSrcModeS& mode, const FloatS& dsa_in, const BoolS& noise, 
                                  const BoolS& gain, const RFPortS& port, const FloatS& dsa_out) :
      Task(task), Brick(brick), Module(module), Mode(mode),DSAIn(dsa_in), Noise(noise), Gain(gain), Port(port), DSAOut(dsa_out), FloatReadback(UTL_VOID), BoolReadback(UTL_VOID)
    {
    }
    UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortSrcModeS& mode, const RFPortS& port, FloatS& floatReadback, BoolS& boolReadback) :
      Task(task), Brick(brick), Module(module), Mode(mode), DSAIn(UTL_VOID), Noise(UTL_VOID), Gain(UTL_VOID), Port(port), DSAOut(UTL_VOID), FloatReadback(floatReadback), BoolReadback(boolReadback)
    {
    }
  };

  // port module receive setup structure
  struct UTL_RF_PORT_SETUP_RCV_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_PORT_SETUP_RCV_TASK_ENUM Task;
    const RFBrickS&                 Brick;
    const RFModuleS&                Module;
    const RFPortS&                  Port;
    const RFPortRcvModeS&           Mode;
    const FloatS&                   DSAIn;
    const BoolS&                    Gain1;
    const BoolS&                    Gain2;
    const RFPortDiscriminatorS&     Discriminator;
    const BoolS&                    Gain3;
    const BoolS&                    LOTerminated;
    const BoolS&                    LOLowFrequency;
    const RFPortDiplexerS&          Diplexer;
    const FloatS&                   DSA;
    const RFPortFilterS&            Filter;
    const FloatS&                   DSAVector;
          FloatS&                   FloatReadback;

    UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortS& port, const RFPortRcvModeS& mode, const FloatS& dsa_in, 
                                  const BoolS& gain1, const BoolS& gain2, const RFPortDiscriminatorS& discriminator, const BoolS& gain3, const BoolS& lo_terminated, const BoolS& lo_low_frequency, 
                                  const RFPortDiplexerS& diplexer, const FloatS& dsa, const RFPortFilterS& filter, const FloatS& dsaVector) :
      Task(task), Brick(brick), Module(module), Port(port), Mode(mode), DSAIn(dsa_in), Gain1(gain1), Gain2(gain2), Discriminator(discriminator), Gain3(gain3), LOTerminated(lo_terminated), 
      LOLowFrequency(lo_low_frequency), Diplexer(diplexer), DSA(dsa), Filter(filter), DSAVector(dsaVector), FloatReadback(UTL_VOID)
    {
    }
    UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortS& port, const RFPortRcvModeS& mode, const FloatS& dsa_in, 
                                  const BoolS& gain1, const BoolS& gain2, const RFPortDiscriminatorS& discriminator, const BoolS& gain3, const BoolS& lo_terminated, const BoolS& lo_low_frequency, 
                                  const RFPortDiplexerS& diplexer, const FloatS& dsa, const RFPortFilterS& filter, const FloatS& dsaVector, FloatS& floatReadback) :
      Task(task), Brick(brick), Module(module), Port(port), Mode(mode), DSAIn(dsa_in), Gain1(gain1), Gain2(gain2), Discriminator(discriminator), Gain3(gain3), LOTerminated(lo_terminated), 
      LOLowFrequency(lo_low_frequency), Diplexer(diplexer), DSA(dsa), Filter(filter), DSAVector(dsaVector), FloatReadback(floatReadback)
    {
    }
  };

  // port module digital potentiometer setup structure
  struct UTL_RF_PORT_DIG_POT_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_PORT_DIG_POT_TASK_ENUM Task;
    const RFBrickS&               Brick;
    const RFModuleS&              Module;
    const RFPortDigPotS&          DigPot;
    const UnsignedS&              Value;
          UnsignedS&              UnsignedReadback;

    UTL_RF_PORT_DIG_POT_STRUCT (UTL_RF_PORT_DIG_POT_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortDigPotS& dig_pot, const UnsignedS& value) :
      Task(task), Brick(brick), Module(module), DigPot(dig_pot), Value(value), UnsignedReadback(UTL_VOID)
    {
    }
    UTL_RF_PORT_DIG_POT_STRUCT (UTL_RF_PORT_DIG_POT_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortDigPotS& dig_pot, const UnsignedS& value, UnsignedS& unsignedReadback) :
      Task(task), Brick(brick), Module(module), DigPot(dig_pot), Value(UTL_VOID), UnsignedReadback(unsignedReadback)
    {
    }
  };

  // HMM setup structure
  struct UTL_RF_HMM_SETUP_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_HMM_SETUP_TASK_ENUM      Task;
    const RFBrickS&                 Brick;
    const RFModuleS&                Module;
    const FloatS&                   DSA;
    const RFHmmIFFilterS            Filter;
    const RFPortS&                  Port;
  
    UTL_RF_HMM_SETUP_STRUCT (UTL_RF_HMM_SETUP_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const FloatS& dsa, 
                                  const RFHmmIFFilterS filter, const RFPortS& port) :
      Task(task), Brick(brick), Module(module), DSA(dsa), Filter(filter), Port(port)
    {
    }
  };

  // MODULE setup structure
  struct UTL_RF_MODULE_SETUP_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MODULE_SETUP_TASK_ENUM    Task;
    const RFBrickS&                 Brick;
    const RFModuleS&                Module;
  
    UTL_RF_MODULE_SETUP_STRUCT (UTL_RF_MODULE_SETUP_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module) :
      Task(task), Brick(brick), Module(module)
    {
    }
  };

  // HMM digital potentiometer setup structure
  struct UTL_RF_HMM_DIG_POT_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_HMM_DIG_POT_TASK_ENUM  Task;
    const RFBrickS&               Brick;
    const RFModuleS&              Module;
    const RFHmmDigPotS&           DigPot;
    const UnsignedS&              Value;
    const RFPortS&                Port;

    UTL_RF_HMM_DIG_POT_STRUCT (UTL_RF_HMM_DIG_POT_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFHmmDigPotS& dig_pot, const UnsignedS& value, const RFPortS& port) :
      Task(task), Brick(brick), Module(module), DigPot(dig_pot), Value(value), Port(port)
    {
    }
  };

  // HMM monitor structure
  struct UTL_RF_HMM_MONITOR_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MONITOR_TASK_ENUM        Task;
    const RFBrickS&                 Brick;
    const RFModuleS&                Module;
    const RFHmmMonitorS&            Monitor;
    const FloatS&                   DetectorWait;
    FloatS&                         Result;

    UTL_RF_HMM_MONITOR_STRUCT (UTL_RF_MONITOR_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, 
                                                          const RFHmmMonitorS& monitor, const FloatS& detector_wait, FloatS& result) :
      Task(task), Brick(brick), Module(module), Monitor(monitor), DetectorWait(detector_wait), Result(result)
    {
    }
  };

  // RedDragon MSB control structure
  struct UTL_RF_PR_MSB_CONTROL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_PR_MSB_CONTROL_TASK_ENUM  Task;
    const RFBrickS&               Brick;
    const RFModuleS&              Module;
    const RFMSBFilterS&           Filter;
    const FloatS&                 DsaValue;
    const RFIFOutputS&            Output;
          FloatS&                 DsaReadback;

    UTL_RF_PR_MSB_CONTROL_STRUCT (UTL_RF_PR_MSB_CONTROL_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFMSBFilterS& filter) :
        Task(task), Brick(brick), Module(module), Filter(filter), DsaValue(UTL_VOID), Output (UTL_VOID), DsaReadback(UTL_VOID)
    {
    }
    UTL_RF_PR_MSB_CONTROL_STRUCT(UTL_RF_PR_MSB_CONTROL_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const FloatS& dsaValue, FloatS& dsaReadback = UTL_VOID) :
        Task(task), Brick(brick), Module(module), Filter(UTL_VOID), DsaValue(dsaValue), Output (UTL_VOID), DsaReadback(dsaReadback)
    {
    }
    UTL_RF_PR_MSB_CONTROL_STRUCT(UTL_RF_PR_MSB_CONTROL_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module,  const RFIFOutputS& output) :
        Task(task), Brick(brick), Module(module), Filter(UTL_VOID), DsaValue(UTL_VOID), Output (output), DsaReadback(UTL_VOID)
    {
    }
  };

  // mux module dsa calfactors structure
  struct UTL_RF_MUX_DSA_CAL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_MUX_DSA_CAL_TASK_ENUM  Task;
    const RFBrickS&               Brick;
    const RFModuleS&              Module;
    UnsignedS2D&                  AmpOff;
    UnsignedS2D&                  AmpOn;

    UTL_RF_MUX_DSA_CAL_STRUCT (UTL_RF_MUX_DSA_CAL_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, UnsignedS2D& amp_off, UnsignedS2D& amp_on) :
      Task(task), Brick(brick), Module(module), AmpOff(amp_off), AmpOn(amp_on)
    {
    }
  };

  // generator command structure
  struct UTL_RF_GENERATOR_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_GENERATOR_TASK_ENUM  Task;
    const RFGeneratorS&         Generator;
    const RFGeneratorCommandS&  Command;
    FloatS1D&                   Parameters;
    StringS&                    Response;
    FloatS&                     Limit;

    UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_TASK_ENUM task, const RFGeneratorS& generator, const RFGeneratorCommandS& command, FloatS1D& parameters, StringS& response, FloatS& limit) :
      Task(task), Generator(generator), Command(command), Parameters(parameters), Response(response), Limit(limit)
    {
    }
  };
  
   // generator command structure
  struct UTL_RF_MEASURE_DIGITIZER_STRUCT : public UTL_GENERIC_STRUCT
  {
    const RFPortS&              Port;
    const UnsignedS&            Option;
    UnsignedS&                  Digindex;

    UTL_RF_MEASURE_DIGITIZER_STRUCT (const RFPortS& port, const UnsignedS& option, UnsignedS& digindex): Port(port), Option(option), Digindex(digindex)
    {
    }
  };

//  // raven port setup receive tasks
//  enum UTL_RAVEN_PORT_SETUP_RCV_TASK_ENUM
//  {
//    UTL_RAVEN_PORT_SETUP_RCV_RESET_TASK,
//    UTL_RAVEN_PORT_SETUP_RCV_TASK,
//    UTL_RAVEN_PORT_SETUP_RCV_INPUT_TASK,
//    UTL_RAVEN_PORT_SETUP_RCV_IF_TASK,
//    //UTL_RAVEN_PORT_SETUP_RCV_OUTPUT_TASK,
//    //UTL_RAVEN_PORT_SETUP_RCV_OUTPUT_DSA_TASK,
//    UTL_RAVEN_PORT_SETUP_RCV_DUMP_TASK,
//    UTL_RAVEN_PORT_SETUP_RCV_TASK_NUM
//  };

//  // raven port module receive setup structure
//  struct UTL_RAVEN_PORT_SETUP_RCV_STRUCT : public UTL_GENERIC_STRUCT
//  {
//    UTL_RAVEN_PORT_SETUP_RCV_TASK_ENUM Task;
//    const RFBrickS&                    Brick;
//    const RFModuleS&                   Module;
//    const RFPortRcvModeS&              Mode;
//    const FloatS&                      DSA;
//    const RAVENPortFilterS&            Filter;

//    UTL_RAVEN_PORT_SETUP_RCV_STRUCT (UTL_RAVEN_PORT_SETUP_RCV_TASK_ENUM task, const RFBrickS& brick, const RFModuleS& module, const RFPortRcvModeS& mode, const FloatS& dsa, 
//                                     const RAVENPortFilterS& filter) : Task(task), Brick(brick), Module(module), Mode(mode), DSA(dsa), Filter(filter)
//    {
//    }
//  };

  /*************************************************************
   *   NIGHTHAWK SUPPORT
   *************************************************************/

  /************************* UTL_RF_NH_IO_STRUCT **************************************/
  struct UTL_RF_NH_IO_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_NH_IO_TASK_ENUM       Task;
    const RFBrickS&              Brick;
    const unsigned               Reg;
    const unsigned               Value;
    UnsignedS&                   rdData;
    unsigned char *            CmemData;
    unsigned *                   UmemData;
    float *                      FmemData;
    double *                     DmemData;
    const unsigned               startAddr;
    const unsigned               nElem;
    const unsigned               loopCnt;
    const unsigned               startAddr2;
    const unsigned               nElem2;
    const unsigned               loopCnt2;
    const unsigned               chan;
    const unsigned               page;
    const RFNHAwgDacS&           DAC;
    const BoolS&                 boolValue;
    const double                 SampleRate;
    const unsigned               DeciRatio;
    const double                 NCOFreq;

    /********************* WSrite reg *********************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick,  const unsigned reg,  const unsigned value):
      Task(task), Brick(brick), Reg(reg),Value(value),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /********************* WSrite AWG DAC *********************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick, const RFNHAwgDacS& dac,   const unsigned page, const unsigned reg,  const unsigned value):
      Task(task), Brick(brick), Reg(reg),Value(value),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(page),DAC(dac),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /************************* Read reg **********************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick,  const unsigned reg,   UnsignedS&  readData):
      Task(task), Brick(brick), Reg(reg),Value(0),rdData(readData),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /************************* Read AWG DAC **********************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick,   const RFNHAwgDacS& dac,const unsigned page, const unsigned reg,   UnsignedS&  readData):
      Task(task), Brick(brick), Reg(reg),Value(0),rdData(readData),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(page),DAC(dac),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /***************************** Write/Read memory **********************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick,  const unsigned memAddr, unsigned * data, const unsigned elem):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(data),FmemData(NULL),DmemData(NULL),
      startAddr(memAddr),nElem(elem),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /*************************** Read Waveform ***********************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task,const RFBrickS& brick, unsigned chan,  const unsigned memAddr, double * data, const unsigned elem, 
			 const unsigned averages,const BoolS& raw):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(data),
      startAddr(memAddr),nElem(elem),loopCnt(0),chan(chan),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(averages),boolValue(raw),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /*************************** Read Waveform LOW PRECISION version ***********************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task,const RFBrickS& brick, unsigned chan,  const unsigned memAddr, double * data, const unsigned elem, const BoolS& raw):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(data),
      startAddr(memAddr),nElem(elem),loopCnt(0),chan(chan),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(raw),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /****************************** Start *******************************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick,  const unsigned memAddr,  const unsigned elem, unsigned loops):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(memAddr),nElem(elem),loopCnt(loops),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /****************************** Start Digitizer*******************************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick,  const unsigned memAddr,  const unsigned elem, unsigned loops,
			 const unsigned deci_Ratio, const double sample_Rate, const double nco_Freq):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(memAddr),nElem(elem),loopCnt(loops),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(sample_Rate),DeciRatio(deci_Ratio),NCOFreq(nco_Freq)
    {
    }
    /****************************** Start Synchronized*******************************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick,  const unsigned AwgAddr,  const unsigned AwgElem, unsigned AwgLoops,
			const unsigned DigAddr,  const unsigned DigElem, unsigned DigLoops ):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(AwgAddr),nElem(AwgElem),loopCnt(AwgLoops),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(DigAddr),nElem2(DigElem),loopCnt2(DigLoops),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /********************************************** Stop ****************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    }
    /********************************************** Enable/Disable generic ****************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick, const BoolS& enable):
      Task(task), Brick(brick), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(enable),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    } 
    /********************************************** Enable/Disable log ****************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task):
      Task(task), Brick(UTL_VOID), Reg(0),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    } 
    /*************************** CPE FLASH Read/Write Commands ***********************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const RFBrickS& brick, unsigned cpeModule,  const unsigned flashCmd, 
                         const unsigned addr, unsigned char * data, const unsigned numDataBytes):
      Task(task), Brick(brick), Reg(cpeModule),Value(flashCmd),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(addr),nElem(numDataBytes),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0), CmemData(data)
    {
    }
     /********************************************** Connect NH AutoCal LB Clock to Port****************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const unsigned portNum):
      Task(task), Brick(UTL_VOID), Reg(portNum),Value(0),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    } 
     /********************************************** Connect NH AutoCal LB Port to Port****************************/
    UTL_RF_NH_IO_STRUCT (UTL_RF_NH_IO_TASK_ENUM task, const unsigned portNum1, const unsigned portNum2):
      Task(task), Brick(UTL_VOID), Reg(portNum1),Value(portNum2),rdData(UTL_VOID),UmemData(NULL),FmemData(NULL),DmemData(NULL),
      startAddr(0),nElem(0),loopCnt(0),chan(0),page(0),DAC(UTL_VOID),
      startAddr2(0),nElem2(0),loopCnt2(0),boolValue(UTL_VOID),SampleRate(0),DeciRatio(0),NCOFreq(0)
    {
    } 
 };

  /************************ UTL_RF_NH_AWG_DIAG_STRUCT **************************************/
  struct UTL_RF_NH_AWG_DIAG_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_NH_AWG_DIAG_TASK_ENUM     Task;
    const RFBrickS&                  Brick;
    const DSPMarkerS&                Marker;
    const BoolS&                     Bool;
    const UnsignedS1D&               Data;

    //Support for ClearMarker
    UTL_RF_NH_AWG_DIAG_STRUCT (UTL_RF_NH_AWG_DIAG_TASK_ENUM task, const RFBrickS& brick, const DSPMarkerS& marker):
      Task(task),Brick(brick),Marker(marker),Bool(UTL_VOID),Data(UTL_VOID)
    {
    }
    //Support for Enable/Disable Marker
    UTL_RF_NH_AWG_DIAG_STRUCT (UTL_RF_NH_AWG_DIAG_TASK_ENUM task, const RFBrickS& brick, const DSPMarkerS& marker, const BoolS& enable):
      Task(task),Brick(brick),Marker(marker),Bool(enable),Data(UTL_VOID)
    {
    }
    //Support for Load Marker
    UTL_RF_NH_AWG_DIAG_STRUCT (UTL_RF_NH_AWG_DIAG_TASK_ENUM task, const RFBrickS& brick, const DSPMarkerS& marker, const UnsignedS1D& data, const BoolS& singleShot):
      Task(task),Brick(brick),Marker(marker),Bool(singleShot),Data(data)
    {
    }
  };
  /******************** UTL_RF_NH_MODULE_STRUCT *****************************/

  struct UTL_RF_NH_MODULE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_NH_MODULE_TASK_ENUM Task;
    const RFBrickS&                  Brick;

    const RFNHSourceFilterS&         SrcFilter;
    const RFNHSourcePathS&           SrcPath;
    const RFNHSrcDsaSelS&            SrcDsa;

    const RFNHSynthPathS             SynthPath;
    UnsignedS&                       UnsignedRetValue;

    const RFNHRecvDsaS&             RecvDsa;
    const RFNHRecvGainS&            RecvGain;
    const RFNHRecvDiscS&            RecvDisc;
    const RFNHRecvFEPathS&          RecvFEPath;
    const RFNHRecvIFFilterS&        RecvIFFilter;

    const UnsignedS                 Port;

    UnsignedS                       UnsignedValue;
    UnsignedS                       UnsignedValue2;
    const RFNHDigPathS&             DigPath;

    const RFNHAwgPathS&             AwgPath;
    const RFNHAwgDacS&              AwgDac;

    const RFNHDigDeviceS&           DigDevice;
    const UnsignedS&                DigDeviceCmdAddr;
    const UnsignedS&                DigDeviceData;
    const UnsignedS&                DigDeviceChan;

    //BOB_DMA    const RFNHDebugS&               TestId;
    const RFNHRecvAdcS&             RecvAdcSel;
    const RFNHSrcAdcS&              SrcAdcSel;
    const RFNHSynthAdcS&            SynthAdcSel;
    const RFNHAwgAdcS&              AwgAdcSel;
    BoolS&                          BoolValue;

    const RFNHDigBBGainS            BBGain;
    const RFNHDigBBImpedanceS       BBz;
    const RFNHDigBBOffsetS          BBOffset;
    unsigned * dmaAddr;
    unsigned dmaLen;
    double doubleValue;
    double doubleValue2;
    FloatS&                         FloatSRead;

    const RFNHAwgModeS&             AwgMode;
    /**************************************Src Syntax***************************/
    //Support for SetNighthawkSrcPath
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHSourcePathS& path):
      Task(task), Brick(brick),
      SrcPath(path),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkSrcFilter
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHSourceFilterS & filter) :
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(filter),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkSrcDsa
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHSrcDsaSelS & sel, const UnsignedS value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(sel),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(value),UnsignedValue2(0),doubleValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    /*****************************Synth syntax******************************************/
    //Support for SetNighthawkSynthPath
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHSynthPathS & path):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(path),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }

    //Support for SetNighthawkSynthSrc
    //Support for SetNighthawkSynthMsr
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick,  UnsignedS pwr,double freq, UnsignedS cp_curr):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(pwr),UnsignedValue2(cp_curr),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(freq),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkSynthDutClk
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick, double freq):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(freq),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }

    //Support for SetNighthawkAwgSampleRate
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick, double freq, UnsignedS InterpolationRatio, BoolS zeroHold ):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(InterpolationRatio),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(freq),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(zeroHold),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }

    //Support for WaitNighthawkDig
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick,  double dblVal, BoolS& to):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(dblVal),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(to),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }

    //Support for WaitNighthawkDig with chan. //Checks for channel triggered
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick,  double dblVal, BoolS& to, const UnsignedS  chan):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(chan),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(dblVal),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(to),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }

    /******************************************************************************/
    /*************************AWG Syntax***************************************/
    //Support for SetNighthawkAwgPath
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHAwgPathS& enb):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(enb),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkAwgDCOutput
    //Support for SetNighthawkAwgOffset
    //Support for SetNighthawkAwgGain
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick, const RFNHAwgDacS& dac, double dblVal):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(dac),
      dmaAddr(0),dmaLen(0),doubleValue(dblVal),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick, const RFNHAwgDacS& dac, const UnsignedS code):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(code),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(dac),
      dmaAddr(0),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkAwgUpconverter
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick, const RFNHAwgDacS& dac, double NCOfreq, double SampleRate):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(dac),
      dmaAddr(0),dmaLen(0),doubleValue(NCOfreq),doubleValue2(SampleRate),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for DumpNighthawkAwgDacRegisters
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    /*******************************************************************************************/
    /*************************************Recv Syntax*******************************************/
    //Support for SetNighthawkRecvPath
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHRecvGainS& gain, const RFNHRecvDiscS& disc, 
			     const RFNHRecvFEPathS& fePath, const RFNHRecvIFFilterS& filter, UnsignedS port): 
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(gain),RecvDisc(disc),RecvFEPath(fePath),RecvIFFilter(filter),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkRecvDsa
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHRecvDsaS& sel , const UnsignedS port, UnsignedS& value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(sel),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(value),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    /**************************************Dig Syntax*******************************************/
    //Support for ConnectNighthawkDig syntax
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHDigPathS& path, const UnsignedS& port):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(path),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for NighthawkDigBB syntax
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHDigBBGainS gain, const RFNHDigBBImpedanceS z,const RFNHDigBBOffsetS off,  const UnsignedS& port):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(gain),BBz(z),BBOffset(off),FloatSRead(UTL_VOID)
    {
    }
    //Support for ConnectNighthawkDigIF syntax
    //Support for ConnectNighthawkDigCalIF syntax
    //Support for SetNighthawkSynthDutDsa
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const UnsignedS port):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(port),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for ConnectNighthawkDigCalBBOff syntax
    //Support for ConnectNighthawkDigCalBBGainImpedance
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHDigBBGainS gain, const  RFNHDigBBImpedanceS z,const UnsignedS port):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(gain),BBz(z),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for ConnectNighthawkDigCalBBOff syntax with offset control
    //Support for ConnectNighthawkDigCalBBGainImpedance with offset control
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHDigBBGainS gain, const  RFNHDigBBImpedanceS z, 
			     const UnsignedS port, const RFNHDigBBOffsetS off):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(gain),BBz(z),BBOffset(off),FloatSRead(UTL_VOID)
    {
    }
    //Support for ConnectNighthawkDigCalBBGain syntax
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  const RFNHDigBBGainS gain, const UnsignedS port):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),DigDeviceChan(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(gain),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkDigCalDac
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHDigDeviceS& device, const UnsignedS& chan, const UnsignedS& data ):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(UTL_VOID),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(device),DigDeviceCmdAddr(UTL_VOID),DigDeviceData(data),DigDeviceChan(chan),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkDigAdcReg
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, 
			     const UnsignedS& adcChan, const UnsignedS& addr, const UnsignedS& data ):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(adcChan), DigDeviceCmdAddr(addr),DigDeviceData(data),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for SetNighthawkAwgMode
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHAwgModeS& mode):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(NULL),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(mode),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
#ifdef BOB_DMA
    //Support for WriteNighthawkAwgMemory &  SetNighthawkModule(debug)
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick,const RFNHDebugS& test,  unsigned * dmData ,unsigned nelem):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(0),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),TestId(test),AwgDac(UTL_VOID),
      dmaAddr(dmData),dmaLen(nelem), 
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
#endif
    /****************************************read/write register syntax******************************/
    //Support for WriteNighthawkReg 
    //            SetNighthawkCpeMux
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick,  unsigned regNum ,unsigned value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(regNum),UnsignedValue2(value),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0), 
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for ReadNighthawkReg 
    //            GetNighthawkCpeMux
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick,  unsigned regNum ,UnsignedS& value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(value),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(regNum),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0), 
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for IsNighthawkCpePresent
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick,  unsigned moduleNum, BoolS& cpePresent):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(moduleNum),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0), 
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(cpePresent),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for IsNighthawkCPIn
    UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,BoolS& CPIn):
      Task(task), Brick(UTL_VOID),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(UTL_VOID),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(UTL_VOID),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0), 
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(CPIn),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    /******************************ADC Recieve all modules***********************************/
    //Support for GetNighthawkRecvAdc
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick, const RFNHRecvAdcS& sel,  const UnsignedS port, UnsignedS average, UnsignedS& value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(value),Port(port),SynthPath(UTL_VOID),
      UnsignedValue(average),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(sel),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for GetNighthawkSrcAdc
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHSrcAdcS& sel,  UnsignedS average, UnsignedS& value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(value),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(average),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(sel),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for GetNighthawkSynthAdc
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHSynthAdcS& sel,  UnsignedS average, UnsignedS& value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(value),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(average),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(sel),AwgAdcSel(UTL_VOID),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }
    //Support for GetNighthawkAwgAdc
     UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task, const RFBrickS& brick, const RFNHAwgAdcS& sel,  UnsignedS average, UnsignedS& value):
      Task(task), Brick(brick),
      SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
      RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
      UnsignedRetValue(value),Port(0),SynthPath(UTL_VOID),
      UnsignedValue(average),UnsignedValue2(0),
      DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
      dmaAddr(0),dmaLen(0),doubleValue(0),doubleValue2(0),
      RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(sel),
      DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
      BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(UTL_VOID)
    {
    }


    //Support for GetNighthawkBBGainCalFactor
        UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick, const UnsignedS port, unsigned impedance, unsigned range, FloatS& gain):

           Task(task), Brick(brick),
           SrcPath(UTL_VOID),SrcFilter(UTL_VOID),SrcDsa(UTL_VOID),
           RecvDsa(UTL_VOID),RecvGain(UTL_VOID),RecvDisc(UTL_VOID),RecvFEPath(UTL_VOID),RecvIFFilter(UTL_VOID),
           UnsignedRetValue(UTL_VOID),Port(port),SynthPath(UTL_VOID),
           UnsignedValue(0),UnsignedValue2(0),
           DigPath(UTL_VOID),AwgPath(UTL_VOID),AwgDac(UTL_VOID),
           dmaAddr(0),dmaLen(0),doubleValue(impedance),doubleValue2(range),
           RecvAdcSel(UTL_VOID),SrcAdcSel(UTL_VOID),SynthAdcSel(UTL_VOID),AwgAdcSel(UTL_VOID),
           DigDevice(UTL_VOID),DigDeviceChan(UTL_VOID), DigDeviceCmdAddr(UTL_VOID),DigDeviceData(UTL_VOID),BoolValue(UTL_VOID),AwgMode(UTL_VOID),
           BBGain(UTL_VOID),BBz(UTL_VOID),BBOffset(UTL_VOID),FloatSRead(gain)
    {
    }
 };
#ifdef BOB_DMA
  struct UTL_RF_NH_DMA_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_NH_MODULE_TASK_ENUM Task;
    const RFBrickS&                 Brick;
    const RFNHDebugS&               TestId;
    unsigned int *              dmaData;
    UTL_RF_NH_DMA_STRUCT (UTL_RF_NH_MODULE_TASK_ENUM task,  const RFBrickS& brick,const RFNHDebugS& test,  unsigned * dmData/*, const  unsigned nelem*/):
      Task(task), Brick(brick),TestId(test), dmaData(dmData)
    {
    }
  };
#endif
  struct UTL_RF_NH_UTIL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_RF_NH_UTIL_TASK_ENUM  Task;
    FloatS&                   Temp1;
    FloatS&                   Temp2;
    FloatS&                   Temp3;
    FloatS&                   Temp4;
	const RFBrickS&          Brick;
	StringS&                  CpinRev;
  	UnsignedS&				  CalStorageSize;
	StringS&                  NHrev;
	StringS&                  PN;
	StringS&                  Serial;
	FloatS1D&                 Results;
    const StringS&           fileName;
    const UnsignedS&         Module;

    UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, FloatS& temp1,  FloatS& temp2) :
      Task(task), Brick(brick), Temp1(temp1), Temp2(temp2), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID), CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), fileName(UTL_VOID), Module(UTL_VOID) {}
    UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, FloatS& temp1,  FloatS& temp2,  FloatS& temp3,  FloatS& temp4, const UnsignedS& module) :
      Task(task), Brick(brick), Temp1(temp1), Temp2(temp2), Temp3(temp3), Temp4(temp4), CpinRev(UTL_VOID), CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), fileName(UTL_VOID), Module(module) {}
	UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, StringS& cpinRev) :
      Task(task), Brick(brick), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(cpinRev) , CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), fileName(UTL_VOID), Module(UTL_VOID){}
	UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, UnsignedS& calSize) :
      Task(task), Brick(brick), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(calSize), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), fileName(UTL_VOID), Module(UTL_VOID){}
    UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, StringS& PN, StringS& Serial, StringS& NHrev, const UnsignedS& module) :
      Task(task), Brick(brick), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(UTL_VOID), 
	  NHrev(NHrev), PN(PN), Serial(Serial), Results(UTL_VOID), fileName(UTL_VOID), Module(module){}
    UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, StringS& PN, StringS& Serial, StringS& NHrev) :
      Task(task), Brick(brick), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(UTL_VOID), 
	  NHrev(NHrev), PN(PN), Serial(Serial), Results(UTL_VOID), fileName(UTL_VOID), Module(UTL_VOID){}
	UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, FloatS1D& Results) :
      Task(task), Brick(brick), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(Results), fileName(UTL_VOID), Module(UTL_VOID){}
  	UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, const StringS& fileName) :
      Task(task), Brick(brick), fileName(fileName), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), Module(UTL_VOID){}
  	UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, const UnsignedS& module, const StringS& fileName) :
      Task(task), Brick(brick), fileName(fileName), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), Module(module){}
  	UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick) :
      Task(task), Brick(brick), fileName(UTL_VOID), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), Module(UTL_VOID){}
  	UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_UTIL_TASK_ENUM task, const RFBrickS& brick, const UnsignedS& module) :
      Task(task), Brick(brick), fileName(UTL_VOID), Temp1(UTL_VOID), Temp2(UTL_VOID), Temp3(UTL_VOID), Temp4(UTL_VOID), CpinRev(UTL_VOID) , CalStorageSize(UTL_VOID), 
	  NHrev(UTL_VOID), PN(UTL_VOID), Serial(UTL_VOID), Results(UTL_VOID), Module(module){}
  };




}







/// @endcond





