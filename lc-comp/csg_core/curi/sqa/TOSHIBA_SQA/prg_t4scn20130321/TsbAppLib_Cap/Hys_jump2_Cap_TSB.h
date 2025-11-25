// *************************************************************************************
//  Module      : Hys_jump2_Cap.cpp
//  Description : Hys test method
//
//  Copyright 2013 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2013.01.11]  (SHK)Kawamoto       First Edit(Base:Hys_v100_jump2_sanokou.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#ifndef Hys_jump2_Cap_H
#define Hys_jump2_Cap_H
#include <Unison.h>
#include "CoreFamily.h" 
#include <iostream>
#include <iomanip>
#include <math.h>

//enum FUNC_MODE_ENUM { 
//    SETUP,              // Prepares a functional pattern for execution - not currently supported
//    EXECUTE,            // Executes a previously setup functional pattern - not currently supported
//    SETUP_AND_EXECUTE   // Prepares the functional pattern and executes it
//};

enum SLOPE_Hys
     {
         SLOPE_Hys_UpDown,
         SLOPE_Hys_DownUp,
         SLOPE_Hys_Up,
         SLOPE_Hys_Down
     };
enum Input_Hys
     {
         Input_Hys_VIH,
         Input_Hys_VIL,
         Input_Hys_DPS,
         Input_Hys_PMU,
//       Input_Hys_UDC,
//       Input_Hys_MDC
     };

using namespace LTXC;
using namespace std;

namespace TSB 
{

    class Hys_jump2_Cap : public CoreFamily
    {
     public:
        Hys_jump2_Cap();
        virtual ~Hys_jump2_Cap() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        PinML                            TestPins;
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
        FunctionCall                     CallAfterSetupHys;
//      EnumS<FUNC_MODE_ENUM>            TestMode;
        StringS                          TestPatterns;
        StringS                          TestPatternsHys;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             MinorID;
        BoolS                            DisablePatternDatalog;
        BoolS                            ExecuteSitesSerially;
//      BoolS                            CharacterizationEnable;
//      Margin                           CharacterizationObject;
        BoolS                            DisableDatalog;


        //Hys 
        EnumS<SLOPE_Hys>                 Slope;
        EnumS<Input_Hys>                 InputSource;
        PinML                            InputPin;
        FloatS                           InputLow;
        FloatS                           InputHigh;
        FloatS                           JumpStep;
        FloatS                           InputEndLev;
        FloatS                           InputStep;
        FloatS                           InputWait;

        BoolS                            by_waveform;

       //limit
        FloatM                           Vp_Limit_Low;
        FloatM                           Vp_Limit_High;
        FloatM                           Vn_Limit_Low;
        FloatM                           Vn_Limit_High;
        FloatM                           Vh_Limit_Low;
        FloatM                           Vh_Limit_High;


        // class variables
        BoolS                            run_time_characterization;
        BoolS                            debugation;

        // class functions
        TMResultM                        TestPhase();

        void                             Force_Hyspin(FloatS input);
        
    private:
        // characterization support
        static Hys_jump2_Cap  *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();
        IntM             Vout;
        IntM             VoutRef;
        IntM             VoutChange;
        

    };

} // namespace TSB

#endif  // FUNCTEST_H
