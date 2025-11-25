// *************************************************************************************
//  Module      : FuncTest.h
//  Description : Functional test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef EFUSE_T_H
#define EFUSE_T_H

#include <Unison.h>
#include "CoreFamily.h" 
#include <iostream>
#include <sstream>

enum FUNC_MODE_ENUM { 
    SETUP,              // Prepares a functional pattern for execution - not currently supported
    EXECUTE,            // Executes a previously setup functional pattern - not currently supported
    SETUP_AND_EXECUTE   // Prepares the functional pattern and executes it
};
enum EFUSE_BLOW_CONDITION_T { BLOW_ALL_CONDITION_T, BLOW_PROBER_START_ONLY_T, NOT_BLOW_T };

using namespace LTXC;

using namespace std;

namespace TSB 
{

    class EFUSE_T : public CoreFamily
    {
     public:
        EFUSE_T();
        virtual ~EFUSE_T() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();
        void             FuseData_chk(IntS Dnum, IntS F_data);

     protected:
        // locally defined parameter variables
//      PinML                            TestPins;
        PinML                            WritePin;
        PinML                            ReadPin;
        Levels                           LevelsSetup;
//      Levels                           LevelsSetup_rise;
//      Levels                           LevelsSetup_down;
        FunctionCall                     CallAfterSetup;
        EnumS<FUNC_MODE_ENUM>            TestMode;
//      StringS                          TestPatterns;
        StringS                          VectorFileProgramming;
//      StringS                          VectorFileProgramming_W;
        StringS                          WRStartLabel;
        StringS                          VectorFileRead;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             MinorID;
        BoolS                            DisablePatternDatalog;
        BoolS                            ExecuteSitesSerially;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;
        EnumS<EFUSE_BLOW_CONDITION_T>    ExecBlowCondition;
        BoolS                            Read_Only_SW;
        IntS                             Capture_Bit_Num;
        IntS                             efsue_Bit_Num;

        //write data
        StringM                          rd_data_f0;
        StringM                          rd_data_f1;
        StringM                          rd_data_f2;
        StringM                          rd_data_f3;
        StringM                          rd_data_f4;
        StringM                          rd_data_f5;
        StringM                          rd_data_f6;
        StringM                          rd_data_f7;
        StringM                          rd_data_f8;
        StringM                          rd_data_f9;
        StringM                          rd_data_f10;
        StringM                          rd_data_f11;
        StringM                          rd_data_f12;
        StringM                          rd_data_f13;
        StringM                          rd_data_f14;
        StringM                          rd_data_f15;
        StringM                          rd_data_f16;
        StringM                          rd_data_f17;
        StringM                          rd_data_f18;
        StringM                          rd_data_f19;
        StringM                          rd_data_f20;
        StringM                          rd_data_f21;
        StringM                          rd_data_f22;
        StringM                          rd_data_f23;
        StringM                          rd_data_f24;
        StringM                          rd_data_f25;
        StringM                          rd_data_f26;
        StringM                          rd_data_f27;
        StringM                          rd_data_f28;
        StringM                          rd_data_f29;
        StringM                          rd_data_f30;
        StringM                          rd_data_f31;
        StringS                          FuseDataString2Array(StringS rd_data_f,IntS reverse);

        IntS                             WriteStartOffset;
        IntS                             MaxRetryCount;
        IntS1D                           FData_Chk_Bit;
        IntS                             Reverse_rd_data;
        BoolS                            Log_Disp_SW;

        // class variables
        BoolS                            run_time_characterization;

        // class functions
        TMResultM                        SetupPhase();
        TMResultM                        TestPhase();
        
    private:
        // characterization support
        static EFUSE_T  *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();

    };

} // namespace TSB

#endif  // EFUSE_T
