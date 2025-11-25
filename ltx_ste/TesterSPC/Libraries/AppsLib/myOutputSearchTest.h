// *************************************************************************************
//  Module      : myOutputSearchTest.h
//  Description : Output search test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef MYOUTPUTSEARCHTEST_H
#define MYOUTPUTSEARCHTEST_H

#include <Unison.h>
#include "CoreFamily.h"

#define READ_SEARCH_LAST_PASS_SIM_VALUE_FIXED   0

enum LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT };

using namespace LTXC;

namespace LTXCapps
{

    class myOutputSearchTest : public CoreFamily
    {
     public:
        myOutputSearchTest();
        virtual ~myOutputSearchTest() { }
                                        // supports PinType DigitalPin
        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;


        TM_RETURN    Execute();
        BoolM        ParamCheck();

     protected:
        // locally defined parameter variables
        PinML                            TestPins;
        EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        EnumM<DIGITAL_SEARCH_STATUS>     SearchStatus;
        Levels                           LevelsSetup;
        FunctionCall                     SearchSetupFunction;
        Axis                             SearchAxis;
        DigitalSearchAlgorithmS          SearchAlgorithm;
        StringS                     SearchPattern;
        BoolS                            TestPerPin;
        FloatM                           LowLimit;
        FloatM                           HighLimit;
        LimitStruct                      LimitStructure;
        FunctionCall                     CallAfterSetup;
        FunctionCall                     CallAtEnd;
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

    private:
        // characterization support
        static myOutputSearchTest *ParamPtr;
        void                    SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();

    };

} // namespace LTXCapps

#endif  // MYOUTPUTSEARCHTEST_H
