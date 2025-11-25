///@file ModDemodMeasurement.h
///\brief Rf Measurement Object
///////////////////////////////////////////////////////////////////
// Name:          ModDemodMeasurement.h
// Purpose:       Rf Measurement Object
// Author:        James Kondel
// Copyright:     (c) LTXC 2016
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Jun 22, 2016   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"
//#include "ModDemodLib.h"
//#include "ModDemodHardware.h"
//#include "ModDemodWaveform.h"

namespace UTL {
    namespace APPS {

        class RfMeasurement
        {
        
          public:
            RfMeasurement(){};
            ~RfMeasurement(){};
        
          private:
            /*
            These are properties of a measurement
                    //Measure Cache
        
                    //Things user can set
                    PinM m_MeasurePinCache;
                    UnsignedS m_NumSamplesCache;
        
                    FloatS m_SampleRateCache;
                    UnsignedS m_NumAveragesCache;
                    FloatM1D m_DigitizerWaveformCache;
                    BoolS m_MeasureIsComplete;
                    FloatS m_MeasureFreqCache;
                    FloatS m_loOffsetCache;
                    BoolS m_envelopeTriggerCache;
                    BoolS m_dutTriggerCache;
                    FloatS m_DigLoFreqCache;
                    RfTriggerSourceType m_MeasureTriggerSourceType;
                    UnsignedM m_OffsetSamples;
                    UnsignedS m_ReadbackSamples;
                    StringS m_CurrentMeasureSetupNameCache;
                    BoolM m_measureOverrange;
                    BoolS m_IsComplexCache;
        
        
                    //Static calfactors, not accounting for IF flatness
                    FloatM m_IfCalfactor;
                    FloatM m_RfCalfactor;
        
            */
        };

    }; // namespace APPS
};     // namespace UTL
