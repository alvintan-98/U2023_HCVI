#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_properties.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-03-15 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "support_lib/rf/rf_properties.h"
#include "reddragon_external_mux.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace REDDRAGON
{
    // classless properties
    extern UTL_PROPERTY_UNSIGNED_PM1D*                     REDDRAGONBin;
    extern UTL_PROPERTY_UNSIGNED_PM1D*                     REDDRAGONDecimationRatioRead;
    extern UTL_PROPERTY_BOOL_PM1D*                         REDDRAGONDownConversion;
    extern UTL_PROPERTY_BOOL_PM1D*                         REDDRAGONDownConversionRead;
    extern UTL_PROPERTY_BOOL_PM1D*                         REDDRAGONFIRFilterEnabled;
    extern UTL_PROPERTY_BOOL_PM1D*                         REDDRAGONFIRFilterEnabledCopy;
    extern UTL_PROPERTY_BOOL_PM1D*                         REDDRAGONFIRFilterLoaded;
    extern UTL_PROPERTY_FLOAT_PM1D*                        REDDRAGONFIRFilterScale;
    extern UTL_PROPERTY_FLOAT_PM1D*                        REDDRAGONIFDSAGain;
    extern UTL_PROPERTY_BOOL_PM1D*                         REDDRAGONLowSampling;
    extern UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>*     REDDRAGONNominalCalFactor;
    extern UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*            REDDRAGONReceivePathFilter;
    extern UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*            REDDRAGONReceivePathNoFilter;
    extern UTL_PROPERTY_UNSIGNED_PM1D*                     REDDRAGONUndersamplingFactor;

    // property pointers for cache
    extern UTL_REDDRAGON_PR_AVERAGE_MODE*                  REDDRAGONAverageMode;
    extern UTL_REDDRAGON_PR_AVERAGES*                      REDDRAGONAverages;
    extern UTL_REDDRAGON_PR_CARRIER*                       REDDRAGONCarrier;
    extern UTL_REDDRAGON_PR_CONNECTION*                    REDDRAGONConnection;
    extern UTL_REDDRAGON_PR_CONVERTER_RATE*                REDDRAGONConverterRate;
    extern UTL_REDDRAGON_PR_DECIMATION_RATIO*              REDDRAGONDecimationRatio;
    extern UTL_REDDRAGON_PR_DIG_FILTER_FREQUENCY*          REDDRAGONDigFilterFrequency;
    extern UTL_REDDRAGON_PR_DIG_IF_FREQUENCY*              REDDRAGONDigIFFrequency;
    extern UTL_REDDRAGON_PR_DIG_LO_FREQUENCY*              REDDRAGONDigLOFrequency;
    extern UTL_REDDRAGON_PR_DIG_MEASURE_SETUP*             REDDRAGONDigMeasureSetup;
    extern UTL_REDDRAGON_PR_DIPLEXER_FREQUENCY*            REDDRAGONDiplexerFrequency;
    extern UTL_REDDRAGON_PR_DUT_GAIN*                      REDDRAGONDUTGain;
    extern UTL_REDDRAGON_PR_FILTER_FREQUENCY*              REDDRAGONFilterFrequency;
    extern UTL_REDDRAGON_PR_FILTER_TYPE*                   REDDRAGONFilterType;
    extern UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ*         REDDRAGONFrequencyDomainRead;
    extern UTL_REDDRAGON_PR_FREQUENCY_TONE_1*              REDDRAGONFrequencyTone1;
    extern UTL_REDDRAGON_PR_FREQUENCY_TONE_2*              REDDRAGONFrequencyTone2;
    extern UTL_REDDRAGON_PR_FREQUENCY_TYPE*                REDDRAGONFrequencyType;
    extern UTL_REDDRAGON_PR_GENERATOR_ID_TONE_1*           REDDRAGONGenIDTone1;
    extern UTL_REDDRAGON_PR_GENERATOR_ID_TONE_2*           REDDRAGONGenIDTone2;
    extern UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_1*        REDDRAGONGenLevelTone1;
    extern UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_2*        REDDRAGONGenLevelTone2;
    extern UTL_REDDRAGON_PR_HARMONIC*                      REDDRAGONHarmonic;
    extern UTL_REDDRAGON_PR_IF_DET_TO_DIG_SLOPE*           REDDRAGONIFDetSlope;
    extern UTL_REDDRAGON_PR_IF_DET_TO_DIG_OFFSET*          REDDRAGONIFDetOffset;
    extern UTL_REDDRAGON_PR_IF_FREQUENCY*                  REDDRAGONIFFrequency;
    extern UTL_REDDRAGON_PR_IF_GAIN*                       REDDRAGONIFGain;
    extern UTL_REDDRAGON_PR_IF_OUTPUT*                     REDDRAGONIFOutput;
    extern UTL_REDDRAGON_PR_IF_OUTPUT_PATH*                REDDRAGONIFOutputPath;
    extern UTL_REDDRAGON_PR_IF_RESPONSE*                   REDDRAGONIFResponse;
    extern UTL_REDDRAGON_PR_INITIALIZE*                    REDDRAGONInitialize;
    extern UTL_REDDRAGON_PR_INVALID_MEASURE_VALUE*         REDDRAGONInvalidMeasureValue;
    extern UTL_REDDRAGON_PR_LEVEL_TONE_1*                  REDDRAGONLevelTone1;
    extern UTL_REDDRAGON_PR_LEVEL_TONE_2*                  REDDRAGONLevelTone2;
    extern UTL_REDDRAGON_PR_LO_FREQUENCY*                  REDDRAGONLOFrequency;
    extern UTL_REDDRAGON_PR_LO_OFFSET*                     REDDRAGONLOOffset;
    extern UTL_REDDRAGON_PR_LOOPS*                         REDDRAGONLoops;
    extern UTL_REDDRAGON_PR_MEASURE_FREQUENCY*             REDDRAGONMeasureFrequency;
    extern UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP*        REDDRAGONMeasureFrequencyStep;
    extern UTL_REDDRAGON_PR_MEASURE_LEVEL*                 REDDRAGONMeasureLevel;
    extern UTL_REDDRAGON_PR_MEASURE_LEVEL_OFFSET*          REDDRAGONMeasureLevelOffset;
    extern UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY*          REDDRAGONMeasureLOFrequency;
    extern UTL_REDDRAGON_PR_MEASURE_MODE*                  REDDRAGONMeasureMode;
    extern UTL_REDDRAGON_PR_MEASURE_PERFORMANCE*           REDDRAGONMeasurePerformance;
    extern UTL_REDDRAGON_PR_MEASURE_SETUP*                 REDDRAGONMeasureSetup;
    extern UTL_REDDRAGON_PR_MEASURE_START*                 REDDRAGONMeasureStart;
    extern UTL_REDDRAGON_PR_MODULATION*                    REDDRAGONModulation;
    extern UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP*           REDDRAGONNoiseMeasureSetup;
    extern UTL_REDDRAGON_PR_NOISE_MODE*                    REDDRAGONNoiseMode;
    extern UTL_REDDRAGON_PR_NOISE_POWER_COLD*              REDDRAGONNoisePowerCold;
    extern UTL_REDDRAGON_PR_NOISE_POWER_HOT*               REDDRAGONNoisePowerHot;
    extern UTL_REDDRAGON_PR_NOISE_SOURCE*                  REDDRAGONNoiseSource;
    extern UTL_REDDRAGON_PR_NOISE_SOURCE_CONNECTION*       REDDRAGONNoiseSourceConnection;
    extern UTL_REDDRAGON_PR_NOISE_SOURCE_FREQUENCY*        REDDRAGONNoiseSourceFrequency;
    extern UTL_REDDRAGON_PR_OCCUPIED_BANDWIDTH*            REDDRAGONOccupiedBandwidth;
    extern UTL_REDDRAGON_PR_PATH_MODE*                     REDDRAGONPathMode;
    extern UTL_REDDRAGON_PR_POWER*                         REDDRAGONPower;
    extern UTL_REDDRAGON_PR_PRECISION*                     REDDRAGONPrecision;
    extern UTL_REDDRAGON_PR_QUIET_MODE*                    REDDRAGONQuietMode;
    extern UTL_REDDRAGON_PR_READ_CALFACTORS*               REDDRAGONReadCalFactors;
    extern UTL_REDDRAGON_PR_RECEIVE_PATH*                  REDDRAGONReceivePath;
    extern UTL_REDDRAGON_PR_RESOLUTION_BANDWIDTH*          REDDRAGONResolutionBandwidth;
    extern UTL_REDDRAGON_PR_RF_CALFACTOR*                  REDDRAGONRFCalfactor;
    extern UTL_REDDRAGON_PR_RF_GAIN*                       REDDRAGONRFGain;
    extern UTL_REDDRAGON_PR_SAMPLE_RATE*                   REDDRAGONSampleRate;
    extern UTL_REDDRAGON_PR_SAMPLES*                       REDDRAGONSamples;
    extern UTL_REDDRAGON_PR_SEQUENCE_MODE*                 REDDRAGONSequenceMode;
    extern UTL_REDDRAGON_PR_SET_USERCAL*                   REDDRAGONSetUserCal;
    extern UTL_REDDRAGON_PR_READ_SETUP*                    REDDRAGONReadSetup;
    extern UTL_REDDRAGON_PR_SLICE_SAMPLES*                 REDDRAGONSliceSamples;
    extern UTL_REDDRAGON_PR_SOURCE_LEVEL_OFFSET*           REDDRAGONSourceLevelOffset;
    extern UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP*            REDDRAGONSourceNoiseSetup;
    extern UTL_REDDRAGON_PR_SOURCE_PATH*                   REDDRAGONSourcePath;
    extern UTL_REDDRAGON_PR_SOURCE_PERFORMANCE*            REDDRAGONSourcePerformance;
    extern UTL_REDDRAGON_PR_SOURCE_SETUP*                  REDDRAGONSourceSetup;
    extern UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_1*            REDDRAGONSourcePAPRTone1;
    extern UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_2*            REDDRAGONSourcePAPRTone2;
    extern UTL_PROPERTY_FLOAT_PM1D*                        REDDRAGONSourceLevelRangeMin;
    extern UTL_PROPERTY_FLOAT_PM1D*                        REDDRAGONSourceLevelRangeMax;
    extern UTL_REDDRAGON_PR_SYNC_MODE*                     REDDRAGONSyncMode;
    extern UTL_REDDRAGON_PR_TERMINATION*                   REDDRAGONTermination;
    extern UTL_REDDRAGON_PR_TIME_DOMAIN_READ*              REDDRAGONTimeDomainRead;
    extern UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET*            REDDRAGONToDSPGainOffset;
    extern UTL_REDDRAGON_PR_USER_MEASURE_SETUP*            REDDRAGONUserMeasureSetup;
    extern UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP*    REDDRAGONVector1PortMeasureSetup;
    extern UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP*    REDDRAGONVector2PortMeasureSetup;
    extern UTL_REDDRAGON_PR_VECTOR_WAIT*                   REDDRAGONVectorWait;
    extern UTL_REDDRAGON_PR_VECTOR_RATIO_AVERAGES*         REDDRAGONVectorRatioAverages;
    extern UTL_REDDRAGON_PR_SOURCE_ALC_MODE*               REDDRAGONSourceAlcModeTone1;
    extern UTL_REDDRAGON_PR_SOURCE_ALC_MODE*               REDDRAGONSourceAlcModeTone2;
    extern UTL_REDDRAGON_PR_RECV_RX_DSA *                  REDDRAGONRecvRXDsa;
    extern UTL_REDDRAGON_PR_RECV_IF_DSA *                  REDDRAGONRecvIFDsa;
    extern UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA*       REDDRAGONSweptMeasureReadData;
    extern UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP*     REDDRAGONSwept1PortMeasureSetup;
    extern UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP*     REDDRAGONSwept2PortMeasureSetup;
    extern UTL_REDDRAGON_PR_SWEPT_MEASURE_FREQUENCIES*     REDDRAGONSweptFrequencies;
    extern UTL_REDDRAGON_PR_SWEPT_NUM_REQUESTED_FREQS*     REDDRAGONSweptNumRequestedFreqs;
    extern UTL_REDDRAGON_PR_MODULATION_CAL_MODE*           REDDRAGONModulatonCalMode;
    extern UTL_REDDRAGON_PR_DIGITIZER_LO_FREQUENCY*        REDDRAGONDigitizerLoFrequency;
    extern UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_WRITE*        REDDRAGONWriteWidebandIQMode;
    extern UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_READ*         REDDRAGONReadWidebandIQMode;
}
