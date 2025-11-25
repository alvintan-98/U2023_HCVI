// *************************************************************************************
//  Module      : SearchTest.h
//  Description : Search test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef SEARCHTEST_H
#define SEARCHTEST_H

#include <Unison.h>
#include "CoreFamily.h"
#include <iostream>
#include <iomanip>


//enum LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT };

using namespace LTXC;
using namespace std;

namespace TSB
{

    class SearchTest : public CoreFamily
    {
     public:
        SearchTest();
        virtual ~SearchTest() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        TM_RETURN    Execute();
        BoolM        ParamCheck();

     protected:
        // locally defined parameter variables
//      EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        Levels                           LevelsSetup;
        FunctionCall                     SearchSetupFunction;
        Axis                             SearchAxis;
        SearchAlgorithmS                 SearchAlgorithm;          
        FunctionCall                     StepSetupFunction;
        FunctionCall                     StepResultFunction;
        FunctionCall                     StepPostProcessFunction;
        BoolS                            TestPerPin;
        FloatM                           LowLimit;
        FloatM                           HighLimit;
//      LimitStruct                      LimitStructure;
        FunctionCall                     CallAfterSetup;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        IntS                             MinorID;
        BoolS                            DisableDatalog;
        TMResultM                        SimulatedTestResult;
        BoolS                            OutputRunTimeErrors;
        BoolS                            ExecuteSitesSerially;
        FloatM1D                         PerPinMeasurements;
        FloatM1D                         SimulatedPerPinMeasurements;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;
        // class variables
        BoolS                            run_time_characterization;
        Search                           local_search;
        
    private:
        // characterization support
        static SearchTest *ParamPtr;
        void         SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();
        static TMResultM PerPinCallback();
        // search support
        static BoolM SearchStepFunction();
        TMResultM ProcessSearchErrors(BoolS output_errors, SearchErrorsM search_result);

    };

} // namespace TSB


#endif  // SEARCHTEST_H
