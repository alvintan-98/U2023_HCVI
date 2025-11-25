////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  RunTimeCache.h
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"
#include "GlobalEnums.h"
#include "UTL_OA_TestProgram.h"

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ****************************************************

    #define UTL_NO_WAFER_COORD	-32768

    /** @file
    @brief Defines @ref RunTimeCacheAPIs "RunTimeCache" object APIs */
    /** @defgroup RunTimeCacheAPIs RunTimeCache  
    @{
    @ingroup ObjectAccess
    @par RunTime

    The RunTime object is an instance of a global RunTimeCache object that is
    created and maintained by the system software. It represents the context
    of the run time executive software. 
            
    The RunTime object gives the user the ability to test the present state
    of the tester run time software including the active FlowNode object,
    active TestGroup object, and active PatternSetup objects. There is also access
    to the structs of data updated every device run.
	*/
        /** @defgroup RunTimeCache_Access RunTimeCache Context Access 
        @{
        @ingroup RunTimeCacheAPIs
        */
	/** @} */
        /** @defgroup RunTimeCache_EOT_Access RunTimeCache Per-Run Tally Access 
        @{
        @ingroup RunTimeCacheAPIs
        These routines provide access to running tallies that are updated after each device run.
        */
	/** @} */
              
    /** @defgroup RunTimeCache_EOT RunTimeCache Per-Run Tally Structs 
    @{
    @ingroup RunTimeCacheAPIs
    These structs contain running tallies that are updated after each device run.
    */
    /** @brief RunTimeCache end of test struct */
    struct EndOfTestStruct {
	IntM SerialNumbers;			///< DUT serial numbers by site
	IntM HardwareBinNumbers;		///< Hardware bin numbers by site
	IntM SoftwareBinNumbers;		///< Software bin numbers by site
	StringM BinNames;			///< Result Bin names by site
	StringM PartTexts;			///< User defined Part text by site
	BoolM Results;				///< Pass / Fail result by site
	FloatM TestTimes;			///< Execution time by site
	FloatS OverallTestTime;     ///< Overall execution time
        IntM XCoord;				///< X Wafer coordinate 
        IntM YCoord;				///< Y Wafer coordinate 
	BoolS Retest;				///< Execution was retested parts or not
    };

    /** @brief RunTimeCache execution count struct */
    struct BinCountStruct {
	UnsignedS Count;			///< Total count since clear of counters
	UnsignedM SiteCount;			///< Per site count since clear of counters
	UnsignedS FinalCount;			///< Total count since last Final Summary
	UnsignedM FinalSiteCount;		///< Per site count since last Final Summary
    };

    /** @brief RunTimeCache bin info struct */
    struct BinInfoArrayStruct {
	IntS NumBins;				///< Number of Bins stored in struct
	StringS1D BinName;			///< Bin name
	StringS1D Description;			///< Bin description
	IntS1D SWBinNumber;			///< Software bin number
	IntS1D HWBinNumber;			///< Hardware bin number
	UnsignedS1D MaxCount;			///< Defined maximum bin count
	BoolS1D OverFlowBin;			///< Bin is configured for OverFlow
	UnsignedS1D Count;			///< Total count since clear of counters
	UnsignedM1D SiteCount;			///< Per site count since clear of counters
	UnsignedS1D FinalCount;			///< Total count since last Final Summary
	UnsignedM1D FinalSiteCount;		///< Per site count since last Final Summary
    };
    
    /** @brief RunTimeCache hardware bin info struct */
    struct HWBinInfoArrayStruct {
        IntS NumBins;                           ///< Number of Bins stored in struct
        StringS1D BinName;                      ///< Bin name
        StringS1D Description;                  ///< Bin description
        IntS1D BinNumber;                       ///< Bin number
        UnsignedS1D Count;                      ///< Total count since clear of counters
        UnsignedM1D SiteCount;                  ///< Per site count since clear of counters
        UnsignedS1D FinalCount;                 ///< Total count since last Final Summary
        UnsignedM1D FinalSiteCount;             ///< Per site count since last Final Summary
    };

    /** @brief RunTimeCache wafer map array struct */
    struct WaferPointArrayStruct {
	IntS NumPoints;				///< Number of Points stored in struct
	IntS1D XCoord;				///< X coordinate for point
	IntS1D YCoord;				///< Y coordinate for point
	IntS1D SWBinNumber;			///< Software bin number
	IntS1D HWBinNumber;			///< Hardware bin number
	IntS1D SerialNumber;			///< Serial number for point
	TMResultS1D Stat;			///< Status (Pass, Fail, or Untested) for point
	IntS1D SiteNumber;			///< Site for point
    };

    /** @brief RunTimeCache die site tally struct */
    struct WaferInfoStruct {
	IntS NumDie;				///< Number of Die on Wafer
	IntS NumXPoints;			///< Max number of X points
	IntS NumYPoints;			///< Max number of Y points
	WaferPointArrayStruct Points;		///< Per point Die information
	IntS NumPasses;				///< Total number of passes
	IntS NumFails;				///< Total number of fails
	IntS NumTested;				///< Total number tested
	IntS NumRetested;			///< Total number retested
	StringS Comment;			///< Comment from WaferDescription
	StringS DeviceName;			///< Device name from program
	StringS LotID;				///< Current LotID
	StringS WaferID;			///< Current WaferID (AKA SubstrateID)
	FloatS TestYield;			///< Yield of tested Die
	FloatS NormalizedYield;			///< Normalized yield
        StringS SubstrateType;                  ///< Wafer, Strip, or Tray
        IntS NumXDie;                           ///< Number of die in X direction (Strip or Tray)
        IntS NumYDie;                           ///< Number of die in Y direction (Strip or Tray)
    };

    /** @brief RunTimeCache test synopsis record struct */
    struct TSRInfoStruct {
	IntS1D TestNum;				///< Array of TestNumbers captured
	StringS1D TestText;			///< Array of associated text text - descriptions
	StringS1D TestType;			///< Array of associated types - "P" (Parametric), "M" (Multiple Parametric), or "F" (Functional)
	StringS1D PinName;			///< Array of associated pin names
	UnsignedM1D NumTested;			///< Array of associated total tests executed
	UnsignedM1D NumFails;			///< Array of associated number of tests failing
	FloatM1D PassPercent;			///< Array of associated pass percentage
	FloatM1D MinValue;			///< Array of associated minimum values - UTL_VOID_VALUE on Functional tests
	FloatM1D MaxValue;			///< Array of associated maximum values - UTL_VOID_VALUE on Functional tests
	FloatM1D Sums;				///< Array of associated sum of values - UTL_VOID_VALUE on Functional tests
	FloatM1D SumOfSquares;			///< Array of associated sum of squared values - UTL_VOID_VALUE on Functional tests
	TMResultM1D LastStatus;			///< Array of associated last reported test status
	FloatM1D LastValue;			///< Array of associated last reported values - UTL_VOID_VALUE on Functional tests
    };

	/** @} */

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for run time context and tally info */
    class RunTimeCache : public Object
    {
        public:
            explicit RunTimeCache( const MagicVar & );
            ~RunTimeCache();

            /** @addtogroup RunTimeCache_Access
            @{
            @ingroup RunTimeCacheAPIs

            These routines return contextual and environmental information
            for the currently executing code.
            */
            /** 
            @par Synopsis
            
            - FlowNode myNode = RunTime.GetActiveFlowNode()
            @par Description
            
            Returns a reference to the active FlowNode. 
            
            @par Example
            
            @code
if (RunTime.BreakpointActive("AfterMeasure")) {
    StringS node_name = RunTime.GetActiveFlowNode().GetName();
    ...
}
            @endcode
                    
            @par See Also

            - GetActiveTest() - returns a reference to the active TestGroup.
            - GetActivePatternSetup() - returns a reference to the active PatternSetup object. 
            - GetActiveTestBlockName() - returns the active Test block name.
            */
            static FlowNode GetActiveFlowNode();
            /** 
            @par Synopsis
            
            - TestGroup myTest = RunTime.GetActiveTest()
            @par Description
            
            Returns a reference to the active TestGroup object. 
            
            @par Example
            
            @code
if (RunTime.BreakpointActive("AfterMeasure")) {
    StringS test_name = RunTime.GetActiveTest().GetName();
    ...
}
            @endcode
            @par See Also

            - GetActiveFlowNode() - returns a reference to the active FlowNode.
            - GetActivePatternSetup() - returns a reference to the active PatternSetup object. 
            - GetActiveTestBlockName() - returns the active Test block name.
            */
            static TestGroup GetActiveTest();
            /** 
            @par Synopsis
            
            - PatternSetup mySetup = RunTime.GetActivePatternSetup();
            @par Description
            
            Returns a reference to the active PatternSetup object. 
            @par Example
            
            @code
RunTimeCache here_we_are(UTL_VOID);            
if (RunTime.GetActivePatternSetup().Valid()) {
    // got a valid PatternSetup
    ...
    }
else {
    cout << "no valid PatternSetup found \n";
    }
            @endcode
            
            @par See Also

            - GetActiveFlowNode() - returns a reference to the active FlowNode.
            - GetActiveTest() - returns a reference to the active TestGroup.
            - GetActiveTestBlockName() - returns the active Test block name.
            */
            static PatternSetup GetActivePatternSetup();
            /** 
            @par Synopsis
            
            - StringS myBlock = RunTime.GetActiveTestBlockName()
            @par Description
            
            Returns the active Test block name. 
            
            @par Example
            
            @code
if (RunTime.BreakpointActive("AfterMeasure")) {
    cout << "Block name is " << RunTime.GetActiveTestBlockName() << "\n";
    ...
}
            @endcode
            @par See Also

            - GetActiveFlowNode() - returns a reference to the active FlowNode.
            - GetActiveTest() - returns a reference to the active TestGroup.
            - GetActivePatternSetup() - returns a reference to the active PatternSetup object. 
            */
            static StringS GetActiveTestBlockName();
           /** 
            @par Synopsis
            
            - IntS myBlock = RunTime.GetActiveTestBlockIndex()
            @par Description
            
            Returns the index of the active Test block.
            
            @par Example
            
           *@code
if (RunTime.BreakpointActive("AfterMeasure")) {
    cout << "Block index is " << RunTime.GetActiveTestBlockIndex() << "\n";
    ...
}

            @endcode
            @par See Also

            - GetActiveFlowNode() - returns a reference to the active FlowNode.
            - GetActiveTest() - returns a reference to the active TestGroup.
            - GetActivePatternSetup() - returns a reference to the active PatternSetup object. 
            */
            static IntS GetActiveTestBlockIndex();
           /** 
            @par Synopsis
            
            - FunctionCall myFunction = RunTime.GetActiveFunctionCall()
            @par Description
            
            Returns a reference to the active FunctionCall object. 
            */
            static FunctionCall GetActiveFunctionCall();

           /** 
            @par Synopsis
            
            - SyncTable mySync = RunTime.GetActiveSyncTable()
            @par Description
            
            Returns a reference to the active SyncTable object. 
            @par Example
            
            @code
SyncTable ActiveSync = RunTime.GetActiveSyncTable();
            @endcode
            @par See Also

            - GetActiveFlowNode() - returns a reference to the active FlowNode.
            - GetActiveTest() - returns a reference to the active TestGroup.
            - GetActivePatternSetup() - returns a reference to the active PatternSetup object. 
            */
            static SyncTable GetActiveSyncTable();
#if defined(WHEN_THESE_ARE_THERE)
            /**
            @par Synopsis
            
            - ObjectML myBadPats = RunTime.GetFailingPatterns ();
            
            @par Description
            
            The GetFailingPatterns method will return a list of failing patterns
            per site representing the last PatternBurst execution. The PatternBurst
            object has three execution modes that interact with this service,
            Default, Serial, and SerialOnFail. If the PatternBurst is running
            in Default mode the list on any site will contain the first
            failing pattern (or pattern block when PatternBurst blocking
            feature is used). If the PatternBurst is running in Serial or
            SerialOnFail mode, the list will represent every failing pattern in the last burst.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ ObjectML variable containing a list of failing patterns
                        per site. If the site passed the pattern burst\, the list will be empty. }
              @endrow
            @endtable
            
            @par Context
            
            This method is valid only on the VLSI model of the PatternSetup.
            
            @par Examples
            
            @code
ObjectML pats = RunTime.GetFailingPatterns();
if (pats.GetSize().AnyGreater(0)) {
}
            @endcode
            
            @par See Also
            
            -  Pattern() - various services.
            */
            static ObjectML GetFailingPatterns();
#endif
            /** @} RunTimeCache_Access */

        /** @defgroup Site_ACCESS Sites Access
        @{
        @ingroup Sites
        */
            /** @defgroup Sites_CTL Sites Info and Controls
            @{
            @ingroup Site_ACCESS
            */
            /**
            @par Synopsis
            
            - bool mySiteActive = RunTime.SetActiveSites (NewSites);
            - bool mySiteActive = RunTime.SetActiveSites (NewSite);
            
            @par Description
            
            The SetActiveSites method will set the currently active sites
            for the test program to the specified Sites object or the specified
            SITE enumerated value. The software will insure that the specified
            sites are a subset of the Flow object Enabled sites. The currently
            active sites can be read using the #ActiveSites global object.

            This call will update the active sites for all of Unison including
            the user variables, the drivers, the objects, and built in functions. 
            The burden is on the user to re-enable active sites for continued
            execution, but the Flow interpreter will automatically set the active
            sites upon start of a new FlowNode.

            The method will return true if the action resulted in at least one
            active site. If the action results in the sites being empty the method
            will error and execution will stop.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ NewSites }
                 @cell{ Sites object with at least one enabled site.  }
              @endrow
              @startrow
                 @cell{ NewSite }
                 @cell{ SITE enumerated value\, SITE_1 through SITE_64.  }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool variable equal to true if at least one active site is enabled
                        after the action. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object
            - NewSites cannot be empty
            
            @par Examples
            
            @code
Sites SaveSites = ActiveSites;            // get a copy of ActiveSites so I can iterate on it
for (SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1) {
    RunTime.SetActiveSites(*s1);
                                          // do my task here
}
if (SaveSites.GetNumSites() > 0 )
RunTime.SetActiveSites(SaveSites);        // restore for further testing
            @endcode
            
            @par See Also
            
            - @ref Sites "Sites" object - Sites object reference.
            - @ref SITESContext "SitesContext" object - for use if 
                    access to #LoadedSites or #SelectedSites is required
            */
            static bool SetActiveSites(const Sites &NewSites);
            /** See @ref SetActiveSites() */
            static bool SetActiveSites(const SITE &NewSite);
            /** @} Sites_CTL */
        /** @} Sites */
            
        /** @addtogroup RunTimeCacheAPIs
        @{
        @ingroup ObjectAccess
        */
            /** @addtogroup RunTimeCache_Access
            @{
            @ingroup RunTimeCacheAPIs
            */
            /**
            @par Synopsis
            
            - StringS myMajorID = RunTime.GetMajorIdString ();
            
            @par Description
            
            The GetMajorIdString method will return a formatted string representing
            the major identifier assigned to the FlowNode. The major identifier
            could have been assigned as a string but is typically is assigned
            as an integer. If the major identifier was assigned as an integer,
            this method will return a string version of that integer value.
            
            Unison supports two types of MajorId, numerical (most typically
            used) and string based. The Unison test numbers are typically
            composed of two components, a MajorId and a MinorId. The MajorId
            is assigned to the Flow node in support of Test reuse where
            the MinorId is assigned at the actual test by the programmer.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS variable containing the formatted major identifier
                        or an empty string if no identifier has been assigned to the FlowNode. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object
            
            @par Examples
            
            @code
StringS majorid = RunTime.GetMajorIdString();
            @endcode
            
            @par See Also
            
            -  GetTestID() - Get integer version of test identifier.
            */
            static StringS GetMajorIdString();
            /** 
            @par Synopsis
            
            - bool myOnTester = RunTime.ConnectedToTester();
            @par Description
            
            Returns a boolean true if running on tester hardware, 
            false if running in a simulator. 
            @par Examples
            
            @code
if (RunTime.ConnectedToTester()) {
    // on tester hardware, not a simulator
    ...
}
            @endcode
            */
            static bool ConnectedToTester();
            /**
            @par Synopsis
            
            - bool myReset = RunTime.ResetPressed();
            
            @par Description
            
            The ResetPressed method returns true if the Reset button was
            pressed by the user previous to the call but before the
            reset was realized. This is provided so the test writer can
            avoid starting a long or complex routine when the program is
            in reset test program execution. It may also allow the user
            to set his code to a reasonable state before the TC reacts
            to the reset.

            ResetPressed() does not by itself cause the reset to be
            reacted to in the TC, even when it returns true.

            Most driver statements will allow the TC to react to a
            reset, so user code normally does not get a chance to
            do anything. However, manipulations of structured variables
            do not react to a reset in order to keep speed optimized.
            This means that an accidental endless loop while performing
            no driver statements could potentially never react to the 
            reset, requiring restart_tester to recover. An unbreakable
            loop can be avoided by using the code as shown in the example.
            Using "TIME.Wait(0.1us);" or similar will also allow the TC
            to react to the reset.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ True if reset was pressed before the call\, false
                        if reset was not pressed. }
              @endrow
            @endtable
            
            @par Examples
            
            @code

bool BailOut = false;
while ( outer_loop ) {
    if (BailOut)
        break;
    while (inner_loop ) {    
        if (RunTime.ResetPressed()) {
            BailOut = true;
            break;
        }
        // inner loop stuff
    }
}
TIME.Wait(0.1us);   // allows TC to react to reset
            @endcode
            
            @par See Also
            
            - DuringTestExecution() - Execution is between Start of Test and End of Test.
            */
            static bool ResetPressed();
            /**
            @par Synopsis
            
            - bool myRunning = RunTime.DuringTestExecution ();
            
            @par Description
            
            The DuringTestExecution method returns true if the program 
            execution is currently between the Start of Test and End of Test events.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ True if execution is between Start of Test and End of Test. }
              @endrow
            @endtable
            
            @par Examples
            
            @code
if (RunTime.DuringTestExecution() == false) {
}
            @endcode
            
            @par See Also
            
            - ResetPressed() - Reset has been initiated.
            */
            static bool DuringTestExecution(); 	// returns true if between and inclusive of StartOfTest and EndOfTest

	    // Datalog Services
        /** 
        @par Synopsis

        - IntS myTestID = RunTime.GetTestID(MinorID);

        @par Description

        Returns the test ID, given the MinorID. This routine adds the MinorID
        to the MajorID for the FlowNode.
        
        @par Example

        @code
IntS test_id = RunTime.GetTestID(123);
        @endcode
            
        @par See Also

        - GetMajorIdString() - Returns the MajorID as a string.
        */
	    static IntS GetTestID(const IntS &MinorID);
        /** 
        @par Synopsis

        - if(!RunTime.IsPrivateContext()) 

        @par Description
            
        IsPrivateContext is a way for the RunTime to check if at the current moment, 
        the execution is in a private context before possibly sending sensitive information to 
        unencrypted output files or locations.

        Returns true if the program is encrypted, currenty executing in a Private object and Remote Debug is turned off.
        Returns false otherwise.

        @par Example

        @code
if (!RunTime.IsPrivateContext() && writeFile) {
    // Current context is accessible (and writeFile is true)
    ...
}
        @endcode

        @par See Also

        - @ref unisonencryptionmain
        - EnableDerivedPrivacyUpdate()
        - DisableDerivedPrivacyUpdate()
        - RunTimeCache::ScopedDisableDerivedPrivacyUpdate
        */
	    static bool IsPrivateContext();

        /** 
 
        @par Synopsis

        - RunTime.EnableDerivedPrivacyUpdate();

        @par Description

        Enables the calculation of all objects' derived privacy settings.
        
        @par Example

        @code
RunTime.EnableDerivedPrivacyUpdate();
...
RunTime.DisableDerivedPrivacyUpdate();
        @endcode

        @par See Also

        - @ref unisonencryptionmain
        - IsPrivateContext()
        - DisableDerivedPrivacyUpdate()
        - RunTimeCache::ScopedDisableDerivedPrivacyUpdate
        */
        static void EnableDerivedPrivacyUpdate();
        /** 
 
        @par Synopsis

        - RunTime.DisableDerivedPrivacyUpdate();

        @par Description

        Warning: Calling the RunTime.DisableDerivedPrivacyUpdate API anytime during execution does not automatically re-enable the derived privacy calculations at the end of Unison execution.
        If you must call this API during runtime, it is highly recommended that its counterpart, RunTime.EnableDerivedPrivacyUpdate(),
        be called later on down the line. For a more automated approach, refer to RunTimeCache::ScopedDisableDerivedPrivacyUpdate.
        <br>
        <br>
        Disables the calculation of all objects' derived privacy settings until re-enabled.
        
        @par Example

        @code
RunTime.EnableDerivedPrivacyUpdate();
...
RunTime.DisableDerivedPrivacyUpdate();
        @endcode

        @par See Also

        - @ref unisonencryptionmain
        - IsPrivateContext()
        - EnableDerivedPrivacyUpdate()
        - RunTimeCache::ScopedDisableDerivedPrivacyUpdate
        */
        static void DisableDerivedPrivacyUpdate();
        /** 
 
        @par Synopsis

        - RunTime::ScopedDisableDerivedPrivacyUpdate scopedDisableDerivedPrivacyUpdate;

        @par Description

        Warning: Calling this API will not calculate any objects' derived privacy if RunTime.DisableDerivedPrivacyUpdate()
        API was called during Unison execution or any previous Unison execution.
        <br>
        This API will temporarily disable the calculation of object's derived privacy setting when constructed.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ bool updateOnDestruction }
             @cell{ If updateOnDestruction is true, the calculation of all objects' derived privacy setting will be calculated upon destruction of the class.
                    <br>
                    If updateOnDestruction is false, the calculation of all objects' derived privacy settings will not be calculated upon destruction of the class.
            }
          @endrow
        @endtable
        
        @par Example

        @code
RunTime::ScopedDisableDerivedPrivacyUpdate scopedDisableDerivedPrivacyUpdate(true);
        @endcode

        @par See Also

        - @ref unisonencryptionmain
        - IsPrivateContext()
        - EnableDerivedPrivacyUpdate()
        - DisableDerivedPrivacyUpdate()
        */
        class ScopedDisableDerivedPrivacyUpdate{
            public:
                ScopedDisableDerivedPrivacyUpdate(bool updateOnDestruction = true);
                ~ScopedDisableDerivedPrivacyUpdate();
            private:
                bool callEnableOnDestruction;
                bool updateOnDestruction;
        };

        /** 
 
        @par Synopsis

        - FloatS myGMT = RunTime.GetCurrentTime();

        @par Description

        Returns the current time in GMT/UTC. The time is composed as tv.sec + (tv.usec *10-6). 
        It can be used to get a delta time between the current time and a previously saved time. 
        
        @par Example

        @code
FloatS time_start = RunTime.GetCurrentTime();
...
FloatS elapsed_time = RunTime.GetCurrentTime() - time_start;
        @endcode
        */
	    static FloatS GetCurrentTime();
        /** 
        @par Synopsis

        - FloatS myTime = RunTime.GetCurrentLocalTime();

        @par Description

        Returns the current time for the local timezone. The time is composed as tv.sec + (tv.usec *10-6). 
        It can be used to get a delta time between the current time and a previously saved time. 
        
        @par Example

        @code
FloatS time_start = RunTime.GetCurrentLocalTime();
...
FloatS elapsed_time = RunTime.GetCurrentLocalTime() - time_start;
        @endcode
        */
	    static FloatS GetCurrentLocalTime();

    	/** @} RunTimeCache_Access */
        /** @addtogroup RunTimeCache_EOT_Access
        @{
        @ingroup RunTimeCacheAPIs
                
        These routines provide access to running tallies that are updated after each device run.
        */
        /**
        @par Synopsis

        - FloatS myTestTime = RunTime.GetOverallTestTime();

        @par Description

        Returns the overall test time, as reported in the BinTool. If
        run before end of test, the value returned is of the prior
        test program run.
        
        @par Example

        @code
std::cout << "Test Time: " << RunTime.GetOverallTestTime() << std::endl;
        @endcode
                
        @sa
          - GetEndOfTestData() - get struct of end-of-test info
        */
            
	    static FloatS GetOverallTestTime();
        /**
        @par Synopsis

        - bool myTestDone = RunTime.GetEndOfTestData(EOT);

        @par Description

        Provides access to the #EndOfTestStruct data.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ #EndOfTestStruct &EOT }
             @cell{ Tallies updated after each run. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if execution is before Start of Test or after End of Test. }
          @endrow
        @endtable
            
        @par See Also

        - GetBinInfo() - get bin result structs.
        - GetWaferInfo() - wafer map struct.
        */
	    static bool GetEndOfTestData(EndOfTestStruct &EOT);
        /**
        @par Synopsis

        - bool myTestDone = RunTime.GetBinInfo(BinInfo, Passes, Fails);

        @par Description

        Provides access to the Bin data.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ #BinInfoArrayStruct &BinInfo }
             @cell{ Tallies updated after each run. }
          @endrow
          @startrow
             @cell{ #BinCountStruct &Passes }
             @cell{ Tallies for all Pass bins\, updated after each run. }
          @endrow
          @startrow
             @cell{ #BinCountStruct &Fails }
             @cell{ Tallies for all Fail bins\, updated after each run. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if execution is before Start of Test or after End of Test. }
          @endrow
        @endtable
            
        
        @par Example

        @code
BinCountStruct pass_counts, fail_counts;
BinInfoArrayStruct bin_info;
RunTime.GetBinInfo(bin_info, pass_counts, fail_counts);
FloatS passes = pass_counts.Count;  // note cast to Float
FloatS fails = fail_counts.Count;
FloatS yield = 100. * passes/(fails+passes);
        @endcode
        @par See Also

        - GetEndOfTestData() - get test result struct.
        - GetWaferInfo() - wafer map struct.
        */
	    static bool GetBinInfo(BinInfoArrayStruct &BinInfo, BinCountStruct &Passes, BinCountStruct &Fails);
        /**
        @par Synopsis

        - bool myTestDone = RunTime.GetBinInfo(BinInfo);

        @par Description

        Provides access to the Bin data.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ #HWBinInfoArrayStruct &BinInfo }
             @cell{ Tallies updated after each run. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if execution is before Start of Test or after End of Test. }
          @endrow
        @endtable
            
        
        @par Example

        @code
HWBinInfoArrayStruct hw_bin_info;
RunTime.GetBinInfo(hw_bin_info);
        @endcode
        @par See Also

        - GetEndOfTestData() - get test result struct.
        - GetWaferInfo() - wafer map struct.
        */
	    static bool GetBinInfo(HWBinInfoArrayStruct &BinInfo);
        /**
        @par Synopsis

        - bool myWaferOK = RunTime.GetWaferInfo(WaferInfo);

        @par Description

        Provides access to the #WaferInfoStruct data.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ #WaferInfoStruct &WaferInfo }
             @cell{ Wafer information updated after each run. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if there was a valid WaferDescriptor installed. }
          @endrow
        @endtable
            
        @par See Also

        - GetEndOfTestData() - get test result struct.
        - GetBinInfo() - get bin result structs.
        */
	    static bool GetWaferInfo(WaferInfoStruct &WaferInfo);

    	/** @} RunTimeCache_EOT_Access */
        /** @addtogroup RunTimeCache_Access
        @{
        @ingroup RunTimeCacheAPIs
        */
        /**
        @par Synopsis
        
        - StringS1D myTagNames = RunTime.GetActiveTestBlockTagNames(argName);
        
        @par Description
        
        Each ArrayOf argument row may have user tags applied, to allow the user
        to add meaning to the values for each row. From within the code, the tag
        names can be retrieved using this syntax, where argName is the name of
        the ArrayOf parameter.
                
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ StringS &argName  }
             @cell{ Name of ArrayOf parameter to get tag names of. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ StringS1D array of tag names }
          @endrow
        @endtable
            
        @par See Also
        
        - Test::GetTagNames() - get argument tags for any test block in the TestGroup object

        */
            static StringS1D GetActiveTestBlockTagNames(const StringS &argName);
    	/** @} RunTimeCache_Access */
        /** @addtogroup RunTimeCache_EOT_Access
        @{
        @ingroup RunTimeCacheAPIs
        */
        /**
        @par Synopsis

        - bool myTSRValid = RunTime.GetTSRInformation(TSRInfo);

        @par Description

        Provides access to the Test Synopsis Record #TSRInfoStruct data.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ #TSRInfoStruct &TSRInfo }
             @cell{ TSR information updated after each run. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if there was a valid #TSRInfoStruct. }
          @endrow
        @endtable
            
        @par See Also

        - GetEndOfTestData() - get test result struct.
        - GetBinInfo() - get bin result structs.
        */
	    static bool GetTSRInformation(TSRInfoStruct &TSRInfo);
        /** @} RunTimeCache_EOT_Access */
          
        /** @addtogroup RunTimeCache_Access
        @{
        @ingroup RunTimeCacheAPIs
        */
        /**
        @par Synopsis

	    - bool myTSROn = RunTime.GetTSREnable();

        @par Description

        Detects whether Test Synopsis Records are enabled.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if Test Synopsis Records are enabled. }
          @endrow
        @endtable
            
        @par See Also

        - SetTSREnable() - turn TSRs on or off
        - GetTSRInformation() - retrieve TSR data
        */
	    static bool GetTSREnable();
        /**
        @par Synopsis

	    - RunTime.SetTSREnable(Enable, UseDefault = false)
        
        @par Description

        Sets whether Test Synopsis Records are enabled.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ bool Enable }
             @cell{ Turn on TSR if True }
          @endrow
          @startrow
             @cell{ bool UseDefault }
             @cell{ Listen to user setting from OperatorTool instead\, if True
                     otherwise use Enable setting }
          @endrow
        @endtable
            
        @par See Also

        - GetTSREnable() - read whether TSRs are on or off
        - GetTSRInformation() - retrieve TSR data
        */
	    static void SetTSREnable(bool Enable, bool UseDefault = false);

        /**
        @par Synopsis

	    - bool Licensed = RunTime.TestForLicenseFeature(Feature, NumLicenses);

        @par Description

        Test for specified hardware license feature. The method will return
        false if the feature is not licensed or unknown. Some features can
        be licensable on one instrument and always available on other
        instruments.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS Feature }
             @cell{ Feature name }
          @endrow
          @startrow
             @cell{ const UnsignedS NumLicenses }
             @cell{ Number of licenses to test for. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if feature is licensed. }
          @endrow
        @endtable
        
        @par Example
                  
        @code
bool Licensed = RunTime.TestForLicenseFeature("MyFeature1");
        @endcode
                
        @par See Also
                
        - GetNumberOfLicensedBoards() - get count of licensed boards
        */
	    static bool TestForLicenseFeature(const StringS &Feature, const UnsignedS & NumLicenses = 1);

        /**
        @par Synopsis

	    - int myLicensedCount = RunTime.GetNumberOfLicensedBoards(Feature);

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS Feature }
             @cell{ Feature name }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Number of boards for which the feature is licensed. }
          @endrow
        @endtable
        
        @par Description
       
        Returns the number of boards licensed for the specified per-board hardware
        license feature. If there is a license, any boards can use the feature
        as long as the total number of boards using the feature does not
        exceed the number licensed. The method will return zero if the feature
        is not licensed or unknown. Some features can be licensable on one
        instrument and always available on other instruments.

        @par Example
        
        @code
int myLicensedCount = RunTime.GetNumberOfLicensedBoards("MyFeature1");
        @endcode
                
        @par See Also
                
        - TestForLicenseFeature() - see if the feature is licensed
        */
	    static int GetNumberOfLicensedBoards(const StringS &Feature);

        /**
        @par Synopsis

        - unsigned checkedOutLicenses = 
          RunTime.GetCheckedOutLicenses(Feature);

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS Feature }
             @cell{ Feature name }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Total number of licenses checked out for the
                  specified feature. }
          @endrow
        @endtable
        
        @par Description
       
        Will return the total number of licenses checked out for
	    specified feature. Will return 0 if the feature is not currently valid.
	    For example, if a trial license expires. In this case, before returning
	    0, an attempt will be made to checkout the missing features from the
	    server.

        @par Example
        
        @code
unsigned checkedOutLicenses =         
RunTime.GetCheckedOutLicenses("MyFeature1");         
        @endcode
                
        @par See Also
                
        - CheckoutLicense() - Checks out amount of feature if it's not 
          already checked out.
        */
        static UnsignedS GetCheckedOutLicenses(const StringS &Feature);

        /**
        @par Synopsis

        - unsigned numberLicenses = 
          RunTime.TestAndCheckoutLicense(Feature);

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS Feature }
             @cell{ Feature name }
          @endrow
          @startrow
             @cell{ UnsignedS NumLicense }
             @cell{ Number of licenses to check out. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Total number of licenses checked out for the
                  specified feature. }
          @endrow
        @endtable

        @par Description

        Test and get a license with no capability to do administration
	    on the checkout. This is provided as a simple interface that will
	    both test and checkout as needed. The checkout will be released
	    at unload of the test program. Will return the number of licenses
	    checked out or will return zero indicating the license(s) were not
	    available.

        @par Example

        @code
unsigned numberLicenses = RunTime.TestAndCheckoutLicense("MyFeature1");
        @endcode

        @par See Also

        - CheckoutLicense() - Checks out amount of feature if it's not 
          already checked out.
        */
        static UnsignedS TestAndCheckoutLicense(const StringS &Feature, const UnsignedS & NumLicenses = 1);

        // Will test if the feature and amount is checked out and if not will
        // will checkout the feature and return a value (called a CheckoutId) 
        // representing the allocation that can be used in the methods below.
        // If the allocation is not successful this will return UTL_VOID.


        /**
        @par Synopsis

        - string feature = RunTime.CheckoutLicense(Feature); 

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS Feature }
             @cell{ Feature name }
          @endrow
          @startrow
             @cell{ UnsignedS NumLicense }
             @cell{ Number of licenses to check out. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The feature checked out. }
          @endrow
        @endtable

        @par Description

        Will test if the feature and amount is checked out and if not will
	    will checkout the feature and return a value (called a CheckoutId) 
	    representing the allocation that can be used in the methods below.
	    If the allocation is not successful this will return UTL_VOID.

        @par Example

        @code
string numberLicenses = RunTime.CheckoutLicense("MyFeature1");
        @endcode

        @par See Also

        - TestAndCheckoutLicense() - Tests and checks out the license 
          for the specified feature.
        */
        static StringS CheckoutLicense(const StringS &Feature, const UnsignedS & NumLicenses = 1);

        /**
        @par Synopsis

        - bool status = RunTime.ModifyCheckout(checkoutId, 3); 

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS CheckoutId }
             @cell{ The checkout id.) }
          @endrow
          @startrow
             @cell{ UnsignedS NewNumLicense }
             @cell{ New number of licenses to check out. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if success, false otherwise. }
          @endrow
        @endtable

        @par Description

        Will modify a previous checkout without losing the already checked
	    out licenses that need to remain unless the server has had
	    changes made that reduce the total available licenses. Returns true 
	    on success, false otherwise.

        @par Example

        @code
bool status = RunTime.ModifyCheckout(checkoutId, 3);
        @endcode

        @par See Also

        - ReleaseLicense() - Releases a previous checkout.
        */
        static BoolS ModifyCheckout(const StringS & CheckoutId, const UnsignedS & NewNumLicenses);

        /**
        @par Synopsis

        - bool status = RunTime.ReleaseLicense(checkoutId); 

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS CheckoutId }
             @cell{ The checkout id.) }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if success, false otherwise. }
          @endrow
        @endtable

        @par Description

        Will release a previous checkout.

        @par Example

        @code
bool status = RunTime.ReleaseLicense(checkoutId);
        @endcode

        @par See Also

        - ModifyCheckout() - Modifies a previous checkout.
        */
        static BoolS ReleaseLicense(const StringS & CheckoutId);

        struct LicenseInfoStruct {
            StringS Feature;
            UnsignedS LicenseNum;
        };

        /**
        @par Synopsis

        - struct LicenseInfoStruct info = 
          RunTime.GetLicenseInfo(checkoutId);

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS CheckoutId }
             @cell{ The checkout id.) }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The feature and number of licenses of a previous
                  checkout. }
          @endrow
        @endtable

        @par Description

        Will return the feature and number of licenses of a previous 
        checkout. 

        @par Example

        @code
struct LicenseInfoStruct info = RunTime.GetLicenseInfo(checkoutId);
        @endcode

        @par See Also

        - ModifyCheckout() - Modifies a previous checkout.
        */
        static LicenseInfoStruct GetLicenseInfo(const StringS & CheckoutId);

        /**
        @par Synopsis

        - ArrayOfBasicVar Values = RunTime.GetStorageData();

        @par Description

        Returns an array of arbitrary data from system library. The user code
        is kept in dynamically linked libraries. Any global variables in those
        libraries will be removed and re-instanciated when the library is
        rebuilt and relinked. This method will return an array that is kept
        in the system software library so it has persistence. Conceptually
        the version of the array is global and should be used for application
        level global variables. For data that is contextual or conditional use
        the key version of GetStorageData below.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ C++ reference to an ArrayOfBasicVar variable. }
          @endrow
        @endtable
        @par Example
            
        @code
if (RunTime.GetStorageData().GetSize() < NUM_GLOBAL_VARS)
    RunTime.GetStorageData().Resize(NUM_GLOBAL_VARS);	// needs to be resized the first time executed

// test to make sure calibration has been previously run
if (RunTime.GetStorageData()[CAL_DATA_SLOT].GetType() != SV_FLOAT) {	// hasn't been stuffed yet
   FloatM1D CalData = ExecCalibration(my_pins);
   RunTime.GetStorageData()[CAL_DATA_SLOT] = CalData;	// assign my values into the array
}

// read back out the calibration values
const FloatM1D CalValues = RunTime.GetStorageData()[CAL_DATA_SLOT].GetFloatM1D();
        @endcode
        @par See Also

        - GetDataIndexFromKey(Key) - Get a data index based off a key
        - GetStorageData(Key) - Get persistent data based off a key
        */
            static ArrayOfBasicVar &GetStorageData();

        /**
        @par Synopsis

        - int myIndex = RunTime.GetDataIndexFromKey(Key);
        
        @par Description

        Returns an index for the specified key string. This service can be used
        to test if a Key is already used or not. It can also be used as an array
        index that represent the specified key. The key indexes are allocated
        starting at zero. If the key string is not found the method will return
        a negative one (-1).

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS &Key }
             @cell{ Unique string to use as a key to retrieve unique data }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer index assigned to key string or negative 1 (-1). }
          @endrow
        @endtable
        @par Example
            
        @code
if (RunTime.GetDataIndexFromKey(UserKey) < 0) {		// first time user key has been used
    ArrayOfBasicVar &Data = RunTime.GetStorageData(UserKey);
    Data.Resize(NUM_VARS);
    ....
}
        @endcode
            
        @par See Also
        - GetStorageData() - Get persistent global data 
        - GetStorageData(Key) - Get persistent data based off a key

        */
            static int GetDataIndexFromKey(const StringS &Key);

        /**
        @par Synopsis

        - ArrayOfBasicVar myValues = RunTime.GetStorageData(Key);

        @par Description

        Returns an array of arbitrary data from system library. The user code
        is kept in dynamically linked libraries. Any variables in those
        libraries will be removed and re-instanciated when the library is
        rebuilt and relinked. This method will return an array that is kept
        in the system software library so it has persistence. This version
        of the service can be used to get a private array of data based
        off a unique string. There is still a possibility that the string
        is used by other code so design of the key string should be done 
        with other usage in mind.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const StringS &Key }
             @cell{ Unique string to use as a key to retrieve unique data }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ C++ reference to an ArrayOfBasicVar variable. }
          @endrow
        @endtable
        @par Example
            
        @code
ArrayOfBasicVar &Data = RunTime.GetDataIndexFromKey("DCAppsFunctionLib_Func1_Data");
if (Data.GetSize() == 0) {			// need to initialize the array
	....
}
        @endcode
        @par See Also

        - GetDataIndexFromKey() - Get a data index based off a key
        - GetStorageData() - Get persistent global data 
        */
            static ArrayOfBasicVar &GetStorageData(const StringS &Key);

        /**
        @par Synopsis

           - RunTime.LimitStructActive(Limit);
           
        @par Description

        This API is used with test sampling and test skipping. The API 
        returns true if a test is meant be executed, or false if the
        test is meant to be skipped. It is used when a test block has a
        mix of tests in which only some are meant to be skipped, so that
        user code can omit the tests meant to be skipped. 
                
        The API also registers the LimitStruct with the current block.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ LimitStruct &Limit }
             @cell{ LimitStruct to reference }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if the LimitStruct is active }
          @endrow
        @endtable
        
        @par Example

        @code
bool active = RunTime.LimitStructActive(LimitStruct(10));
        @endcode
                      
        @sa
        - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">Test Sampling</a>
        - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSkipping">Test Skipping</a>
        - @ref TestGroup::RegisterLimitStruct() "TestGroup.RegisterLimitStruct()" - register LimitStruct with a TestGoup block
        */
            static bool LimitStructActive(const LimitStruct &Limit);

        /**
        @par Synopsis
        
        - ExecutionModeS RunTime.GetCurrentExecutionMode();
        
        @par Description
        
        GetCurrentProgramExecutionMode returns the current execution
        mode, of type #PROGRAM_EXECUTION_MODE. For a test which might
        get run normally or one of the QA modes, this API allows
        detecting which mode it is being run in.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ ExecutionModeS execution mode }
          @endrow
        @endtable
        
        @par Errors
        
        None
        
        @par Example
        
        @code
ExecutionModeS executionMode = RunTime.GetCurrentExecutionMode();
        @endcode
                
        @sa
        - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">Test Tool section on Inline QA</a>.
        - @ref TestProgram::GetProgramExecutionMode() "TestProg.GetProgramExecutionMode()" - detect the mode the program is set to run in.
        */
            static ExecutionModeS GetCurrentExecutionMode();
    	/** @} RunTimeCache_Access */

          
	/** @defgroup RunTimeCacheCharacterization RunTimeCache Characterization Access
        @ingroup RunTimeCacheAPIs
        @{
	These routines provide access to Characterization ShmooData enable flags for 
    the named results.
	*/ 

        /**
        @par Synopsis

 	    -  RunTime.RegisterCharacterizationResult(ResultName, Enable);

        Register a characterization result name for the current Test
        Group and Block and specify an initial enable flag state. If
        this result name has already been registered, only the enable
        state will be updated. Registering the result name means that
        the TestTool can be made aware of the specified enable flag
        name. This allows user GUI control of whether data enabled by
        this tag is collected during characterization.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const char* ResultName }
             @cell{ Characterization result enable name. }
          @endrow
          @startrow
             @cell{ bool Enable }
             @cell{ Enable is the initial enable flag state. }
          @endrow
        @endtable

        @par Example
            
        @code
	FuncTest::FuncTest()
	{
	    ...
	    RunTime.RegisterCharacterizationResult("Pin Fail Count", false);
	    ...
	}

        @endcode

        @par See Also
        - GetCharacterizationResultEnable(const char* ResultName) - Get the characaterization result enable state.

        */
            static void RegisterCharacterizationResult(const char* ResultName, bool Enable);
        /**
        @par Synopsis

 	    -  ResultEnabled = GetCharacterizationResult(ResultName);

        Return the value of the characterization result enable flag for 
        the named result, for the current Test Group and Block. If the
        result name has not been registered, register it and set the
        enable flag to false. This routine allows the characterization
        execution to decide whether to collect ShmooData for the named
        result.

        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ const char* ResultName }
             @cell{ Characterization result enable name. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The characterization result enable flag state. It returns false
                    if characterization is not running (meaning a Shmoo 
                    object is not being executed), or if the flag was set false
                    from the GUI tool or at registration. It returns true only if
                    characterization is running and if the flag was set true at 
                    registration or from the tool. }
          @endrow
        @endtable

        @par Example
            
        @code
	TMResultM FuncTest::Callback ()
	{
	...
	if (RunTime.GetCharacterizationResultEnable("Pin Fail Count")) 
	{
		UnsignedM1D pin_fail_counts; 
		DIGITAL.ReadCounter (ParamPtr->TestPins, DIGITAL_FAIL_COUNTER, 
				 pin_fail_counts, 0);
		DLOG.CharacterizationValue (ParamPtr->TestPins, pin_fail_counts, "Pin Fail Count"); 
	}
	...
	}

        @endcode

        @par See Also
        - RegisterCharacterizationResult(const char* ResultName, bool Enable) - Register/set the given characterization result enable.

        */
            static bool GetCharacterizationResultEnable(const char* ResultName);

    	/** @} RunTimeCache_Characterization_Access */

        /** @defgroup DEBUGAPIs RunTimeCache Breakpoints
        @{
        @ingroup RunTimeCacheAPIs
        @par Breakpoints

        Unison allows the programming of named breakpoints into the code. The names are
        found by the tools, and users of the code can select any or all of the defined
        breakpoints as places to stop program execution.

        Breakpoints defined in this way operate the same whether or not the source code is
        available, as the code debugger is not needed. Programmed breakpoints allow the code
        writer to provide convenient places for the code user to stop program execution and
        debug. Several tools can be launched in context directly from the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Debug_Tools&topic=section_BreakpointTool">Breakpoint Tool</a>
        when the breakpoint is reached.

        */
             /**
            @par Synopsis
            
            - bool myReset = RunTime.Breakpoint(name, text);
            @par Description
            
            Inserts a named breakpoint into the code. When the breakpoint name is added to
            the list of selected breakpoints, and Break is turned on, program execution
            will stop at the place in the code this call is inserted.

            @starttable
               @startrow
                   @header{ Arguments }
                   @header{ Meaning }
               @endrow
               @startrow
                   @cell{ const char *name }
                   @cell{ Breakpoint name displayed in tool menus. Must be a legal 
                           identifier. }
               @endrow
               @startrow
                   @cell{ const char *text }
                   @cell{ Description text that appears in the Breakpoint Tool transcript area. } 
               @endrow
               @startrow
                   @cell{ return bool }
                   @cell{ The BIF returns true upon a test program reset\, otherwise it returns false. } 
               @endrow
            @endtable
                       
            The breakpoint name declared in this BIF is the name that appears in breakpoint
            selection lists, and is used to identify the breakpoint. The breakpoint name will
            appear in the selection lists only after it has been executed one time, or has
            been registered with the RegisterBreakpoint() BIF.
                       
            @par Example
            
            @code
// stop here to debug the measurement
RunTime.Breakpoint("AfterMeasure","After Measurement");
            @endcode

            */
            static bool Breakpoint( const char *name, const char *text );
             /**
             @par Synopsis

            - bool myBreakActive = RunTime.BreakpointActive(name);

            @par Description
            
            The Method or test writer can call the BreakpointActive BIF at any point in
            their code to determine if the breakpoint identified by breakpoint name argument
            is selected and active. If the breakpoint name given has been selected and the
            breakpoint mechanism has been made active, this BIF will return true. The Method
            or test writer can use this BIF to output additional debug help to the
            transcript or to perform actions required only when the breakpoint is active.

            @par Example
            
            @code
if (RunTime.BreakpointActive("AfterMeasure")) {
    cout << "the argument we received was:" + msg + "\n";
}
            @endcode
            */
            static bool BreakpointActive( const char *name );
             /**
            @par Synopsis
            - RunTime.RegisterBreakpoint(name);
            @par Description
            
            This BIF is used to inform the system that this breakpoint name exists. When
            executed, the breakpoint name is registered as a global breakpoint name. The
            registered breakpoint names appear in the Global Breakpoint finders in the
            Operator Tool, Test Tool, Flow Tool and Breakpoint Tool. This code only needs
            to be executed once per program load, and would normally be part of Method
            initialization.
            
            If the user selects this global name and turns Break on, program execution will
            stop at all breakpoints of this name anywhere in the program execution.

            @par Example
            
            @code
// Add AfterMeasure to global Breakpoint finders
RunTime.RegisterBreakpoint("AfterMeasure");
            @endcode
            */
            static void RegisterBreakpoint( const char *name );
            /** @} */
        private:
            RunTimeCache( const StringS & );
            RunTimeCache( const char * );
    };
	/** @} */

   extern RunTimeCache RunTime;   // Global variable representing runtime
} // namespace UTL
//------------------------------------------------------------------------------

/*
            @par Synopsis
            
            - bool isAccessAllowed = RunTime.IsPrivateContext()
            @par Description
            
            Returns a boolean true if content is viewable, 
            false if content is not viewable. 
            
            @par Example
            
            @code
if (RunTime.IsPrivateContext()) {
    // Data within context is returnable
    ...
}
            @endcode
*/
