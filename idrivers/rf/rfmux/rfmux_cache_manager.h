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
#include "rfmux_source_api.h"
#include "rfmux_measure_api.h"
#include "rfmux_noise_api.h"
#include "rfmux_vector_api.h"
#include "rfmux_swept_api.h"
#include "rfmux_common_api.h"
#include "rfmux_swept_api.h"

namespace RFMUX
{
    class RFMUX_CACHE_MANAGER
        {
        public:
            ~RFMUX_CACHE_MANAGER();
            static RFMUX_CACHE_MANAGER &get();
    
            UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR> *NominalCalFactor;
    
            Xfer_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> *AverageMode;
            Xfer_PROPERTY_UNSIGNED_PM1D *Averages;
            Xfer_PROPERTY_UNSIGNED_PM1D *Bin;
            Xfer_PROPERTY_FLOAT_PM1D *Carrier;
            Xfer_PROPERTY_FLOAT_PM1D *ConverterRate;
            Xfer_PROPERTY_UNSIGNED_PM1D *DecimationRatio;
            Xfer_PROPERTY_UNSIGNED_PM1D *DecimationRatioRead;
            Xfer_PROPERTY_FLOAT_PM1D *FilterFrequency;
            Xfer_PROPERTY_BOOL_PM1D *FIRFilter;
            Xfer_PROPERTY_BOOL_PM1D *FIRFilterCopy;
            Xfer_PROPERTY_FLOAT_PM1D *DigFilterFrequency;
            Xfer_PROPERTY_FLOAT_PM1D *DigIFFrequency;
            Xfer_PROPERTY_FLOAT_PM1D *DigLOFrequency;
            UTL_RFMUX_PR_DIG_MEASURE_SETUP *DigMeasureSetup;
            Xfer_PROPERTY_FLOAT_PM1D *DiplexerFrequency;
            Xfer_PROPERTY_BOOL_PM1D *DownConversion;
            Xfer_PROPERTY_BOOL_PM1D *DownConversionRead;
            UTL_RFMUX_PR_FREQUENCY_DOMAIN_READ *FrequencyDomainRead;
            Xfer_PROPERTY_UNSIGNED_PM1D *Harmonic;
            Xfer_PROPERTY_FLOAT_PM1D *IFDSAGain;
            Xfer_PROPERTY_FLOAT_PM1D *IFFrequency;
            Xfer_PROPERTY_FLOAT_PM1D *IFGain;
            Xfer_PROPERTY_FLOAT_PM1D *IFDetSlope;
            Xfer_PROPERTY_FLOAT_PM1D *IFDetOffset;
            Xfer_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> *FilterType;
            Xfer_PROPERTY_FLOAT_PM1D *IFResponse;
            Xfer_PROPERTY_FLOAT_PM1D *InvalidMeasureValue;
            Xfer_PROPERTY_FLOAT_PM1D * LOFrequency;
            Xfer_PROPERTY_FLOAT_PM1D *LOOffset;
            Xfer_PROPERTY_UNSIGNED_PM1D *Loops;
            Xfer_PROPERTY_BOOL_PM1D *LowSampling;
            Xfer_PROPERTY_FLOAT_PM1D *MeasureFrequency;
            Xfer_PROPERTY_FLOAT_PM1D *MeasureFrequencyStep;
            Xfer_PROPERTY_FLOAT_PM1D *MeasureLevel;
            Xfer_PROPERTY_FLOAT_PM1D *MeasureLevelOffset;
            Xfer_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> *MeasureMode;
            Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE> *MeasurePerformance;
            Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE> *SourcePerformance;
            UTL_RFMUX_PR_MEASURE_START *MeasureStart;
            Xfer_PROPERTY_FLOAT_PM1D *OccupiedBandwidth;
            Xfer_PROPERTY_ENUM_PM1D<RF_PATH_MODE> *PathMode;
            Xfer_PROPERTY_FLOAT_PM1D *Power;
            Xfer_PROPERTY_ENUM_PM1D<RF_PRECISION> *Precision;
            Xfer_PROPERTY_STRUCT_PINML *ReadCalFactors;
            Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePath;
            Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePathFilter;
            Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePathNoFilter;
            Xfer_PROPERTY_FLOAT_PM1D *ReceiveIFDSA;
            Xfer_PROPERTY_FLOAT_PM1D *ReceiveRXDSA;
            Xfer_PROPERTY_FLOAT_PM1D *ResolutionBandwidth;
            Xfer_PROPERTY_FLOAT_PM1D *RFCalFactor;
            Xfer_PROPERTY_FLOAT_PM1D *ReadRFCalFactors;
            Xfer_PROPERTY_FLOAT_PM1D *Gain;
            Xfer_PROPERTY_FLOAT_PM1D *SampleRate;
            Xfer_PROPERTY_UNSIGNED_PM1D *Samples;
            //Xfer_PROPERTY_STRUCT *SetUserCal;
            Xfer_PROPERTY_ENUM_S<RF_SYNC_MODE> *SyncMode;
            //UTL_RFMUX_PR_TIME_DOMAIN_READ_DATA *TimeDomainReadData;
            UTL_RFMUX_PR_TIME_DOMAIN_READ *TimeDomainRead;
            Xfer_PROPERTY_UNSIGNED_PM1D *UnderSamplingFactor;
            Xfer_PROPERTY_STRUCT_PINML *UserMeasureReadData;
            UTL_RFMUX_PR_USER_MEASURE_SETUP *UserMeasureSetup;
            Xfer_PROPERTY_INT_PINML *Termination;
            Xfer_PROPERTY_STRUCT_PINML *OverlayControl;
            UTL_RFMUX_PR_LEVEL_CONSTRAINTS *LevelConstraints;
            UTL_RFMUX_PR_FREQUENCY_TONE_1 *FrequencyTone1;
            UTL_RFMUX_PR_LEVEL_TONE_1 *LevelTone1;
            UTL_RFMUX_PR_FREQUENCY_TONE_2 *FrequencyTone2;
            UTL_RFMUX_PR_LEVEL_TONE_2 *LevelTone2;            
            Xfer_PROPERTY_STRUCT_PINML *TimeDomainReadData;
            UTL_RFMUX_PR_ATTEN_USER_DSA*  AttenUserDSA;   
            UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_SETUP* Vector2PortSetup;      
            UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_SETUP* Swept2PortSetup; 
            Xfer_PROPERTY_STRUCT_PINML * SweptMeasureReadData;
            UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_READ * Swept1PortMeasureRead;
            UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_SETUP * Swept1PortSetup;
            Xfer_PROPERTY_STRUCT_PINML * FrequencyDomainReadData;
            UTL_RFMUX_PR_START * Start;
            Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE> * Connection;
            UTL_RFMUX_PR_SOURCE_NOISE_SETUP * SourceNoiseSetup;
            UTL_RFMUX_PR_SETUP_INIT * SetupInit;
    
        private:
            RFMUX_CACHE_MANAGER();
                };
                
}
