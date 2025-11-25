// *************************************************************************************
//  Module      : FuncTest.h
//  Description : Functional test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef FUNCTEST_H
#define FUNCTEST_H

#include <Unison.h>
#include "CoreFamily.h" 

enum FUNC_MODE_ENUM { 
    SETUP,              // Prepares a functional pattern for execution - not currently supported
    EXECUTE,            // Executes a previously setup functional pattern - not currently supported
    SETUP_AND_EXECUTE   // Prepares the functional pattern and executes it
};

using namespace LTXC;

namespace TSB 
{

    class FuncTest : public CoreFamily
    {
     public:
        FuncTest();
        virtual ~FuncTest() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        PinML                            TestPins;
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
        EnumS<FUNC_MODE_ENUM>            TestMode;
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
        
        // class variables
        BoolS                            run_time_characterization;

        // class functions
        TMResultM                        SetupPhase();
        TMResultM                        TestPhase();
        
    private:
        // characterization support
        static FuncTest  *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();

    };

} // namespace TSB

#endif  // FUNCTEST_H
