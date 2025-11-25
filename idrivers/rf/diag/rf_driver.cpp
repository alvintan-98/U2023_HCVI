/*************************************************************************\
* (c) Copyright 2009-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-11-13 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"
#include "rf_driver.h"
#include "../../dsp/apps/dsp_driver.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver pointer
extern RF_DRIVER* RFDriver;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// property manager pointer
UTL_PROPERTY_MANAGER* RFPropertyManager = NULL;

// dsp property manager pointer
UTL_PROPERTY_MANAGER* DSPPropertyManager = NULL;

// generic SYSTEM driver property manager object pointer
UTL_PROPERTY_MANAGER* SYSTEMPropertyManager;

// waveform manager pointer
UTL_WAVEFORM_MANAGER* WaveformManager = NULL; // DSP
UTL_RF_WAVEFORM_MANAGER *RFWaveformManager = NULL; // RF

// delay manager pointer
UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

// setup manager pointer
UTL_RF_SETUP_MANAGER* RFSetupManager = NULL;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_DRIVER::Initialize() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
  // register atomic properties
  RegisterPropertyName (UTL_RF_PR_AVERAGES,                       "Number of Averages",               "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_AVERAGE_MODE,                   "Average Mode",                     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_BIN,                            "Bin",                              "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_CARRIER,                        "Carrier Frequency",                "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_CONNECTION,                     "Connection",                       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_CONVERTER_RATE,                 "Converter Rate",                   "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DECIMATION_RATIO,               "Decimation Ratio",                 "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
	RegisterPropertyName (UTL_RF_PR_DECIMATION_RATIO_READ,          "Decimation Ratio Read",            "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_DIG_FILTER_FREQUENCY,           "Digitizer Filter Frequency",       "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DIG_IF_FREQUENCY,               "Digitizer IF Frequency",           "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DIG_LO_FREQUENCY,               "Digitizer LO Frequency",           "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DIG_MODE,                       "Digitizer Mode",                   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_DIPLEXER_FREQUENCY,             "Diplexer Frequency",               "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DOWN_CONVERSION,                "Down Conversion",                  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
	RegisterPropertyName (UTL_RF_PR_DOWN_CONVERSION_READ,           "Down Conversion Read",             "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
  RegisterPropertyName (UTL_RF_PR_DUT_GAIN,                       "DUT Gain",                         "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_FILTER_FREQUENCY,               "Filter Frequency",                 "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_FILTER_TYPE,                    "Filter Type",                      "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_FIR_FILTER,                     "FIR Filter",                       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
	RegisterPropertyName (UTL_RF_PR_FIR_FILTER_COPY,                "FIR Filter",                       "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (UTL_RF_PR_FIR_FILTER_SCALE,              "FIR Filter Scale",                "dBm",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_FIR_FILTER_LOADED,               "FIR Filter Loaded",                "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
  RegisterPropertyName (UTL_RF_PR_FREQUENCY_TONE_1,               "Frequency 1st Tone",               "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_FREQUENCY_TONE_2,               "Frequency 2nd Tone",               "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);  
  RegisterPropertyName (UTL_RF_PR_DSA1_TONE_1,                    "DSA1  1st Tone",                   "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DSA1_TONE_2,                    "DSA1 2nd Tone",                    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DSA2_TONE_1,                    "DSA2 1st Tone",                    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DSA2_TONE_2,                    "DSA2 2nd Tone",                    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DSA3_TONE_1,                    "DSA3 1st Tone",                    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DSA3_TONE_2,                    "DSA3 2nd Tone",                    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_FREQUENCY_TYPE,                 "Frequency Type",                   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_GENERATOR_ID_TONE_1,            "Generator ID 1st Tone",            "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_GENERATOR_ID_TONE_2,            "Generator ID 2nd Tone",            "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_GENERATOR_LEVEL_TONE_1,         "Generator Level 1st Tone",         "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_GENERATOR_LEVEL_TONE_2,         "Generator Level 2nd Tone",         "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_HARMONIC,                       "Harmonics",                        "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_DSA_GAIN,                    "IF DSA Gain",                      "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_DSA_GAIN_HI,                 "IF Gain DSA High",                 "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_DSA_GAIN_LO,                 "IF Gain DSA High",                 "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_IF_FREQUENCY,                   "IF Frequency",                     "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_GAIN,                        "IF Gain",                          "dB",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_IF_GAIN_HI,                     "IF Gain High",                     "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_GAIN_LO,                     "IF Gain Low",                      "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_DET_TO_DIG_SLOPE,            "IF Detector to Dig Slope",         "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_DET_TO_DIG_OFFSET,           "IF Detector to Dig Offset",        "dB",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_IF_RESPONSE,                    "IF Response",                      "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_RESPONSE_HI,                 "IF Response High",                 "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (UTL_RF_PR_IF_RESPONSE_LO,                 "IF Response Low",                  "dB",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_INVALID_MEASURE_VALUE,          "Invalid Measure Value",            "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_LEVEL_TONE_1,                   "Level 1st Tone",                   "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_POWER_LEVEL);
  RegisterPropertyName (UTL_RF_PR_LEVEL_TONE_2,                   "Level 2nd Tone",                   "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_POWER_LEVEL);
  RegisterPropertyName (UTL_RF_PR_MEASURE_LO_FREQUENCY,           "Measure LO Frequency Setup",       "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_LO_FREQUENCY,                   "LO Frequency",                     "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_LO_OFFSET,                      "LO Offset",                        "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_LOOPS,                          "Number of Loops",                  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_LOW_SAMPLING,                   "Low Sampling",                     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
  RegisterPropertyName (UTL_RF_PR_MEASURE_FREQUENCY,              "Measure Frequency",                "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_MEASURE_FREQUENCY_STEP,         "Measure Frequency Step",           "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_MEASURE_LEVEL,                  "Measure Level",                    "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_MEASURE_LEVEL_OFFSET,           "Measure Level Offset",             "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_MEASURE_MODE,                   "Measure Mode",                     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
	RegisterPropertyName (UTL_RF_PR_MEASURE_PERFORMANCE,            "Measure Performance",              "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_MODULATION,                     "Modulation",                       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
  RegisterPropertyName (UTL_RF_PR_NOISE_POWER_COLD,               "Noise Power Cold",                 "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_NOISE_POWER_HOT,                "Noise Power Hot",                  "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_NOISE_SOURCE,                   "Noise Source",                     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_NOISE_SOURCE_CONNECTION,        "Noise Source Connection",          "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_NOISE_SOURCE_FREQUENCY,         "Noise Source Frequency",           "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_NOMINAL_CAL_FACTOR,             "Nominal Cal Factor",               "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_OCCUPIED_BANDWIDTH,             "Occupied Bandwidth",               "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_PATH_MODE,                      "Path Mode",                        "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_POWER,                          "Power",                            "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_PRECISION,                      "Digitizer Precision",              "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_QUIET_MODE,                     "Quiet Mode",                       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_S);
  RegisterPropertyName (UTL_RF_PR_RECEIVE_PATH,                   "Receive Path",                     "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
	RegisterPropertyName (UTL_RF_PR_RECEIVE_PATH_FILTER,            "Receive Path (with filter)",       "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
	RegisterPropertyName (UTL_RF_PR_RECEIVE_PATH_NO_FILTER,         "Receive Path (without filter)",    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_RESOLUTION_BANDWIDTH,           "Resolution Bandwidth",             "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_RF_GAIN,                        "RF Gain",                          "dB",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_RF_CALFACTOR,                   "RF Calfactor",                     "dB",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_RECV_RX_DSA_WRITE,              "Measure RXDSA Write",              "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_SAMPLE_RATE,                    "Sample Rate",                      "Hz",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_SAMPLES,                        "Number of Samples",                "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_SAMPLING_MODE,                  "AWG Sampling Mode",                "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_SEQUENCE_MODE,                  "Sequence Mode",                    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_SEQUENCER_JUMP,                 "Sequencer Jump",                   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
  RegisterPropertyName (UTL_RF_PR_SLICE_SAMPLES,                  "Number of Slice Samples",          "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_LEVEL_OFFSET,            "Source Level Offset",              "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_PATH,                    "Source Path",                      "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_PERFORMANCE,             "Source Performance",               "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_SOURCE_PAPR_TONE_1,             "Source Waveform PaPR 1st tone",    "dB",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_PAPR_TONE_2,             "Source Waveform PaPR 2nd tone",    "dB",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_LEVEL_RANGE_MIN,         "Source Level Range Min",           "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_LEVEL_RANGE_MAX,         "Source Level Range Max",           "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_SYNC_MODE,                      "Sync Mode",                        "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
	RegisterPropertyName (UTL_RF_PR_UNDERSAMPLING_FACTOR,           "Undersampling Factor",             "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_VECTOR_WAIT,                    "2 Port Vector Wait Time",          "s",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_VECTOR_DIRECTION,               "Vector Measure Direction",         "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_VECTOR_RATIO_AVERAGES,          "Number of Vector Ratio Averages",  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName (UTL_RF_PR_IF_OUTPUT,                      "IF Output",                        "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_IF_OUTPUT_PATH,                 "IF Output Path",                   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_LOG_AMP,                        "Log Amp",                        "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES,      "List of Measured Swept Frequencies",  "Hz", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S1D);
  RegisterPropertyName (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS,      "Number of requested user frequencies in Swept",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_S);
  RegisterPropertyName (UTL_RF_PR_PHASE_NOISE_OPTIMIZATION,       "Set Phase Noise Optimization Mode","",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_ALC_MODE_TONE_1,         "Automatic Level Control Mode 1st Tone", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_ALC_MODE_TONE_2,         "Automatic Level Control Mode 2nd Tone", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);  

  // register setup properties
  RegisterPropertyName (UTL_RF_PR_DIG_MEASURE_SETUP,              "Digital Measurement Setup",        "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_ENVELOPE_POWER,                 "Envelope Power",                   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_GENERATOR_COMMAND,              "Generator Command",                "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_HARMONICS_MEASURE_SETUP,        "Harmonics Measurement Setup",      "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_INITIALIZE,                     "Initialize",                       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC);
  RegisterPropertyName (UTL_RF_PR_MEASURE_SETUP,                  "Standard Measurement Setup",       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_MEASURE_START,                  "Measure Start",                    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_NOISE_MEASURE_SETUP,            "Noise Measurement Setup",          "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_NOISE_MODE,                     "Noise Measurement Mode",           "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_PREPARE,                        "Prepare",                          "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC);
  RegisterPropertyName (UTL_RF_PR_READ_SETUP,                     "Read Setup",                       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_START,                          "Start",                            "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_SETUP,                          "Setup",                            "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_S);
  RegisterPropertyName (UTL_RF_PR_SOURCE_NOISE_SETUP,             "Source Noise",                     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_SOURCE_SETUP,                   "Source",                           "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_TERMINATION,                    "Terminate",                        "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_USER_MEASURE_SETUP,             "User Measurement Setup",           "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP,     "1 Port Vector Measurement Setup",  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,     "2 Port Vector Measurement Setup",  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP,      "1 Port Swept Measurement Setup",   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP,      "2 Port Swept Measurement Setup",   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
	RegisterPropertyName (UTL_RF_PR_WAVEFORM_LOAD,                  "Waveform Load",                    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_IF_OUTPUT_SETUP,                "IF Output Setup",                  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_LOG_AMP_SETUP,                  "Log Amp Setup",                    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_MEASURE_GAIN,                	  "RF and IF Gain Setup",             "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML); 
  RegisterPropertyName (UTL_RF_PR_DUT_CLK_SETUP,                  "Set Source Dut Clock",             "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

  // register read properties
  RegisterPropertyName (UTL_RF_PR_ENVELOPE_POWER_READ,            "Envelope Power Read",              "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_FREQUENCY_DOMAIN_READ,          "Frequency Domain Read",            "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA,     "Frequency Domain Read Data",       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_HARMONICS_MEASURE_READ,         "Harmonics Measure Read",           "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_HARMONICS_MEASURE_READ_DATA,    "Harmonics Measure Read Data",      "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_MEASURE_READ,                   "Measure Read",                     "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_NOISE_MEASURE_READ,             "Noise Measure Read",               "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_TIME_DOMAIN_READ,               "Time Domain Read",                 "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_INTEGER_TIME_DOMAIN_READ,       "Time Domain Read Integer",         "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_PM2D);
  RegisterPropertyName (UTL_RF_PR_TIME_DOMAIN_READ_DATA,          "Time Domain Read Data",            "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_TIMEDOMAIN_TO_DATABUFF,         "Time Domain DataBuff Read",        "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_USER_MEASURE_READ,              "User Measure Read",                "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_USER_MEASURE_READ_DATA,         "User Measure Read Data",           "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_VECTOR_1PORT_MEASURE_READ,      "1 Port Vector Measure Read",       "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_VECTOR_2PORT_MEASURE_READ,      "2 Port Vector Measure Read",       "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_VECTOR_MEASURE_READ_DATA,       "Vector Measure Read Data",         "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,       "1 Port Swept Measure Read",        "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_SWEPT_2PORT_MEASURE_READ,       "2 Port Swept Measure Read",        "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_SWEPT_MEASURE_READ_DATA,        "Swept Measure Read Data",          "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_READ_TEMPERATURE,               "Temperature Read",                 "C",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

  // register autocal loadboard properties
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_CLOSE,                  "Auto Cal Close",                   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_CONNECT,                "Auto Cal Connect",                 "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_CONNECT_MODE,           "Auto Cal Connect Mode",            "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA,      "Auto Cal Factors Read Data",       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER, "Auto Cal External Source Freq and Power", "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_FACTORS_READ,           "Auto Cal Factors Read",            "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_NOISE,                  "Auto Cal Noise",                   "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF, "Auto Cal External Source On/Off",  "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_OPEN,                   "Auto Cal Open",                    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_POWER_READ_DATA,        "Auto Cal Power Read Data",         "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_POWER_READ,             "Auto Cal Power Read",              "dBm",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_RELAY_COUNT,            "Auto Cal Relay Count",             "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_S1D);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_SERIAL,                 "Auto Cal Serial",                  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_S);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_TYPE,                   "Auto Cal Type",                    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_FILEINFO,               "Auto Cal Print File Info",         "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_S);
  RegisterPropertyName (UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS,      "Zero Auto Cal Power Meters",       "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC);  

   // register cal read properties
  RegisterPropertyName (UTL_RF_PR_READ_CALFACTORS,                "Read Calfactors",                  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_READ_IF_CALFACTORS,             "Read IF Calfactors",               "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_READ_NOISE_CALFACTORS,          "Read Noise Calfactors",            "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS,   "Read Vector 1 Port Calfactors",    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS,   "Read Vector 2 Port Calfactors",    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS,    "Read Swept 1 Port Calfactors",     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS,    "Read Swept 2 Port Calfactors",     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_READ_RF_CALFACTORS,             "Read RF Calfactors",               "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
   
  // cal file manipulation
  RegisterPropertyName (UTL_RF_PR_MODIFY_CAL_FILE,                "Modify Cal File",                  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  RegisterPropertyName (UTL_RF_PR_SET_USERCAL,                "Set User Cal File",                  "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  
  // DCV Dispatcher
  RegisterPropertyName (UTL_RF_PR_DCV_DISPATCH,                   "3rd party diag dispatch for RF",   "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

  // For Nighthawk
  RegisterPropertyName (UTL_RF_PR_NH_SRC_DSA_ONE,                 "NH Src DSA #1     ",              "dB",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_NH_SRC_DSA_TWO,                 "NH Src DSA #2     ",              "dB",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_NH_RECV_SRC_DSA,                "NH Src DSA OUT    ",              "dB",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_RECV_RX_DSA,                    "Src DSA RX        ",              "dB",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_RECV_IF_DSA,                    "Src DSA IF        ",              "dB",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_DRIVER,                         "Driver Control"     ,               "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  RegisterPropertyName (UTL_RF_PR_DSP_CALFACTOR_DATA,             "Get AWG/DSP Calfactors",           "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  RegisterPropertyName (UTL_RF_PR_TO_DSP_GAIN_OFFSET,            "Send Gain and offset to Driver",    "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_SOURCE_FILTER_FREQUENCY,        "Source Filter Frequency",          "Hz",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_RF_AWG_EXTERNAL,                "Internal/External AWG",             "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_S);
  
  RegisterPropertyName (UTL_RF_PR_EXTRN_DSP_DOWRITE, "External DSP command with UTL_TOKENNEST", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_EXTRN_DSP_DOREAD,  "External DSP read into UTL_TOKENNEST",    "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_EXTRN_DSP_READM1D, "External DSP result read M1D",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_EXTRN_DSP_READM2D, "External DSP result read M2D",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);

  RegisterPropertyName (UTL_RF_PR_OVERLAY_CONTROL, "Overlay control to underlying driver",  "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_MODULATION_CAL_MODE, "Set Cal Mode",                         "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
  RegisterPropertyName (UTL_RF_PR_DIGITIZER_LO_FREQUENCY, "Digitizer LO Frequency", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName (UTL_RF_PR_WIDEBAND_IQ_MODE_WRITE, "Set Wideband IQ mode", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_S);
  RegisterPropertyName (UTL_RF_PR_WIDEBAND_IQ_MODE_READ, "Read Wideband IQ mode", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_S);
  
  RegisterPropertyName (UTL_RF_PR_SETUP_CACHEDATA, "Setup Rf CacheData", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (UTL_RF_PR_SETUP_INIT,  "Setup Rf Initialization", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRING_S);


  RegisterPropertyName (UTL_RF_PR_WAIT,                         "RF Wait"     ,               "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  
  RegisterPropertyName (UTL_RF_PR_ATTEN_USER_DSA, "User DSA Attenuation", "dB", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  
  // get waveform manager pointer
  WaveformManager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  RFWaveformManager = UTL_RF_WAVEFORM_MANAGER::GetInstance();

  // get setup manager pointer
  RFSetupManager = UTL_RF_SETUP_MANAGER::GetRFSetupManager();

  // get property manager pointer
  RFPropertyManager = GetPropertyManager();

  // get DSP property manager pointer
  DSPPropertyManager =  UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");

  // get SYSTEM property manager pointer
  SYSTEMPropertyManager =  UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("system");
}

