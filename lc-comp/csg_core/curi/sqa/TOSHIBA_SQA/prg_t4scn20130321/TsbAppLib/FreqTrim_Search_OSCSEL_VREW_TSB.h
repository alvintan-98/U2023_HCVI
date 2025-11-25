// *************************************************************************************
//  Module      : FreqTrim_Search_OSCSEL.h
//  Description : Frequency test include file
//
//  Copyright 2012 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2012.12.21]  (SHK)Kawamoto       First Edit(Base:FreqTrim_Search_OSCSEL_VREW_v100.alg)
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

    class FreqTrim_Search_OSCSEL_VREW : public CoreFamily
    {
     public:
        FreqTrim_Search_OSCSEL_VREW();
        virtual ~FreqTrim_Search_OSCSEL_VREW() { }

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
        PinML                            TrimSetPin_OSCSEL;
        IntS                             TrimBit_Num_OSCSEL;
        IntS                             TrimDataCnt_OSCSEL;
        IntS                             TrimStaAddr_OSCSEL;
        IntS1D                           TrimCode_Num_OSCSEL;
        IntS                             Default_TrimBit_Num_OSCSEL;
        IntS                             Rev_Bit_OSC;
        FloatS                           Target_Freq;
        FloatS                           WaitAfterVectorStart;

        //Reg trim
        StringM                          Set_Trimming_Data;
        IntS                             TrimSetBit_Num;
        IntS                             TrimSetDataCnt;
        IntS                             TrimSetStaAddr;
        StringS                          WRStartLabelR;

        //efuse data
        StringM                          Trimming_Data_OSCSEL;

       //Log
        BoolS                            Display_Val_Data;
        BoolS                            Log_Disp_SW;

        // sub function
        void             Exec_Trim_wr_S(IntM TTBData, StringS TrimStaAddrX, IntS TrimBit_NumX, IntS TrimDataCntX, Sites WrSites);
        void             Print_Trim_OSC(SiteIter dut0, IntS F_Trim_Value_O, FloatS F_get_Value_O);
        
    private:
        // characterization support
        static FreqTrim_Search_OSCSEL_VREW *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();
        
    };

} // namespace TSB

#endif  // FREQTEST_H
