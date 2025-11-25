// *************************************************************************************
//  Module      : FreqTrim_Search_A15B.h
//  Description : DC test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef FreqTrim_Search_A15B_H
#define FreqTrim_Search_A15B_H

#include <Unison.h>
#include "CoreFamily.h"
#include <iostream>
#include <iomanip>

//enum DC_LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT, USE_LEVELS_SETUP };
enum FREQ_TEST_METHOD_ENUM { 
    ASYNCHRONOUS,   // Frequency measurement is not required to be stimulated by a digital pattern 
    SYNCHRONOUS     // Frequency measurement is triggered as defined in an associated test pattern or burst
};

using namespace LTXC;
using namespace std;

namespace TSB
{
    class FreqTrim_Search_A15B : public CoreFamily
    {
     public:
        FreqTrim_Search_A15B();
        virtual ~FreqTrim_Search_A15B() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;


        TM_RETURN        Execute();
        BoolM            ParamCheck();

    protected:
        // locally defined parameter variables
        PinML                            TestPins;
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
        FloatM                           MaxExpectedFrequency;
        UnsignedM                        SampleSize;
        EnumS<FREQ_TEST_METHOD_ENUM>     MethodOfTest;
        BoolS                            ShowPresetArgs;
        PinML                            PresetTestPins;
        StringS                          PresetPatterns;
//      BoolS                            OverridePatternFails;
        PinML                            PresetPinsHigh;
        PinML                            PresetPinsLow;
        FunctionCall                     CallAfterPreset;
        FloatM                           LowLimit;
        FloatM                           HighLimit;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;

        FloatM                           InterSampleDelay;
        UnsignedM                        MeasurementAverages;
        EnumS<OPTIMIZATION_METHOD>       OptimizationMethod;
        IntS                             PresetPatternMinorID;
        BoolS                            DisablePatternDatalog;
        IntS                             MinorID;
        BoolS                            DisableDatalog;
        BoolS                            ExecuteSitesSerially;
        BoolS                            EnablePerPinMeasurements;
        FloatM1D                         PerPinMeasurements;
        FloatM                           SimulatedPerPinMeasurements;
        UnsignedM1D                      NumberOfPulses;
        UnsignedM1D                      SimulatedNumberOfPulses;
        FloatM1D                         GateTime;
        FloatM1D                         SimulatedGateTime;
        FloatM1D                         MeasureResolution;
        FloatM1D                         SimulatedMeasureResolution;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;
        
       // Trim 
        PinML                            TrimmingPin_LSB_to_MSB;
        IntS                             MinTrimP_Bit;
        IntS                             MaxTrimP_Bit;
        IntS                             MinTrimM_Bit;
        IntS                             MaxTrimM_Bit;
        IntS                             TrimmingPin_SearchBit;

        PinML                            TrimSetPin_OSCSEL;
        IntS                             TrimSetPin_OSCSEL_SearchBit;

        PinML                            TrimSetPin;

        IntS                             Start_TrimBit_Num;
        IntS                             Init_TrimBit_Num;

        IntM                             Trim_LowLimit;
        IntM                             Trim_HighLimit;

        FloatS                           Target_Freq;
        FloatS                           WaitAfterVectorStart;
        IntS                             Rev_Bit;
        IntS                             Rev_Bit_OSC;
        StringM                          Trimming_Data;
        StringM                          Set_Trimming_Data;
        StringM                          Set_Trimming_Data_OSCSEL;

       //Log
        BoolS                            Display_Val_Data;
        BoolS                            Log_Disp_SW;
        BoolS                            Char_Data;

        // class variables
        BoolS                            run_time_characterization;

    private:
        // characterization support
        static FreqTrim_Search_A15B    *ParamPtr;
        void                       SetParamPtr() { ParamPtr = this; }
        static TMResultM           Callback();
        
    };

} // namespace TSB

#endif  // FreqTrim_Search_A15B_H
