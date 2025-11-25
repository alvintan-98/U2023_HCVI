// *************************************************************************************
//  Module      : GenericTest.h
//  Description : Generic test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h"

namespace LTXC 
{

    /** @file
    @brief Defines @ref GenericTestMethod "GenericTest" Test Method */
    /** @brief %Test method used for executing arbitrary FunctionCall objects */
    class GenericTest : public LTXC::CoreFamily
    {
     
     public:
        GenericTest();
        virtual ~GenericTest() { }

        // method entry points
        /** @defgroup GenericTestMethod Generic Test Method
        @{
        @ingroup Methods
        @par Generic Test Description
                
        The Generic Test Method allows the user to insert any arbitrary
        collection of FunctionCall or Levels objects for sequential 
        execution. Any FunctionCall objects executed which return a 
        #TM_RESULT have the returned result summed into the 
        result returned by the method.
        @note The SimulatedTestResult overrides the results of all GenericTest
        rows, when running in simulation. To allow the row values to have
        affect when simulating, the SimulatedTestResult cell contents must
        be explicitly cut.
        */
        /**
        For GenericTest, the primary task is to iterate through the list
        of entered objects and execute them. If any FunctionCall objects 
        executed return a TMResultM or EnumM<#TM_RESULT>, results from
        those routines will be included in the overall result from the
        test (see DLOG::AccumulateResults()).
        
        A breakpoint named AfterRow is available to allow stopping the 
        program after each object has executed.
        
        @copydetails MethodCommonEntryExecute 
        */
        TM_RETURN        Execute();
        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();
        /** In GenericTest the Initialize is used to find the number of rows (objects) to execute,
        and to initialize the row results to #TM_NOTEST. */
        BoolM            Initialize();
        /** @} */

    protected:
        // locally defined parameter variables
        /** @addtogroup GenericTestMethod
        @{
        @ingroup Methods
        */
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;
        /** @copydetails MethodExecuteSitesSerially */
        BoolS                            ExecuteSitesSerially;
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;
        /** Each object executed in the method has its own enable. If the enable is
        TRUE (the default), the object is executed. If the expression
        evaluates to FALSE, the execution of this object is skipped.
        */
        ArrayOfBoolS                     RowEnable;
        /** FunctionCall or Levels Object for execution.*/
        ArrayOfObjectS                   RowObject;
        /** Each object executed in the method has its own override. If the override is
        TRUE, test results generated when the object is executed are ignored. If the expression
        evaluates to FALSE (the default), test results (of type #TM_RESULT) if any,
        from the execution of this object are included in the test block result.
        */
        ArrayOfBoolS                     OverrideRowFails;
        /** Any FunctionCall object that returns a #TM_RESULT will set the result
        for the row to the result returned from executing the object. These results
        (except for those with OverrideRowFails set TRUE) are combined to create 
        the result for the GenericTest in the block.
        All other return types are ignored, and RowResult is set to #TM_PASS.
        */
        ArrayOfEnumM<TM_RESULT>          RowResult;
        /** @copydetails MethodSimulatedTestResult 
        @note The SimulatedTestResult overrides the results of all GenericTest
        rows, when running in simulation. To allow the row values to have
        affect when simulating, the SimulateRowResults parameter must
        be set to TRUE.
        */
        TMResultM                        SimulatedTestResult;
        /** If set to FALSE (the default) then the value of
        SimulatedTestResult is always used for the method result when
        executed in simulation.  If set to TRUE then the actual result
        of the execution of the rows defined in the method is used for
        the method result.  This allows the user to have
        simulation-specific code in the routines used in the rows, and
        allows the program flow to be tested dependent on those results.
        */
        BoolS                            SimulateRowResults;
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
        /** @endcond */
        
    private:
        // characterization support
	      static GenericTest *ParamPtr;
        void               SetParamPtr() { ParamPtr = this; }
        /** @addtogroup GenericTestMethod
        @{
        @ingroup Methods
        */
        /** @copydetails MethodCallback() */
        static TMResultM   ExecuteRows();
        /** @} */
        
    };

} // namespace LTXC
