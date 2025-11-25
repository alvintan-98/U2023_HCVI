// *************************************************************************************
//  Module      : AcTrim_Search_TSB.h
//  Description : Search test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef AcTrim_Search_TSB_H
#define AcTrim_Search_TSB_H

#include <Unison.h>
#include "CoreFamily.h"
#include <iostream>
#include <iomanip>


//enum LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT };

using namespace LTXC;
using namespace std;

namespace TSB
{

    class AcTrim_Search : public CoreFamily
    {
     public:
        AcTrim_Search();
        virtual ~AcTrim_Search() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        TM_RETURN    Execute();
        BoolM        ParamCheck();

     protected:
        // locally defined parameter variables
        PinML                            TestPins;
        Levels                           LevelsSetup;
        FunctionCall                     SearchSetupFunction;
        Axis                             SearchAxis;
        DigitalSearchAlgorithmS          SearchAlgorithm;
        StringS                          SearchPattern;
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
//      BoolS                            ExecuteSitesSerially;
        FloatM1D                         PerPinMeasurements;
        FloatM1D                         SimulatedPerPinMeasurements;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;
        // class variables
        BoolS                            run_time_characterization;
        Search                           local_search;

        ArrayOfBoolS                     IterEnable;
        ArrayOfFloatS                    AC_Val_min;
        ArrayOfFloatS                    AC_Val_max;
        ArrayOfStringS                   Trim_Val;

       // Trim 
        StringM                          Trimming_Data;

        //Log
        BoolS                            Log_sw;
        BoolS                            Log_Disp_SW;

       
    private:
        // characterization support
        static AcTrim_Search *ParamPtr;
        void         SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();
        static TMResultM PerPinCallback();
        // search support
        static BoolM SearchStepFunction();
        TMResultM ProcessSearchErrors(BoolS output_errors, SearchErrorsM search_result);

    };

} // namespace TSB


#endif  // AcTrim_Search_TSB_H
