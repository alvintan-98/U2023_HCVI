// *************************************************************************************
//  Module      : IODR_Trim_SearchB.h
//  Description : DC test method
//
//  Copyright 2012 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2012.12.26]  (SHK)Kawamoto       First Edit(Base:IODR_Trim_SearchB_v102.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************


#ifndef IODR_Trim_SearchB_H
#define IODR_Trim_SearchB_H

#include <Unison.h>
#include "CoreFamily.h"
#include <iostream>
#include <iomanip>

//enum DC_LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT, USE_LEVELS_SETUP };

using namespace LTXC;

using namespace std;

namespace TSB
{
    class IODR_Trim_SearchB : public CoreFamily
    {
     public:
        IODR_Trim_SearchB();
        virtual ~IODR_Trim_SearchB() { }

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
        FloatM                           PMU_IS;
        FloatM                           ForceRange;
        FloatM                           MeasureRange;
        FloatM                           LowLimit;
        FloatM                           HighLimit;
        FloatM                           LowLimitV;
        FloatM                           HighLimitV;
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
        FloatS                           Target_R;
        FloatS                           Delta_R;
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
        static IODR_Trim_SearchB    *ParamPtr;
        void                       SetParamPtr() { ParamPtr = this; }
        static TMResultM           Callback();
        
    };

} // namespace TSB

#endif  // IODR_Trim_SearchB_H
