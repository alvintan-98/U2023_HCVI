//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_properties.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-03-15 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "support_lib/rf/rf_properties.h"


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RAVEN
{
  // classless properties
  extern UTL_PROPERTY_UNSIGNED_PM1D*                 RAVENBin;
  extern UTL_PROPERTY_UNSIGNED_PM1D*                 RAVENDecimationRatioRead;
  extern UTL_PROPERTY_BOOL_PM1D*                     RAVENDownConversion;
  extern UTL_PROPERTY_BOOL_PM1D*                     RAVENDownConversionRead;
  extern UTL_PROPERTY_BOOL_PM1D*                     RAVENFIRFilter;
  extern UTL_PROPERTY_BOOL_PM1D*                     RAVENFIRFilterCopy;
  extern UTL_PROPERTY_FLOAT_PM1D*                    RAVENIFDSAGain;
  extern UTL_PROPERTY_BOOL_PM1D*                     RAVENLowSampling;
  extern UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>* RAVENNominalCalFactor;
  extern UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*        RAVENReceivePathFilter;
  extern UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*        RAVENReceivePathNoFilter;
  extern UTL_PROPERTY_UNSIGNED_PM1D*                 RAVENUndersamplingFactor;

  // property pointers for cache
  extern UTL_RAVEN_PR_AVERAGE_MODE*                  RAVENAverageMode;
  extern UTL_RAVEN_PR_AVERAGES*                      RAVENAverages;
  extern UTL_RAVEN_PR_CARRIER*                       RAVENCarrier;
  extern UTL_RAVEN_PR_CONNECTION*                    RAVENConnection;
  extern UTL_RAVEN_PR_CONVERTER_RATE*                RAVENConverterRate;
  extern UTL_RAVEN_PR_DECIMATION_RATIO*              RAVENDecimationRatio;
  extern UTL_RAVEN_PR_DIG_FILTER_FREQUENCY*          RAVENDigFilterFrequency;
  extern UTL_RAVEN_PR_DIG_IF_FREQUENCY*              RAVENDigIFFrequency;
  extern UTL_RAVEN_PR_DIG_LO_FREQUENCY*              RAVENDigLOFrequency;
  extern UTL_RAVEN_PR_DIG_MEASURE_SETUP*             RAVENDigMeasureSetup;
  extern UTL_RAVEN_PR_DUT_GAIN*                      RAVENDUTGain;
  extern UTL_RAVEN_PR_FILTER_FREQUENCY*              RAVENFilterFrequency;
  extern UTL_RAVEN_PR_FILTER_TYPE*                   RAVENFilterType;
  extern UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ*         RAVENFrequencyDomainRead;
  extern UTL_RAVEN_PR_FREQUENCY_TONE_1*              RAVENFrequencyTone1;
  extern UTL_RAVEN_PR_FREQUENCY_TYPE*                RAVENFrequencyType;
  extern UTL_RAVEN_PR_GENERATOR_ID_TONE_1*           RAVENGenIDTone1;
  extern UTL_RAVEN_PR_GENERATOR_LEVEL_TONE_1*        RAVENGenLevelTone1;
  extern UTL_RAVEN_PR_IF_DET_TO_DIG_SLOPE*           RAVENIFDetSlope;
  extern UTL_RAVEN_PR_IF_DET_TO_DIG_OFFSET*          RAVENIFDetOffset;
  extern UTL_RAVEN_PR_IF_FREQUENCY*                  RAVENIFFrequency;
  extern UTL_RAVEN_PR_IF_GAIN*                       RAVENIFGain;
  extern UTL_RAVEN_PR_IF_OUTPUT*                     RAVENIFOutput;
  extern UTL_RAVEN_PR_IF_OUTPUT_PATH*                RAVENIFOutputPath;
  extern UTL_RAVEN_PR_IF_RESPONSE*                   RAVENIFResponse;
  extern UTL_RAVEN_PR_INITIALIZE*                    RAVENInitialize;
  extern UTL_RAVEN_PR_INVALID_MEASURE_VALUE*         RAVENInvalidMeasureValue;
  extern UTL_RAVEN_PR_LEVEL_TONE_1*                  RAVENLevelTone1;
  extern UTL_RAVEN_PR_LO_FREQUENCY*                  RAVENLOFrequency;
  extern UTL_RAVEN_PR_LO_OFFSET*                     RAVENLOOffset;
  extern UTL_RAVEN_PR_LOOPS*                         RAVENLoops;
  extern UTL_RAVEN_PR_MEASURE_FREQUENCY*             RAVENMeasureFrequency;
  extern UTL_RAVEN_PR_MEASURE_LEVEL*                 RAVENMeasureLevel;
  extern UTL_RAVEN_PR_MEASURE_LEVEL_OFFSET*          RAVENMeasureLevelOffset;
  extern UTL_RAVEN_PR_MEASURE_LO_FREQUENCY*          RAVENMeasureLOFrequency;
  extern UTL_RAVEN_PR_MEASURE_MODE*                  RAVENMeasureMode;
  extern UTL_RAVEN_PR_MEASURE_PERFORMANCE*           RAVENMeasurePerformance;
  extern UTL_RAVEN_PR_MEASURE_SETUP*                 RAVENMeasureSetup;
  extern UTL_RAVEN_PR_MEASURE_START*                 RAVENMeasureStart;
  extern UTL_RAVEN_PR_MODULATION*                    RAVENModulation;
  extern UTL_RAVEN_PR_NOISE_MEASURE_SETUP*           RAVENNoiseMeasureSetup;
  extern UTL_RAVEN_PR_NOISE_POWER_COLD*              RAVENNoisePowerCold;
  extern UTL_RAVEN_PR_NOISE_POWER_HOT*               RAVENNoisePowerHot;
  extern UTL_RAVEN_PR_NOISE_SOURCE*                  RAVENNoiseSource;
  extern UTL_RAVEN_PR_NOISE_SOURCE_CONNECTION*       RAVENNoiseSourceConnection;
  extern UTL_RAVEN_PR_NOISE_SOURCE_FREQUENCY*        RAVENNoiseSourceFrequency;
  extern UTL_RAVEN_PR_OCCUPIED_BANDWIDTH*            RAVENOccupiedBandwidth;
  extern UTL_RAVEN_PR_PATH_MODE*                     RAVENPathMode;
  extern UTL_RAVEN_PR_POWER*                         RAVENPower;
  extern UTL_RAVEN_PR_PRECISION*                     RAVENPrecision;
  extern UTL_RAVEN_PR_QUIET_MODE*                    RAVENQuietMode;
  extern UTL_RAVEN_PR_READ_CALFACTORS*               RAVENReadCalFactors;
  extern UTL_RAVEN_PR_RECEIVE_PATH*                  RAVENReceivePath;
  extern UTL_RAVEN_PR_RESOLUTION_BANDWIDTH*          RAVENResolutionBandwidth;
  extern UTL_RAVEN_PR_RF_CALFACTOR*                  RAVENRFCalfactor;
  extern UTL_RAVEN_PR_RF_GAIN*                       RAVENRFGain;
  extern UTL_RAVEN_PR_SAMPLE_RATE*                   RAVENSampleRate;
  extern UTL_RAVEN_PR_SAMPLES*                       RAVENSamples;
  extern UTL_RAVEN_PR_SEQUENCE_MODE*                 RAVENSequenceMode;
  extern UTL_RAVEN_PR_SET_USERCAL*                   RAVENSetUserCal;
  extern UTL_RAVEN_PR_READ_SETUP*                    RAVENReadSetup;
  extern UTL_RAVEN_PR_SLICE_SAMPLES*                 RAVENSliceSamples;
  extern UTL_RAVEN_PR_SOURCE_LEVEL_OFFSET*           RAVENSourceLevelOffset;
  extern UTL_RAVEN_PR_SOURCE_NOISE_SETUP*            RAVENSourceNoiseSetup;
  extern UTL_RAVEN_PR_SOURCE_PATH*                   RAVENSourcePath;
  extern UTL_RAVEN_PR_SOURCE_PERFORMANCE*            RAVENSourcePerformance;
  extern UTL_RAVEN_PR_SOURCE_SETUP*                  RAVENSourceSetup;
  extern UTL_RAVEN_PR_SYNC_MODE*                     RAVENSyncMode;
  extern UTL_RAVEN_PR_TERMINATION*                   RAVENTermination;
  extern UTL_RAVEN_PR_TIME_DOMAIN_READ*              RAVENTimeDomainRead;
  extern UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET*            RAVENToDSPGainOffset;
  extern UTL_RAVEN_PR_USER_MEASURE_SETUP*            RAVENUserMeasureSetup;
  extern UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP*    RAVENVector1PortMeasureSetup;
  extern UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP*    RAVENVector2PortMeasureSetup;
  extern UTL_RAVEN_PR_VECTOR_WAIT*                   RAVENVectorWait;
  extern UTL_RAVEN_PR_VECTOR_RATIO_AVERAGES*         RAVENVectorRatioAverages;
}
