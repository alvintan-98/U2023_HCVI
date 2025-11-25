// *************************************************************************************
//  Module      : FuncTest.h
//  Description : Functional test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h" 

/** @file
@brief Defines @ref FuncTestMethod "FuncTest" Test Method */
/** @defgroup FuncTestMethod FuncTest Functional Test Method
@ingroup Methods
*/

namespace LTXC 
{
    /** @brief %Test method used for digital pattern tests */
    class FuncTest : public LTXC::CoreFamily
    {
     public:
        /** @addtogroup FuncTestMethod 
        @{
        FuncTest method execution modes */
        enum FUNC_MODE_ENUM { 
            SETUP,              ///< Prepares a functional pattern for execution - not currently supported
            EXECUTE,            ///< Executes a previously setup functional pattern - not currently supported
            SETUP_AND_EXECUTE   ///< Prepares the functional pattern and executes it
        };
        /** @} */
        /** @addtogroup FuncTestMethod 
        @{
        FuncTest method execution modes */
        enum SYNCREFS_CONNECT_ENUM { 
            CONNECT_ONLY,               ///< Connect SyncRefs
            DISCONNECT_ONLY,           ///< Disconnect SyncRefs
            CONNECT_AND_DISCONNECT,   ///< Connect and Disconnect SyncRefs
	    DEFAULT_NOCONNECT        ///< Default Mode - No Change to SyncRefs connection
        };
        /** @} */
            
        FuncTest();
        virtual ~FuncTest() { }

        // method entry points
        /** @addtogroup FuncTestMethod
        @{
        @ingroup Methods
        @par FuncTest Description

        The FuncTest method is used to execute functional test patterns
        and is capable of supporting pattern execution in the VLSI and
        MSDI models. Pins must all be of PinType #PINTYPE_DIGITAL_PIN.

        @par Return values

        The test result of the Execute method is returned in the block
        Result field.

        @par Exceptions

        CallAfterSetup and CallAtEnd are the available exception points.

        @par Characterization support

        FuncTest supports run-time characterization of the pattern
        execution.

        */
        /** @copydetails MethodCommonEntryExecute */
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();
        BoolM            Initialize();

     protected:
        // locally defined parameter variables
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;
        /** @copydetails MethodExecuteSitesSerially */
        BoolS                            ExecuteSitesSerially;
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;
        /** @copydetails MethodTestPins */
        PinML                            TestPins;
        /**
        TestPatterns - String expression specifying the Test Pattern or PatternBurst to
        be executed. The Pattern or PatternBurst must exist in the PatternSetup or 
        PatternSequence object specified in a the TestGroup object Entry Objects fields.
        */
        StringS                          TestPatterns;
        /**
        TestMode - #FUNC_MODE_ENUM expression selects test execution mode.<br>
        Available modes are:
        
        @starttable
          @startrow
             @header{ Value }
             @header{ Description }
          @endrow
          @startrow
             @cell{ #SETUP }
             @cell{ Prepares a functional pattern for execution. - Mode not currently supported }
          @endrow
          @startrow
             @cell{ #EXECUTE }
             @cell{ Executes a previously setup functional pattern. - Mode not currently supported  }
          @endrow
          @startrow
             @cell{ #SETUP_AND_EXECUTE }
             @cell{ Prepares the functional pattern and executes it }
          @endrow
        @endtable

        The default value for this parameter is #SETUP_AND_EXECUTE.
        */
        EnumS<FUNC_MODE_ENUM>            TestMode;
        /**
        ConnectSyncRefs - Optional #SYNCREFS_CONNECT_ENUM expression allows users to connect
	and/or disconnect SyncRefs on per test block basis.<br>
        Available values are:
        
        @starttable
          @startrow
             @header{ Value }
             @header{ Description }
          @endrow
          @startrow
             @cell{ #CONNECT_ONLY }
             @cell{ Connect SyncRefs }
          @endrow
          @startrow
             @cell{ #DISCONNECT_ONLY }
             @cell{ Disconnect SyncRefs  }
          @endrow
          @startrow
             @cell{ #CONNECT_AND_DISCONNECT }
             @cell{ Connect and Disconnect SyncRefs }
          @endrow
          @startrow
             @cell{ #DEFAULT_NOCONNECT }
             @cell{ Default Mode - No Change to SyncRefs connection }
          @endrow
	  
        @endtable

        The default value for this parameter is #DEFAULT_NOCONNECT.
        */
        EnumS<SYNCREFS_CONNECT_ENUM>            ConnectSyncRefs;
	
        /** @copydetails MethodDisablePatternDatalog */
        BoolS                            DisablePatternDatalog;
        /** @copydetails MethodTestLimitSource */
        EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        /**
        ExpectedResult - #EXPECTED_RESULT expression that defines the expected result for
        the pattern execution.  Allows the user to run a pattern that is expected to fail
        and still get a #TM_PASS datalog.  If this parameter is set to #ER_FAIL and the
        pattern passes then the result of the test would be #TM_FAIL.  The default value
        for this parameter is #ER_PASS.
        */
        ExpectedResultS                  ExpectedResult;
        /** @copydetails MethodLimitStructure */
        LimitStruct                      LimitStructure;
        /** @copydetails MethodMinorID */
        IntS                             MinorID;
        /** @copydetails MethodDatalogText */
        StringS                          DatalogText;
        /** @copydetails MethodFailBin */
        Bin                              FailBin;
        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;
        /** @copydetails MethodCharacterizationEnable */
        BoolS                            CharacterizationEnable;
        /** @copydetails MethodCharacterizationObject */
        Margin                           CharacterizationObject;
        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */
        
        /** @cond OMIT */
        // class variables
        BoolS                            run_time_characterization;

        // class functions
        TMResultM                        SetupPhase();
        TMResultM                        TestPhase();
        /** @endcond */
        
    private:
        // characterization support
        static FuncTest  *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM Callback();

    };

} // namespace LTXC
