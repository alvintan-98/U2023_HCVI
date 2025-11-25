// *************************************************************************************
//  Module      : DCTest.h
//  Description : DC test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef DCTEST_H
#define DCTEST_H

#include <Unison.h>
#include "CoreFamily.h"

//enum DC_LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT, USE_LEVELS_SETUP };

using namespace LTXC;

namespace TSB
{
    class DCTest2 : public CoreFamily
    {
     public:
        DCTest2();
        virtual ~DCTest2() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;


        TM_RETURN        Execute();
        BoolM            ParamCheck();

    protected:
        // locally defined parameter variables
        PinML                            TestPins;
        Levels                           LevelsSetup;
//      EnumS<DC_LIMITS_TYPE_ENUM>          TestLimitSource;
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
        FloatS                           InterSampleDelay;
        UnsignedS                        MeasurementAverages;
        EnumS<OPTIMIZATION_METHOD>       OptimizationMethod;
        IntS                             PresetPatternMinorID;
        BoolS                            DisablePatternDatalog;
        IntS                             MinorID;
        BoolS                            DisableDatalog;
        BoolS                            ExecuteSitesSerially;
        TMResultM                        SimulatedTestResult;
        FloatM1D                         PerPinMeasurements;
        FloatM1D                         SimulatedPerPinMeasurements;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;
        
        // class variables
        BoolS                            run_time_characterization;

    private:
        // characterization support
        static DCTest2   *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();
        
    };

} // namespace TSB

#endif  // DCTEST_H
