// *************************************************************************************
//  Module      : FreqTrim_Search_OSC_VREW.h
//  Description : Frequency test include file
//
//  Copyright 2012 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2012.12.21]  (SHK)Kawamoto       First Edit(Base:FreqTrim_Search_OSC_VREW_v102.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#ifndef FREQTEST_H
#define FREQTEST_H

#include <Unison.h>
#include "CoreFamily.h"
#include <iostream>
#include <iomanip>

//enum LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT };

// local enumerated types
enum FREQ_TEST_METHOD_ENUM { 
    ASYNCHRONOUS,   // Frequency measurement is not required to be stimulated by a digital pattern 
    SYNCHRONOUS     // Frequency measurement is triggered as defined in an associated test pattern or burst
};

using namespace LTXC;
using namespace std;

namespace TSB
{

    class FreqTrim_Search_OSC_VREW : public CoreFamily
    {
     public:
        FreqTrim_Search_OSC_VREW();
        virtual ~FreqTrim_Search_OSC_VREW() { }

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
        StringS                          WRStartLabel;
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

       // Trim 
//      PinML                            TrimSetPin;
        PinML                            TrimSetPin;
        IntS                             TrimBit_Num;
        IntS                             TrimDataCnt;
        IntS                             TrimStaAddr;
        IntS1D                           TrimCode_Num;
        IntS                             Default_TrimBit_Num;
        IntS                             Start_TrimBit0;
        IntS                             Start_TrimBit1;
        IntS                             Rev_Bit;
        FloatS                           Target_Freq;
        FloatS                           WaitAfterVectorStart;
        IntM                             Trim_LowLimit;
        IntM                             Trim_HighLimit;

        //Reg trim
        ArrayOfBoolS                     IterEnable;
        ArrayOfStringM                   Set_TrimD;
        ArrayOfIntS                      TrimSetBit_Num;
        ArrayOfIntS                      TrimSetDataCnt;
        ArrayOfIntS                      TrimSetStaAddr;
        ArrayOfStringS                   WRStartLabelR;
        ArrayOfUnsignedS                 WRStartOffsetR;
        ArrayOfBoolS                     CharData_SetPar_SW;
        ArrayOfIntS                      SetParBit_def;
        ArrayOfIntS                      SetParBit_sta;
        ArrayOfIntS                      SetParBit_spa;
        ArrayOfStringS                   comment;

        //efuse data
        StringM                          Trimming_Data;

       //Log
        BoolS                            Display_Val_Data;
        BoolS                            Log_Disp_SW;
        BoolS                            Char_Data;
	UnsignedM1D			 efuse_wr_data;

        // sub function
        void             Exec_Trim_wr_S(IntM TTBData, StringS TrimStaAddrX, UnsignedS TrimStaOffset, IntS TrimBit_NumX, IntS TrimDataCntX, Sites WrSites);
        void             Exec_Trim_wr_SS(IntS TTBData, StringS TrimStaAddrX, UnsignedS TrimStaOffset, IntS TrimBit_NumX, IntS TrimDataCntX, Sites WrSites);
        void             Print_Trim(SiteIter dut0, IntS F_Trim_Value_O);
        void             Print_Trim2(SiteIter dut0, IntS F_Trim_Value, IntS F_Trim_Value_O, FloatS F_get_Value_O);
        
    private:
        // characterization support
        static FreqTrim_Search_OSC_VREW *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();
        
    };

} // namespace TSB

#endif  // FREQTEST_H
