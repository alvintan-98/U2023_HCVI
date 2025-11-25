// *************************************************************************************
//  Module      : Counter_Output_TSB.h
//  Description : Counter_Output test include file
//
//  Copyright 2012 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2012.12.21]  (SHK)Kawamoto       First Edit(Base:Counter_Output_v103.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#ifndef Counter_Output_TSB_H
#define Counter_Output_TSB_H

#include <Unison.h>
#include "CoreFamily.h" 
#include <iostream>
#include <iomanip>

using namespace LTXC;
using namespace std;

namespace TSB 
{

    class Counter_Output : public CoreFamily
    {
     public:
        Counter_Output();
        virtual ~Counter_Output() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
//      PinML                            TestPins;
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
//      EnumS<FUNC_MODE_ENUM>            TestMode;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             MinorID;
        BoolS                            DisablePatternDatalog;
        BoolS                            DisableDatalog;
        BoolS                            ExecuteSitesSerially;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;

        IntS                             Cap_Size; 
        IntM                             Counter_LowLimit;
        IntM                             Counter_HighLimit;

        
        // class variables
        BoolS                            run_time_characterization;

       //Log
        BoolS                            Log_Disp_SW;

       //test
        ArrayOfBoolS                     IterEnablePatt;
        ArrayOfPinML                     GetPins;
        ArrayOfStringS                   TestPatterns;

       //Judge
        ArrayOfBoolS                     IterEnable;
        ArrayOfIntS                      Diff_Judge_Ex1;
        ArrayOfIntS                      Diff_Judge_Ex2;
        ArrayOfIntM                      Diff_Judge_LowLimit;
        ArrayOfIntM                      Diff_Judge_HighLimit;

        // class functions
        TMResultM                        SetupPhase();
        TMResultM                        TestPhase();
        
    private:
        // characterization support
        static Counter_Output  *ParamPtr;
        void                 SetParamPtr() { ParamPtr = this; }
        static TMResultM     Callback();

    };

} // namespace TSB

#endif  // CID_READ_TSB_H
