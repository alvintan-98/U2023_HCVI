// *************************************************************************************
//  Module      : RegTrim_SearchB.h
//  Description : DC test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef RegTrim_SearchB_H
#define RegTrim_SearchB_H

#include <Unison.h>
#include "CoreFamily.h"
#include <iostream>
#include <iomanip>

//enum DC_LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT, USE_LEVELS_SETUP };

using namespace LTXC;

using namespace std;

namespace TSB
{
    class RegTrim_SearchB : public CoreFamily
    {
     public:
        RegTrim_SearchB();
        virtual ~RegTrim_SearchB() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;


        TM_RETURN        Execute();
        BoolM            ParamCheck();

    protected:
        // locally defined parameter variables
        PinM                             TestPins;
        Levels                           LevelsSetup;
//      EnumS<DC_LIMITS_TYPE_ENUM>       TestLimitSource;
        FloatM                           ForceValue;
        FloatM                           ForceRange;
        FloatM                           MeasureRange;
        FloatM                           LowLimit;
        FloatM                           HighLimit;
//      LimitStruct                      LimitStructure;
        FloatM                           LowClamp;
        FloatM                           HighClamp;
        FunctionCall                     CallAfterSetup;
        BoolS                            ShowPresetArgs;
        PinML                            PresetTestPins;
        StringS                          PresetPatterns;
        BoolS                            OverridePatternFails;
        PinML                            PresetPinsHigh;
        PinML                            PresetPinsLow;
        FunctionCall                     CallAfterPreset;
        FloatS                           MeasurementDelay;
        EnumS<MEASURE_METHOD>            MethodOfTest;
        EnumS<VI_CONNECT_SEQUENCE>       MakeBeforeBreakRelays;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        FloatM                           InterSampleDelay;
        UnsignedM                        MeasurementAverages;
        EnumS<OPTIMIZATION_METHOD>       OptimizationMethod;
        IntS                             PresetPatternMinorID;
        BoolS                            DisablePatternDatalog;
        IntS                             MinorID;
        BoolS                            DisableDatalog;
        BoolS                            ExecuteSitesSerially;
        TMResultM                        SimulatedTestResult;
        FloatM1D                         PerPinMeasurements;
        FloatM                           SimulatedPerPinMeasurements;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;
        
       // Trim 
        PinML                            TrimmingPin_LSB_to_MSB;
        IntS1D                           TrimCode_Num;
        IntS                             StartCode_Num;
        FloatS                           Target_Voltage;
        FloatS                           Delta_V;
        FloatS                           WaitAfterVectorStart;
        IntS                             Rev_Bit;
        StringM                          Trimming_Data;

       //Log
        BoolS                            Display_Val_Data;
        BoolS                            Char_Data;

        // class variables
        BoolS                            run_time_characterization;

    private:
        // characterization support
        static RegTrim_SearchB    *ParamPtr;
        void                       SetParamPtr() { ParamPtr = this; }
        static TMResultM           Callback();
        
    };

} // namespace TSB

#endif  // RegTrim_SearchB_H
