//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_properties.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-03-15 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_PROPERTIES_H
#define RF32_PROPERTIES_H

#include "rf32.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// property pointers for cache
extern UTL_RF32_PR_AVERAGE_MODE*                RF32AverageMode;
extern UTL_RF32_PR_AVERAGES*                    RF32Averages;
extern UTL_RF32_PR_BIN*                         RF32Bin;
extern UTL_RF32_PR_CARRIER*                     RF32Carrier;
extern UTL_RF32_PR_CONNECTION*                  RF32Connection;
extern UTL_RF32_PR_CONVERTER_RATE*              RF32ConverterRate;
extern UTL_RF32_PR_DECIMATION_RATIO*            RF32DecimationRatio;
extern UTL_PROPERTY_UNSIGNED_PM1D*              RF32DecimationRatioRead;
extern UTL_RF32_PR_DIG_FILTER_FREQUENCY*        RF32DigFilterFrequency;
extern UTL_RF32_PR_DIG_IF_FREQUENCY*            RF32DigIFFrequency;
extern UTL_RF32_PR_DIG_LO_FREQUENCY*            RF32DigLOFrequency;
extern UTL_RF32_PR_DIG_MEASURE_SETUP*           RF32DigMeasureSetup;
extern UTL_RF32_PR_DIPLEXER_FREQUENCY*          RF32DiplexerFrequency;
extern UTL_RF32_PR_DUT_GAIN*                    RF32DUTGain;
extern UTL_RF32_PR_DOWN_CONVERSION*             RF32DownConversion;
extern UTL_PROPERTY_BOOL_PM1D*                  RF32DownConversionRead;
extern UTL_RF32_PR_FILTER_FREQUENCY*            RF32FilterFrequency;
extern UTL_RF32_PR_FILTER_TYPE*                 RF32FilterType;
extern UTL_PROPERTY_BOOL_PM1D*                  RF32FIRFilter;
extern UTL_PROPERTY_BOOL_PM1D*                  RF32FIRFilterCopy;
extern UTL_RF32_PR_FREQUENCY_DOMAIN_READ*       RF32FrequencyDomainRead;
extern UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA*  RF32FrequencyDomainReadData;
extern UTL_RF32_PR_FREQUENCY_TONE_1*            RF32FrequencyTone1;
extern UTL_RF32_PR_FREQUENCY_TONE_2*            RF32FrequencyTone2;
extern UTL_RF32_PR_FREQUENCY_TYPE*              RF32FrequencyType;
extern UTL_RF32_PR_GENERATOR_ID_TONE_1*         RF32GenIDTone1;
extern UTL_RF32_PR_GENERATOR_ID_TONE_2*         RF32GenIDTone2;
extern UTL_RF32_PR_GENERATOR_LEVEL_TONE_1*      RF32GenLevelTone1;
extern UTL_RF32_PR_GENERATOR_LEVEL_TONE_2*      RF32GenLevelTone2;
extern UTL_RF32_PR_HARMONIC*                    RF32Harmonic;
extern UTL_RF32_PR_IF_DET_TO_DIG_SLOPE*         RF32IFDetSlope;
extern UTL_RF32_PR_IF_DET_TO_DIG_OFFSET*        RF32IFDetOffset;
extern UTL_PROPERTY_FLOAT_PM1D*                 RF32IFDSAGain;
extern UTL_RF32_PR_IF_FREQUENCY*                RF32IFFrequency;
extern UTL_RF32_PR_IF_GAIN*                     RF32IFGain;
extern UTL_RF32_PR_IF_OUTPUT*                   RF32IFOutput;
extern UTL_RF32_PR_IF_OUTPUT_PATH*              RF32IFOutputPath;
extern UTL_RF32_PR_IF_RESPONSE*                 RF32IFResponse;
extern UTL_RF32_PR_INITIALIZE*                  RF32Initialize;
extern UTL_RF32_PR_INVALID_MEASURE_VALUE*       RF32InvalidMeasureValue;
extern UTL_RF32_PR_LEVEL_TONE_1*                RF32LevelTone1;
extern UTL_RF32_PR_LEVEL_TONE_2*                RF32LevelTone2;
extern UTL_RF32_PR_LO_FREQUENCY*                RF32LOFrequency;
extern UTL_RF32_PR_LO_OFFSET*                   RF32LOOffset;
extern UTL_RF32_PR_LOOPS*                       RF32Loops;
extern UTL_RF32_PR_LOW_SAMPLING*                RF32LowSampling;
extern UTL_RF32_PR_MEASURE_FREQUENCY*           RF32MeasureFrequency;
extern UTL_RF32_PR_MEASURE_FREQUENCY_STEP*      RF32MeasureFrequencyStep;
extern UTL_RF32_PR_MEASURE_LEVEL*               RF32MeasureLevel;
extern UTL_RF32_PR_MEASURE_LEVEL_OFFSET*        RF32MeasureLevelOffset;
extern UTL_RF32_PR_MEASURE_LO_FREQUENCY*        RF32MeasureLOFrequency;
extern UTL_RF32_PR_MEASURE_MODE*                RF32MeasureMode;
extern UTL_RF32_PR_MEASURE_PERFORMANCE*         RF32MeasurePerformance;
extern UTL_RF32_PR_MEASURE_SETUP*               RF32MeasureSetup;
extern UTL_RF32_PR_MEASURE_START*              	RF32MeasureStart;
extern UTL_RF32_PR_MODULATION*                  RF32Modulation;
extern UTL_RF32_PR_NOISE_MEASURE_SETUP*         RF32NoiseMeasureSetup;
extern UTL_RF32_PR_NOISE_POWER_COLD*            RF32NoisePowerCold;
extern UTL_RF32_PR_NOISE_POWER_HOT*             RF32NoisePowerHot;
extern UTL_RF32_PR_NOISE_SOURCE*                RF32NoiseSource;
extern UTL_RF32_PR_NOISE_SOURCE_CONNECTION*     RF32NoiseSourceConnection;
extern UTL_RF32_PR_NOISE_SOURCE_FREQUENCY*      RF32NoiseSourceFrequency;
extern UTL_RF32_PR_NOMINAL_CAL_FACTOR*          RF32NominalCalFactor;
extern UTL_RF32_PR_OCCUPIED_BANDWIDTH*          RF32OccupiedBandwidth;
extern UTL_RF32_PR_PATH_MODE*                   RF32PathMode;
extern UTL_RF32_PR_POWER*                       RF32Power;
extern UTL_RF32_PR_PRECISION*                   RF32Precision;
extern UTL_RF32_PR_QUIET_MODE*                  RF32QuietMode;
extern UTL_RF32_PR_READ_CALFACTORS*             RF32ReadCalFactors;
extern UTL_RF32_PR_RECEIVE_PATH*                RF32ReceivePath;
extern UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*     RF32ReceivePathFilter;
extern UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*     RF32ReceivePathNoFilter;
extern UTL_RF32_PR_RECV_RX_DSA*                 RF32RecvRXDSA;
extern UTL_RF32_PR_RESOLUTION_BANDWIDTH*        RF32ResolutionBandwidth;
extern UTL_RF32_PR_RF_CALFACTOR*                RF32RFCalfactor;
extern UTL_RF32_PR_RF_GAIN*                     RF32RFGain;
extern UTL_RF32_PR_SAMPLE_RATE*                 RF32SampleRate;
extern UTL_RF32_PR_SAMPLES*                     RF32Samples;
extern UTL_RF32_PR_SEQUENCE_MODE*               RF32SequenceMode;
extern UTL_RF32_PR_SET_USERCAL*	                RF32SetUserCal;
extern UTL_RF32_PR_READ_SETUP*                  RF32ReadSetup;
extern UTL_RF32_PR_SLICE_SAMPLES*               RF32SliceSamples;
extern UTL_RF32_PR_SOURCE_LEVEL_OFFSET*         RF32SourceLevelOffset;
extern UTL_RF32_PR_SOURCE_NOISE_SETUP*          RF32SourceNoiseSetup;
extern UTL_RF32_PR_SOURCE_PATH*                 RF32SourcePath;
extern UTL_RF32_PR_SOURCE_PERFORMANCE*          RF32SourcePerformance;
extern UTL_RF32_PR_SOURCE_SETUP*                RF32SourceSetup;
extern UTL_RF32_PR_SOURCE_PAPR_TONE_1*          RF32SourcePAPRTone1;
extern UTL_RF32_PR_SOURCE_PAPR_TONE_2*          RF32SourcePAPRTone2;
extern UTL_PROPERTY_FLOAT_PM1D*                 RF32SourceLevelRangeMin;
extern UTL_PROPERTY_FLOAT_PM1D*                 RF32SourceLevelRangeMax;
extern UTL_RF32_PR_SYNC_MODE*                   RF32SyncMode;
extern UTL_RF32_PR_TERMINATION*                 RF32Termination;
extern UTL_RF32_PR_TIME_DOMAIN_READ*            RF32TimeDomainRead;
extern UTL_RF32_PR_TIME_DOMAIN_READ_DATA*       RF32TimeDomainReadData;
extern UTL_RF32_PR_TO_DSP_GAIN_OFFSET*          RF32ToDSPGainOffset;
extern UTL_PROPERTY_UNSIGNED_PM1D*              RF32UndersamplingFactor;
extern UTL_RF32_PR_USER_MEASURE_READ_DATA*      RF32UserMeasureReadData;
extern UTL_RF32_PR_USER_MEASURE_SETUP*          RF32UserMeasureSetup;
extern UTL_RF32_PR_VECTOR_MEASURE_READ_DATA*    RF32VectorMeasureReadData;
extern UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP*  RF32Vector1PortMeasureSetup;
extern UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP*  RF32Vector2PortMeasureSetup;
extern UTL_RF32_PR_VECTOR_WAIT*                 RF32VectorWait;
extern UTL_RF32_PR_SWEPT_MEASURE_READ_DATA*     RF32SweptMeasureReadData;
extern UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP*   RF32Swept1PortMeasureSetup;
extern UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP*   RF32Swept2PortMeasureSetup;
extern UTL_RF32_PR_SWEPT_MEASURE_FREQUENCIES*   RF32SweptFrequencies;
extern UTL_RF32_PR_SWEPT_NUM_REQUESTED_FREQS*   RF32SweptNumRequestedFreqs;

#endif
