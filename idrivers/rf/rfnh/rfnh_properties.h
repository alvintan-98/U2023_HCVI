/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#ifndef RFNH_PROPERTIES_H
#define RFNH_PROPERTIES_H

#include "nh_recv_io.h"
#include "nh_src_io.h"
#include "rf/rfnh/rfnh_hardware.h"

/***********************************
 * EXTERNAL_REFERENCES
 **************************************/
// property pointers for cache

extern UTL_RFNH_PR_CONNECTION*                  RFNHConnection;
extern UTL_RFNH_PR_SOURCE_SETUP*                RFNHSourceSetup;
extern UTL_RFNH_PR_SOURCE_LEVEL_OFFSET *        RFNHSourceLevelOffset;
extern UTL_RFNH_PR_MODULATION*                  RFNHModulation;

extern UTL_RFNH_PR_AVERAGE_MODE*                RFNHAverageMode;
extern UTL_RFNH_PR_AVERAGES*                    RFNHAverages;
extern UTL_RFNH_PR_BIN*                         RFNHBin;
extern UTL_RFNH_PR_CARRIER*                     RFNHCarrier;
extern UTL_RFNH_PR_CONVERTER_RATE*              RFNHConverterRate;
extern UTL_RFNH_PR_DECIMATION_RATIO*            RFNHDecimationRatio;
extern UTL_RFNH_PR_DIG_FILTER_FREQUENCY*        RFNHDigFilterFrequency;
extern UTL_RFNH_PR_SOURCE_FILTER_FREQUENCY*     RFNHSrcFilterFrequency;
extern UTL_RFNH_PR_DIG_IF_FREQUENCY*            RFNHDigIFFrequency;
extern UTL_RFNH_PR_DIG_LO_FREQUENCY*            RFNHDigLOFrequency;
extern UTL_RFNH_PR_DIPLEXER_FREQUENCY*          RFNHDiplexerFrequency;
extern UTL_RFNH_PR_DOWN_CONVERSION*             RFNHDownConversion;
extern UTL_RFNH_PR_DUT_GAIN*                    RFNHDUTGain;
extern UTL_RFNH_PR_FILTER_FREQUENCY*            RFNHFilterFrequency;
extern UTL_RFNH_PR_FILTER_TYPE*                 RFNHFilterType;
extern UTL_RFNH_PR_FREQUENCY_TONE_1*            RFNHFrequencyTone1;
extern UTL_RFNH_PR_FREQUENCY_TYPE*              RFNHFrequencyType;
extern UTL_RFNH_PR_HARMONIC*                    RFNHHarmonic;
extern UTL_RFNH_PR_IF_FREQUENCY*                RFNHIFFrequency;
extern UTL_RFNH_PR_IF_GAIN*                     RFNHIFGain;
extern UTL_RFNH_PR_IF_OUTPUT*                   RFNHIFOutput;
extern UTL_RFNH_PR_IF_OUTPUT_PATH*              RFNHIFOutputPath;
extern UTL_RFNH_PR_IF_RESPONSE*                 RFNHIFResponse;
extern UTL_RFNH_PR_DUT_CLK_SETUP*               RFNHDutClk;
extern UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION*    RFNHPhaseNoiseOpt;
extern UTL_RFNH_PR_INVALID_MEASURE_VALUE*       RFNHInvalidMeasureValue;
extern UTL_RFNH_PR_LEVEL_TONE_1 *               RFNHLevelTone1;
extern UTL_RFNH_PR_DSA1_TONE_1*            		  RFNHDSA1Tone1;
extern UTL_RFNH_PR_DSA1_TONE_2*            		  RFNHDSA1Tone2;
extern UTL_RFNH_PR_DSA2_TONE_1*            		  RFNHDSA2Tone1;
extern UTL_RFNH_PR_DSA2_TONE_2*            		  RFNHDSA2Tone2;
extern UTL_RFNH_PR_DSA3_TONE_1*            		  RFNHDSA3Tone1;
extern UTL_RFNH_PR_DSA3_TONE_2*            		  RFNHDSA3Tone2;

extern UTL_RFNH_PR_LO_OFFSET *                  RFNHLOOffset;
extern UTL_RFNH_PR_LOW_SAMPLING*                RFNHLowSampling;
extern UTL_RFNH_PR_MEASURE_FREQUENCY*           RFNHMeasureFrequency;
extern UTL_RFNH_PR_MEASURE_LEVEL*               RFNHMeasureLevel;
extern UTL_RFNH_PR_MEASURE_LEVEL_OFFSET*        RFNHMeasureLevelOffset;
extern UTL_RFNH_PR_MEASURE_MODE *               RFNHMeasureMode;
extern UTL_RFNH_PR_NOMINAL_CAL_FACTOR*          RFNHNominalCalFactor;
extern UTL_RFNH_PR_OCCUPIED_BANDWIDTH*          RFNHOccupiedBandwidth;
extern UTL_RFNH_PR_PATH_MODE*                   RFNHPathMode;
extern UTL_RFNH_PR_POWER*                       RFNHPower;
extern UTL_RFNH_PR_PRECISION *                  RFNHPrecision;
extern UTL_RFNH_PR_QUIET_MODE*                  RFNHQuietMode;
extern UTL_RFNH_PR_RECEIVE_PATH *               RFNHReceivePath;
extern UTL_RFNH_PR_RESOLUTION_BANDWIDTH*        RFNHResolutionBandwidth;
extern UTL_RFNH_PR_RF_GAIN *                    RFNHRFGain;
extern UTL_RFNH_PR_RF_CALFACTOR *               RFNHRFCalfactor;
extern UTL_RFNH_PR_SAMPLE_RATE*                 RFNHSampleRate;
extern UTL_RFNH_PR_SELECT_MEASURE*              RFNHSelectMeasure;
extern UTL_RFNH_PR_SEQUENCE_MODE*               RFNHSequenceMode;
extern UTL_RFNH_PR_SLICE_SAMPLES*               RFNHSliceSamples;
extern UTL_RFNH_PR_SOURCE_PATH *                RFNHSourcePath;
extern UTL_RFNH_PR_TIMEOUT *                    RFNHTimeout;

extern UTL_RFNH_PR_TIME_DOMAIN_READ_DATA *      RFNHTimeDomainReadData;
extern UTL_RFNH_PR_TIME_DOMAIN_READ *           RFNHTimeDomainRead;
extern UTL_RFNH_PR_SAMPLES *                    RFNHSamples;
extern UTL_RFNH_PR_LOOPS *                      RFNHLoops;
extern UTL_RFNH_PR_DIG_MEASURE_SETUP *          RFNHDigMeasureSetup;
extern UTL_RFNH_PR_MEASURE_SETUP *              RFNHMeasureSetup;
extern UTL_RFNH_PR_USER_MEASURE_SETUP *         RFNHUserMeasureSetup;
extern UTL_RFNH_PR_USER_MEASURE_READ_DATA *     RFNHUserMeasureReadData;
extern UTL_RFNH_PR_FREQUENCY_DOMAIN_READ *      RFNHFrequencyDomainRead;
extern UTL_RFNH_PR_FREQUENCY_DOMAIN_READ_DATA * RFNHFrequencyDomainReadData;
extern UTL_RFNH_PR_SYNC_MODE *                  RFNHSyncMode;
extern UTL_RFNH_PR_LO_FREQUENCY *               RFNHLOFrequency;
extern UTL_RFNH_PR_MEASURE_PERFORMANCE *        RFNHMeasurePerformance;
extern UTL_RFNH_PR_NH_SRC_DSA_ONE *             RFNHSrcDsa1;
extern UTL_RFNH_PR_NH_SRC_DSA_TWO *             RFNHSrcDsa2;
extern UTL_RFNH_PR_NH_RECV_SRC_DSA *            RFNHRecvSrcDsa;
extern UTL_RFNH_PR_NH_RECV_RX_DSA *             RFNHRecvRXDsa;
extern UTL_RFNH_PR_NH_RECV_IF_DSA *             RFNHRecvIFDsa;
extern UTL_RFNH_PR_READ_CALFACTORS *            RFNHReadCalFactors;
extern UTL_RFNH_PR_IF_OUTPUT_SETUP *			RFNHIFOutputSetup;

#endif
