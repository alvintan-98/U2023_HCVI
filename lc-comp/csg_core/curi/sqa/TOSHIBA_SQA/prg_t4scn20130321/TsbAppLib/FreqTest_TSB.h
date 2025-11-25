// *************************************************************************************
//  Module      : FreqTest.h
//  Description : Frequency test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef FREQTEST_H
#define FREQTEST_H

#include <Unison.h>
#include "CoreFamily.h"

//enum LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT };

// local enumerated types
enum FREQ_TEST_METHOD_ENUM { 
    ASYNCHRONOUS,   // Frequency measurement is not required to be stimulated by a digital pattern 
    SYNCHRONOUS     // Frequency measurement is triggered as defined in an associated test pattern or burst
};

using namespace LTXC;

namespace TSB
{

    class FreqTest : public CoreFamily
    {
     public:
        FreqTest();
        virtual ~FreqTest() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        TM_RETURN        Execute();
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        PinML                            TestPins;
//      EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
        FloatM                           MaxExpectedFrequency;
        UnsignedM                        SampleSize;
        EnumS<FREQ_TEST_METHOD_ENUM>     MethodOfTest;
        BoolS                            ShowPresetArgs;
        PinML                            PresetTestPins;
        StringS                          PresetPatterns;
        BoolS                            OverridePatternFails;
        PinML                            PresetPinsHigh;
        PinML                            PresetPinsLow;
        FunctionCall                     CallAfterPreset;
        FloatM                           LowLimit;
        FloatM                           HighLimit;
//      LimitStruct                      LimitStructure;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             PresetPatternMinorID;
        BoolS                            DisablePatternDatalog;
        IntS                             MinorID;
        BoolS                            DisableDatalog;
        BoolS                            ExecuteSitesSerially;
        BoolS                            EnablePerPinMeasurements;
        FloatM1D                         PerPinMeasurements;
        FloatM1D                         SimulatedPerPinMeasurements;
        UnsignedM1D                      NumberOfPulses;
        UnsignedM1D                      SimulatedNumberOfPulses;
        FloatM1D                         GateTime;
        FloatM1D                         SimulatedGateTime;
        FloatM1D                         MeasureResolution;
        FloatM1D                         SimulatedMeasureResolution;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;

        // class variables
        BoolS                            run_time_characterization;
        
    private:
        // characterization support
        static FreqTest *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();
        
    };

} // namespace TSB

#endif  // FREQTEST_H
