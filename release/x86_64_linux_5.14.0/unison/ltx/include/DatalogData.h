#pragma once

#include "UTL_OA_PatternBurst.h"
#include "UTL_OA_PatternSetup.h"
#include <iostream>
#include <memory>

class UTLDatalogData;   // Forward declaration to hide the real class.

// ***************************************************************************** 
// Shared data types needed by both Datalog and Drivers for communication

namespace UTL
{




    enum DIGITAL_COLLECT_MODE
    {
        DIGITAL_COLLECT_PATTERN,   // Collect only pattern level information (TestPattern)
        DIGITAL_COLLECT_PIN_FAILS, // Collect pattern and pin failing information (TestPattern)
        DIGITAL_COLLECT_ALL_PINS,  // Collect pattern all pin information on failing cycles (TestPattern)
	DIGITAL_COLLECT_COMPARE,   // Collect compare state (TestCompareState)
	DIGITAL_COLLECT_SCAN       // Collect scan failing information (TestPattern)
    };
    
    typedef EnumS<DIGITAL_COLLECT_MODE>      DigitalCollectModeS;

    // @brief Per site pattern information
    // Pattern information collected is per site.
    // The information is available after a pattern burst up to the point of another pattern burst or
    // the execution of another PatternSetup as context. If called out of context the driver will fault.
    // Arrays will be sized to the largest number of sites.
    // - If collection was not performed on the last burst, all records will be zero length.
    // - If a site passes there will be a single record identifying final cycle of the burst.
    // - If a site fails there will be one to up to collection size of information in arrays.
    // - Fields DomainName, DataRatio, MTDCount, MTDVecOffset, MTDSourceLine are valid for MTD (Multiple Time Domain) context.
    //   These members will be populated if the Burst was configured for MTD. If not, they will be set to  UTL_VOID.
    //   The Domain name and Data Ratio members indicate the MTD setup. The MTD support is consistent on each site
    //   so the outer axis of the ArrayOf variable have an instance for each unique Time Domain and Data Ratio instance.
    //   The multisite arrays within them will have the exact same indexing as the Count, VecOffset, and SourceLine members.
    //   If the Burst is configured as MTD, the Count, VecOffset, and SourceLine members will contain 
    //   the same values as the first array index of the MTDCount, MTDVecOffset, and MTDSourceLine members.
    struct DigitalPatternInfoStruct
    {
        // Global information
        StringS BurstName;                // PatternBurstName that data was collected against
        PatternBurst Burst;               // PatternBurst object that data was collected against
        PatternSetup Setup;               // PatternSetup that Burst was running within
        TMResultM Result;                 // Per site Pass / Fail status. If the result is not applicable the variable will be set to the TM_NOTEST value.
        DigitalCollectModeS Mode;         // Mode used to collect the data
                                          // The collection mode used when this data was collected,
                                          //          one of DIGITAL_COLLECT_PATTERN, DIGITAL_COLLECT_PIN_FAILS,
                                          //          or DIGITAL_COLLECT_ALL_PINS.
        IntM NumRecords;                  // @brief Number of valid entries collected per site.
                                          // In a passing pattern this will be set to one.
                                          //          Otherwise it will be the number of failing cycle records.
        BoolM FailOverflow;               // @brief Fail overflow indicator per site.
                                          // If there were additional fails that the hardware was
                                          //          unable to collect this will be set to true.
        UnsignedM1D Count;                // Array of cycle counts or array of failures per site, one for each cycle collected
        ObjectM1D PatternObject;          // Array of pattern objects per site, one for each cycle collected
        UnsignedM1D VecOffset;            // Array of pattern offsets per site, one for each cycle collected
        StringM1D SourceFile;             // Array of pattern source file names per site, one for each cycle collected
        UnsignedM1D SourceLine;           // Array of pattern source line numbers per site, one for each cycle collected
        IntM1D ScanRegister;              // @brief Array of scan vector or register numbers per site, one for each cycle collected or negative 1 (-1)
                                          // The ScanRegister is the instance number of the scan vector
                                          //           in the pattern object and the ScanBit is the bit cell number
                                          //           within the scan vector. If the identified cycle does not represent
                                          //           a scan cycle the variable for the site will be equal to negative one (-1).
        IntM1D ScanBit;                   // @brief Array of scan bit numbers within register per site, one for each cycle collected
                                          // The ScanBit is the bit cell into the the scan vector representing the 
                                          //           identified cycle. If the identified cycle does not represent
                                          //           a scan cycle the variable for the site will be equal to negative one (-1).
        ArrayOfStringS DomainName;        // Domain name as entered into Pattern object. There can be multiple instances of the same name. Only valid under MTD context.
        ArrayOfIntS DataRatio;            // Associated Data Ratio number for each Domain name. Only valid under MTD context.
        ArrayOfUnsignedM1D MTDCount;      // Cycle count of Domain & Data Ratio. Only valid under MTD context.
        ArrayOfUnsignedM1D MTDVecOffset;  // Vector offset into Pattern of Domain & Data Ratio. Only valid under MTD context.
        ArrayOfUnsignedM1D MTDSourceLine; // Pattern source line number of Domain & Data Ratio. Only valid under MTD context.
    };

    // @brief Per site pattern pin information
    // Pattern pin information collected is per site.
    // The information is available after a pattern burst up to the point of another pattern burst or
    // the execution of another PatternSetup as context. If called out of context the driver will fault.
    // If a site has passed, the list for it will contain a single structure representing the last cycle
    // executed and the FailingPinsCount value will be equal to zero. If a site has failed, the list for
    // it will contain structures representing only failed cycles up to the number defined in the OpTool
    // Datalog dialog. 
    struct DigitalPatternPinStruct
    {
        // If pin collection was not enable the Pins field will be set to UTL_VOID and NumRecords will be set to zero
        PinML Pins;                       // Pin group representing the pins in the reported cycle as per the SubsetPins of the reported cycle.
        IntM NumRecords;                  // Number of valid entries collected per site.
        UnsignedM1D FailingPinsCount;     // @brief Number of failing pins per site per collected cycle
                                          // Number of pins in the pin group that were failing at the cycle. If the variable is equal to zero it indicates that the cycle passed.
        BoolM2D PinStatus;                // @brief Per site pass fail, first index is collected cycle index, second index is pin index
                                          // A boolean value per record per pin indexed in the order of the Pins variable.
                                          //          True indicates that the pin has passed the test.
        StringM1D DatalogChar;            // @brief Per site datalog character, first index is collected cycle index, second index is pin index
                                          // A list of per pin datalog character indexed in the order of the Pins variable.
                                          //          The DatalogChar string is really an array of characters but the string is terminated so it can be printed as a complete string.
        IntM2D HeaderPinIndex;            // Index into HeaderPins array per site, per collected cycle, one per Domain/DataRatio combination
        ArrayOfPinML HeaderPins;          // Array of unique signal header pin groups used on the collected cycles
                    // The StuffPassFailString method will stuff the specified string variable
                    // with specified pass / fail characters based of the PinStatus variable in
                    // the order of the associated HeaderPins. It will return false if any input
                    // does not match the content of the struct.
        bool StuffPassFailString(StringS &str, SITE site, int cycle_index, char PassChar, char FailChar) const;
                    // StuffComplexString method will work the same as the StuffPassFailString
                    // except that it will output the pass / fail characters put into DatalogChar
                    // field by the DIGITAL driver.
        bool StuffComplexString(StringS &str, SITE site, int cycle_index) const;
                    // This variation of the StuffComplexString will work the same as the original version
                    // except that it will substitute the enhanced characters with optional characters
                    // specified in the enhanced_chars parameter. The string is an ordered list of characters
                    // that represent 'L' (compare low), 'H', (compare high), 'M' (compare midband), and
                    // 'V' (compare valid) in that order ("LHMV");. The characters supplied in the
                    // enhanced_chars string will in the same position will be substituted. This gives
                    // the ability to specify an alternative version of the enhanced characters.
        bool StuffComplexString(StringS &str, SITE site, int cycle_index, const StringS &enhanced_chars) const;
                                            // The StuffHeaderPins method will stuff the specified PinML variable
                                            // with Pattern header pins for the specified site and fail cycle index.
                                            // If the Multiple Time Domain (MTD) feature is in use this will compose
                                            // a pin group representing the pins of all Domains and DataRatios in
                                            // the order of the Pattern declaration. If there is any error in the
                                            // inputs this routine will return false and stuff the overall PatternSetup
                                            // pins into the pins variable.
	bool StuffHeaderPins(SITE site, int cycle_index, UTL::PinML &pins) const;
    };

    // @brief Per site Scan Pattern information
    // Scan Pattern information collected is per site.
    // The information is available when this feature is enabled and after a Scan Pattern execution 
    // up to the point of another pattern burst or the execution of another PatternSetup as context. 
    // This feature is typically used to collect deep Scan failures for early feedback to design.
    // See the DIGITAL driver Pattern Execution APIs for more information. If called out of context 
    // the driver will fault.
    // Arrays will be sized to the largest number of sites.
    // - If collection was not performed on the last burst, all records will be zero length.
    // - If a site passes there will be a single record identifying final cycle of the burst.
    // - If a site fails there will be one to up to collection size of information in arrays.
    struct DigitalScanInfoStruct {
	// Name of the pattern execution
	StringS BurstName;

	// PatternBurst object if applicable
	PatternBurst Burst;

	// PatternSetup object that burst was running within
	PatternSetup Setup;

	// Name of active Test object
	StringS TestName;

	// Total cycle count for burst
	UnsignedS BurstCount;       

	// List of patterns in burst
	StringS1D Patterns;

	// Cycle counts per pattern
	UnsignedS1D PatternCounts;

	// Pattern execution pins
	PinML Pins;

	// Total cycle count per scan pin fails
	UnsignedM TotalFails;

	// Number of fails per site
	IntM NumRecords;

	// Collected count fails.
	// Note: FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	// index. Any value in the FailCount array that is equal to zero means that index 
	// on that site is not valid and can be considered the end of the array for that site.
	UnsignedM1D FailCount;

	// Index into Pins member per fail.
	// Note: FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	// index. Any value in the FailCount array that is equal to zero means that index 
	// on that site is not valid and can be considered the end of the array for that site.
	UnsignedM1D FailPin;

	// The Pattern expect alias character per fail.
	// Note: The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	// index. Any value in the FailCount array that is equal to zero means that index 
	// on that site is not valid and can be considered the end of the array for that site.
	StringM ExpectAlias;

	// Failing pattern pattern index into Patterns variable
	IntM1D PatternIndex;

	// Failing pattern vector offset.
	// The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	// index. Any value in the FailCount array that is equal to zero means that index 
	// on that site is not valid and can be considered the end of the array for that site.
	IntM1D PatternVec;

	// Scan chain index number. If any failure represents a parallel vector fail the ScanRegister and ScanBit
	// value will be negative 1 indicating the failure did not come from a scan vector.
	// Note: The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	// index.Any value in the FailCount array that is equal to zero means that index 
	// on that site is not valid and can be considered the end of the array for that site.
	IntM1D ScanRegister;

	// Chain bit cells. If any failure represents a parallel vector fail the ScanRegister and ScanBit
	// value will be negative 1 indicating the failure did not come from a scan vector.
	// Note: The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	// index. Any value in the FailCount array that is equal to zero means that index 
	// on that site is not valid and can be considered the end of the array for that site.
	IntM1D ScanBit;
    };


    class DatalogCachedPinInfo {
public:

        static int GetTransactionCount();

        static StringS GetAdapterboardName();

        // DUT Pin Cache services

        static int GetNumPins();

        static int GetPinIdentifier(int pin_index);

        static int GetPinIdentifier(const PinM &pin);


        static StringS GetPinName(int pin_identifier);

        static StringS GetPinPPId(int pin_identifier);

        static StringS GetPinPinType(int pin_identifier);

        static StringS GetPinChannelName(int pin_identifier, SITE site);
        

        static int GetNumPinGroups();

        static int GetPinGroupIdentifier(int pg_index);

        static int GetPinGroupIdentifier(const PinML &pins);


        static StringS GetGroupName(int pg_identifier);

        static int GetNumPinsInGroup(int pg_identifier);

        static int GetPinIdentifier(int pg_identifier, int pin_index);

        // PinType Cache services

        static int GetPinTypeIdentifier(const StringS &pintype_name);

        static StringS GetPinTypeType(const StringS &pintype_name);
    };
    extern DatalogCachedPinInfo DLPinCache;





class DatalogLimitPair
{
    public:

        DatalogLimitPair(const BasicVar &low_limit, const BasicVar &high_limit);

        DatalogLimitPair(const DatalogLimitPair &other);

        ~DatalogLimitPair();


        bool operator < (const DatalogLimitPair &) const;      // logical less than

    private:
       BasicVar LLimit;
       BasicVar HLimit;
       double LLimitScalar = 0, HLimitScalar = 0;
       bool LLimitIsScalar = false;
       bool HLimitIsScalar = false;
};

class DatalogBaseUserData 
{
public:

    DatalogBaseUserData()
    {
    }

    virtual ~DatalogBaseUserData()			// needs to be virtual to turn on polymorphism for dynamic_cast
    {
    }


    virtual const UnsignedS &GetTestID() const;


    static double CalculateUnitScale(const StringS &units, StringS &ustr);


    static double CalculateUnitScale(const StringS &units, const BasicVar &result, const BasicVar &low_limit, const BasicVar &high_limit, StringS &si_units, StringS &scale_units);
                        // units scaling prefix is removed from the units in ustr

    static double CalculateBaseUnitScale(const StringS &units, StringS &ustr);
							// will calculate a common scale value for all variables if scale is autorange

    static double CalculateAutoRangeUnitScale(const StringS &units, StringS &ustr, const BasicVar &dataS1, 
						const BasicVar &dataS2 = UTL_VOID, const BasicVar &dataS3 = UTL_VOID);
							// will transfer scale information from FloatS, FloatS1D, and FloatML variables
    static double CalculateAutoRangeUnitScale(StringS &ustr, const BasicVar &float_data);
							// will format pin group as pin_name, pin_group name, or array of pins

    static void FormatPins(StringS &str, const PinML &pins, int num_chars);
							// expects config to be SV_SCALAR_S and scale to be pre-calculated, return false on UTL_VOID

    static bool FormatSVData(StringS &str, const BasicVar &dataS, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// expects S, S1D, or SL and scale to be pre-calculated, return false on UTL_VOID
    static bool FormatSVData(StringS &str, const BasicVar &data, int index, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// will figure out the number of data in the variable
    static bool FormatSVData(StringS &str, SV_TYPE type, const BasicVar &dataS, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// expects S, S1D, or SL and scale to be pre-calculated, return false on UTL_VOID
    
    static bool FormatSVData(StringS &str, SV_TYPE type, const BasicVar &data, int index, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// will figure out the number of data in the variable

    static int GetNumberOfElements(const BasicVar &data);

    

    static StringS GetCellIdentityField(const StringS &field);

private:
    DatalogBaseUserData(const DatalogBaseUserData &);				// made private so it is not used
    DatalogBaseUserData &operator = (const DatalogBaseUserData &);		// made private so it is not used
};



class DatalogSummaryInfo : public DatalogBaseUserData 
{
public:

    DatalogSummaryInfo();
    DatalogSummaryInfo(		bool do_partial,
				bool end_of_wafer);
    DatalogSummaryInfo(		bool do_partial,
				bool end_of_wafer,
                bool file_closing_after_summary);
    DatalogSummaryInfo(const DatalogSummaryInfo &);

    virtual ~DatalogSummaryInfo();

    DatalogSummaryInfo &operator=(const DatalogSummaryInfo &);


    bool GetPartialSummary() const;
    

    bool GetEndOfWafer() const;
    

    bool GetFileClosingAfterSummary() const;

    bool GetTSRAvailable() const;  // Depricated method
private:
    bool DoPartial;
    bool EndOfWafer;
    bool FileClosingAfterSummary;
};



class DatalogParametric : public DatalogBaseUserData 
{
public:
    enum Values {
	Test,		// measured value
	LowLimit,	// test low limit
	HighLimit	// test high limit
    };

    DatalogParametric();

    DatalogParametric(		const PinML &pins,
				const BasicVar &test_value,
				const BasicVar &limit_low,
				const BasicVar &limit_high,
				const TMResultM &result,
				const StringS &units,
				const StringS &comment,
				const UnsignedS &test_id);
    DatalogParametric(		const PinML &pins,
				const BasicVar &test_value,
				const BasicVar &limit_low,
				const BasicVar &limit_high,
				const TMResultM &result,
				const StringS &units,
				const StringS &comment,
				const UnsignedS &test_id,
       				const IntS &ls_id);
    DatalogParametric(const DatalogParametric &);

    virtual ~DatalogParametric();

    DatalogParametric &operator=(const DatalogParametric &);


    const PinML &GetPins() const;

    const TMResultM &GetResult() const;

    const StringS &GetUnits() const;

    const StringS &GetComment() const;

    const UnsignedS &GetTestID() const;


    const IntS &GetLimitStructID() const;

    SV_TYPE GetType() const;						// Will return the SV_TYPE representing the data

    bool Valid(Values which) const;					// Will return true if variable is specified (not equal to UTL_VOID)

    FloatM GetFloatValue(Values which) const;			        // Will return UTL_VOID if Type is not equal to SV_FLOAT
    IntM GetIntValue(Values which) const;			        // Will return UTL_VOID if Type is not equal to SV_INT
    UnsignedM GetUnsignedValue(Values which) const;		        // Will return UTL_VOID if Type is not equal to SV_UINT

    const BasicVar &GetBaseSData(Values which, SITE site) const;	// Will return UTL_VOID if Config is not equal to SV_SCALAR_M
    const BasicVar &GetBaseMData(Values which) const;			// Will return UTL_VOID if Config is not equal to SV_SCALAR_M
private:
    struct Impl;
    std::shared_ptr<Impl> dataPtr;
    std::aligned_storage<504,1>::type storage;
};


class DatalogParametricArray : public DatalogBaseUserData 
{
public:
    enum Values {
	Test,     // test measured value
	LowLimit, // test low limit 
	HighLimit // test high limit
    };

    DatalogParametricArray();

    DatalogParametricArray(	const PinML &pins,
				const BasicVar &test_value,
				const BasicVar &limit_low,
				const BasicVar &limit_high,
				const TMResultM1D &results,
				const StringS &units,
				const StringS &comment,
				const UnsignedS &test_id);
    DatalogParametricArray(	const PinML &pins,
				const BasicVar &test_value,
				const BasicVar &limit_low,
				const BasicVar &limit_high,
				const TMResultM1D &results,
				const StringS &units,
				const StringS &comment,
				const UnsignedS &test_id,
				const IntS &limit_struct_id);
    DatalogParametricArray(const DatalogParametricArray &);

   virtual ~DatalogParametricArray();

    DatalogParametricArray &operator=(const DatalogParametricArray &);

    const PinML &GetPins() const;

    const TMResultM1D &GetResults() const;
    const StringS &GetUnits() const;
    const StringS &GetComment() const;
    const UnsignedS &GetTestID() const;
    const IntS &GetLimitStructID() const;

    int   GetNumValues(Values which) const;

    SV_TYPE GetType() const;						// Will return the SV_TYPE representing the data
    bool Valid(Values which) const;					// Will return true if variable is specified (not equal to UTL_VOID)
    FloatM1D GetFloatValue(Values which) const;			// Will return UTL_VOID if Type is not equal to SV_FLOAT
    IntM1D GetIntValue(Values which) const;			// Will return UTL_VOID if Type is not equal to SV_INT
    UnsignedM1D GetUnsignedValue(Values which) const;		// Will return UTL_VOID if Type is not equal to SV_UINT

    const BasicVar &GetBaseS1DData(Values which, SITE site) const;	// Will return UTL_VOID if Config is not equal to SV_ARRAY_M1D
    const BasicVar &GetBaseM1DData(Values which) const;			// Will return UTL_VOID if Config is not equal to SV_ARRAY_M1D

    void StuffSData(BasicVar &Var, Values which, int index, SITE site) const;	// Will return UTL_VOID upon any parameter error

private:
    struct Impl;
    std::shared_ptr<Impl> dataPtr;
    std::aligned_storage<504,1>::type storage;
};

// ***************************************************************************** 


class DatalogFunctional : public DatalogBaseUserData 
{
public:

    DatalogFunctional();

    DatalogFunctional(	const PinML &pins,
			const TMResultM &result,
			const StringS &comment,
			const UnsignedS &test_id);
    DatalogFunctional(	const PinML &pins,
			const TMResultM &result,
			const StringS &comment,
			const UnsignedS &test_id,
                        const IntS &ls_id);
    DatalogFunctional(const DatalogFunctional &);

    virtual ~DatalogFunctional();
    DatalogFunctional &operator=(const DatalogFunctional &);

    const PinML &GetPins() const;
    const TMResultM &GetResult() const;
    const StringS &GetComment() const;
    const UnsignedS &GetTestID() const;
    const IntS &GetLimitStructID() const;

private:
    struct Impl;
    std::shared_ptr<Impl> dataPtr;
    std::aligned_storage<240,1>::type storage;
};

// ***************************************************************************** 


class DatalogText : public DatalogBaseUserData 
{
public:

    DatalogText(const StringS &text = UTL_VOID, bool is_debug = false);
    DatalogText(const DatalogText &);

    virtual ~DatalogText();

    DatalogText &operator=(const DatalogText &);


    const StringS &GetText() const;

    bool GetIsDebug() const;
private:
    bool IsDebug;
    StringS Text;			// User text string
};

// ***************************************************************************** 


class DatalogGeneric : public DatalogBaseUserData 
{
public:

    DatalogGeneric(const ArrayOfBasicVar &data = UTL_VOID);
    DatalogGeneric(const DatalogGeneric &);

    virtual ~DatalogGeneric();

    DatalogGeneric &operator=(const DatalogGeneric &);


    const ArrayOfBasicVar &GetData() const;

private:
    ArrayOfBasicVar Data;		// User generic information, each element can represent any of the SV types
};

// ***************************************************************************** 


class DatalogData 
{
public:

    DatalogData();

    virtual ~DatalogData();


    virtual void Format(const char *format, bool fail_only_mode, std::ostream &output) = 0;


    const Sites &GetDlogSites() const;

    const StringS &GetTestName() const;

    const StringS &GetBlockName() const;

    time_t GetDatalogTime() const;

    static void AppendPinNameToTestText(const PinML &Pins, StringS &TestText);
    static void AppendPinNameToTestText(const StringS &pin_name, StringS &test_text);
private:
    DatalogData(const DatalogData &);
    DatalogData &operator=(const DatalogData &);

    //! Unison internal data object that does the real work.
    UTLDatalogData *utlData;
};

}

