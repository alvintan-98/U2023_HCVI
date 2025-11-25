// Container class for the dlog bifs.

#pragma once

#include "UTL_OA_LimitStruct.h"


namespace UTL
{
    /** @file 
    @brief Defines @ref DLOGAPIs "DLOG.*" built-in datalog functions */
    /** @defgroup DLOGAPIs Datalog
    @ingroup BIFS
    @par Overview
    
    For Datalogging,
    - The @ref DLOG_BIFS describe routines for data logging and testing of values.            
    - The @ref DLOG_BIFS_LS routines are for data logging and testing of values
    using limits from LimitStruct objects.
    - The @ref UnisonDatalog supplied in Unison reacts to the BIF calls and 
    causes the data to be logged per the Datalog setup.
    
    The BIFs for @ref DLOG_BIFS_CHAR are used for characterization and 
    are not directly related to the other Datalog APIs.
    */

    /** @defgroup DLOG_BIFS Datalog Built-In Functions
    @ingroup DLOGAPIs */
    /** @defgroup DLOG_BIFS_LS Datalog Built-In Functions using LimitStruct
    @ingroup DLOGAPIs */
    /** @defgroup DLOG_EVENTS Summaries and Events
    @ingroup DLOGAPIs */
    /** @defgroup DLOG_BIFS_CHAR Characterization Logging
    @ingroup DLOGAPIs */
    
    /** @addtogroup DLOG_BIFS 
    @{
    @par Overview
    The DLOG BIFs describe routines for data logging and testing of values.
    */
    /** @brief Summary lot type used by @ref UTL_DLOG::OutputSummary() "OutputSummary()"*/
    /** @details Summary lot type used by @ref UTL_DLOG::OutputSummary() "OutputSummary()" */
    enum SUMMARY_LOT_TYPE {
        SUMMARY_LOT,        /**< Both the Sublot Summary for the current wafer 
                            or sublot and the Lot Summary for all sublots or 
                            wafers in the current lot are generated.*/
        SUMMARY_SUBLOT      /**< Sublot Summary for the current wafer or sublot is generated.*/
    };
    typedef EnumS<SUMMARY_LOT_TYPE> SummaryLotTypeS;
    
    /** @brief Summary type used by @ref UTL_DLOG::OutputSummary() "OutputSummary()"*/
    /** @details Summary type used by @ref UTL_DLOG::OutputSummary() "OutputSummary()"*/
    enum SUMMARY_MODE {
        SUMMARY_FINAL,      /**< If the selected #SUMMARY_LOT_TYPE is #SUMMARY_SUBLOT 
                            the sublot bin counters are cleared, if the #SUMMARY_LOT_TYPE 
                            is #SUMMARY_LOT, both the sublot and lot bin counters are cleared. */
        SUMMARY_PARTIAL     /**< No bin counters are cleared. */
    };
    typedef EnumS<SUMMARY_MODE> SummaryModeS;

    enum  EXPECTED_RESULT  /** Expected result for DLOG BIF */
        {
            ER_PASS,       /**< Expect pass */
            ER_FAIL,       /**< Expect fail */
            ER_DONT_CARE   /**< Don't care */
        };

    typedef EnumS <EXPECTED_RESULT>      ExpectedResultS;
    /** @} */
    
    /** @brief Class for @ref DLOGAPIs "DLOG.*" built-in datalog functions */
    class UTL_DLOG
        {
        public:
        /** @addtogroup DLOG_BIFS
        @{
        @ingroup DLOGAPIs
        */
            /**
            @par Synopsis
            
            - Result = DLOG.Functional (Pins, PatternResult, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML Pins }
                 @cell{ I }
                 @cell{ A single pin or a list of pins }
              @endrow
              @startrow
                 @cell{ #TMResultM PatternResult }
                 @cell{ I }
                 @cell{ A multi-site pattern execution result }
              @endrow
              @startrow
                 @cell{ StringS Comment }
                 @cell{ I }
                 @cell{ A comment. It's not required by default. }
              @endrow
              @startrow
                 @cell{ StringS FailBin }
                 @cell{ I }
                 @cell{ A string indicating a bin to be executed for a failing site (if any). It's not required by default. }
              @endrow
              @startrow
                 @cell{ BoolM ORFail }
                 @cell{ I }
                 @cell{ A boolean value where the test result will be ORed. True indicates a failure. It's not required by default. }
              @endrow
              @startrow
                 @cell{ IntS MinorID }
                 @cell{ I }
                 @cell{ A value representing the minor ID in the log. It is picked automatically by default. }
              @endrow
              @startrow
                 @cell{ ExpectedResultS ExpectedResult }
                 @cell{ I }
                 @cell{ Expected result\, which can be used to invert the pattern result. }
              @endrow
              @startrow
                 @cell{ BoolS DLOGEnable }
                 @cell{ I }
                 @cell{ Enables the DLOG output. It is true by default. }
              @endrow
              @startrow
                 @cell{ Return }
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{ TMResultM }
                 @cell{ O }
                 @cell{ Output result }
              @endrow
           @endtable
            @endtable
             
            @par Description
                      
            This statement can datalog test results from a previously
            executed pattern and set the bin in case of a failure. Full 
            datalog results require that Digital.TestPattern
            @ref PatternDataCollection "Pattern Data Collection"
            be turned on.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ A list of pins or a single pin }
              @endrow
              @startrow
                 @cell{ PatternResult }
                 @startcell 
                    A multi-site test result.
                    - #TM_PASS indicates that the pattern has passed for a given site.
                    - #TM_FAIL indicates that the pattern has failed for a given site. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Comment }
                 @cell{ A comment. #UTL_VOID is passed by default\, which causes this argument to be ignored. }
              @endrow
              @startrow
                 @cell{ FailBin }
                 @startcell 
                    A string representing a bin to be executed in case the 
                    test has failed. #UTL_VOID is passed by default, which causes this argument to be ignored.
                    Note a fault will be produced if FailBin does not resolve to a valid Bin, if the
                    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_VerifyBin">Verify Bin</a>
                    feature is enabled. When Verify %Bin is enabled, the NullBin can be used to avoid the fault.
                 @endcell
              @endrow
              @startrow
                 @cell{ ORFail }
                 @cell{ A multi-site boolean value to be OR-ed with the test result. True indicates a 
                         test failure. #UTL_VOID is passed by default\, which causes this argument to be ignored. }
              @endrow
              @startrow
                 @cell{ MinorID }
                 @cell{ A value be used as a minor ID in the datalog. Zero is passed by default\, which causes the minor ID will be computed automatically by adding one to the previously used or computed minor ID. }
              @endrow
              @startrow
                 @cell{ ExpectedResult }
                 @startcell
                    One of the following:
                    - #ER_PASS indicates that the expected pattern result is a pass. This is the default value.
                    - #ER_FAIL indicates that the expected pattern result is a fail. This argument is used to invert the return/log result.
                    - #ER_DONT_CARE indicates that the result of the test can be pass or fail. In this case the return/log result will always be a pass. 
                 @endcell
              @endrow
              @startrow
                 @cell{ DLOGEnable }
                 @cell{ A boolean flag allowing to skip the data logging and only perform the test and binning (if specified). }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ A TMResultM is returned based upon the PatternResult and the ExpectedResult. 
                      #TM_PASS indicates that the test has passed for a given site\,
                      or that the Override Fails %Flow Policy is in use.}
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - #ERR_INVALID_PARAMETER - An attempt is made to pass an invalid bin.
            @par Examples
                      
            @code
TMResultM MyPatternResult = DIGITAL.TestPattern("MyBurst", true);
DLOG.Functional (MyPins, MyPatternResult); 
DLOG.Functional (MyPins, MyPatternResult, "My Comment");
DLOG.Functional (MyPins, MyPatternResult, "My Comment", "MyFailBin");
BoolM MyFails = false;
DLOG.Functional (MyPins, MyPatternResult1, "My Comment1", "MyFailBin", MyFails);
DLOG.Functional (MyPins, MyPatternResult2, "My Comment2", "MyFailBin", MyFails);
if (MyFails == false)
 // Both patterns passed.
 ...

DLOG.Functional (MyPins, MyPatternResult, "My Comment", UTL_VOID, UTL_VOID, MyMinorID);
            @endcode
                    
            @par See also
                    
            - Value() - Tests and logs a value.
            - Text() - Logs a text value. 
            */
            static TMResultM Functional (const PinML& Pins,
                                    const TMResultM& PatternResult,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = 0,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);

            /**
            @par Synopsis
            
            - DLOG.Text (Text);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Text }
                 @cell{ I }
                 @cell{ A string to log }
              @endrow
            @endtable
             
            @par Description
                      
            This statement logs a character string into the datalog.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Text }
                 @cell{ A character string to log }
              @endrow
            @endtable
             
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            None
            @par Examples
            @code
DLOG.Text ("My Text");
            @endcode
            @par See also
            - Functional() - Logs functional test results.
            - Value() - Tests and logs a value.
            - Generic() - Logs numeric values.
            */
            static void Text       (const StringS& Text);

            /**
            @par Synopsis
            
            - DLOG.DebugText (Text);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Text }
                 @cell{ I }
                 @cell{ A string to log }
              @endrow
            @endtable
            @par Description
                      
            This statement conditionally logs a character string only into
            the ASCII datalog. It is gated by the Debug Data switch of the datalog. The
            routine does not create an STDF Datalog Text Record (DTR).

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Text }
                 @cell{ A character string to log }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            None
            @par Examples
            @code
DLOG.DebugText ("My Debug Text");
            @endcode
            @par See also
            - Text() - Logs a text string.
            */
            static void DebugText       (const StringS& Text);                    

            /**
            @par Synopsis
            
            - DLOG.Generic(Data);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ ArrayOfBasicVar& Data }
                 @cell{ I }
                 @cell{ Numeric data to log }
              @endrow
            @endtable

            @par Description

            This statement is used to log numeric data and PinM. It is 
            supported only in the ASCII datalog and STDFv4 to write GDR records to an STDF file. Data values can be a mix
            of single-valued or multisite values or arrays, of PinM, Float, 
            Int, or Unsigned.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Data }
                 @cell{ Numeric data to log }
              @endrow
            @endtable
                      
            @par Context
                      
            Not context dependent.
                      
            @par Restrictions
                      
            No restrictions apply.
                      
            @par Errors
            
            If non-numeric data is entered, the datalog output reports
            a "** Unsupported variable type found in array **" message.
            
            @par Examples
            
            @code
ArrayOfBasicVar Input;
DLOG.Generic(Input);
            @endcode
                    
            @par See also

            - Text() - Logs a text string.
            */
            static void Generic    (const ArrayOfBasicVar& Data);
            /**
            @par Synopsis
            
            - Result = DLOG.Value (Pins, Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
            - Result = DLOG.Value (Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML Pins }
                 @cell{ I }
                 @cell{ Pin or pin list }
              @endrow
              @startrow
                 @cell{ FloatM\, FloatM1D\, UnsignedM\, UnsignedM1D\, IntM\, IntM1D Value }
                 @cell{ I }
                 @cell{ A scalar value or an array of values (one per pin) to test and log }
              @endrow
              @startrow
                 @cell{ FloatM\, FloatM1D\, UnsignedM\, UnsignedM1D\, IntM\, IntM1D LowLimit }
                 @cell{ I }
                 @cell{ A scalar value or an array of values (one per pin) representing the low limit for testing the value  }
              @endrow
              @startrow
                 @cell{ FloatM\, FloatM1D\, UnsignedM\, UnsignedM1D\, IntM\, IntM1D HighLimit }
                 @cell{ I }
                 @cell{ A scalar value or an array of values (one per pin) representing the high limit for testing the value  }
              @endrow
              @startrow
                 @cell{ StringS Units }
                 @cell{ I }
                 @cell{ A string or an array of strings (one per pin) indicating the units of the value(s). It's not required by default. }
              @endrow
              @startrow
                 @cell{ StringS Comment }
                 @cell{ I }
                 @cell{ A string or an array of strings (one per pin) indicating comment(s). It's not required by default. }
              @endrow
              @startrow
                 @cell{ StringS FailBin }
                 @cell{ I }
                 @cell{ A string or an array of strings (one per pin) indicating bins to be executed for a failing site (if any). It's not required by default. }
              @endrow
              @startrow
                 @cell{ BoolM\, BoolM1D ORFail }
                 @cell{ I }
                 @cell{ A single value or an array of boolean results (one per pin) where the test result will be ORed. True indicates a failure. It's not required by default. }
              @endrow
              @startrow
                 @cell{ IntS MinorID }
                 @cell{ I }
                 @cell{ A single value or an array of values (one per pin) representing the minor ID in the log. It is picked automatically by default. }
              @endrow
              @startrow
                 @cell{ ExpectedResultS ExpectedResult }
                 @cell{ I }
                 @cell{ Expected result\, which can be used to invert the test result. }
              @endrow
              @startrow
                 @cell{ BoolS DLOGEnable }
                 @cell{ I }
                 @cell{ Enables the DLOG output. It is true by default. }
              @endrow
              @startrow
                 @cell{ Return }
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{ #TMResultM }
                 @cell{ O }
                 @cell{ A multi-site test result }
              @endrow
            @endtable

            - Result = DLOG.Value (Pins, Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
            - Result = DLOG.Value (Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ ArrayOfFloatM\, ArrayOfFloatM1D\, ArrayOfUnsignedM\, ArrayOfUnsignedM1D\, ArrayOfIntM\, ArrayOfIntM1D Value }
                 @cell{ I }
                 @cell{ A scalar value or an array of values to test and log }
              @endrow
              @startrow
                 @cell{ ArrayOfFloatM\, ArrayOfFloatM1D\, ArrayOfUnsignedM\, ArrayOfUnsignedM1D\, ArrayOfIntM\, ArrayOfIntM1D Value }
                 @cell{ I }
                 @cell{ A scalar value or an array of values representing the low limit for testing the value  }
              @endrow
              @startrow
                 @cell{ ArrayOfFloatM\, ArrayOfFloatM1D\, ArrayOfUnsignedM\, ArrayOfUnsignedM1D\, ArrayOfIntM\, ArrayOfIntM1D Value }
                 @cell{ I }
                 @cell{ A scalar value or an array of values representing the high limit for testing the value  }
              @endrow
              @startrow
                 @cell{ StringS1D Units }
                 @cell{ I }
                 @cell{ An array of strings indicating the units of the value(s). It's not required by default. }
              @endrow
              @startrow
                 @cell{ StringS1D Comment }
                 @cell{ I }
                 @cell{ An array of strings indicating comment(s). It's not required by default. }
              @endrow
              @startrow
                 @cell{ StringS1D FailBin }
                 @cell{ I }
                 @cell{ An array of strings indicating bins to be executed for a failing site (if any). It's not required by default. }
              @endrow
              @startrow
                 @cell{ ArrayOfBoolM\, ArrayOfBoolM1D ORFail }
                 @cell{ I }
                 @cell{ A array of single values or an array of boolean results where the test result will be ORed. True indicates a failure. It's not required by default. }
              @endrow
              @startrow
                 @cell{ IntS1D MinorID }
                 @cell{ I }
                 @cell{ An array of values representing the minor ID in the log. It is picked automatically by default. }
              @endrow
              @startrow
                 @cell{ ExpectedResultS ExpectedResult }
                 @cell{ I }
                 @cell{ Expected result\, which can be used to invert the test result. }
              @endrow
              @startrow
                 @cell{ BoolS DLOGEnable }
                 @cell{ I }
                 @cell{ Enables the DLOG output. It is true by default. }
              @endrow
              @startrow
                 @cell{ Return }
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{ #TMResultM }
                 @cell{ O }
                 @cell{ A multi-site test result }
              @endrow
            @endtable
             
            @par Description

            These statements can test a value, datalog it, and execute a bin
            in case of a failure. The first statement accepts pins and the second doesn't.
            The two methods have multiple prototypes supporting the following scenarios:
                    
            - A scalar test value - In this case single or multi-site values are accepted through M types. The
            limits, units, comment, bin, and ORed-fail are scalars too. The test value and
            the limits can be single or multi-site, i.e. can be mixed, and each site is
            evaluated independently.
            - An array of test values with scalar limits - In this case a single or multi-site array of 
            test values is accepted through M1D types. The limits, units, the comment, and the bin are scalars. 
            The ORed-fail is an array. The test values and the limits can be single or multi-site, i.e. can
            be mixed, and each site is evaluated independently.
            -  An array of test values with arrays of limits - In this case single or multi-site arrays of test 
            values, limits, and ORed-fails are accepted through M1D types. The units, comments, and bins are single-site
            arrays. In this scenario test values originate from independent tests which happen to be logged with a single statement.
            - Note that mixing of fundamental types (e.g. integer and float) is not supported directly and requires casting.

            Following is the description of the arguments.
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ Array of pins or pin lists. The method ignores
                        all pins assigned to Null pin (No Connect) when 
                        processing the Parametric (PTR) and
                        ParametricArray (MPR) records. The value does
                        not contribute to the test result\, the Bin
                        decision\, the Datalog call\, or the TSR. Any
                        increment of the TestID that would have happened
                        if the Pin was not a Null pin still occurs so
                        the MinorID assignments are consistent in spite
                        of the Null pin assignment. }
                 @endrow
              @startrow
                 @cell{ Value }
                 @cell{ A single or multi-site value or array to be tested and logged.
                        If #UTL_FAIL_VALUE is passed for any pin or site\,
                        a failure is logged with no measured value for that pin and site.
                        #UTL_FAIL_VALUE is meant to be used in the case of a measurement failure\, such as a search
                        with no transitions found\, rather than a failing measured value.  }
              @endrow
              @startrow
                 @cell{ LowLimit }
                 @startcell 
                    A single or multi-site value or array representing the low test limit. If #UTL_VOID is passed, 
                    no low limit check will be performed. 
                 @endcell
              @endrow
              @startrow
                 @cell{ HighLimit }
                 @startcell 
                    A single or multi-site value or array representing the high test limit. If #UTL_VOID is passed, 
                    no high limit check will be performed. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Units }
                 @startcell
                    A single value or an array of strings representing the units. This argument allows 
                    the values to be scaled automatically. For example:
                    - "V" will auto-scale the values before logging;
                    - "mV" will scale the values to millivolts;
                    - A match to a user-defined unit (see @ref TestProgram::DefineUnitString() "TestProg.DefineUnitString()")
                      will scale the value as defined by the unit scale setting.
                    - "=V" will not perform scaling and will log the values in the base unit. 
                    @newline
                    #UTL_VOID is passed by default, which causes this argument will be ignored and no notion 
                    of units to appear in the datalog. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Comment }
                 @startcell 
                    A single string or an array of strings representing comment(s). #UTL_VOID is passed by default, 
                    which causes this argument to be ignored. 
                 @endcell
              @endrow
              @startrow
                 @cell{ FailBin }
                 @startcell 
                    A single string or an array of strings representing bin(s) to be executed in case the 
                    test has failed. #UTL_VOID is passed by default, which causes this argument to be ignored.
                    Note a fault will be produced if FailBin does not resolve to a valid Bin, if the
                    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_VerifyBin">Verify Bin</a>
                    feature is enabled. When Verify %Bin is enabled, the NullBin can be used to avoid the fault.
                 @endcell
                 @endrow
              @endrow
              @startrow
                 @cell{ ORFail }
                 @startcell 
                    A multi-site boolean value or an array of values to be OR-ed with the test result. 
                    True indicates a test failure. #UTL_VOID is passed by default, which causes this argument to be ignored. 
                 @endcell
              @endrow
              @startrow
                 @cell{ MinorID }
                 @startcell
                    A single value or an array of values to be used as a minor ID in the datalog. 
                    #UTL_VOID is passed by default, which causes the minor ID to be computed automatically 
                    by adding one to the previously used or computed minor ID.
                         
                    When datalogging per-pin array data (M1D) for Value, the default
                    behavior is that a single (STDF MPR) datalog record is produced
                    and all pins have the same test number. Because it is an MPR record,
                    this violates no STDF rules. Entering the one's complement (all bits inverted) of the 
                    desired MinorID (for example, ~MyMinorID) causes a record per pin (STDF PTR) to be generated, 
                    starting at the MinorID and incrementing the MinorID for each pin.
                 @endcell
              @endrow
              @startrow
                 @cell{ ExpectedResult }
                 @startcell 
                    One of the following:
                    - #ER_PASS indicates that the expected result of the test against the limits is a pass. This is the default value.
                    - #ER_FAIL indicates that the expected result of the test against the limits is a fail, i.e. the values are supposed 
                      to be outside the limits. This argument is used to invert the return/log result.
                    - #ER_DONT_CARE indicates that the result of the test can be pass or fail. In this case the 
                      return/log result will always be a pass.
                         
                    If the measured value is #UTL_FAIL_VALUE, the datalog will fail regardless of the
                         ExpectedResult.
                 @endcell
              @endrow
              @startrow
                 @cell{ DLOGEnable }
                 @cell{ A boolean flag allowing to skip the data logging and only perform the test and binning (if specified). }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell 
                    A multi-site test result.
                    - #TM_PASS indicates that the test has passed for a given site,
                      or that the Override Fails %Flow Policy is in use.
                    - #TM_FAIL indicates that the test has failed for a given site.
                    - #TM_PARAM_FAIL indicates that the parameter check has failed. It's applicable when executed 
                      in a test method parameter check routine. 
                 @endcell
              @endrow
            @endtable
             
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - #ERR_INVALID_PARAMETER - An attempt is made to pass an invalid bin name or the size of the test value
            array is greater than the size of any other array or the length of the pin list.
            @par Examples
            
            @code
FloatM1D MyLowLimits (MyPins.GetNumPins(),0.6);
FloatM1D MyHighLimits(MyPins.GetNumPins(),0.8);

DLOG.Value (MyPin, MyValue, 0.6, 0.8);
DLOG.Value (MyPin, MyValue, UTL_VOID, 0.8); // no low limit
DLOG.Value (MyValue, 0.6, UTL_VOID); // no high limit and no pins
DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits);   
DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits);
DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits, "V");
DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits, "V", "My test");
DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits, "V", "My test", "MyFailBin");
DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits, MyUnits, MyComments, MyBins);

BoolM1D MyFails (MyPins.GetNumPins(), false);
DLOG.Value (MyPins, MyValues1, MyLowLimits, MyHighLimits, "V", "My test1", "MyFailBin", MyFails);
DLOG.Value (MyPins, MyValues2, MyLowLimits, MyHighLimits, "V", "My test2", "MyFailBin", MyFails);
if (MyFails == false)
 // Both tests passed.
 //...

DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits, "V", "My test", UTL_VOID, UTL_VOID, ~5);  // minor ID 5 autoincremented

if (DLOG.Value (MyPins, MyValues, MyLowLimits, MyHighLimits, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false) == TM_PASS) // test only
  // Test passed.
 
            @endcode
            @par See also
            
            - Functional() - Logs functional test results.
            - Text() - Logs a text.
            */
            static TMResultM Value (const PinML& Pins,
                                    const FloatM& TestValue,
                                    const FloatM& LowLimit,
                                    const FloatM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const PinML& Pins,
                                    const FloatM1D& TestValue,
                                    const FloatM1D& LowLimit,
                                    const FloatM1D& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM1D& ORFail = UTL_VOID,        
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM& TestValue,
                                    const ArrayOfFloatM& LowLimit,
                                    const ArrayOfFloatM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM1D& TestValue,
                                    const ArrayOfFloatM1D& LowLimit,
                                    const ArrayOfFloatM1D& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM1D& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const PinML& Pins,
                                    const UnsignedM& TestValue,
                                    const UnsignedM& LowLimit,
                                    const UnsignedM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const PinML& Pins,
                                    const UnsignedM1D& TestValue,
                                    const UnsignedM1D& LowLimit,
                                    const UnsignedM1D& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM1D& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM& TestValue,
                                    const ArrayOfUnsignedM& LowLimit,
                                    const ArrayOfUnsignedM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM1D& TestValue,
                                    const ArrayOfUnsignedM1D& LowLimit,
                                    const ArrayOfUnsignedM1D& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM1D& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const PinML& Pins,
                                    const IntM& TestValue,
                                    const IntM& LowLimit,
                                    const IntM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const PinML& Pins,
                                    const IntM1D& TestValue,
                                    const IntM1D& LowLimit,
                                    const IntM1D& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM1D& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM& TestValue,
                                    const ArrayOfIntM& LowLimit,
                                    const ArrayOfIntM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM1D& TestValue,
                                    const ArrayOfIntM1D& LowLimit,
                                    const ArrayOfIntM1D& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM1D& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const FloatM& TestValue,
                                    const FloatM& LowLimit,
                                    const FloatM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfFloatM& TestValue,
                                    const ArrayOfFloatM& LowLimit,
                                    const ArrayOfFloatM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const UnsignedM& TestValue,
                                    const UnsignedM& LowLimit,
                                    const UnsignedM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfUnsignedM& TestValue,
                                    const ArrayOfUnsignedM& LowLimit,
                                    const ArrayOfUnsignedM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const IntM& TestValue,
                                    const IntM& LowLimit,
                                    const IntM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfIntM& TestValue,
                                    const ArrayOfIntM& LowLimit,
                                    const ArrayOfIntM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            /** See @ref Value() */                    
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfBasicVar& TestValue,
                                    const ArrayOfBasicVar& LowLimit,
                                    const ArrayOfBasicVar& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBasicVar& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
				    
       /**

        DLOG.AccumulateResults is used to accumulate the per-site results
        from successive tests within a method (or other test code).

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ TMResultM &test_result }
                 @cell{ I/O }
                 @cell{ Existing #TM_RESULT\, if any }
              @endrow
              @startrow
                 @cell{ TMResultM new_result }
                 @cell{ I }
                 @cell{ #TM_RESULT to be summed into test_result }
              @endrow
              @startrow
                 @cell{ TMResultM Return }
                 @cell{ O }
                 @cell{ #TM_RESULT with new_result summed into test_result }
              @endrow
            @endtable
        
        For each site, if the existing test_result has not yet failed
        (it is #TM_PASS or #TM_NOTEST), then test_result gets the value
        of new_result, unless new_result is #TM_NOTEST. For all other
        cases, test_result remains unchanged.
                      
        @starttable
          @startrow
             @header{ Previous Accumulated Test Result test_result }
             @header{ new_result }
             @header{ Resultant Block Test Result returned }
             @header{ Comment }
          @endrow
          @startrow
             @cell{ #TM_NOTEST }
             @cell{ #TM_PASS }
             @cell{ #TM_PASS }
             @cell{ First pass result. }
          @endrow
          @startrow
             @cell{ Not #TM_NOTEST }
             @cell{ #TM_PASS }
             @cell{ no change from previous }
             @cell{ If already passed\, stays passed\, otherwise stays failed. }
          @endrow
          @startrow
             @cell{ #TM_NOTEST or #TM_PASS }
             @cell{ Not #TM_PASS }
             @cell{ FunctionCall result }
             @cell{ First failure result. }
          @endrow
          @startrow
             @cell{ Not (#TM_NOTEST or #TM_PASS) }
             @cell{ Not #TM_PASS }
             @cell{ no change }
             @cell{ Preserves first failure. }
          @endrow
        @endtable

        @par Example
                      
        @code
if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
    local_result = CallAfterSetup.Execute().GetEnumM();
    test_result = DLOG.AccumulateResults(test_result, local_result);
}
        @endcode
        */
            static TMResultM AccumulateResults (TMResultM &test_result,
	                                        const TMResultM new_result);

	    /**
	    @par Synopsis

	    - UnsignedM testCount = DLOG.GetNumTestsExecuted();

	    @par Description

        Use this function to return the accumulated per-site count of
        executed DLOG statements since the start of test program
        execution. The datalog test counter is reset to 0 at the start
        of the test program. The datalog test counter is incremented for
        every datalog record created by any call to a DLOG statement
        with DLOGEnable = true (default setting). The datalog test
        counter is not affected by the global datalog enable setting.

        A possible usage scenario is to make sure that the test program
        has gone through all the tests, before the device is binned to a
        good bin. An additional test could be placed at the end of the
        flow and prior to setting a good bin, which could compare the
        number of tests executed against a pre-set lower and upper
        limit.

	    @par Restrictions 

	    No restrictions apply.

            @par Example
                      
            @code
UnsignedM NumTests = DLOG.GetNumTestsExecuted();
DLOG.Value(NumTests, TestLowLimit, TestHighLimit, UTL_VOID, "Number of tests executed");
            @endcode
	    */
            static UnsignedM GetNumTestsExecuted();

            /** @} */
            /** @addtogroup DLOG_BIFS_LS
            @{
            @par Overview
                    
            The DLOG BIFs for LimitStruct support data logging and testing of values
            based on limits contained in LimitStruct objects. The LimitStructs are contained in
            the active LimitTable. Usually the LimitTable is a read-only object programmed by the Unison 
    		<a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitTableEditor">
            Test Tool LimitTable Editor</a>.
                    
            These APIs compare the measurement value against the limits in the LimitStruct
            to produce a pass or fail return value. 
            
            @anchor LimitStructBin
            @par LimitStruct Binning
            
            If the %Bin field contains a valid Bin,
            - If <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            LimitTable Downgrade Binning</a> is disabled, the Bin is always executed if and only if the value fails the limits. The Bin PASS or FAIL setting does not matter.
            If #SOFT_BIN_PRIORITY is in use, an upgrade Bin is disallowed.
            - If <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            LimitTable Downgrade Binning</a> is enabled in the LimitTable header, multiple sets of limits can be defined.
                - The test value is compared against the limits from
                left (Limit A) to right.
                - If the test value fails the limits and the Bin is a
                FAIL bin (as defined in the Bin Spreadsheet P/F column),
                the Bin is deemed eligible to be executed.
                - If the test value passes the limits and the Bin is a
                PASS bin, the Bin is deemed eligible to be executed.
                If #SOFT_BIN_PRIORITY is in use, the Bin is not eligible
                if it would cause an upgrade.
                - The first eligible Bin is executed.
                
            For more information on binning, refer to the 
            <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_BinningRule">
            Binning Rule</a>.
                */
            /**
            @par Synopsis

            - TMResultM DLOG.ValueLS (Value, Limits, DLOGEnable);
            - TMResultM DLOG.ValueLS (Pins, Value, Limits, DLOGEnable);
            - TMResultM DLOG.ValueLS (Value, TestNum, DLOGEnable);
            - TMResultM DLOG.ValueLS (Pins, Value, TestNum, DLOGEnable);
            - TMResultM DLOG.ValueLS (Value, Name, DLOGEnable);
            - TMResultM DLOG.ValueLS (Pins, Value, Name, DLOGEnable);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML Pins }
                 @cell{ I }
                 @cell{ Pins that were measured for Value parameter. }
              @endrow
              @startrow
                 @cell{ BasicVar Value }
                 @cell{ I }
                 @cell{ FloatM\, FloatM1D\, IntM\, IntM1D\, UnsignedM\, UnsignedM1D variable or UTL_VOID. }
              @endrow
              @startrow
                 @cell{ LimitStruct Limits }
                 @cell{ I }
                 @cell{ Valid LimitStruct object. }
              @endrow
              @startrow
                 @cell{ IntS TestNum }
                 @cell{ I }
                 @cell{ Test number matching a LimitStruct in the active LimitTable. }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Valid name of LimitStruct in the active LimitTable. }
              @endrow
              @startrow
                 @cell{ BoolS DLOGEnable }
                 @cell{ I }
                 @cell{ true or false. }
              @endrow
            @endtable

            @par Description

            The ValueLS() BIF allows the user to test measurements
            against the LimitStruct objects. Each API has three variations, one that takes in LimitStruct
            object references, one that takes the TestNumber value, and
            one that takes in the LimitStruct name. The ValueLS() statement will
            test the measurements against the limits, execute any Bin
            object upon failure on a site (see warning below), and optionally process a datalog
            for the test. This version of the ValueLS() supports testing multisite
            values (FloatM, IntM, UnsignedM) without pins, multisite values
            (FloatM, IntM, UnsignedM) with pins as a datalog comment, and
            per pin measurements using multisite arrays (FloatM1D, IntM1D,
            UnsignedM1D) with pins as the index into the arrays. 
            
            Use ArrayLS() to datalog arrays of measurements.

            When datalogging per-pin array data (M1D) for Value, the
            default behavior (LimitStruct Increment is set to
            #NO_INCREMENT) is that a single (STDF MPR) datalog record is
            produced and all pins have the same test number, TestNum
            from the LimitStruct. Because it is an MPR record, this
            violates no STDF rules. Setting the Increment argument of
            the LimitStruct to #INC_BY_TESTNUMBER causes a record per
            pin (STDF PTR) to be generated, starting at the LimitStruct
            TestNum and incrementing the the test number for each
            pin.
            
            @warning The %Bin execution behavior depends upon whether or not
            Downgrading has been enabled, see @ref LimitStructBin "LimitStruct Binning" and
    		<a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            LimitTable Downgrade Binning</a>. 

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ User specified pin or pin group that the measure
                        Value variable represents. If this field is used
                        and the Value field is an array (FloatM1D\, IntM1D\,
                        UnsignedM1D) then it is expected that the length
                        of the array matches the number of pins and if the
                        datalog is enabled\, a datalog record per pin will be output. @newline
                        The method ignores all pins assigned to Null pin (No Connect) when 
                        processing the Parametric (PTR) and
                        ParametricArray (MPR) records. The value does
                        not contribute to the test result\, the Bin
                        decision\, the Datalog call\, or the TSR. Any
                        increment of the TestID that would have happened
                        if the Pin was not a Null pin still occurs so
                        the MinorID assignments are consistent in spite
                        of the Null pin assignment. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ The value to be tested against the specified LimitStruct.
                        If the type of the Value does not match the type
                        of the LimitStruct limits the method will fault. 
                        If #UTL_FAIL_VALUE is passed for any pin or site\,
                        a failure is logged with no measured value for that pin and site.
                        #UTL_FAIL_VALUE is meant to be used in the case of a measurement failure\, such as a search
                        with no transitions found\, rather than a failing measured value.  }
            @endrow
              @startrow
                 @cell{ Limits }
                 @cell{ User specified LimitStruct to be used to test against
                        the value. If the TestNum field is invalid the method
                        will fault. All other fields are optional. }
              @endrow
              @startrow
                 @cell{ TestNum }
                 @cell{ A test number to be used to lookup a LimitStruct
                        from the active LimitTable. If a LimitStruct is not found the method will fault. }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ A string to be used to lookup a LimitStruct from
                        the active LimitTable. If a LimitStruct is not found the method will fault. }
              @endrow
              @startrow
                 @cell{ DLOGEnable }
                 @cell{ If true and any datalog slots are enabled the method
                        will datalog the results of the test. If false the
                        datalog will be suppressed but the test result will
                        still be processed and the values contributed to the TSR database if enabled. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #TMResultM with per site pass / fail result of the test. 
                        If downgrade binning is enabled and multiple sets of limits
                        are defined, #TM_FAIL is returned for sites that do not pass
                        any of the sets of limits. }
              @endrow
            @endtable

            @note
            The %Bin in the LimitStruct indicates the Bin to be executed (if any) by the limits processing. It's not required by default. 
            However, a fault will be produced if the %Bin does not resolve to a valid Bin if the
            <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_VerifyBin">Verify Bin</a>
            feature is enabled. When Verify %Bin is enabled, the NullBin can be used to avoid the fault.

            @par Errors


            - ERR0002 - Invalid parameter.

            - ERR0010 - Invalid object

            @par Examples

            @code
LimitStruct l1; 
DLOG.ValueLS(my_values, l1, true);
TMResultM Res = DLOG.ValueLS(my_values, 0x1001, false);
if (Res.AnyEqual(TM_FAIL)) {
}
Res = DLOG.ValueLS(my_pins, my_values, 0x2034, true);
            @endcode

            @par See Also

            - ArrayLS() - datalog an array using a LimitStruct
            - FunctionalLS() - datalog a functional test using a LimitStruct 
            */
            static TMResultM ValueLS (const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ValueLS() */                    
            static TMResultM ValueLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ValueLS() */                    
            static TMResultM ValueLS (const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ValueLS() */                    
            static TMResultM ValueLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ValueLS() */                    
            static TMResultM ValueLS (const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ValueLS() */                    
            static TMResultM ValueLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);

            /**
            @anchor DLOGArrayLS
            @par Synopsis

            - TMResultM DLOG.ArrayLS (Value, Limits, DLOGEnable);
            - TMResultM DLOG.ArrayLS (Value, TestNum, DLOGEnable);
            - TMResultM DLOG.ArrayLS (Value, Name, DLOGEnable);
            - TMResultM DLOG.ArrayLS (Pins, Value, Limits, DLOGEnable);
            - TMResultM DLOG.ArrayLS (Pins, Value, TestNum, DLOGEnable);
            - TMResultM DLOG.ArrayLS (Pins, Value, Name, DLOGEnable);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ ArrayOfPinML Pins }
                 @cell{ I }
                 @cell{ Pins that were measured for each index of the Value parameter. }
              @endrow
              @startrow
                 @cell{ ArrayOfBasicVar Value }
                 @cell{ I }
                 @cell{ Array of FloatM\, FloatM1D\, IntM\, IntM1D\, UnsignedM and UnsignedM1D values. }
              @endrow
              @startrow
                 @cell{ LimitStruct Limits }
                 @cell{ I }
                 @cell{ Valid LimitStruct object. }
              @endrow
              @startrow
                 @cell{ IntS TestNum }
                 @cell{ I }
                 @cell{ Test number matching a LimitStruct in the active LimitTable. }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Valid name of LimitStruct in the active LimitTable. }
              @endrow
              @startrow
                 @cell{ BoolS DLOGEnable }
                 @cell{ I }
                 @cell{ true or false. }
              @endrow
            @endtable

            @par Description

            The ArrayLS() BIF allows the user to test an array of measurements
            against the LimitStruct objects. The ArrayLS() statement will
            test the measurements against the limits, execute any Bin
            object upon failure on a site (see warning below), and optionally process a datalog
            for the test. ArrayLS() is provided to speed up testing
            of complex tests that result in multiple associated results
            that each need to be independently tested.
            
            Each API has three variations, one that takes in a LimitStruct
            object reference, one that takes the TestNumber value, and
            one that takes in the LimitStruct name. These perform the same purpose,
            which is to identify the LimitStruct row to use as the starting 
            location in the LimitTable. Depending on the settings and data types
            used, the ArrayLS will automatically traverse down the rows of the 
            LimitTable.

            The API expects that it
            will test each index of the measured data against the LimitStruct
            that follows the previous in the LimitTable up to the size of
            the measured data array. This is done this way so the test numbers
            do not need to be contiguous and thus the automatic pin increment
            can also be supported. If the user wants any test that includes
            pins they will need to use the version with the Pins array.
            For any test that does not need pins when using the Pins
            version of the ArrayLS(), the user can set the Pins array at that
            index to #UTL_VOID to suppress the pin behavior.

            For per pin measurements the TestNumber will automatically increment
            per pin if the Increment argument of the LimitStruct is #INC_BY_TESTNUMBER.

            @warning The %Bin execution behavior depends upon whether or not
            Downgrading has been enabled, see @ref LimitStructBin "LimitStruct Binning" and
    		<a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            LimitTable Downgrade Binning</a>. 

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ Array of user specified pin or pin group that the
                        measure Value variable represents at the specific
                        index. If this field is used and the Value field
                        is an array (FloatM1D\, IntM1D\, UnsignedM1D) then
                        it is expected that the length of the array matches
                        the number of pins and if the datalog is enabled\,
                        a datalog record per pin will be output. @newline
                        The method ignores all pins assigned to Null pin (No Connect) when 
                        processing the Parametric (PTR) and
                        ParametricArray (MPR) records. The value does
                        not contribute to the test result\, the Bin
                        decision\, the Datalog call\, or the TSR. Any
                        increment of the TestID that would have happened
                        if the Pin was not a Null pin still occurs so
                        the MinorID assignments are consistent in spite
                        of the Null pin assignment. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ The array of values to be tested against the specified
                        range of LimitStruct objects. For each element\,
                        if the type of the Value does not match the type
                        of the LimitStruct limits the method will fault. 
                        If #UTL_FAIL_VALUE is passed for any pin or site\,
                        a failure is logged with no measured value for that pin and site.
                        #UTL_FAIL_VALUE is meant to be used in the case of a measurement failure\, such as a search
                        with no transitions found\, rather than a failing measured value.  }
              @endrow
              @startrow
                 @cell{ Limits }
                 @cell{ User specified LimitStruct to be used to test against
                        the value. If the TestNum field is invalid the method
                        will fault. All other fields are optional. }
              @endrow
              @startrow
                 @cell{ TestNum }
                 @cell{ A test number to be used to lookup a LimitStruct
                        from the active LimitTable. If a LimitStruct is not found the method will fault. }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ A string to be used to lookup a LimitStruct from
                        the active LimitTable. If a LimitStruct is not found the method will fault. }
              @endrow
              @startrow
                 @cell{ DLOGEnable }
                 @cell{ If true and any datalog slots are enabled the method
                        will datalog the results of the test. If false the
                        datalog will be suppressed but the test result will
                        still be processed and the values contributed to the TSR database if enabled. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #TMResultM with per site pass / fail result of the test. 
                        If downgrade binning is enabled and multiple sets of limits
                        are defined, #TM_FAIL is returned for sites that do not pass
                        any of the sets of limits.}
              @endrow
            @endtable
                      
            @note
            The %Bin in the LimitStruct indicates the Bin to be executed (if any) by the limits processing. It's not required by default. 
            However, a fault will be produced if %Bin does not resolve to a valid Bin if the
            <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_VerifyBin">Verify Bin</a>
            feature is enabled. When Verify %Bin is enabled, the NullBin can be used to avoid the fault.

            @par LimitTable Traversal
            
            The LimitStruct identified by the Limits, Name, or TestNum
            argument can be considered the starting point of a sequence
            of consecutive LimitStructs in the LimitTable.
            DLOG.ArrayLS() always uses this first LimitStruct. It will
            step to the next and subsequent LimitStructs if either of
            these is true:

            - A Value array (M1D) is being datalogged, AND the LimitStruct
              Increment is set to #INC_BY_LIMITSTRUCT. In this case,
              each array element uses a new row in the LimitTable. Each
              array element is datalogged as a STDF PTR using the 
              TestID from the LimitStruct for that LimitTable row.
              For this condition, the #ARRAY_END flag becomes valid.

            - ArrayOf Value data is used. For each new row of ArrayOf
              Value data, ArrayLS() steps to the next LimitStruct in the
              LimitTable, and datalogs the row of data using that
              LimitStruct.

            @par Increment Choices
            
            The behavior of DLOG.ArrayLS() when datalogging array Value data
            (M1D) is dependent upon the the selection of the LimitStruct
            Increment. For non-array data, this field is ignored.
                - #NO_INCREMENT - The data is datalogged as a single STDF MPR record.
                  The same TestID is used for all values. For array data,
                  the number of pins must match the size of the array.
                - #INC_BY_TESTNUMBER - each array element is datalogged
                  as a STDF PTR with the TestID incremented for each. For array data,
                  the number of pins must match the size of the array.
                - #INC_BY_LIMITSTRUCT - Each array element uses a new row in the LimitTable.
                 Each array element is datalogged as a STDF PTR using the 
                 TestID from the LimitStruct for that LimitTable row.
                 
            @par LimitStruct Increment
            
            When Increment #INC_BY_LIMITSTRUCT is used with array Value data,
            there are certain behaviors to be aware of:

            - For this condition, the #ARRAY_END flag becomes valid. Its
            purpose is to prevent misalignment of the data versus the
            LimitStructs applied. #ARRAY_END should be applied to the
            last LimitStruct row to be processed by one ArrayLS call or
            ArrayOf row. If a ArrayLS call or ArrayOf row traverses
            the LimitTable past the #ARRAY_END tagged LimitStruct, a
            runtime error is generated.
            - The check for match of pin list size and data array size
            is removed. 
            <ul>              
            <li> if there are fewer pins than array elements, the first pin
            in the list is used for all additional values.             
            <li> if there are more pins than array elements, the extra pins
            are silently ignored.
            </ul>
            - The SimValue in each LimitStruct traversed cannot be an
            array; it must be one multisite or single value. This is
            because each LimitStruct is used to datalog only one value
            from the array. 
            - The Increment setting is ignored for each LimitStruct
            after the first one (which is the one setting it to
            #INC_BY_LIMITSTRUCT).
            - If the number of array elements exceeds the number of
            LimitStructs remaining in the table, the last LimitStruct is
            re-used for all remaining data.

            @par ArrayOf Data
            
            When using ArrayOf data, ArrayLS() starts at the beginning LimitStruct 
            and steps to the next LimitStruct for each row of ArrayOf data. For each
            row of ArrayOf data, the Increment rules for the LimitStruct are applied.
            
            When a row includes an array and the struct Increment is set to #INC_BY_LIMITSTRUCT,
            ArrayLS() steps to a new LimitStruct per array element. The next ArrayOf
            row steps to the LimitStruct after where this row finished.

            If the number of ArrayOf rows exceeds the number of
            LimitStructs remaining in the LimitTable, the last LimitStruct is
            re-used for all remaining data.

            @par Errors

            - ERR0002 - Invalid parameter.
            - ERR0010 - Invalid object
            - Invalid ARRAY_END - The number of array elements to be datalogged
              using #INC_BY_LIMITSTRUCT has caused ArrayLS to reach an #ARRAY_END
              flag before the data is exhausted. This signals a mismatch between
              the intended LimitTable usage and the data presented.

            @par Examples

            @code
ArrayOfBasicVar Value(2); // initialize array to a length of 2
ArrayOfPinML Pins(2);
FloatM SingleMeas = my_meas_function1();
FloatM1D PinMeas = my_meas_function2(my_pins);
Value[0] = SingleMeas;
Pins[0] = UTL_VOID;
Value[1] = PinMeas;
Pins[1] = my_pins;
TMResultM Result = DLOG.ArrayLS(Pins, Value, 1000, true);
            @endcode
                    
            Suppose we have a LimitTable that has these settings:
            @starttable 
              @startrow
                 @header{ TestNumber }
                 @header{ Increment }
                 @header{ Array End }
              @endrow
              @startrow
                @cell{ 10 }
                @cell{ None (#NO_INCREMENT) }
                @emptycell
              @endrow
              @startrow
                @cell{ 12 }
                @cell{ #INC_BY_LIMITSTRUCT }
                @emptycell
              @endrow
              @startrow
                @cell{ 14 }
                @cell{ don't care }
                @emptycell
              @endrow
              @startrow
                @cell{ 16 }
                @cell{ don't care }
                @emptycell
              @endrow
              @startrow
                @cell{ 18 }
                @cell{ don't care }
                @cell{X}
              @endrow
              @startrow
                @cell{ 20 }
                @cell{ #INC_BY_TESTNUMBER }
                @emptycell
              @endrow
              @startrow
                @cell{ 30 }
                @cell{ None (#NO_INCREMENT) }
                @emptycell
              @endrow
            @endtable
                 
            We choose 12 as our TestNum argument.   
            Then, using array of, we use these rows of data for Value:
            @starttable 
              @startrow
                 @header{ Pins }
                 @header{ Value }
              @endrow
              @startrow
                @cell{ PinA\, PinB }
                @cell{ Val1[4] }
              @endrow
              @startrow
                @cell{ PinA\, PinB\, PinC\, PinD }
                @cell{ Val2[4] }
              @endrow
               @startrow
                @cell{ PinA\, PinB\, PinC\, PinD }
                @cell{ Val3[4] }
              @endrow
            @endtable
            
            What we get from the datalog is:
            @starttable 
              @startrow
                 @header{ Test Number }
                 @header{ Pin Value }
                 @header{ STDF Record Type }
                 @header{ Comment }
              @endrow
              @startrow
                @cell{ 12 }
                @cell{PinA\, Val1[0]}
                @cell{PTR}
                @cell{uses #INC_BY_LIMITSTRUCT\, 1st LimitStruct (identified by 12)\, 1st pin\, 1st value in the array}
              @endrow
              @startrow
                @cell{ 14 }
                @cell{PinB\, Val1[1]}
                @cell{PTR}
                @cell{2nd LimitStruct\, 2nd pin\, 2nd value in the array}
              @endrow
              @startrow
                @cell{ 16 }
                @cell{PinA\, Val1[2]}
                @cell{PTR}
                @cell{3rd LimitStruct\, 3rd value in the array\, PinA is reused}
              @endrow
              @startrow
                @cell{ 18 }
                @cell{PinA\, Val1[3]}
                @cell{PTR}
                @cell{4th LimitStruct\, 4th value in the array\, PinA is reused}
              @endrow
              @startrow
                @cell{ 20 }
                @cell{PinA\, Val2[0]}
                @cell{PTR}
                @cell{uses 5th LimitStruct\, which is set to #INC_BY_TESTNUMBER\, 1st pin\, 1st value in the array}
              @endrow
               @startrow
                @cell{ 21 }
                @cell{PinB\, Val2[1]}
                @cell{PTR}
                @cell{5th LimitStruct\, autoincrement\, 2nd pin\, 2nd value in the array}
              @endrow
              @startrow
                @cell{ 22 }
                @cell{PinC\, Val2[2]}
                @cell{PTR}
                @cell{5th LimitStruct\, autoincrement\, 3rd pin\, 3rd value in the array}
              @endrow
              @startrow
                @cell{ 23 }
                @cell{PinD\, Val2[3]}
                @cell{PTR}
                @cell{5th LimitStruct\, autoincrement\, 4th pin\, 4th value in the array}
              @endrow
              @startrow
                @cell{ 30 }
                @cell{PinA\, Val3[0]}
                @cell{MPR}
                @cell{uses 6th LimitStruct\, which is set to #NO_INCREMENT\, 1st pin\, 1st value in the array}
              @endrow
              @startrow
                @cell{ 30 }
                @cell{PinB\, Val3[1]}
                @cell{MPR}
                @cell{uses 6th LimitStruct\, 2nd pin\, 2nd value in the array}
              @endrow
              @startrow
                @cell{ 30 }
                @cell{PinC\, Val3[2]}
                @cell{MPR}
                @cell{uses 6th LimitStruct\, 3rd pin\, 3rd value in the array }
              @endrow
              @startrow
                @cell{ 30 }
                @cell{PinD\, Val3[3]}
                @cell{MPR}
                @cell{uses 6th LimitStruct\, 4th pin\, 4th value in the array }
              @endrow
           @endtable
                                
           

            @par See Also

            - ValueLS() - datalog using a LimitStruct
            - FunctionalLS() - datalog a functional test using a LimitStruct 
            */
            static TMResultM ArrayLS (const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const ArrayOfBasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const ArrayOfPinML& Pins,
                                      const ArrayOfBasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const ArrayOfBasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const ArrayOfPinML& Pins,
                                      const ArrayOfBasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const ArrayOfBasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            /** See @ref ArrayLS() */                    
            static TMResultM ArrayLS (const ArrayOfPinML& Pins,
                                      const ArrayOfBasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);

            /**
            @par Synopsis

            - TMResultM DLOG.FunctionalLS (Res, Limits, DLOGEnable);
            - TMResultM DLOG.FunctionalLS (Res, TestNum, DLOGEnable);
            - TMResultM DLOG.FunctionalLS (Res, Name, DLOGEnable);
            - TMResultM DLOG.FunctionalLS (Res, Limits, ExpectedResult, DLOGEnable);
            - TMResultM DLOG.FunctionalLS (Res, TestNum, ExpectedResult, DLOGEnable);
            - TMResultM DLOG.FunctionalLS (Res, Name, ExpectedResult, DLOGEnable);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ #TMResultM Res }
                 @cell{ I }
                 @cell{ #TMResultM value from functional test. }
              @endrow
              @startrow
                 @cell{ LimitStruct Limits }
                 @cell{ I }
                 @cell{ Valid LimitStruct object. }
              @endrow
              @startrow
                 @cell{ IntS TestNum }
                 @cell{ I }
                 @cell{ Test number matching a LimitStruct in the active LimitTable. }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Valid name of LimitStruct in the active LimitTable. }
              @endrow
              @startrow
                 @cell{ ExpectedResultS ExpectedResult }
                 @cell{ I }
                 @cell{ Expected result\, which can be used to invert the pattern result. }
              @endrow
              @startrow
                 @cell{ BoolS DLOGEnable }
                 @cell{ I }
                 @cell{ true or false. }
              @endrow
            @endtable

            @par Description

            The FunctionalLS() BIF is used to test a functional test result
            against a specified LimitStruct object or a reference to that
            object. The API has three variations, one that takes in LimitStruct
            object references, one that takes the TestNumber value, and
            one that takes in the LimitStruct name. In normal situations this event is redundant to the
            result that is passed in, but by calling this event the result
            will be registered with the LimitStruct, the Bin is processed
            if defined (see warning below), and the result datalogged if enabled. The LimitStruct
            can be used to flip the polarity of the test (test for a fail)
            by setting the limits to #TM_FAIL instead of #TM_PASS in the LimitStruct.
            
            Full datalog results require that Digital.TestPattern
            @ref PatternDataCollection "Pattern Data Collection" be turned
            on.

            @warning The %Bin execution behavior depends upon whether or not
            Downgrading has been enabled, see @ref LimitStructBin "LimitStruct Binning" and
    		<a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            LimitTable Downgrade Binning</a>.
            
            If LimitTable Downgrade Binning is in use, the following rules apply:
            - If the pattern fails and there is a fail Bin in the LimitStruct, the
            first fail Bin (left to right) is executed.
            - If the pattern fails and there is no fail Bin in the LimitStruct, the
            no Bin is executed.
            - If the pattern passes and there is a pass Bin in the LimitStruct, the
            first pass Bin (left to right) is executed.
            - If the pattern passes and there is no pass Bin in the LimitStruct, the
            no Bin is executed.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Res }
                 @cell{ The functional result to be tested against the specified
                        LimitStruct. The
                        result is already a #TMResultM but this mechanism
                        allows the user to record that result into the LimitStruct
                        to be used for Adaptive test results or for complex
                        Bin decisions after running multiple functional tests. }
              @endrow
              @startrow
                 @cell{ Limits }
                 @cell{ User specified LimitStruct to be used to test against
                        the value. If the TestNum field is invalid the method
                        will fault. All other fields are optional. }
              @endrow
              @startrow
                 @cell{ TestNum }
                 @cell{ A test number to be used to lookup a LimitStruct
                        from the active LimitTable. If a LimitStruct is not found the method will fault. }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ A string to be used to lookup a LimitStruct from
                        the active LimitTable. If a LimitStruct is not found the method will fault. }
              @endrow
              @startrow
                 @cell{ ExpectedResult }
                 @startcell
                    One of the following:
                    - #ER_PASS indicates that the expected pattern result is a pass. This is the default value.
                    - #ER_FAIL indicates that the expected pattern result is a fail. This argument is used to invert the return/log result.
                    - #ER_DONT_CARE indicates that the result of the test can be pass or fail. In this case the return/log result will always be a pass. 
                 @endcell
              @endrow
              @startrow
                 @cell{ DLOGEnable }
                 @cell{ If true and any datalog slots are enabled the method
                        will datalog the results of the test. If false the
                        datalog will be suppressed but the test result will
                        still be processed and the values contributed to the TSR database if enabled. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #TMResultM with per site pass / fail result of the test. 
                     #TM_PASS indicates that the test has passed for a given site,
                      or that the Override Fails %Flow Policy is in use.
}
              @endrow
            @endtable

            @note
            The %Bin in the LimitStruct indicates the Bin to be executed (if any) by the limits processing. It's not required by default. 
            However, a fault will be produced if %Bin does not resolve to a valid Bin if the
            <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_VerifyBin">Verify Bin</a>
            feature is enabled. When Verify %Bin is enabled, the NullBin can be used to avoid the fault.

            @par Errors


            - ERR0002 - Invalid parameter.

            - ERR0010 - Invalid object

            @par Examples

            @code
TMResultM PatResult = DIGITAL.TestPattern("MyPattern");
TMResultM Result = DLOG.FunctionalLS(PatResult, 2010, true);
TMResultM Result = DLOG.FunctionalLS(PatResult, 2020, TM_FAIL, false);
            @endcode

            @par See Also

            - ValueLS() - datalog using a LimitStruct
            - ArrayLS() - datalog an array using a LimitStruct
            */
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           LimitStruct& Limits,
                                           const BoolS& DLOGEnable = true);
            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const IntS& TestNum,
                                           const BoolS& DLOGEnable = true);
            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const StringS& Name,
                                           const BoolS& DLOGEnable = true);

            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           LimitStruct& Limits,
                                           const ExpectedResultS& ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const IntS& TestNum,
                                           const ExpectedResultS& ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const StringS& Name,
                                           const ExpectedResultS& ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           LimitStruct& Limits,
                                           EXPECTED_RESULT ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const IntS& TestNum,
                                           EXPECTED_RESULT ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            /** See @ref FunctionalLS() */                    
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const StringS& Name,
                                           EXPECTED_RESULT ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            /** @} */

            /** @addtogroup DLOG_BIFS_CHAR
            @{
            @par Overview
            The DLOG BIFs for Characterization allow the user to log data to the characterization plots.
	    They allow characterization data gathering to occur only during characterization and not during
	    normal program execution. The captured data and associated pins are tagged by a result name in the
        associated ShmooData container.@newline
	    The data is not sent to the regular datalog streams such as STDF.
            */

            /**
            @par Synopsis
            
            - DLOG.CharacterizationValue (Pins, Value,  ResultName);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML Pins }
                 @cell{ I }
                 @cell{ Pin or pin list }
              @endrow
              @startrow
                 @cell{ FloatM\, FloatM1D\, UnsignedM\, UnsignedM1D\, IntM\, IntM1D\, #TMResultM Value }
                 @cell{ I }
                 @cell{ A scalar value or an array of values (one per pin) to log characterization results. }
              @endrow
              @startrow
                 @cell{ StringS ResultName }
                 @cell{ I }
                 @cell{ Characterization result name. }
              @endrow
            @endtable

            - DLOG.CharacterizationValue (Pins, Value, ResultName);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ ArrayOfPinML Pins }
                 @cell{ I }
                 @cell{ ArrayOf Pin or pin list }
              @endrow
              @startrow
                 @cell{ ArrayOfFloatM\, ArrayOfFloatM1D\, ArrayOfUnsignedM\, ArrayOfUnsignedM1D\, ArrayOfIntM\, ArrayOfIntM1D Value }
                 @cell{ I }
                 @cell{ A scalar value or an array of values per pin row  to log to characterization results. }
              @endrow
              @startrow
                 @cell{ StringS ResultName }
                 @cell{ I }
                 @cell{ Characterization result name. }
              @endrow
            @endtable
             
            @par Description

            These statements log a value and associated pins to the named
            characterization ShmooData results, when run in the context
            of characterization execution of a Shmoo object. When not
            characterizing, these routines do nothing.
                      
            The second set of methods allows the entry of ArrayOf pins and data.

            The two methods have multiple prototypes supporting the following scenarios:
                    
            - A scalar characterization value - In this case single or multi-site values are accepted through M types.
            The characterization value and can be single or multi-site, i.e. can be mixed, and each site is
            evaluated independently.
            - An array of characterization values - In this case a single or multi-site array of 
            characterization values is accepted through M1D types. The characterization values can be single or multi-site, i.e. can
            be mixed, and each site is evaluated independently.
            - Note that mixing of fundamental types (e.g. integer and float) is not supported directly and requires casting.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ Pins or array of pins or pin lists. The value of Pins 
			can be UTL_VOID. }
                 @endrow
              @startrow
                 @cell{ Value }
                 @cell{ A single or multi-site value or array to be logged. }
              @endrow
              @startrow
                 @cell{ ResultName }
                 @startcell 
                    The characterization Result Name is used to tag the saved Value in the characterization results ShmooData.
                 @endcell
              @endrow
            @endtable
                         
            @note The ResultName does not necessarily need to match the name specified in the
            @ref RunTimeCache::GetCharacterizationResultEnable() "RunTime.GetCharacterizationResultEnable" 
            or the @ref RunTimeCache::RegisterCharacterizationResult "RunTime.RegisterCharacterizationResult" 
            call. The ResultName is the tag for the data in the
            ShmooData container, whereas the ResultEnable APIs refer to
            the GUI label for the enable. However, it may create
            confusing code if the names used are not the same or easily
            associated. In the example below, "Pin Fail Count" is used
            for both.

            @par Context
            Only does anything when run as part of a characterization Shmoo object execution.
            @par Restrictions
            No restrictions apply.
            @par Errors
	    	Errors are reported if the length of the Pins ArrayOf does not match the length of Value ArrayOf.
            @par Examples
            
            @code
	TMResultM FuncTest::Callback ()
	{
	...
	if (RunTime.GetCharacterizationResultEnable("Pin Fail Count")) 
	{
		UnsignedM1D pin_fail_counts; 
		DIGITAL.ReadCounter (TestPins, DIGITAL_FAIL_COUNTER, 
				 pin_fail_counts, 0);
		DLOG.CharacterizationValue (TestPins, pin_fail_counts, "Pin Fail Count"); 
	}
	...
	}
 
            @endcode
            @par See also
            - @ref RunTimeCache::RegisterCharacterizationResult "RunTime.RegisterCharacterizationResult" - register a result enable control name
            - @ref RunTimeCache::GetCharacterizationResultEnable() "RunTime.GetCharacterizationResultEnable" - get the state of the enable
            */
            static void CharacterizationValue (const PinML& Pins,
                                    const FloatM& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const PinML& Pins,
                                    const FloatM1D& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM1D& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const PinML& Pins,
                                    const UnsignedM& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const PinML& Pins,
                                    const UnsignedM1D& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM1D& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const PinML& Pins,
                                    const IntM& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const PinML& Pins,
                                    const IntM1D& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM1D& Value,
                                    const StringS& ResultName);
            /** See @ref CharacterizationValue() */                    
	    static void CharacterizationValue (const PinML& Pins,
				    const TMResultM& Value,
				    const StringS& ResultName);				    
 
	    /** @}  */

        /** @addtogroup DLOG_EVENTS
        @{
        @ingroup DLOGAPIs
        @par Description
                
        There are built-in functions to allow Unison to generate program
        events which would normally only appear from a prober or handler
        EIM. These events can in turn cause other program flows to be
        executed and summaries to be generated. These routines can only
        be executed after the test program RunDone event has been
        issued, such as during the OnAfterBin flow, they cannot occur
        during device execution.
                
        */
	    /**
	    @par Synopsis

	    - BoolS DLOG.OutputSummary(SummaryLotTypeS LotType, SummaryModeS Mode);

	    @starttable 
	      @startrow
	         @header{ Argument }
	         @header{ In/Out }
	         @header{ Acceptable Values }
	      @endrow
	      @startrow
	         @cell{ SummaryLotTypeS LotType }
	         @cell{ I }
	         @cell{ - #SUMMARY_LOT\, \n - #SUMMARY_SUBLOT. }
	      @endrow
	      @startrow
	         @cell{ SummaryModeS Mode }
	         @cell{ I }
	         @cell{ - #SUMMARY_FINAL\, \n - #SUMMARY_PARTIAL. }
	      @endrow
	    @endtable

	    @par Description

	    This BIF is used to allow user to dump summaries from inside the test program.
	    OutputSummary function causes a partial or final, lot or sublot summary to be issued.

	    @starttable 
	      @startrow
	         @header{ Argument }
	         @header{ Description }
	      @endrow
	      @startrow
	         @cell{ SummaryLotTypeS LotType }
	         @cell{ Lot or sublot summary to be issued. 
                    - #SUMMARY_LOT - Both the Sublot Summary for the current
                    wafer or sublot and the Lot Summary for all sublots or
                    wafers in the current lot are generated.
                    - #SUMMARY_SUBLOT - Sublot Summary for the current wafer or
                    sublot is generated.}
	      @endrow
	      @startrow
	         @cell{ SummaryModeS Mode }
	         @cell{ Final or partial summary to be issued. 
                    - #SUMMARY_FINAL - If the selected #SUMMARY_LOT_TYPE is 
                    #SUMMARY_SUBLOT the sublot bin counters are cleared\, 
                    if the #SUMMARY_LOT_TYPE is #SUMMARY_LOT\, both the 
                    sublot and lot bin counters are cleared.
                    - #SUMMARY_PARTIAL - No summary bin counters are cleared.}
	      @endrow
	      @startrow
	         @cell{ Return }
	         @cell{ true\, if the function succeeds\, and false otherwise. }
	      @endrow
	    @endtable

	    @par Errors 
	    - ERR_GENERIC_WARNING - No active new Flow found.
	    - ERR_GENERIC_WARNING - OutputSummary should not be called in between StartOfTest and EndOfTest.

	    @par See Also

	    -  SummaryEvent() causes a full lot summary to be issued
	    -  EndOfLotEvent() causes an end-of-lot event to be issued
	    -  EndOfWaferEvent() causes an end-of-wafer event to be issued
	    */
        static BoolS OutputSummary(SummaryLotTypeS LotType, SummaryModeS Mode);
	    /**
	    @par Synopsis

	    - BoolS DLOG.SummaryEvent();

	    @par Description

	    The SummaryEvent function causes a full lot summary to be issued. If a
        datalog file was open it is closed.

	    Returns true, if the function succeeds, and false otherwise.

        @par Restrictions

        This routine can only be executed after the test program RunDone
        event has been issued, such as during the OnAfterBin flow, it
        cannot occur during device execution.

	    @par Errors

	    - ERR_GENERIC_WARNING - No active new Flow found.
	    - ERR_GENERIC_WARNING - SummaryEvent should not be called in between StartOfTest and EndOfTest.

	    @par See Also

	    -  EndOfLotEvent() causes an end-of-lot event to be issued
	    -  EndOfWaferEvent() causes an end-of-wafer event to be issued
	    */
        static BoolS SummaryEvent();
	    /**
	    @par Synopsis

	    - BoolS DLOG.EndOfLotEvent();

	    @par Description

        EndOfLotEvent function causes an end-of-lot event to be issued. The
        end-of-lot event in turn will cause a final lot summary to be
        issued, the datalog file is closed, and if defined, the OnEndLot
        flow will execute.

	    Returns true, if the function succeeds, and false otherwise.

        @par Restrictions

        This routine can only be executed after the test program RunDone
        event has been issued, such as during the OnAfterBin flow, it
        cannot occur during device execution.

	    @par Errors 

	    - ERR_GENERIC_WARNING - No active new Flow found.
	    - ERR_GENERIC_WARNING - Should not be called in between StartOfTest and EndOfTest.

	    @par See Also

	    -  SummaryEvent() causes a full lot summary to be issued
	    -  EndOfWaferEvent() causes an end-of-wafer event to be issued
	    */
        static BoolS EndOfLotEvent();
	    /**
	    @par Synopsis

	    - BoolS DLOG.EndOfWaferEvent();

	    @par Description

	    EndOfWaferEvent function causes an end-of-wafer event to be issued.
        The end-of-wafer event in turn will cause a final sublot summary to be
        issued, and if defined, the OnWaferEnd flow will execute.

	    Returns true, if the function succeeds, and false otherwise.

        @par Restrictions

        This routine can only be executed after the test program RunDone
        event has been issued, such as during the OnAfterBin flow, it
        cannot occur during device execution.

	    @par Errors 

	    - ERR_GENERIC_WARNING - No active new Flow found.
	    - ERR_GENERIC_WARNING - Should not be called in between StartOfTest and EndOfTest.

	    @par See Also

	    -  SummaryEvent() causes a full lot summary to be issued
	    -  EndOfLotEvent() causes an end-of-lot event to be issued
	    */
        static BoolS EndOfWaferEvent();
        /** @}  */


        };
        extern UTL_DLOG DLOG; /**< Instantiated class for @ref DLOGAPIs "DLOG.*" built-in datalog functions */
}                

