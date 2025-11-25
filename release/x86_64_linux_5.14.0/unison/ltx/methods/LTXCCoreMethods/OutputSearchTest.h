// *************************************************************************************
//  Module      : OutputSearchTest.h
//  Description : Output search test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h"

#define READ_SEARCH_LAST_PASS_SIM_VALUE_FIXED   0

namespace LTXC
{

    /** @file
    @brief Defines @ref OutputSearchTestMethod "OutputSearchTest" Test Method */
    /** @brief %Test method used to search for a value based on digital pattern execution */
    class OutputSearchTest : public LTXC::CoreFamily
    {
     public:
        OutputSearchTest();
        virtual ~OutputSearchTest() { }
                                        // supports PinType DigitalPin
        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        /** @defgroup OutputSearchTestMethod OutputSearchTest Test Method
        @{
        @ingroup Methods

        The OutputSearchTest method provides a general purpose engine for
        finding transition points on parameters or expressions, when the
        pass or fail determination is the result of a digital pattern.
        This method is a wrapper for the Digital.ExecuteSearch() API.
        The method performs the search by varying the Spec parameters via an Axis object,
        looking for the pass/fail boundary. Search step calculations are based
        on the selected #DIGITAL_SEARCH_ALGORITHM search algorithm.
                
        This method can only search on pins designated as
        #PINTYPE_DIGITAL_PIN in the Adapterboard PinType.
        
        */

        /** @copydetails MethodCommonEntryExecute 
        
        @par OutputSearch
        
        In the case of the OutputSearchTest, the primary task it
        performs is to execute the Search object created using the
        user-supplied #TestPins, #SearchAxis, and digital pattern.

        The search results returned depend on whether #TestPerPin is
        true or false. If #TestPerPin is True, the OutputSearch datalogs
        the search values found for each pin. If #TestPerPin is False,
        the OutputSearch datalogs the last passing value across all
        #TestPins.

        Breakpoints are provided at AfterSetup and AfterFail.
        */
        TM_RETURN    Execute();
        /** @copydetails MethodCommonEntryParamCheck 
        @par OutputSearch
        
        In the case of the OutputSearchTest, the ParamCheck()
        checks that there are valid DigitalPins, a valid Pattern 
        Burst, and a valid Axis object.
        */
        BoolM        ParamCheck();
        /** @} */

     protected:
        // locally defined parameter variables
        /** @addtogroup OutputSearchTestMethod
        @{
        @ingroup Methods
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
        /** @copydetails MethodLimitStructure */
        LimitStruct                      LimitStructure;
        /** @copydetails MethodMinorID */
        IntS                             MinorID;
        /** @copydetails SearchTest::LowLimit */
        FloatM                           LowLimit;
        /** @copydetails SearchTest::HighLimit */
        FloatM                           HighLimit;
        /** @copydetails MethodDatalogText */
        StringS                          DatalogText;
        /** @copydetails MethodFailBin */
        Bin                              FailBin;
        /** @copydetails SearchTest::SearchSetupFunction */
        FunctionCall                     SearchSetupFunction;
        /** @copydetails SearchTest::OutputRunTimeErrors */
        BoolS                            OutputRunTimeErrors;
        /** @copydetails SearchTest::TestPerPin 
        When FALSE, the measurement datalogged (and not returned) is the
        last passing Axis value for all pins combined.
        */
        BoolS                            TestPerPin;
        /** @copydetails MethodTestPins         
        These are the pins on which the search is performed. The
        pins must all be #PINTYPE_DIGITAL_PIN.
        @note The search is performed on the method TestPins. Pins in the Axis object
        are ignored.
        */
        PinML                            TestPins;
        /** @copydetails SearchTest::SearchAxis 
        @note The search is performed on the method TestPins. Pins in the Axis object
        are ignored.
        */
        Axis                             SearchAxis;
        /**
        SearchAlgorithm - #DIGITAL_SEARCH_ALGORITHM expression selects search algorithm used.
        
        Available methods are:
        
        @starttable
          @startrow
             @header{ Value }
             @header{ Method }
          @endrow
          @startrow
             @cell{ #DIGITAL_SEARCH_BINARY }
             @cell{ Standard binary search }
          @endrow
          @startrow
             @cell{ #DIGITAL_SEARCH_LINEAR }
             @cell{ Standard linear search }
          @endrow
          @startrow
             @cell{ #DIGITAL_SEARCH_BINARY_LINEAR }
             @cell{ Coarse binary\, fine linear search }
          @endrow
          @startrow
             @cell{ #DIGITAL_SEARCH_LINEAR_LINEAR }
             @cell{ Coarse linear\, fine linear search }
          @endrow
          @startrow
             @cell{ #DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL }
             @cell{ Linear pass to fail search }
          @endrow
          @startrow
             @cell{ #DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS }
             @cell{ Linear fail to pass search }
          @endrow
        @endtable       
        The default value for this parameter is #DIGITAL_SEARCH_BINARY.
        */
        DigitalSearchAlgorithmS          SearchAlgorithm;
        /**
        SearchPattern - Required string expression specifying the Test Pattern or PatternBurst,
        executed on every iteration. This is the pattern used to determine pass or fail
        at each step of the search algorithm. The Pattern or PatternBurst must exist in the
        PatternSetup or PatternSequence object specified in a the TestGroup object Entry Objects fields.
        */          
        StringS                          SearchPattern;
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
        /** @endcond */

    private:
        // characterization support
        static OutputSearchTest *ParamPtr;
        void                    SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();

    };

} // namespace LTXC
