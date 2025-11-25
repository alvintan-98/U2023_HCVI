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
#include "dev/UTLRFCommon.h"
#include "dev/UTLProperty.h"
#include "hmm_props.h"
#include "hmm_measure.h" // for UTL_HMM_PR_USER_MEASURE_SETUP

namespace mmWave_HMM
{
    class UTL_HMM_PR_READ_CALFACTORS;

    class HMM_CACHE_MANAGER
    {
    public:
        ~HMM_CACHE_MANAGER();
        static HMM_CACHE_MANAGER &get();
        UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> *AverageMode;
        UTL_PROPERTY_UNSIGNED_PM1D *Averages;
        UTL_PROPERTY_UNSIGNED_PM1D *Bin;
        UTL_PROPERTY_FLOAT_PM1D *Carrier;
        UTL_PROPERTY_FLOAT_PM1D *ConverterRate;
        UTL_PROPERTY_UNSIGNED_PM1D *DecimationRatio;
        UTL_PROPERTY_UNSIGNED_PM1D *DecimationRatioRead;
        UTL_PROPERTY_FLOAT_PM1D *FilterFrequency;
        UTL_PROPERTY_BOOL_PM1D *FIRFilter;
        UTL_PROPERTY_BOOL_PM1D *FIRFilterCopy;
        UTL_PROPERTY_FLOAT_PM1D *DigFilterFrequency;
        UTL_PROPERTY_FLOAT_PM1D *DigIFFrequency;
        UTL_PROPERTY_FLOAT_PM1D *DigLOFrequency;
        UTL_HMM_PR_DIG_MEASURE_SETUP *DigMeasureSetup;
        UTL_PROPERTY_FLOAT_PM1D *DiplexerFrequency;
        UTL_PROPERTY_BOOL_PM1D *DownConversion;
        UTL_PROPERTY_BOOL_PM1D *DownConversionRead;
        UTL_HMM_PR_FREQUENCY_DOMAIN_READ_DATA *FrequencyDomainReadData;
        UTL_HMM_PR_FREQUENCY_DOMAIN_READ *FrequencyDomainRead;
        UTL_PROPERTY_UNSIGNED_PM1D *Harmonic;
        UTL_PROPERTY_FLOAT_PM1D *IFDSAGain;
        UTL_PROPERTY_FLOAT_PM1D *IFFrequency;
        UTL_PROPERTY_FLOAT_PM1D *IFGain;
        UTL_PROPERTY_FLOAT_PM1D *IFDetSlope;
        UTL_PROPERTY_FLOAT_PM1D *IFDetOffset;
        UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> *FilterType;
        UTL_PROPERTY_FLOAT_PM1D *IFResponse;
        UTL_PROPERTY_FLOAT_PM1D *InvalidMeasureValue;
        UTL_PROPERTY_FLOAT_PM1D * LOFrequency;
        UTL_PROPERTY_FLOAT_PM1D *LOOffset;
        UTL_PROPERTY_UNSIGNED_PM1D *Loops;
        UTL_PROPERTY_BOOL_PM1D *LowSampling;
        UTL_PROPERTY_FLOAT_PM1D *MeasureFrequency;
        UTL_PROPERTY_FLOAT_PM1D *MeasureFrequencyStep;
        UTL_PROPERTY_FLOAT_PM1D *MeasureLevel;
        UTL_PROPERTY_FLOAT_PM1D *MeasureLevelOffset;
        UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> *MeasureMode;
        UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> *MeasurePerformance;
        UTL_HMM_PR_MEASURE_START *MeasureStart;
        UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR> *NominalCalFactor;
        UTL_PROPERTY_FLOAT_PM1D *OccupiedBandwidth;
        UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE> *PathMode;
        UTL_PROPERTY_FLOAT_PM1D *Power;
        UTL_PROPERTY_ENUM_PM1D<RF_PRECISION> *Precision;
        UTL_HMM_PR_READ_CALFACTORS *ReadCalFactors;
        UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePath;
        UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePathFilter;
        UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePathNoFilter;
        UTL_PROPERTY_FLOAT_PM1D *ReceiveIFDSA;
        UTL_PROPERTY_FLOAT_PM1D *ReceiveRXDSA;
        UTL_PROPERTY_FLOAT_PM1D *ResolutionBandwidth;
        UTL_PROPERTY_FLOAT_PM1D *CalFactor;
        UTL_PROPERTY_FLOAT_PM1D *Gain;
        UTL_PROPERTY_FLOAT_PM1D *SampleRate;
        UTL_PROPERTY_UNSIGNED_PM1D *Samples;
        UTL_HMM_PR_SET_USERCAL *SetUserCal;
        UTL_PROPERTY_ENUM_S<RF_SYNC_MODE> *SyncMode;
        UTL_HMM_PR_TIME_DOMAIN_READ_DATA *TimeDomainReadData;
        UTL_HMM_PR_TIME_DOMAIN_READ *TimeDomainRead;
        UTL_PROPERTY_UNSIGNED_PM1D *UnderSamplingFactor;
        UTL_HMM_PR_USER_MEASURE_READ_DATA *UserMeasureReadData;
        UTL_HMM_PR_USER_MEASURE_SETUP *UserMeasureSetup;
        UTL_PROPERTY_INT_PINML *Termination;
        UTL_PROPERTY_STRUCT_PINML *OverlayControl;

    private:
        HMM_CACHE_MANAGER();
    };
}
