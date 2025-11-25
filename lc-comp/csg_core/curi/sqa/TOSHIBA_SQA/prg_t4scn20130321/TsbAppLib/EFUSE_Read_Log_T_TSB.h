// *************************************************************************************
//  Module      : EFUSE_Read_Log_T.h
//  Description : Functional test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef EFUSE_Read_Log_T_TSB_H
#define EFUSE_Read_Log_T_TSB_H

#include <Unison.h>
#include "CoreFamily.h" 
#include <iostream>

//enum FUNC_MODE_ENUM { 
//    SETUP,              // Prepares a functional pattern for execution - not currently supported
//    EXECUTE,            // Executes a previously setup functional pattern - not currently supported
//    SETUP_AND_EXECUTE   // Prepares the functional pattern and executes it
//};

using namespace LTXC;

using namespace std;

namespace TSB 
{

    class EFUSE_Read_Log_T_TSB : public CoreFamily
    {
     public:
        EFUSE_Read_Log_T_TSB();
        virtual ~EFUSE_Read_Log_T_TSB() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
//      PinML                            TestPins;
        PinML                            GetPins;
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
//      EnumS<FUNC_MODE_ENUM>            TestMode;
        StringS                          TestPatterns;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             MinorID;
        BoolS                            DisablePatternDatalog;
        BoolS                            ExecuteSitesSerially;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;

        IntS                             Capture_Bit_Num;
        IntS                             efsue_Bit_Num;
        
        IntS1D                           Get_Cnt_Bit;
        IntS1D                           Get_Cnt_Num;
        StringS1D                        Log_Comment;
        BoolS1D                          Rev_SW;

        // sub function
        
        // class variables
        BoolS                            run_time_characterization;

        // class functions
        TMResultM                        SetupPhase();
        TMResultM                        TestPhase();
        
    private:
        // characterization support
        static EFUSE_Read_Log_T_TSB  *ParamPtr;
        void                 SetParamPtr() { ParamPtr = this; }
        static TMResultM     Callback();

    };

} // namespace TSB

#endif  // EFUSE_Read_Log_T_TSB_H
