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





              

    struct EndOfTestStruct {
	IntM SerialNumbers;			// DUT serial numbers by site
	IntM HardwareBinNumbers;		// Hardware bin numbers by site
	IntM SoftwareBinNumbers;		// Software bin numbers by site
	StringM BinNames;			// Result Bin names by site
	StringM PartTexts;			// User defined Part text by site
	BoolM Results;				// Pass / Fail result by site
	FloatM TestTimes;			// Execution time by site
	FloatS OverallTestTime;     // Overall execution time
        IntM XCoord;				// X Wafer coordinate 
        IntM YCoord;				// Y Wafer coordinate 
	BoolS Retest;				// Execution was retested parts or not
    };

    struct BinCountStruct {
	UnsignedS Count;			// Total count since clear of counters
	UnsignedM SiteCount;			// Per site count since clear of counters
	UnsignedS FinalCount;			// Total count since last Final Summary
	UnsignedM FinalSiteCount;		// Per site count since last Final Summary
    };

    struct BinInfoArrayStruct {
	IntS NumBins;				// Number of Bins stored in struct
	StringS1D BinName;			// Bin name
	StringS1D Description;			// Bin description
	IntS1D SWBinNumber;			// Software bin number
	IntS1D HWBinNumber;			// Hardware bin number
	UnsignedS1D MaxCount;			// Defined maximum bin count
	BoolS1D OverFlowBin;			// Bin is configured for OverFlow
	UnsignedS1D Count;			// Total count since clear of counters
	UnsignedM1D SiteCount;			// Per site count since clear of counters
	UnsignedS1D FinalCount;			// Total count since last Final Summary
	UnsignedM1D FinalSiteCount;		// Per site count since last Final Summary
    };
    
    struct HWBinInfoArrayStruct {
        IntS NumBins;                           // Number of Bins stored in struct
        StringS1D BinName;                      // Bin name
        StringS1D Description;                  // Bin description
        IntS1D BinNumber;                       // Bin number
        UnsignedS1D Count;                      // Total count since clear of counters
        UnsignedM1D SiteCount;                  // Per site count since clear of counters
        UnsignedS1D FinalCount;                 // Total count since last Final Summary
        UnsignedM1D FinalSiteCount;             // Per site count since last Final Summary
    };

    struct WaferPointArrayStruct {
	IntS NumPoints;				// Number of Points stored in struct
	IntS1D XCoord;				// X coordinate for point
	IntS1D YCoord;				// Y coordinate for point
	IntS1D SWBinNumber;			// Software bin number
	IntS1D HWBinNumber;			// Hardware bin number
	IntS1D SerialNumber;			// Serial number for point
	TMResultS1D Stat;			// Status (Pass, Fail, or Untested) for point
	IntS1D SiteNumber;			// Site for point
    };

    struct WaferInfoStruct {
	IntS NumDie;				// Number of Die on Wafer
	IntS NumXPoints;			// Max number of X points
	IntS NumYPoints;			// Max number of Y points
	WaferPointArrayStruct Points;		// Per point Die information
	IntS NumPasses;				// Total number of passes
	IntS NumFails;				// Total number of fails
	IntS NumTested;				// Total number tested
	IntS NumRetested;			// Total number retested
	StringS Comment;			// Comment from WaferDescription
	StringS DeviceName;			// Device name from program
	StringS LotID;				// Current LotID
	StringS WaferID;			// Current WaferID (AKA SubstrateID)
	FloatS TestYield;			// Yield of tested Die
	FloatS NormalizedYield;			// Normalized yield
        StringS SubstrateType;                  // Wafer, Strip, or Tray
        IntS NumXDie;                           // Number of die in X direction (Strip or Tray)
        IntS NumYDie;                           // Number of die in Y direction (Strip or Tray)
    };

    struct TSRInfoStruct {
	IntS1D TestNum;				// Array of TestNumbers captured
	StringS1D TestText;			// Array of associated text text - descriptions
	StringS1D TestType;			// Array of associated types - "P" (Parametric), "M" (Multiple Parametric), or "F" (Functional)
	StringS1D PinName;			// Array of associated pin names
	UnsignedM1D NumTested;			// Array of associated total tests executed
	UnsignedM1D NumFails;			// Array of associated number of tests failing
	FloatM1D PassPercent;			// Array of associated pass percentage
	FloatM1D MinValue;			// Array of associated minimum values - UTL_VOID_VALUE on Functional tests
	FloatM1D MaxValue;			// Array of associated maximum values - UTL_VOID_VALUE on Functional tests
	FloatM1D Sums;				// Array of associated sum of values - UTL_VOID_VALUE on Functional tests
	FloatM1D SumOfSquares;			// Array of associated sum of squared values - UTL_VOID_VALUE on Functional tests
	TMResultM1D LastStatus;			// Array of associated last reported test status
	FloatM1D LastValue;			// Array of associated last reported values - UTL_VOID_VALUE on Functional tests
    };


    // CLASS DECLARATION *******************************************************

    class RunTimeCache : public Object
    {
        public:
            explicit RunTimeCache( const MagicVar & );
            ~RunTimeCache();



            static FlowNode GetActiveFlowNode();

            static TestGroup GetActiveTest();

            static PatternSetup GetActivePatternSetup();

            static StringS GetActiveTestBlockName();

            static IntS GetActiveTestBlockIndex();

            static FunctionCall GetActiveFunctionCall();


            static SyncTable GetActiveSyncTable();
#if defined(WHEN_THESE_ARE_THERE)

            static ObjectML GetFailingPatterns();
#endif




            static bool SetActiveSites(const Sites &NewSites);
            static bool SetActiveSites(const SITE &NewSite);
            



            static StringS GetMajorIdString();

            static bool ConnectedToTester();

            static bool ResetPressed();

            static bool DuringTestExecution(); 	// returns true if between and inclusive of StartOfTest and EndOfTest

	    // Datalog Services

	    static IntS GetTestID(const IntS &MinorID);

	    static bool IsPrivateContext();


        static void EnableDerivedPrivacyUpdate();

        static void DisableDerivedPrivacyUpdate();

        class ScopedDisableDerivedPrivacyUpdate{
            public:
                ScopedDisableDerivedPrivacyUpdate(bool updateOnDestruction = true);
                ~ScopedDisableDerivedPrivacyUpdate();
            private:
                bool callEnableOnDestruction;
                bool updateOnDestruction;
        };


	    static FloatS GetCurrentTime();

	    static FloatS GetCurrentLocalTime();



            
	    static FloatS GetOverallTestTime();

	    static bool GetEndOfTestData(EndOfTestStruct &EOT);

	    static bool GetBinInfo(BinInfoArrayStruct &BinInfo, BinCountStruct &Passes, BinCountStruct &Fails);

	    static bool GetBinInfo(HWBinInfoArrayStruct &BinInfo);

	    static bool GetWaferInfo(WaferInfoStruct &WaferInfo);



            static StringS1D GetActiveTestBlockTagNames(const StringS &argName);


	    static bool GetTSRInformation(TSRInfoStruct &TSRInfo);
          


	    static bool GetTSREnable();

	    static void SetTSREnable(bool Enable, bool UseDefault = false);


	    static bool TestForLicenseFeature(const StringS &Feature, const UnsignedS & NumLicenses = 1);


	    static int GetNumberOfLicensedBoards(const StringS &Feature);


        static UnsignedS GetCheckedOutLicenses(const StringS &Feature);


        static UnsignedS TestAndCheckoutLicense(const StringS &Feature, const UnsignedS & NumLicenses = 1);

        // Will test if the feature and amount is checked out and if not will
        // will checkout the feature and return a value (called a CheckoutId) 
        // representing the allocation that can be used in the methods below.
        // If the allocation is not successful this will return UTL_VOID.



        static StringS CheckoutLicense(const StringS &Feature, const UnsignedS & NumLicenses = 1);


        static BoolS ModifyCheckout(const StringS & CheckoutId, const UnsignedS & NewNumLicenses);


        static BoolS ReleaseLicense(const StringS & CheckoutId);

        struct LicenseInfoStruct {
            StringS Feature;
            UnsignedS LicenseNum;
        };


        static LicenseInfoStruct GetLicenseInfo(const StringS & CheckoutId);


            static ArrayOfBasicVar &GetStorageData();


            static int GetDataIndexFromKey(const StringS &Key);


            static ArrayOfBasicVar &GetStorageData(const StringS &Key);


            static bool LimitStructActive(const LimitStruct &Limit);


            static ExecutionModeS GetCurrentExecutionMode();

          
 


            static void RegisterCharacterizationResult(const char* ResultName, bool Enable);

            static bool GetCharacterizationResultEnable(const char* ResultName);




            static bool Breakpoint( const char *name, const char *text );

            static bool BreakpointActive( const char *name );

            static void RegisterBreakpoint( const char *name );
        private:
            RunTimeCache( const StringS & );
            RunTimeCache( const char * );
    };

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
