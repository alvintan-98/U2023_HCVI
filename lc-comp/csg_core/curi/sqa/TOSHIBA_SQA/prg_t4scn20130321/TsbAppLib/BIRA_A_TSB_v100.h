// *************************************************************************************
//  Module      : BIRA_A_TSB.h
//  Description : BIRA_A test include file
//
//  Copyright 2013 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2013.01.11]  (SHK)Kawamoto       First Edit(Base:BIRA_A_v451.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#ifndef BIRA_A_H
#define BIRA_A_H

#include <Unison.h>
#include "CoreFamily.h" 
#include <iostream>
#include <iomanip>


enum BIRA_INIT_SWITCH { BIRA_TEST_INIT_OFF, BIRA_TEST_INIT_ON, BIRA_TEST_INIT_ON_2ND };

using namespace LTXC;
using namespace std;

namespace TSB 
{

    class BIRA_A : public CoreFamily
    {
     public:
        BIRA_A();
        virtual ~BIRA_A() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
        StringS                          bistflg_VectorFile;
        StringS                          judgeflg_VectorFile;
        StringS                          rd_VectorFile;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             MinorID;
        BoolS                            DisableDatalog;
        BoolS                            DisablePatternDatalog;
        BoolS                            ExecuteSitesSerially;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;

        EnumS<BIRA_INIT_SWITCH>          BIRA_Test_Init;
        BoolS                            LogMode;

        PinML                            TestPins_bist;
        PinML                            TestPins_judge;
        PinML                            TestPins_rd;
        ArrayOfIntS                      rd_SoftMacro_Bit;
        BoolS                            rd_Spare_SW;
        IntM                             result;
        IntM                             result2;
        IntM                             result3;
        IntM                             data;
        IntM                             Spflg;
        IntM                             rdflg;
        IntS                             ftest_data;
        IntS                             ftest_info;
        IntM1D                           rd_data;
        IntM1D                           rd_info;
        BoolM                            Disdut1;
        BoolM                            Disdut2;

        // sub function
        IntS                             rd_judge( SiteIter Dnum );
        BoolS                            IsStartedByProber();

       
        // class variables
        BoolS                            run_time_characterization;

       //Log
        BoolS                            Log_Disp_SW;

        // class functions
        TMResultM                        SetupPhase();
        
    private:
        // characterization support
        static BIRA_A  *ParamPtr;
        void                 SetParamPtr() { ParamPtr = this; }
        static TMResultM     Callback_B();

    };

} // namespace TSB

#endif  // BIRA_A_H
