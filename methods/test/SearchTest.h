// *************************************************************************************
//  Module      : SearchTest.h
//  Description : Search test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h"

namespace LTXC
{

    /** @file
    @brief Defines @ref SearchTestMethod "SearchTest" Test Method */
    /** @brief %Test method used to search for a value */
    class SearchTest : public LTXC::CoreFamily
    {
     public:
        SearchTest();
        virtual ~SearchTest() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        /** @defgroup SearchTestMethod SearchTest Test Method
        @{
        @ingroup Methods

        The SearchTest method provides a general purpose engine for
        finding transition points on parameters or expressions.

        The minimum requirements to perform a search are an Axis object
        defining the parameter(s) and/or expression(s) to be varied,
        and a FunctionCall object defining the test to perform to
        detect pass/fail.

        Several search algorithms are available.

        Exceptions are available that allow insertion of user-defined
        actions during the search process.

        This method is valid for pins designated as
        #PINTYPE_DIGITAL_PIN, #PINTYPE_POWER_PIN, and
        #PINTYPE_VI_PIN in the Adapterboard PinType. However, the
        PinTypes cannot be a mix of types in a single call.

        @par Return values

        The test result of the Execute method is returned in the block
        Result field.

        When TestPerPin is FALSE, the search return value will be
        returned in the Value field.

        When TestPerPin is TRUE, the Value field is unused and the
        individual measurements for the tested pins are returned in
        PerPinMeasurements.

        @par Exceptions

        SearchSetupFunction and CallAtEnd are the available exception
        points.

        @par Datalogging

        The results of the SearchTest are datalogged.

        The MinorID may be user-defined for the SearchTest portion of
        the datalog.

        @par Characterization support

        SearchTest supports run-time characterization of the
        measurement. The user must take care not to specify a variance
        in the Margin object that varies the same parameter as that
        used in the SearchTest.
                
        */
        /** @copydetails MethodCommonEntryExecute 
        
        @par Search
        
        In the case of the SearchTest, the primary task it performs is
        to execute the Search object created using the user-supplied
        #SearchAxis and #StepResultFunction FunctionCall.

        The search that is executed and the Callback routine used
        depends on whether #TestPerPin is true or false.
        */
        TM_RETURN    Execute();
        /** @copydetails MethodCommonEntryParamCheck
        
        In the case of the SearchTest, the ParamCheck() performs many
        validity checks, including:
        - a valid Search object was created
        - a valid Search Axis object was supplied
        - a valid #StepResultFunction FunctionCall was supplied which returns a BoolM
        - if #TestPerPin, does the Search Axis have pins defined.
        */
        BoolM        ParamCheck();
        /** @} */

     protected:
        // locally defined parameter variables
        /** @addtogroup SearchTestMethod
        @{
        */
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;
        /** @copydetails MethodDisableDatalog */
        BoolS                            DisableDatalog;
        /** @copydetails MethodExecuteSitesSerially */
        BoolS                            ExecuteSitesSerially;
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;
        /** @copydetails MethodTestLimitSource */
        EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        /** @copydetails LimitStruct */
        LimitStruct                      LimitStructure;
        /** @copydetails MethodMinorID */
        IntS                             MinorID;
        /** @copydetails MethodLowLimit */
        FloatM                           LowLimit;
        /** @copydetails MethodHighLimit */
        FloatM                           HighLimit;
        /** @copydetails MethodDatalogText */
        StringS                          DatalogText;
        /** @copydetails MethodFailBin */
        Bin                              FailBin;
        /**
        SearchSetupFunction - An optional FunctionCall object allowing execution of any 
        valid Unison function. This routine will be executed after execution of 
        the optional LevelsObject, but prior to performing the test.
        
        If the SearchSetupFunction routine has a return type of TMResultM or EnumM<#TM_RESULT>, 
        its return value will be included in the block test result:
        
        @starttable
          @startrow
             @header{ Return Value }
             @header{ Previous Block Test Result }
             @header{ Resultant Block Test Result }
          @endrow
          @startrow
             @cell{ #TM_PASS }
             @cell{ #TM_NOTEST }
             @cell{ #TM_PASS }
          @endrow
          @startrow
             @cell{ #TM_PASS }
             @cell{ Not #TM_NOTEST }
             @cell{ no change }
          @endrow
          @startrow
             @cell{ Not #TM_PASS }
             @cell{ #TM_NOTEST or #TM_PASS }
             @cell{ FunctionCall result }
          @endrow
          @startrow
             @cell{ Not #TM_PASS }
             @cell{ Not (#TM_NOTEST or #TM_PASS) }
             @cell{ no change }
          @endrow
        @endtable
        If the block test return type is other than TMResultM or EnumM<#TM_RESULT>, 
        it will be ignored.
                  
        If ExecuteSitesSerially is enabled, the FunctionCall will be executed 
        for each site prior to the test.
        */
        FunctionCall                     SearchSetupFunction;
        /**
        OutputRunTimeErrors - Boolean expression that causes search runtime errors 
        to be written to the DataViewer if set to TRUE. The default value 
        for this parameter is FALSE.
        */
        BoolS                            OutputRunTimeErrors;
        /**
        TestPerPin - Boolean expression that causes the search to return an individual 
        measurement for each pin defined in the Axis pin field if set to TRUE.

        @starttable
          @startrow
             @header{ Value }
             @header{ Per Pin Values? }
             @header{ Result Destination }
          @endrow
          @startrow
             @cell{ FALSE }
             @cell{ No }
             @cell{ Value field }
          @endrow
          @startrow
             @cell{ TRUE }
             @cell{ Yes }
             @cell{ PerPinMeasurements field }
          @endrow
        @endtable
        The default value for this parameter is FALSE.
        */
        BoolS                            TestPerPin;
        /**
        SearchAxis - A required Axis object defining the values varied during execution 
        of the search.
        */
        Axis                             SearchAxis;
        /**
        SearchAlgorithm - #SEARCH_ALGORITHM expression selects search algorithm used.
        
        Available methods are:
        
        @starttable
          @startrow
             @header{ Value }
             @header{ Method }
          @endrow
          @startrow
             @cell{ #SEARCH_BINARY }
             @cell{ Standard binary search }
          @endrow
          @startrow
             @cell{ #SEARCH_LINEAR }
             @cell{ Standard linear search }
          @endrow
          @startrow
             @cell{ #SEARCH_BIN_LIN }
             @cell{ Coarse binary\, fine linear search }
          @endrow
          @startrow
             @cell{ #SEARCH_LIN_LIN }
             @cell{ Coarse linear\, fine linear search }
          @endrow
          @startrow
             @cell{ #SEARCH_PASS_TO_FAIL }
             @cell{ Linear pass to fail search }
          @endrow
          @startrow
             @cell{ #SEARCH_FAIL_TO_PASS }
             @cell{ Linear fail to pass search }
          @endrow
        @endtable       
        The default value for this parameter is #SEARCH_BINARY.
        */
        SearchAlgorithmS                 SearchAlgorithm;          
        /**
        StepSetupFunction - An optional FunctionCall object allowing execution of any 
        valid Unison function. This routine will be executed after programming the 
        axis step value, but prior to performing the StepResultFunction.
        
        The StepSetupFunction is allowed to have any return type, however the return 
        value will be ignored.
        */
        FunctionCall                     StepSetupFunction;
        /**
        StepResultFunction - A required FunctionCall object allowing execution of any 
        valid Unison function that has a BoolM return value. This routine will be executed 
        after programming the axis step value and its return value will be used to 
        determine the step pass/fail status.
        */
        FunctionCall                     StepResultFunction;
        /**
        StepPostProcessFunction - An optional FunctionCall object allowing execution of any 
        valid Unison function. This routine will be executed after programming the 
        axis step value and executing the StepResultFunction, but before programming 
        the next axis step.
        
        The StepPostProcessFunction is allowed to have any return type, however the return 
        value will be ignored.
        */
        FunctionCall                     StepPostProcessFunction;
        /** @copydetails MethodPerPinMeasurements */
        FloatM1D                         PerPinMeasurements;
        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;
        /** @copydetails MethodSimulatedPerPinMeasurements */
        FloatM1D                         SimulatedPerPinMeasurements;
        /** @copydetails MethodCharacterizationEnable */
        BoolS                            CharacterizationEnable;
        /** @copydetails MethodCharacterizationObject */
        Margin                           CharacterizationObject;
        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */
        // class variables
        /** @cond OMIT */
        BoolS                            run_time_characterization;
        Search                           local_search;
        /** @endcond */
        
    private:
        // characterization support
        static SearchTest *ParamPtr;
        void         SetParamPtr() { ParamPtr = this; }
        /** @addtogroup SearchTestMethod
        @{
        @ingroup Methods
        */
        /** @copydetails MethodCallback() 
        This is the callback routine used if the SearchTest #TestPerPin 
        parameter is FALSE.
        */
        static TMResultM Callback();
        /** @copydetails MethodCallback()
        PerPinCallback() is used if the SearchTest #TestPerPin parameter 
        is TRUE. 
        */
        static TMResultM PerPinCallback();
        /** @} */
        // search support
        static BoolM SearchStepFunction();
        TMResultM ProcessSearchErrors(BoolS output_errors, SearchErrorsM search_result);

    };

} // namespace LTXC
