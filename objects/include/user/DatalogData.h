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

    /** @file
    @brief Defines @ref DatalogDataAPIs "DatalogData" APIs */
    /** @defgroup DatalogDataAPIs DatalogData APIs
    @{
    @ingroup DatalogSystem
    @par Description
    
    The DatalogData class is used by Datalog methods as a base class for the 
    foreground storage of the data to be logged, and the background format
    and output of the data. 
            
    For more information on the datalogger, see 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_HowDatalogWorks">How Datalog Works</a>
    and 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=section_CustomDatalog">Datalog Customization</a>.
    */
    /** @defgroup DatalogDataEnums DatalogData Support Enums and Structs
    @{
    @ingroup DatalogDataAPIs
    */
    enum DIGITAL_COLLECT_MODE
    {
        DIGITAL_COLLECT_PATTERN,   ///< Collect only pattern level information (TestPattern)
        DIGITAL_COLLECT_PIN_FAILS, ///< Collect pattern and pin failing information (TestPattern)
        DIGITAL_COLLECT_ALL_PINS,  ///< Collect pattern all pin information on failing cycles (TestPattern)
	DIGITAL_COLLECT_COMPARE,   ///< Collect compare state (TestCompareState)
	DIGITAL_COLLECT_SCAN       ///< Collect scan failing information (TestPattern)
    };
    
    typedef EnumS<DIGITAL_COLLECT_MODE>      DigitalCollectModeS;

    /// @brief Per site pattern information
    /// @details Pattern information collected is per site.
    /// The information is available after a pattern burst up to the point of another pattern burst or
    /// the execution of another PatternSetup as context. If called out of context the driver will fault.
    /// Arrays will be sized to the largest number of sites.
    /// - If collection was not performed on the last burst, all records will be zero length.
    /// - If a site passes there will be a single record identifying final cycle of the burst.
    /// - If a site fails there will be one to up to collection size of information in arrays.
    /// - Fields DomainName, DataRatio, MTDCount, MTDVecOffset, MTDSourceLine are valid for MTD (Multiple Time Domain) context.
    ///   These members will be populated if the Burst was configured for MTD. If not, they will be set to  UTL_VOID.
    ///   The Domain name and Data Ratio members indicate the MTD setup. The MTD support is consistent on each site
    ///   so the outer axis of the ArrayOf variable have an instance for each unique Time Domain and Data Ratio instance.
    ///   The multisite arrays within them will have the exact same indexing as the Count, VecOffset, and SourceLine members.
    ///   If the Burst is configured as MTD, the Count, VecOffset, and SourceLine members will contain 
    ///   the same values as the first array index of the MTDCount, MTDVecOffset, and MTDSourceLine members.
    struct DigitalPatternInfoStruct
    {
        // Global information
        StringS BurstName;                ///< PatternBurstName that data was collected against
        PatternBurst Burst;               ///< PatternBurst object that data was collected against
        PatternSetup Setup;               ///< PatternSetup that Burst was running within
        TMResultM Result;                 ///< Per site Pass / Fail status. If the result is not applicable the variable will be set to the TM_NOTEST value.
        DigitalCollectModeS Mode;         ///< Mode used to collect the data
                                          ///< @details The collection mode used when this data was collected,
                                          ///<          one of DIGITAL_COLLECT_PATTERN, DIGITAL_COLLECT_PIN_FAILS,
                                          ///<          or DIGITAL_COLLECT_ALL_PINS.
        IntM NumRecords;                  ///< @brief Number of valid entries collected per site.
                                          ///< @details In a passing pattern this will be set to one.
                                          ///<          Otherwise it will be the number of failing cycle records.
        BoolM FailOverflow;               ///< @brief Fail overflow indicator per site.
                                          ///< @details If there were additional fails that the hardware was
                                          ///<          unable to collect this will be set to true.
        UnsignedM1D Count;                ///< Array of cycle counts or array of failures per site, one for each cycle collected
        ObjectM1D PatternObject;          ///< Array of pattern objects per site, one for each cycle collected
        UnsignedM1D VecOffset;            ///< Array of pattern offsets per site, one for each cycle collected
        StringM1D SourceFile;             ///< Array of pattern source file names per site, one for each cycle collected
        UnsignedM1D SourceLine;           ///< Array of pattern source line numbers per site, one for each cycle collected
        IntM1D ScanRegister;              ///< @brief Array of scan vector or register numbers per site, one for each cycle collected or negative 1 (-1)
                                          ///< @details The ScanRegister is the instance number of the scan vector
                                          ///<           in the pattern object and the ScanBit is the bit cell number
                                          ///<           within the scan vector. If the identified cycle does not represent
                                          ///<           a scan cycle the variable for the site will be equal to negative one (-1).
        IntM1D ScanBit;                   ///< @brief Array of scan bit numbers within register per site, one for each cycle collected
                                          ///< @details The ScanBit is the bit cell into the the scan vector representing the 
                                          ///<           identified cycle. If the identified cycle does not represent
                                          ///<           a scan cycle the variable for the site will be equal to negative one (-1).
        ArrayOfStringS DomainName;        ///< Domain name as entered into Pattern object. There can be multiple instances of the same name. Only valid under MTD context.
        ArrayOfIntS DataRatio;            ///< Associated Data Ratio number for each Domain name. Only valid under MTD context.
        ArrayOfUnsignedM1D MTDCount;      ///< Cycle count of Domain & Data Ratio. Only valid under MTD context.
        ArrayOfUnsignedM1D MTDVecOffset;  ///< Vector offset into Pattern of Domain & Data Ratio. Only valid under MTD context.
        ArrayOfUnsignedM1D MTDSourceLine; ///< Pattern source line number of Domain & Data Ratio. Only valid under MTD context.
    };

    /// @brief Per site pattern pin information
    /// @details Pattern pin information collected is per site.
    /// The information is available after a pattern burst up to the point of another pattern burst or
    /// the execution of another PatternSetup as context. If called out of context the driver will fault.
    /// If a site has passed, the list for it will contain a single structure representing the last cycle
    /// executed and the FailingPinsCount value will be equal to zero. If a site has failed, the list for
    /// it will contain structures representing only failed cycles up to the number defined in the OpTool
    /// Datalog dialog. 
    struct DigitalPatternPinStruct
    {
        // If pin collection was not enable the Pins field will be set to UTL_VOID and NumRecords will be set to zero
        PinML Pins;                       ///< Pin group representing the pins in the reported cycle as per the SubsetPins of the reported cycle.
        IntM NumRecords;                  ///< Number of valid entries collected per site.
        UnsignedM1D FailingPinsCount;     ///< @brief Number of failing pins per site per collected cycle
                                          ///< @details Number of pins in the pin group that were failing at the cycle. If the variable is equal to zero it indicates that the cycle passed.
        BoolM2D PinStatus;                ///< @brief Per site pass fail, first index is collected cycle index, second index is pin index
                                          ///< @details A boolean value per record per pin indexed in the order of the Pins variable.
                                          ///<          True indicates that the pin has passed the test.
        StringM1D DatalogChar;            ///< @brief Per site datalog character, first index is collected cycle index, second index is pin index
                                          ///< @details A list of per pin datalog character indexed in the order of the Pins variable.
                                          ///<          The DatalogChar string is really an array of characters but the string is terminated so it can be printed as a complete string.
        IntM2D HeaderPinIndex;            ///< Index into HeaderPins array per site, per collected cycle, one per Domain/DataRatio combination
        ArrayOfPinML HeaderPins;          ///< Array of unique signal header pin groups used on the collected cycles
                    /// The StuffPassFailString method will stuff the specified string variable
                    /// with specified pass / fail characters based of the PinStatus variable in
                    /// the order of the associated HeaderPins. It will return false if any input
                    /// does not match the content of the struct.
        bool StuffPassFailString(StringS &str, SITE site, int cycle_index, char PassChar, char FailChar) const;
                    /// StuffComplexString method will work the same as the StuffPassFailString
                    /// except that it will output the pass / fail characters put into DatalogChar
                    /// field by the DIGITAL driver.
        bool StuffComplexString(StringS &str, SITE site, int cycle_index) const;
                    /// This variation of the StuffComplexString will work the same as the original version
                    /// except that it will substitute the enhanced characters with optional characters
                    /// specified in the enhanced_chars parameter. The string is an ordered list of characters
                    /// that represent 'L' (compare low), 'H', (compare high), 'M' (compare midband), and
                    /// 'V' (compare valid) in that order ("LHMV");. The characters supplied in the
                    /// enhanced_chars string will in the same position will be substituted. This gives
                    /// the ability to specify an alternative version of the enhanced characters.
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

    /// @brief Per site Scan Pattern information
    /// @details Scan Pattern information collected is per site.
    /// The information is available when this feature is enabled and after a Scan Pattern execution 
    /// up to the point of another pattern burst or the execution of another PatternSetup as context. 
    /// This feature is typically used to collect deep Scan failures for early feedback to design.
    /// See the DIGITAL driver Pattern Execution APIs for more information. If called out of context 
    /// the driver will fault.
    /// Arrays will be sized to the largest number of sites.
    /// - If collection was not performed on the last burst, all records will be zero length.
    /// - If a site passes there will be a single record identifying final cycle of the burst.
    /// - If a site fails there will be one to up to collection size of information in arrays.
    struct DigitalScanInfoStruct {
	/// Name of the pattern execution
	StringS BurstName;

	/// PatternBurst object if applicable
	PatternBurst Burst;

	/// PatternSetup object that burst was running within
	PatternSetup Setup;

	/// Name of active Test object
	StringS TestName;

	/// Total cycle count for burst
	UnsignedS BurstCount;       

	/// List of patterns in burst
	StringS1D Patterns;

	/// Cycle counts per pattern
	UnsignedS1D PatternCounts;

	/// Pattern execution pins
	PinML Pins;

	/// Total cycle count per scan pin fails
	UnsignedM TotalFails;

	/// Number of fails per site
	IntM NumRecords;

	/// Collected count fails.
	/// Note: FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	/// index. Any value in the FailCount array that is equal to zero means that index 
	/// on that site is not valid and can be considered the end of the array for that site.
	UnsignedM1D FailCount;

	/// Index into Pins member per fail.
	/// Note: FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	/// index. Any value in the FailCount array that is equal to zero means that index 
	/// on that site is not valid and can be considered the end of the array for that site.
	UnsignedM1D FailPin;

	/// The Pattern expect alias character per fail.
	/// Note: The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	/// index. Any value in the FailCount array that is equal to zero means that index 
	/// on that site is not valid and can be considered the end of the array for that site.
	StringM ExpectAlias;

	/// Failing pattern pattern index into Patterns variable
	IntM1D PatternIndex;

	/// Failing pattern vector offset.
	/// The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	/// index. Any value in the FailCount array that is equal to zero means that index 
	/// on that site is not valid and can be considered the end of the array for that site.
	IntM1D PatternVec;

	/// Scan chain index number. If any failure represents a parallel vector fail the ScanRegister and ScanBit
	/// value will be negative 1 indicating the failure did not come from a scan vector.
	/// Note: The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	/// index.Any value in the FailCount array that is equal to zero means that index 
	/// on that site is not valid and can be considered the end of the array for that site.
	IntM1D ScanRegister;

	/// Chain bit cells. If any failure represents a parallel vector fail the ScanRegister and ScanBit
	/// value will be negative 1 indicating the failure did not come from a scan vector.
	/// Note: The FailCount, FailPin, Expect Alias, PatternVec, ScanRegister, and ScanBit arrays share the same 
	/// index. Any value in the FailCount array that is equal to zero means that index 
	/// on that site is not valid and can be considered the end of the array for that site.
	IntM1D ScanBit;
    };

    /** @brief DUT Pin, PinGroup, and PinType cached information
      * @details DUT Pin, PinGroup, and PinType information needed for Datalog Method Format
      * routines are cached by the Unison runtime software and made available for reading via
      * the DatalogCachedPinInfo class. This class is implemented as a static class with a single
      * instance in the same manner the Unison BIFs and IDrivers are implemented. A global
      * instance called DLPinCache is provided to make the class easier to use.
      *
      * The DUT Pin information is provided as an array which can be iterated through
      * using a for loop can be indexed using a valid Unison PinM variable. Each DUT
      * Pin is assigned an arbitrary identifier number that can be used to lookup each
      * DUT Pin name, optional PPId, assigned PinType object name, and all per site
      * instrument resource assignments for the loaded sites. The interface is designed
      * to use a new set of identifier numbers anytime a new Adapterboard object is
      * activated and loaded into the session. The identifiers allow the Datalog
      * Format routines to cache additional information per DUT Pin and to track when
      * the information changes.
      *
      * The PinGroup information is provided as an array which can be iterated through
      * using a for loop or can be indexed using a valid Unison PinML variable. The
      * service supports PinGroup objects, PinGroup Expressions, and PinML variables.
      * The interface is designed to use a new unique identifer number anytime the
      * content of the PinGroup changes within a single touchdown. Transitional PinML
      * objects will continue to be cached until the start of the next touchdown and
      * will then be removed. The GetIdentifier should be called in the Datalog
      * collector because the PinML lookup will not work after that time. The identifers 
      * allow the Datalog Format to cache additional information per PinGroup and to track 
      * when the information changes. It is recommended to index information based on
      * the identifier using a map and not a vector and to consider synchronizing your
      * cache with this cache at the StartOfTestData constructor by checking to see if
      * the returned number of the GetNumPinsInGroup() method returns zero indicating
      * the group for that identifier is no longer cached.
      *
      * The PinType information is provided as a set of PinType objects which can be
      * indexed using the PinType object name provided by the DUT Pin information or
      * cached from the PinType object. The service provides a unique identifier per
      * PinType object and provides a format string version of the PinType Type member.
      */
    class DatalogCachedPinInfo {
public:
        /** @par Synopsis
        *
        * - count = DLPinCache.GetTransactionCount();
        *
        * @return An integer value.
        *
        * @par Description
        * Returns a transaction counter that will change anytime a new Adapterboard
        * object is made the Active Adapterboard and resolved by Unison.
        *  
        * @code
           int count = DLPinCache.GetTransactionCount();
           if (count != last_cache_count)
           write_out_pin_map();    
        * @endcode
        */
        static int GetTransactionCount();
        /** @par Synopsis
        *
        * - adapter_name = DLPinCache.GetAdapterboardName();
        *
        * @return A StringS variable with cached Adapterboard object name.
        *
        * @par Description
        * Returns the name of the active Adapterboard object that was cached. If invalid
        * a blank string will be returned.
        *  
        * @code
          StringS adapter_name = DLPinCache.GetAdapterboardName();
          if (adapter_name.Length() > 0) {
          }
        * @endcode
        */
        static StringS GetAdapterboardName();

        // DUT Pin Cache services
        /** @par Synopsis
        *
        * - num_pins = DLPinCache.GetNumPins();
        *
        * @return An integer value zero or greater.
        *
        * @par Description
        * Returns number of DUT Pin objects of the active Adapterboard
        * object that are stored in the cache.
        *  
        * @code
          if (last_cache_count != DLPinCache.GetTransactionCount()) {
              my_pin_info.clear();
              int num_pins = DLPinCache.GetNumPins();
              for (int ii = 0; ii < num_pins; ++ii) {
                  int pin_identifier = DLPinCache.GetPinIdentifier(ii);
                  my_pin_info[pin_identifier] = get_pin_info(DLPinCache.GetPinName(pin_identifier));
              }
          }
        * @endcode
        */
        static int GetNumPins();
        /** @par Synopsis
        *
        * - pin_identifier = DLPinCache.GetPinIdentifier(pin_index);
        *
        * @param pin_index An integer greater than or equal to  zero and less than value from GetNumPins().
        * @return An integer value or -1 indicating an invalid input.
        *
        * @par Description
        * Used to look up the unique identifier assigned to the DUT Pin for the
        * specified index into the DUT Pin array.
        *  
        * @code
          if (last_cache_count != DLPinCache.GetTransactionCount()) {
              my_pin_info.clear();
              int num_pins = DLPinCache.GetNumPins();
              for (int ii = 0; ii < num_pins; ++ii) {
                  int pin_identifier = DLPinCache.GetPinIdentifier(ii);
                  my_pin_info[pin_identifier] = get_pin_info(DLPinCache.GetPinName(pin_identifier));
              }
          }
        * @endcode
        */
        static int GetPinIdentifier(int pin_index);
        /** @par Synopsis
        *
        * - pin_identifier = DLPinCache.GetPinIdentifier(pin);
        *
        * @param pin A valid PinM variable.
        * @return An integer value or -1 indicating an invalid input.
        *
        * @par Description
        * Used to look up the unique identifier assigned to the DUT Pin based on
        * the specified PinM instance.
        *  
        * @code
          for (PinIter it1 = pins.Begin(); !it1.End(); ++it1) {
              int pin_identifier = DLPinCache.GetPinIdentifier(*it1);
          }
        * @endcode
        */
        static int GetPinIdentifier(const PinM &pin);

        /** @par Synopsis
        *
        * - pin_name = DLPinCache.GetPinName(pin_identifier);
        *
        * @param pin_identifier A pin identifier returned from GetPinIdentifier method.
        * @return Name of DUT Pin or empty string indicating invalid input.
        *
        * @par Description
        * Returns the name of the DUT Pin represented by specified identifier.
        *  
        * @code
          int num_pins = DLPinCache.GetNumPins();
          for (int ii = 0; ii < num_pins; ++ii) {
              int pin_identifier = DLPinCache.GetPinIdentifier(ii);
              StringS pin_name = DLPinCache.GetPinName(pin_identifier);
              StringS pin_ppid = DLPinCache.GetPinPPId(pin_identifier);
              StringS pin_type = DLPinCache.GetPinPinType(pin_identifier);
              for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                  StringS chan_name = DLPinCache.GetPinChannelName(pin_identifier, *s1);
              }
          }
        * @endcode
        */
        static StringS GetPinName(int pin_identifier);
        /** @par Synopsis
        *
        * - pin_ppid = DLPinCache.GetPinPPId(pin_identifier);
        *
        * @param pin_identifier A pin identifier returned from GetPinIdentifier method.
        * @return Name of Package Pin Identifier or empty string.
        *
        * @par Description
        * Returns the assigned Package Pin Identifier (PPId) for the specified
        * pin identifier. The returned string can be empty if the specified input
        * is not valid or if the PPid was not specified for the DUT Pin.
        *  
        * @code
          int num_pins = DLPinCache.GetNumPins();
          for (int ii = 0; ii < num_pins; ++ii) {
              int pin_identifier = DLPinCache.GetPinIdentifier(ii);
              StringS pin_name = DLPinCache.GetPinName(pin_identifier);
              StringS pin_ppid = DLPinCache.GetPinPPId(pin_identifier);
              StringS pin_type = DLPinCache.GetPinPinType(pin_identifier);
              for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                  StringS chan_name = DLPinCache.GetPinChannelName(pin_identifier, *s1);
              }
          }
        * @endcode
        */
        static StringS GetPinPPId(int pin_identifier);
        /** @par Synopsis
        *
        * - pin_type = DLPinCache.GetPinPinType(pin_identifier);
        *
        * @param pin_identifier A pin identifier returned from GetPinIdentifier method.
        * @return Name of PinType assigned to DUT Pin or empty string.
        *
        * @par Description
        * Returns the name of the assigned PinType object for the specified
        * pin identifier. The returned string can be empty if the specified input
        * is not valid or if the PinType is not assigned for the DUT Pin.
        *  
        * @code
          int num_pins = DLPinCache.GetNumPins();
          for (int ii = 0; ii < num_pins; ++ii) {
              int pin_identifier = DLPinCache.GetPinIdentifier(ii);
              StringS pin_name = DLPinCache.GetPinName(pin_identifier);
              StringS pin_ppid = DLPinCache.GetPinPPId(pin_identifier);
              StringS pin_type = DLPinCache.GetPinPinType(pin_identifier);
              for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                  StringS chan_name = DLPinCache.GetPinChannelName(pin_identifier, *s1);
              }
          }
        * @endcode
        */
        static StringS GetPinPinType(int pin_identifier);
        /** @par Synopsis
        *
        * chan_name = DLPinCache.GetPinChannelName(pin_identifier, site);
        *
        * @param pin_identifier A pin identifier returned from GetPinIdentifier method.
        * @param site A valid loaded site variable.
        * @return Channel assignment or empty string indicating invalid input.
        *
        * @par Description
        * Returns the assigned channel assignment string for the specified pin identifier
        * and specified loaded SITE identifier. This string will be the same string assigned
        * in the Adapterboard syntax.
        *  
        * @code
          int num_pins = DLPinCache.GetNumPins();
          for (int ii = 0; ii < num_pins; ++ii) {
              int pin_identifier = DLPinCache.GetPinIdentifier(ii);
              StringS pin_name = DLPinCache.GetPinName(pin_identifier);
              StringS pin_ppid = DLPinCache.GetPinPPId(pin_identifier);
              StringS pin_type = DLPinCache.GetPinPinType(pin_identifier);
              for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                  StringS chan_name = DLPinCache.GetPinChannelName(pin_identifier, *s1);
              }
          }
        * @endcode
        */
        static StringS GetPinChannelName(int pin_identifier, SITE site);
        
        /** PinGroup Cache services
        * @par Synopsis
        *
        * - num_groups = DLPinCache.GetNumPinGroups();
        *
        * @return An integer value.
        *
        * @par Description
        * Returns the number of cached pin groups which can include PinGroup
        * objects, Pin Expressions, and PinML instances.
        *  
        * @code
          int num_groups = DLPinCache.GetNumPinGroups();
          for (int ii = 0; ii < num_groups; ++ii) {
              int pg_identifier = DLPinCache.GetPinGroupIdentifier(ii);
              StringS group_name = DLPinCache.GetGroupName(pg_identifier);
              int num_pins = DLPinCache.GetNumPinsInGroup(pg_identifier);
              for (int pi = 0; pi < num_pins; ++pi) {
                  int pin_identifier = DLPinCache.GetPinIdentifier(pg_identifier, pi);
              }
          }
        * @endcode
        */
        static int GetNumPinGroups();
        /** @par Synopsis
        *
        * - pg_identifier = DLPinCache.GetPinGroupIdentifier(pg_index);
        *
        * @param pg_index An integer value greater than or equal to zero and less than returned from GetNumPinGroups method.
        * @return An integer value or -1 indicating an invalid input.
        *
        * @par Description
        * Returns a group identifier for the specified index into the array of 
        * cached pin groups.
        *  
        * @code
          int num_groups = DLPinCache.GetNumPinGroups();
          for (int ii = 0; ii < num_groups; ++ii) {
              int pg_identifier = DLPinCache.GetPinGroupIdentifier(ii);
              StringS group_name = DLPinCache.GetGroupName(pg_identifier);
              int num_pins = DLPinCache.GetNumPinsInGroup(pg_identifier);
              for (int pi = 0; pi < num_pins; ++pi) {
                  int pin_identifier = DLPinCache.GetPinIdentifier(pg_identifier, pi);
              }
          }
        * @endcode
        */
        static int GetPinGroupIdentifier(int pg_index);
        /** @par Synopsis
        *
        * - pg_identifier = DLPinCache.GetPinGroupIdentifier(pins);
        *
        * @param pins Valid PinML object.
        * @return An integer value or -1 indicating an invalid input.
        *
        * @par Description
        * Returns a group identifier representing the specified PinML object.
        * This method will return -1 if the PinML object is equal to UTL_VOID or
        * if the PinML object was not cached by the Datalog runtime system. Any
        * PinML object passed into the Datalog Method representing the BIF inputs
        * should be properly cached.
        *  
        * @code
          int pg_identifier = DLPinCache.GetPinGroupIdentifier("AllPins");
        * @endcode
        */
        static int GetPinGroupIdentifier(const PinML &pins);

        /** @par Synopsis
        *
        * - group_name = DLPinCache.GetGroupName(pg_identifier);
        *
        * @param pg_identifier Group identifier returned from GetPinGroupIdentifier method.
        * @return Name of group or empty string.
        *
        * @par Description
        * Returns name of the pin group for the specified pg_identifier if the name is
        * programmed. The name of PinGroup objects will be returned. Some of the
        * Pin Expression names will be returned if the Expressions are named. PinML
        * objects created by source code will typically not be named unless they
        * represent the name PinGroup objects or named Pin Expression objects.
        *  
        * @code
          int num_groups = DLPinCache.GetNumPinGroups();
          for (int ii = 0; ii < num_groups; ++ii) {
              int pg_identifier = DLPinCache.GetPinGroupIdentifier(ii);
              StringS group_name = DLPinCache.GetGroupName(pg_identifier);
              int num_pins = DLPinCache.GetNumPinsInGroup(pg_identifier);
              for (int pi = 0; pi < num_pins; ++pi) {
                  int pin_identifier = DLPinCache.GetPinIdentifier(pg_identifier, pi);
              }
          }
        * @endcode
        */
        static StringS GetGroupName(int pg_identifier);
        /** @par Synopsis
        *
        * - num_pins = DLPinCache.GetNumPinsInGroup(pg_identifier);
        *
        * @param pg_identifier Group identifier returned from GetPinGroupIdentifier method.
        * @return An integer number zero or greater
        *
        * @par Description
        * Returns the number pins in the group of the specified group identifier.
        * If the input is invalid, zero will be returned.
        *  
        * @code
          int num_groups = DLPinCache.GetNumPinGroups();
          for (int ii = 0; ii < num_groups; ++ii) {
              int pg_identifier = DLPinCache.GetPinGroupIdentifier(ii);
              StringS group_name = DLPinCache.GetGroupName(pg_identifier);
              int num_pins = DLPinCache.GetNumPinsInGroup(pg_identifier);
              for (int pi = 0; pi < num_pins; ++pi) {
                  int pin_identifier = DLPinCache.GetPinIdentifier(pg_identifier, pi);
              }
          }
        * @endcode
        */
        static int GetNumPinsInGroup(int pg_identifier);
        /** @par Synopsis
        *
        * - pin_identifier = DLPinCache.GetNumPinsInGroup(pg_identifier, pin_index);
        *
        * @param pg_identifier Group identifier returned from GetPinGroupIdentifier method.
        * @param pin_index An integer greater or equal to zero and less than returned from GetNumPinsInGroup() method.
        * @return Pin identifier or -1 for invalid input.
        *
        * @par Description
        * Returns a pin identifier for the specified group identifier and specified
        * pin index. This pin identifer can be used on any of the DUT Pin services
        * above. 
        *  
        * @code
          int num_groups = DLPinCache.GetNumPinGroups();
          for (int ii = 0; ii < num_groups; ++ii) {
              int pg_identifier = DLPinCache.GetPinGroupIdentifier(ii);
              StringS group_name = DLPinCache.GetGroupName(pg_identifier);
              int num_pins = DLPinCache.GetNumPinsInGroup(pg_identifier);
              for (int pi = 0; pi < num_pins; ++pi) {
                  int pin_identifier = DLPinCache.GetPinIdentifier(pg_identifier, pi);
              }
          }
        * @endcode
        */
        static int GetPinIdentifier(int pg_identifier, int pin_index);

        // PinType Cache services
        /** @par Synopsis
        *
        * - id = DLPinCache.GetPinTypeIdentifier(pintype_name);
        *
        * @param pintype_name Name of a valid PinType object.
        * @return PinType identifier or -1 for invalid input.
        *
        * @par Description
        * Returns a unique identifier for the PinType object. This will be the
        * same id number as returned from the GetIdentifier() method of the PinType
        * object API.
        *  
        * @code
          int pintype_id = DLPinCache.GetPinTypeIdentifier(DLPinCache.GetPinPinType(pin_identifier));
          if (pintype_id >= 0) {
          } 
        * @endcode
        */
        static int GetPinTypeIdentifier(const StringS &pintype_name);
        /** @par Synopsis
        *
        * - pintype_type = DLPinCache.GetPinTypeType(pintype_name);
        *
        * @param pintype_name Name of a valid PinType object.
        * @return String representing assigned Type of PinType object.
        *
        * @par Description
        * Returns a string version of the PINTYPE_TYPE enumeration assigned
        * to the PinType object specified by the name variable. The strings
        * returned are "DigitalPin", "VIPin", etc.
        *  
        * @code
          const StringS pintype_type = DLPinCache.GetPinTypeType(DLPinCache.GetPinPinType(pin_identifier));
          if (pintype_type.Length() > 0) {
          } 
        * @endcode
        */
        static StringS GetPinTypeType(const StringS &pintype_name);
    };
    extern DatalogCachedPinInfo DLPinCache;

    /** @} */

    /** @defgroup DatalogDataTypes DatalogData Support for Record Types
    @{
    @ingroup DatalogDataAPIs
    */
    /** 
    @par Description
    
    The DatalogBaseUserData class is the base class for any data that
    is delivered to the DatalogMethod from the application. The class
    is empty and has no other function except to provide a single API
    for this functionality. In the DatalogMethod handler it is expected
    to use dynamic_cast to get the expected pointer back out. To this
    end the API uses a pointer so the end user does not need to do a
    try / catch operation around a reference cast. 
    
    @code
DatalogData *LTXC_Datalog::
Text(const DatalogBaseUserData *udata)
{
	const DatalogText *tdata = dynamic_cast<const DatalogText *>(udata);
	if (tdata != NULL) {
		SummaryNeeded = true;
		return new TextData(*this, *tdata);
 	}
	return NULL;
}    
    @endcode
    */

    /** @brief Defines "DatalogLimitPair" APIs */
class DatalogLimitPair
{
    public:
    /**
    @par Synopsis
    
    -  DatalogLimitPair(low_limit, high_limit)

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ low_limit }
         @cell{ I }
         @cell{ BasicVar variable }
      @endrow
      @startrow
         @cell{ high_limit }
         @cell{ I }
         @cell{ BasicVar variable }
      @endrow
    @endtable
    @par Description
    
    Alternative constructor for the class.
              
    @par Examples
              
    @code
DatalogLimitPair limit_pair(low_limit, high_limit);    
    @endcode
    */
        DatalogLimitPair(const BasicVar &low_limit, const BasicVar &high_limit);
    /**
    @par Synopsis
    
    -  DatalogLimitPair(other)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ other }
         @cell{ I }
         @cell{ DatalogLimitPair to copy }
      @endrow
    @endtable
    @par Description
    
    Constructor for the class.
              
    @par Examples
              
    @code
DatalogLimitPair limit_pair(other);
    @endcode
    @par See also
    - ~DatalogLimitPair() - destructor
    */
        DatalogLimitPair(const DatalogLimitPair &other);
    /**
    @par Synopsis
    
    - ~DatalogLimitPair()
    
    @par Description
    
    Destructor for the class.

    */
        ~DatalogLimitPair();

    /**
    @par Synopsis
    
    -  DatalogLimitPair < other
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ other }
         @cell{ I }
         @cell{ DatalogLimitPair to compare }
      @endrow
    @endtable
    @par Description
    
     Less than operator for class.
     Useful for storing the class in a sorted container type such as std::map.
              
    @par Examples
              
    @code
if (limit_pair < other) {
}
    @endcode
    */
        bool operator < (const DatalogLimitPair &) const;      // logical less than

    private:
       BasicVar LLimit;
       BasicVar HLimit;
       double LLimitScalar = 0, HLimitScalar = 0;
       bool LLimitIsScalar = false;
       bool HLimitIsScalar = false;
};

    /** @brief Defines "DatalogBaseUserData" APIs */
class DatalogBaseUserData 
{
public:
    /**
    @par Synopsis
    
    -  DatalogBaseUserData()
    
    @par Description
    
    Constructor for the class.
              
    @par Examples
              
    @code
DatalogData *LTXC_Datalog::
FunctionalTest(const DatalogBaseUserData *udata)
{
}    
    @endcode
    @par See also
    - ~DatalogBaseUserData() - destructor
    */
    DatalogBaseUserData()
    {
    }
    /**
    @par Synopsis
    
    - ~DatalogBaseUserData()
    
    @par Description
    
    Virtual Destructor for the class. It needs to be virtual to turn on polymorphism for dynamic_cast.
              
    @par See also
    - DatalogBaseUserData() - constructor

    */
    virtual ~DatalogBaseUserData()			// needs to be virtual to turn on polymorphism for dynamic_cast
    {
    }

    /**
    @par Synopsis
    
    - TestId = GetTestID();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ UnsignedS test identifier }
      @endrow
    @endtable
    @par Description
    
    Retrieves the TestID from the collected test data.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ test identifier }
      @endrow
    @endtable
    @par Context
    Used as part of the formatting of previously collected data.
                            
    @par Examples
              
    @code
FTR.SetInfo(FData.GetTestID(), tdesc);    
    @endcode
    */
    virtual const UnsignedS &GetTestID() const;

    /**
    @par Synopsis
    
    - scale = CalculateUnitScale(units, ustr);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &units }
         @cell{ I }
         @cell{ Input unit string }
      @endrow
      @startrow
         @cell{ StringS &ustr }
         @cell{ O }
         @cell{ Adjusted unit string }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ double scale factor to apply to the data.}
      @endrow
    @endtable
    @par Description
              
    Returns the units and the scale factor of collected datalog data.
    Will return scale = 0.0 when there is no unit multiplier.
              
    @starttable
      @startrow
         @header{ Unit String In }
         @header{ Unit String Out }
         @header{ Scale }
         @header{ Comment }
      @endrow
      @startrow
         @cell{ 'V' }
         @cell{ 'V' }
         @cell{ 0 }
         @cell{ No unit multiplier. }
      @endrow
      @startrow
         @cell{ 'uV' }
         @cell{ 'uV' }
         @cell{ 1e6 }
         @cell{ Unit multiplier "u", scale is one million. }
      @endrow
      @startrow
         @cell{ '=myUnit' }
         @cell{ 'myUnit' }
         @cell{ 1 }
         @cell{ "=" forces the rest of the unit string to be the name of the unit, with no scaling. }
      @endrow
    @endtable
    

    @par Context
    Used as part of the formatting of previously collected data.
              
    @par Examples

    @code
double scale = PData.CalculateUnitScale(units, real_units);                  
    @endcode
    @par See also
    - CalculateBaseUnitScale() 
    - CalculateAutoRangeUnitScale()
    - @ref AboutUnits
    */
    static double CalculateUnitScale(const StringS &units, StringS &ustr);

    /**
    @par Synopsis
    
    - scale = CalculateUnitScale(units, result, low_limit, high_limit, si_units, scale_units);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ const StringS &units }
         @cell{ I }
         @cell{ Input unit string }
      @endrow
      @startrow
         @cell{ const BasicVar &result }
         @cell{ I }
         @cell{ Optional input result value }
      @endrow
      @startrow
         @cell{ const BasicVar &low_limit }
         @cell{ I }
         @cell{ Optional input lower limit }
      @endrow
      @startrow
         @cell{ const BasicVar &high_limit }
         @cell{ I }
         @cell{ Optionl input  high  limit }
      @endrow
      @startrow
         @cell{ StringS &si_units }
         @cell{ O }
         @cell{ SI unit string }
      @endrow
      @startrow
         @cell{ StringS &scale_units }
         @cell{ O }
         @cell{ Units after scale is applied }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ double scale factor to apply to the data.}
      @endrow
    @endtable
    @par Description
              
    This method will calculate scale, SI units, and scaled units for
    the specified user units string and optional result, low limit, and
    high limit values. By default the unit will be scaled based on the
    unit string if an engineering scale is applied to the the units or
    and equal sign is used to identify a fixed scale of 1.0. If the unit
    is specified without a scaling character the range will be computed
    by the absolute max of the specified values. If the scale is not
    computable due to insufficient input, the returned scale value will
    be zero.
              
    @par Examples

    @code
StringS si_units, scale_units;
double scale = 0.0;
if (disable_auto_scaling)
    scale = PData.CalculateUnitScale(units, UTL_VOID, UTL_VOID, UTL_VOID, si_units, scale_units);                  
else
    scale = PData.CalculateUnitScale(units, UTL_VOID, LoLim, HiLim, si_units, scale_units);
if (scale != 0) {    // scaling valid
}
    @endcode
    @par See also
    - CalculateBaseUnitScale() 
    - CalculateAutoRangeUnitScale()
    - @ref AboutUnits
    */
    static double CalculateUnitScale(const StringS &units, const BasicVar &result, const BasicVar &low_limit, const BasicVar &high_limit, StringS &si_units, StringS &scale_units);
                        // units scaling prefix is removed from the units in ustr
    /**
    @par Synopsis
    
    - scale = CalculateBaseUnitScale(units, ustr);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS &units }
         @cell{ I }
         @cell{ units with scaling prefix letter }
      @endrow
      @startrow
         @cell{ StringS &ustr }
         @cell{ I }
         @cell{ base unit types }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ double scale }
      @endrow
    @endtable
    @par Description
	Will return scale = 0.0 when there is no unit multiplier.
    The units scaling prefix is removed from the units in ustr.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ units }
         @cell{ Units associated with the data. }
      @endrow
      @startrow
         @cell{ ustr }
         @cell{ Base units without the scaling prefix }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ scale applied by multiplier }
      @endrow
    @endtable
              
    @starttable
      @startrow
         @header{ Unit String In }
         @header{ Unit String Out }
         @header{ Scale }
         @header{ Comment }
      @endrow
      @startrow
         @cell{ 'V' }
         @cell{ 'V' }
         @cell{ 0 }
         @cell{ No unit multiplier. }
      @endrow
      @startrow
         @cell{ 'uV' }
         @cell{ 'V' }
         @cell{ 1e6 }
         @cell{ Unit multiplier "u", scale is one million. }
      @endrow
      @startrow
         @cell{ '=myUnit' }
         @cell{ 'yUnit' }
         @cell{ 1 }
         @cell{ "=" forces the rest of the unit string to be the name of the unit, with no scaling. }
      @endrow
    @endtable
    @par Context
              
    Used as part of the formatting of previously collected data.
    
    @par Examples
              
    @code
double scale = PData.CalculateBaseUnitScale(units, real_units);    
    @endcode
    @par See also
    - CalculateUnitScale()  
    - CalculateAutoRangeUnitScale() 
    - @ref AboutUnits
    */
    static double CalculateBaseUnitScale(const StringS &units, StringS &ustr);
							// will calculate a common scale value for all variables if scale is autorange
    /**
    @par Synopsis
    
    - scale = CalculateAutoRangeUnitScale(units, ustr, dataS1, dataS2 = UTL_VOID, dataS3 = UTL_VOID);
    - scale = CalculateAutoRangeUnitScale(ustr, float_data);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &units }
         @cell{ I }
         @cell{ Input unit string }
      @endrow
      @startrow
         @cell{ StringS &ustr }
         @cell{ O }
         @cell{ Units used, with multiplier applied.}
      @endrow
      @startrow
         @cell{ BasicVar &dataS1 }
         @cell{ I }
         @cell{ Data to scale, typically the test values}
      @endrow
      @startrow
         @cell{ BasicVar &dataS2 }
         @cell{ I }
         @cell{ Data to scale, typically the low limit}
      @endrow
      @startrow
         @cell{ BasicVar &dataS3 }
         @cell{ I }
         @cell{ Data to scale, typically the high limit }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ double scale }
      @endrow
    @endtable
    @par Description
     Will calculate a common scale value for all variables. For example,
     if the input unit is 'V' and all the numbers are near to 1uV,
     the ustr is set to 'uV' and the returned scale is 1e+06. The data is
     not modified.
              
    @par Context
              
    Used as part of the formatting of previously collected data.
              
              
    @par Examples
              
    @code
double scale = PData.CalculateAutoRangeUnitScale(units, real_units, TV, LL, HL);    
    @endcode
    @par See also
    
    - CalculateUnitScale()  
    - CalculateBaseUnitScale()
    - @ref AboutUnits
    */
    static double CalculateAutoRangeUnitScale(const StringS &units, StringS &ustr, const BasicVar &dataS1, 
						const BasicVar &dataS2 = UTL_VOID, const BasicVar &dataS3 = UTL_VOID);
							// will transfer scale information from FloatS, FloatS1D, and FloatML variables
    /**See @ref CalculateAutoRangeUnitScale() */
    static double CalculateAutoRangeUnitScale(StringS &ustr, const BasicVar &float_data);
							// will format pin group as pin_name, pin_group name, or array of pins
    /**
    @par Synopsis
    
    - FormatPins(str, pins, num_chars);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &str }
         @cell{ O }
         @cell{ String representation of the pin names}
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ Pins to form the name of }
      @endrow
      @startrow
         @cell{ int num_chars }
         @cell{ I }
         @cell{ Number of characters available for the pin name. }
      @endrow
    @endtable
    @par Description
    Will format pin group as pin_name, pin_group name, or array of pins.
    @par Context
              
    Used as part of the formatting of previously collected data.
              
    @par Examples
              
    @code
	StringS str;
	DatalogBaseUserData::FormatPins(str, Pins, GDSize);
	output << setw(TNSize) << right << index << "       " << left << str << endl;    
    @endcode
    @par See also
    - FormatSVData() 

    */
    static void FormatPins(StringS &str, const PinML &pins, int num_chars);
							// expects config to be SV_SCALAR_S and scale to be pre-calculated, return false on UTL_VOID
    /**
    @par Synopsis
    
    - status = FormatSVData(str, dataS, num_chars, scale = 1.0, int int_part_width = 6);
    - status = FormatSVData(str, data, index, num_chars, scale = 1.0, int int_part_width = 6);
    - status = FormatSVData(str, type, data, num_chars, scale = 1.0, int int_part_width = 6);
    - status = FormatSVData(str, type, data, index, num_chars, scale = 1.0, int int_part_width = 6);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &str }
         @cell{ O }
         @cell{ Formatted string of SV data }
      @endrow
      @startrow
         @cell{ SV_TYPE type }
         @cell{ I }
         @cell{ One of #SV_TYPE }
      @endrow
      @startrow
         @cell{ BasicVar &dataS }
         @cell{ I }
         @cell{ Data to format into the string. }
      @endrow
      @startrow
         @cell{  int index }
         @cell{ I }
         @cell{ index into the string }
      @endrow
       @startrow
         @cell{ int num_chars }
         @cell{ I }
         @cell{ Character limit }
      @endrow
     @startrow
         @cell{ double scale }
         @cell{ I }
         @cell{ Scale multiplier to apply to the data. }
      @endrow
       @startrow
         @cell{ int int_part_width }
         @cell{ I }
         @cell{ Character limit of the integer part of float value }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool that represents whether the data was valid  }
      @endrow
    @endtable
    @par Description
    Formats structured variable types into a datalog string. The scale
    multiplier is applied to the data.
    The int_part_width is applied to the float values and
    it's the width of the integer part excluding the significant digits after dot.
    Expects config to be SV_SCALAR_S and scale to be pre-calculated, 
    return false on UTL_VOID.
    @par Context
              
    Used as part of the formatting of previously collected data.
              
    @par Examples
              
    @code
		case SV_FLOAT:
			DatalogBaseUserData::FormatSVData(str, Val, VASize, scale);
			output << setw(VASize) << right << str << units << endl;
			break;    
    @endcode
    @par See also
    - FormatPins() 

    */
    static bool FormatSVData(StringS &str, const BasicVar &dataS, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// expects S, S1D, or SL and scale to be pre-calculated, return false on UTL_VOID
    /** See @ref FormatSVData() */
    static bool FormatSVData(StringS &str, const BasicVar &data, int index, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// will figure out the number of data in the variable
    /** See @ref FormatSVData() */
    static bool FormatSVData(StringS &str, SV_TYPE type, const BasicVar &dataS, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// expects S, S1D, or SL and scale to be pre-calculated, return false on UTL_VOID
    /** See @ref FormatSVData() */
    
    static bool FormatSVData(StringS &str, SV_TYPE type, const BasicVar &data, int index, int num_chars, const double scale = 1.0, int int_part_width = 6);
							// will figure out the number of data in the variable
/**
@par Synopsis

- elementCount = GetNumberOfElements(data);

@starttable
  @startrow
     @header{ Argument }
     @header{ In/Out }
     @header{ Description }
  @endrow
  @startrow
     @cell{ BasicVar &data }
     @cell{ I }
     @cell{ Data to count the elements of. }
  @endrow
  @startrow
     @cell{ Return }
     @cell{ O }
     @cell{ int that represents the number of data. }
  @endrow
@endtable
@par Description
This routine gets the number of elements of a generic record content.
	  
@par Context
	  
Used as part of the formatting of previously collected data.

@par Examples
	  
@code
    int Len = DatalogBaseUserData::GetNumberOfElements(Val);
@endcode
*/
    static int GetNumberOfElements(const BasicVar &data);

    
    /**
    @par Synopsis
    
    - StringS = GetCellIdentityField(field);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &field }
         @cell{ I }
         @cell{ String identifying the field from the TestIdentity.xml file. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ String of data defined for the field in the TestIdentity.xml file. }
      @endrow
    @endtable
    @par Description
    This routine will return a string that is defined in the TestCellIdentity.xml configuration
    file. This file is used by the customer to specify information about a Test Cell that is used
    in RITdb and TEMS but can also be used for other customer specific functions. The TestCellIdentity.xml
    file is stored in the Unison NIC directory under the sys subdirectory.

    If the TestCellIdentity.xml file is not installed in the NIC/sys directory, the file will be created
    and the four mandatory fields will be updated to contain unique UUID strings. After that the customer can
    update the file to meet their naming approches. All non mandatory fields will be omitted by default.

    The customer can also update the file with additional, customer specific fields and access their additional
    fields with this API. The values will be updated from the file the first time this method is called in a program 
    session.

    The following table shows the information supplied by the TestCellIdentity.xml file:
    @starttable
      @startrow
         @header{ Field }
         @header{ Mandatory }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FACILITY_ID }
         @cell{ Y }
         @cell{ Unique identifier representing test facility location }
      @endrow
      @startrow
         @cell{ DOMAIN_ID }
         @cell{ Y }
         @cell{ Unique identifier representing test floor location }
      @endrow
      @startrow
         @cell{ CELL_ID }
         @cell{ Y }
         @cell{ Unique identifier representing TestCell }
      @endrow
      @startrow
         @cell{ CELL_NAME }
         @cell{ Y }
         @cell{ Customer name for TestCell }
      @endrow
      @startrow
         @cell{ COUNTRY }
         @cell{ N }
         @cell{ Physical country of TestCell location }
      @endrow
      @startrow
         @cell{ STATE }
         @cell{ N }
         @cell{ Physical state or providence of TestCell location }
      @endrow
      @startrow
         @cell{ CITY }
         @cell{ N }
         @cell{ Physical city of TestCell location }
      @endrow
      @startrow
         @cell{ ADDRESS }
         @cell{ N }
         @cell{ Physical address of TestCell location }
      @endrow
      @startrow
         @cell{ LATITUDE }
         @cell{ N }
         @cell{ Latitude of TestCell location }
      @endrow
      @startrow
         @cell{ LONGITUDE }
         @cell{ N }
         @cell{ Longitude of TestCell location }
      @endrow
      @startrow
         @cell{ BUILDING }
         @cell{ N }
         @cell{ Building name of TestCell location }
      @endrow
      @startrow
         @cell{ FLOOR }
         @cell{ N }
         @cell{ Test floor name of TestCell location }
      @endrow
    @endtable
              
    @par Context
              
    Used to access cached data from TestCellIdentity.xml

    @par Examples
              
    @code
	writer.Write(eid, 0, "CELL_ID", GetCellIdentityField("CELL_ID"));
        StringS cell_name = DatalogBaseUserData::GetCellIdentityField("CELL_NAME");
    @endcode
    */
    static StringS GetCellIdentityField(const StringS &field);

private:
    DatalogBaseUserData(const DatalogBaseUserData &);				// made private so it is not used
    DatalogBaseUserData &operator = (const DatalogBaseUserData &);		// made private so it is not used
};


/** 
@par Description

The DatalogSummaryInfo class is used to collect information from the system software
to the Summary event.
*/
/** @brief Defines "DatalogSummaryInfo" APIs */
class DatalogSummaryInfo : public DatalogBaseUserData 
{
public:
    /**
    @par Synopsis
    
    - DatalogSummaryInfo();
    - DatalogSummaryInfo(do_partial, end_of_wafer_summary);
    - DatalogSummaryInfo(do_partial, end_of_wafer_summary, file_closing_after_summary);
    - DatalogSummaryInfo(cDatalogSummaryInfo);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool do_partial }
         @cell{ I }
         @cell{ do partial summary, or full summary }
      @endrow
      @startrow
         @cell{ bool end_of_wafer_summary }
         @cell{ I }
         @cell{ Summary called from End of Wafer event }
      @endrow
      @startrow
         @cell{ bool file_closing_after_summary }
         @cell{ I }
         @cell{ Should the datalog file get closed after the summary }
      @endrow
    @endtable
    @par Description
              
    Constructor for a summary output.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
DatalogData *LTXC_Datalog::
Summary(const DatalogBaseUserData *udata)
{
	const DatalogSummaryInfo *sdata = dynamic_cast<const DatalogSummaryInfo *>(udata);
	SummaryNeeded = false;
	bool DoFinal = (sdata != NULL) ? (sdata -> GetPartialSummary() ? false : true) : false;
        bool FileClosingAfterSummary = sdata ? sdata->GetFileClosingAfterSummary() : false;
	return new SummaryData(*this, DoFinal, FileClosingAfterSummary);
}    
    @endcode
    */
    DatalogSummaryInfo();
    /** See @ref DatalogSummaryInfo() */
    DatalogSummaryInfo(		bool do_partial,
				bool end_of_wafer);
    /** See @ref DatalogSummaryInfo() */
    DatalogSummaryInfo(		bool do_partial,
				bool end_of_wafer,
                bool file_closing_after_summary);
    /** See @ref DatalogSummaryInfo() */
    DatalogSummaryInfo(const DatalogSummaryInfo &);
    /**
    @par Synopsis
    
    - ~DatalogSummaryInfo();
    
    @par Description
            
    Virtual destructor for the DatalogSummaryInfo class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par See also
    - DatalogSummaryInfo() 

    */
    virtual ~DatalogSummaryInfo();

    /** See @ref DatalogSummaryInfo(). This is the copy constructor.*/
    DatalogSummaryInfo &operator=(const DatalogSummaryInfo &);

    /**
    @par Synopsis
    
    - status GetPartialSummary();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ true if partial summary }
      @endrow
    @endtable
    @par Description
              
    Returns whether the requested summary is partial (counters are not
    changed) or full (counters are cleared).
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    bool DoFinal = (sdata != NULL) ? (sdata -> GetPartialSummary() ? false : true) : false;
    @endcode
    */
    bool GetPartialSummary() const;
    
    /**
    @par Synopsis
    
    - isEndOfWafer = GetEndOfWafer();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
    
    Returns true if Summary is called from the EndOfWafer event. 
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    */
    bool GetEndOfWafer() const;
    
    /**
    @par Synopsis
    
    - status = GetFileClosingAfterSummary()
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
    
    Returns true if the datalog file should be closed after this summary is output.
    Generally this happens for a full lot summary but not usually otherwise.                    

    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    bool FileClosingAfterSummary = sdata ? sdata->GetFileClosingAfterSummary() : false;
    @endcode
    */
    bool GetFileClosingAfterSummary() const;

    bool GetTSRAvailable() const;  /// Depricated method
private:
    bool DoPartial;
    bool EndOfWafer;
    bool FileClosingAfterSummary;
};


/** 
@par DatalogParametric class
The DatalogParametric class is used to collect the data for a single 
Multisite Parametric test, such as from executing DLOG.Value() with
non-array data.

@anchor AboutUnits
@par Parametric Test Unit Strings
For the DatalogParametric classes the data can contain a Unit string which is used
to format the Test and Limit values. The Unit string can be:
- Automatic scaled unit string (I.E. "V", "A", "s", etc.)
- Fixed scale of one unit string composed with "=" (equal sign) prefix (I.E. "=V", "=A", "=s", etc.)
- Fixed scale unit string composed with engineering notation prefix (I.E. "mV", "uA", "nS", etc.)
  The following are the supported engineering notation values and their scale:
     - 'a' - 1e-18
     - 'f' - 1e-15
     - 'p' - 1e-12
     - 'n' - 1e-9
     - 'u' - 1e-6
     - 'm' - 1e-3
     - 'K' - 1e3
     - 'M' - 1e6
     - 'G' - 1e9
     - 'T' - 1e12
     - 'P' - 1e15
     - 'E' - 1e18
*/
/** @brief Defines "DatalogParametric" APIs */
class DatalogParametric : public DatalogBaseUserData 
{
public:
    /** @brief selects which field to get the value of */
    enum Values {
	Test,		///< measured value
	LowLimit,	///< test low limit
	HighLimit	///< test high limit
    };
    /**
    @par Synopsis
    
    - DatalogParametric();
    - DatalogParametric(const DatalogParametric &);
    - DatalogParametric &operator=(const DatalogParametric &);
    
    @par Description
            
    Constructor for the DatalogParametric class.
              
    @par Context
              
    Used as part of the collection of datalog data.

    */
    DatalogParametric();
    /**
    @par Synopsis
    
    - DatalogParametric(pins, test_value, limit_low, limit_high, result, units, comment, test_id);    
    - DatalogParametric(pins, test_value, limit_low, limit_high, result, units, comment, test_id, ls_id);    
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ measured pins }
      @endrow
      @startrow
         @cell{ BasicVar &test_value }
         @cell{ I }
         @cell{ test measurement }
      @endrow
      @startrow
         @cell{ BasicVar &limit_low }
         @cell{ I }
         @cell{ low limit }
      @endrow
      @startrow
         @cell{ BasicVar &limit_high }
         @cell{ I }
         @cell{ high limit }
      @endrow
      @startrow
         @cell{ TMResultM &result }
         @cell{ I }
         @cell{ Pass/fail result }
      @endrow
      @startrow
         @cell{ StringS &units }
         @cell{ I }
         @cell{ Measurement units, see @ref AboutUnits }
      @endrow
      @startrow
         @cell{ StringS &comment }
         @cell{ I }
         @cell{ Test text comment }
      @endrow
      @startrow
         @cell{ UnsignedS &test_id }
         @cell{ I }
         @cell{ Test number }
      @endrow
      @startrow
         @cell{ IntS &limit_struct_id }
         @cell{ I }
         @cell{ LimitStruct ID }
      @endrow
    @endtable
    @par Description
              
    Constructor for the DatalogParametric class. This constructor
	performs the data collection.

    @par Context
              
    Used as part of the collecting of datalog data.

    @par See also
    - ~DatalogParametric() 

    */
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
    /** See @ref DatalogParametric() */
    DatalogParametric(const DatalogParametric &);
    /**
    @par Synopsis
    
    - ~DatalogParametric()
    
    @par Description
    
    Virtual destructor for the DatalogParametric class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    */
    virtual ~DatalogParametric();

    /** See @ref DatalogParametric(), this is the copy constructor. */
    DatalogParametric &operator=(const DatalogParametric &);

    /**
    @par Synopsis
    
    - Pins = GetPins()
    
    @par Description
              
    Returns the list of pins from the datalog data.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetResult() 
    - GetUnits()
    - GetComment() 
    - GetTestID() 
    */
    const PinML &GetPins() const;
    /**
    @par Synopsis
    
    - Result = GetResult();
    
    @par Description
              
    Returns the pass/fail result from the datalog data.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetPins() 
    - GetUnits()
    - GetComment() 
    - GetTestID() 
    */
    const TMResultM &GetResult() const;
    /**
    @par Synopsis
    
    - units = GetUnits();
    
    @par Description
              
    Returns the measurement units from the datalog data.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetResult() 
    - GetPins() 
    - GetComment() 
    - GetTestID()
    - @ref AboutUnits 
    */
    const StringS &GetUnits() const;
    /**
    @par Synopsis
    
    - testText = GetComment();
    
    @par Description
              
    Returns the comment text from the datalog data.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetResult() 
    - GetPins() 
    - GetUnits()
    - GetTestID()
    - @ref AboutUnits 
    */
    const StringS &GetComment() const;
    /**
    @par Synopsis
    
    - testID = GetTestID()
    
    @par Description
              
    Returns the TestID from the datalog data.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetResult() 
    - GetPins() 
    - GetUnits()
    - GetComment() 
    */
    const UnsignedS &GetTestID() const;

    /**
    @par Synopsis
    
    - LSID = GetLimitStructID()
    
    @par Description
              
    Returns the identifier from applicable LimitStruct or UTL_VOID.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetTestID() 
    - GetUnits()
    - GetComment() 
    */
    const IntS &GetLimitStructID() const;
    /**
    @par Synopsis
    
    - myType = GetType()
    
    @par Description
              
    Returns the SV_TYPE of the measured datalog data.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetFloatValue() 
    - GetIntValue() 
    - GetUnsignedValue()
    */
    SV_TYPE GetType() const;						// Will return the SV_TYPE representing the data
    /**
    @par Synopsis
    
    - isValid = Valid(which)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #Values which }
         @cell{ I }
         @cell{ One of #Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool true if valid }
      @endrow
    @endtable
    @par Description
              
    Checks for the validity of the measured value in the datalog data,
    or the upper or lower limit.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ which }
         @cell{ One of:
             - #Test - value to test
             - #LowLimit - low limit value 
             - #HighLimit - high limit value }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ True if valid, false if UTL_VOID }
      @endrow
    @endtable
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par See also
    - GetFloatValue() 
    - GetIntValue() 
    - GetUnsignedValue()
    - GetBaseSData()
    */
    bool Valid(Values which) const;					// Will return true if variable is specified (not equal to UTL_VOID)
    /**
    @par Synopsis
    
    - FloatM myValue = GetFloatValue(which);
    - IntM myValue = GetIntValue(which);
    - UnsignedM myValue = GetUnsignedValue(which);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #Values which }
         @cell{ I }
         @cell{ one of #Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ FloatM\, IntM\, or UnsignedM value }
      @endrow
    @endtable
    @par Description
              
    Gets the measured value, upper limit, or lower limit of the datalog
    data, of the specified type.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ which }
         @cell{ One of:
             - #Test - measured value to test
             - #LowLimit - low limit value 
             - #HighLimit - high limit value }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the corresponding value }
      @endrow
    @endtable
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par See also
    -  Valid(Values which)
    */
    FloatM GetFloatValue(Values which) const;			        // Will return UTL_VOID if Type is not equal to SV_FLOAT
    /** See @ref GetFloatValue() */
    IntM GetIntValue(Values which) const;			        // Will return UTL_VOID if Type is not equal to SV_INT
    /** See @ref GetFloatValue() */
    UnsignedM GetUnsignedValue(Values which) const;		        // Will return UTL_VOID if Type is not equal to SV_UINT
    /**
    @par Synopsis
    
    - myVal = GetBaseSData(which, site);
    - myVal = GetBaseSData(which);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #Values which }
         @cell{ I }
         @cell{ one of #Values }
      @endrow
      @startrow
         @cell{ #SITE site }
         @cell{ I }
         @cell{ which site }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ BasicVar corresponding value }
      @endrow
    @endtable
    @par Description
              
    Gets the measured value, upper limit, or lower limit of the datalog
    data, returned as a BasicVar. Will return UTL_VOID if Config is not
    equal to SV_SCALAR_M.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ which }
         @cell{ One of:
             - #Test - value to test
             - #LowLimit - low limit value 
             - #HighLimit - high limit value }
      @endrow
      @startrow
         @cell{ #SITE site }
         @cell{ which site }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BasicVar form of the selected value }
      @endrow
    @endtable
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    const BasicVar &TV = PData.GetBaseSData(DatalogParametric::Test, site);
    @endcode
    @par See also
    - GetFloatValue() 
    - GetIntValue() 
    - GetUnsignedValue()
    */
    const BasicVar &GetBaseSData(Values which, SITE site) const;	// Will return UTL_VOID if Config is not equal to SV_SCALAR_M
    /** See @ref GetBaseSData() */
    const BasicVar &GetBaseMData(Values which) const;			// Will return UTL_VOID if Config is not equal to SV_SCALAR_M
private:
    struct Impl;
    std::shared_ptr<Impl> dataPtr;
    std::aligned_storage<504,1>::type storage;
};

/** 
@par Description

The DatalogParametricArray class is used to collect the data for 
multiple Multisite Parametric tests, such as from executing
DLOG.Value() with array data.
*/
/** @brief Defines "DatalogParametricArray" APIs */
class DatalogParametricArray : public DatalogBaseUserData 
{
public:
    /** @brief selects which field to get the value of */
    enum Values {
	Test,     ///< test measured value
	LowLimit, ///< test low limit 
	HighLimit ///< test high limit
    };
    /**
    @par Synopsis
    
    - DatalogParametricArray();
    - DatalogParametricArray(const DatalogParametricArray &);
    - DatalogParametricArray &operator=(const DatalogParametricArray &);
    
    @par Description
            
    Constructors for the DatalogParametricArray class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    */
    DatalogParametricArray();
    /**
    @par Synopsis
    
    - DatalogParametricArray(pins, test_value, limit_low, limit_high, result, units, comment, test_id);    
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ pins measured }
      @endrow
      @startrow
         @cell{ BasicVar &test_value }
         @cell{ I }
         @cell{ measured value }
      @endrow
      @startrow
         @cell{ BasicVar &limit_low }
         @cell{ I }
         @cell{ low limit }
      @endrow
      @startrow
         @cell{ BasicVar &limit_high }
         @cell{ I }
         @cell{ high limit }
      @endrow
      @startrow
         @cell{ TMResultM &result }
         @cell{ I }
         @cell{ pass/fail result }
      @endrow
      @startrow
         @cell{ StringS &units }
         @cell{ I }
         @cell{ units string\, see @ref AboutUnits }
      @endrow
      @startrow
         @cell{ StringS &comment }
         @cell{ I }
         @cell{ test text }
      @endrow
      @startrow
         @cell{ UnsignedS &test_id }
         @cell{ I }
         @cell{ test identifier }
      @endrow
      @startrow
         @cell{ IntS &limit_struct_id }
         @cell{ I }
         @cell{ LimitStruct ID }
      @endrow
    @endtable
    @par Description
              
    Constructor for the DatalogParametricArray class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    */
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
    /** See @ref DatalogParametricArray() */
    DatalogParametricArray(const DatalogParametricArray &);
    /**
    @par Synopsis
    
    - ~DatalogParametricArray()
    
    @par Description
    
    Virtual destructor for the DatalogParametricArray class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    */
   virtual ~DatalogParametricArray();

    /** See @ref DatalogParametricArray() */
    DatalogParametricArray &operator=(const DatalogParametricArray &);

    /** See @ref DatalogParametric::GetPins(). */
    const PinML &GetPins() const;
    /**
    @par Synopsis
    
    - Results = GetResults();
    
    @par Description
              
    Returns the pass/fail results from the datalog data.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    @par See also
    - GetPins() 
    - GetUnits()
    - GetComment() 
    - GetTestID() 
    */
    const TMResultM1D &GetResults() const;
    /** See @ref DatalogParametric::GetUnits() */
    const StringS &GetUnits() const;
    /** See @ref DatalogParametric::GetComment() */
    const StringS &GetComment() const;
    /** See @ref DatalogParametric::GetTestID() */
    const UnsignedS &GetTestID() const;
    /** See @ref DatalogParametric::GetLimitStructID() */
    const IntS &GetLimitStructID() const;
    /**
    @par Synopsis
    
    - valueCount = GetNumValues();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #Values which }
         @cell{ I }
         @cell{ One of #Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ int }
      @endrow
    @endtable
    @par Description
              
    Gets the number of values in the array being datalogged.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ which }
         @cell{ One of:
             - #Test - value to test
             - #LowLimit - low limit value 
             - #HighLimit - high limit value }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ number of values }
      @endrow
    @endtable
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
	int nvalues = PData.GetNumValues(DatalogParametricArray::Test);  
    @endcode
    */
    int   GetNumValues(Values which) const;

    /** See @ref DatalogParametric::GetType() */
    SV_TYPE GetType() const;						// Will return the SV_TYPE representing the data
    /** See @ref DatalogParametric::Valid() */
    bool Valid(Values which) const;					// Will return true if variable is specified (not equal to UTL_VOID)
    /** See @ref DatalogParametric::GetFloatValue(). An array is returned. */
    FloatM1D GetFloatValue(Values which) const;			// Will return UTL_VOID if Type is not equal to SV_FLOAT
    /** See @ref DatalogParametric::GetFloatValue(). An array is returned. */
    IntM1D GetIntValue(Values which) const;			// Will return UTL_VOID if Type is not equal to SV_INT
    /** See @ref DatalogParametric::GetFloatValue(). An array is returned. */
    UnsignedM1D GetUnsignedValue(Values which) const;		// Will return UTL_VOID if Type is not equal to SV_UINT
    /**
    @par Synopsis
    
    - myVal = GetBaseS1DData(which, site);
    - myVal = GetBaseS1DData(which);
  
      @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #Values which }
         @cell{ I }
         @cell{ one of #Values }
      @endrow
      @startrow
         @cell{ #SITE site }
         @cell{ I }
         @cell{ which site }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ BasicVar corresponding value }
      @endrow
    @endtable
    @par Description
              
    Gets the measured value, upper limit, or lower limit of the datalog
    data, returned as a BasicVar.  Will return UTL_VOID if Config is
    not equal to SV_ARRAY_M1D.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ which }
         @cell{ One of:
             - #Test - value to test
             - #LowLimit - low limit value 
             - #HighLimit - high limit value }
      @endrow
      @startrow
         @cell{ #SITE site }
         @cell{ which site }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BasicVar form of the selected value }
      @endrow
    @endtable
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    const BasicVar &TV = PData.GetBaseS1DData(DatalogParametricArray::Test, site);
    @endcode
    @par See also
    - GetFloatValue() 
    - GetIntValue() 
    - GetUnsignedValue()
    */
    const BasicVar &GetBaseS1DData(Values which, SITE site) const;	// Will return UTL_VOID if Config is not equal to SV_ARRAY_M1D
    /** See @ref GetBaseS1DData() */
    const BasicVar &GetBaseM1DData(Values which) const;			// Will return UTL_VOID if Config is not equal to SV_ARRAY_M1D
    /**
    @par Synopsis
    
    - StuffSData(Var, which, index, site);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BasicVar &Var }
         @cell{ O }
         @cell{ Gets the value }
      @endrow
      @startrow
         @cell{ #Values which }
         @cell{ I }
         @cell{ One of:
             - #Test - value to test
             - #LowLimit - low limit value 
             - #HighLimit - high limit value }
      @endrow
      @startrow
         @cell{ int index }
         @cell{ I }
         @cell{ index into parametric data array }
      @endrow
       @startrow
         @cell{ #SITE site }
         @cell{ I }
         @cell{ which site of parametric data array }
      @endrow
    @endtable
    @par Description
              
    Sets the BasicVar Var to the array datalog data value or limit,
    indexed by index and site.

    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
	BasicVar BV;
	for (int ii = 0; ii < num_vals; ii++) {
		PData.StuffSData(BV, DatalogParametricArray::Test, ii, site);
    @endcode
    */
    void StuffSData(BasicVar &Var, Values which, int index, SITE site) const;	// Will return UTL_VOID upon any parameter error

private:
    struct Impl;
    std::shared_ptr<Impl> dataPtr;
    std::aligned_storage<504,1>::type storage;
};

// ***************************************************************************** 

/** 
@par Description

DatalogFunctional class collects the data from a Multisite Functional
test result, such as from executing DLOG.Functional(). The pattern
specific information is obtained by calling back the DIGITAL driver
using the GetPatternInfo, GetPatternPinInfo, and GetNumInfoRecs
methods.
*/
/** @brief Defines "DatalogFunctional" APIs */
class DatalogFunctional : public DatalogBaseUserData 
{
public:
    /**
    @par Synopsis
    
    - DatalogFunctional();
    - DatalogFunctional(const DatalogFunctional &);
    - DatalogFunctional &operator=(const DatalogFunctional &);
    
    @par Description
            
    Constructors for the class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    */
    DatalogFunctional();
    /**
    @par Synopsis
    
    - DatalogFunctional(pins, result, comment, test_id);
    - DatalogFunctional(pins, result, comment, test_id, limit_struct_id);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ pins measured }
      @endrow
      @startrow
         @cell{ TMResultM &result }
         @cell{ I }
         @cell{ pass/fail result }
      @endrow
      @startrow
         @cell{ StringS &comment }
         @cell{ I }
         @cell{ test text }
      @endrow
      @startrow
         @cell{ UnsignedS &test_id }
         @cell{ I }
         @cell{ test identifier }
      @endrow
      @startrow
         @cell{ IntS &limit_struct_id }
         @cell{ I }
         @cell{ LimitStruct ID }
      @endrow
    @endtable
    @par Description
              
    Constructor for the class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    */
    DatalogFunctional(	const PinML &pins,
			const TMResultM &result,
			const StringS &comment,
			const UnsignedS &test_id);
    DatalogFunctional(	const PinML &pins,
			const TMResultM &result,
			const StringS &comment,
			const UnsignedS &test_id,
                        const IntS &ls_id);
    /** See @ref DatalogFunctional() */
    DatalogFunctional(const DatalogFunctional &);
    /**
    @par Synopsis
    
    - ~DatalogFunctional();
    
    @par Description
            
    Virtual destructor for the class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.
    */
    virtual ~DatalogFunctional();
    /** See @ref DatalogFunctional() */
    DatalogFunctional &operator=(const DatalogFunctional &);

    /** See @ref DatalogParametric::GetPins() */
    const PinML &GetPins() const;
    /** See @ref DatalogParametric::GetResult() */
    const TMResultM &GetResult() const;
    /** See @ref DatalogParametric::GetComment() */
    const StringS &GetComment() const;
    /** See @ref DatalogParametric::GetTestID() */
    const UnsignedS &GetTestID() const;
    /** See @ref DatalogParametric::GetLimitStructID() */
    const IntS &GetLimitStructID() const;

private:
    struct Impl;
    std::shared_ptr<Impl> dataPtr;
    std::aligned_storage<240,1>::type storage;
};

// ***************************************************************************** 

/** 
@par Description
        
The DatalogText class is used to collect the string data from a text
datalog, such as when DLOG.Text() is executed.
*/
/** @brief Defines "DatalogText" APIs */
class DatalogText : public DatalogBaseUserData 
{
public:
    /**
    @par Synopsis
    
    - DatalogText(text = UTL_VOID, is_debug = false);
    - DatalogText(const DatalogText &);
    - DatalogText &operator=(const DatalogText &);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &text }
         @cell{ I }
         @cell{ Text string to datalog }
      @endrow
      @startrow
         @cell{ bool is_debug }
         @cell{ I }
         @cell{ True if it is debug text. Debug text is issued to the 
                 ASCII datalogger only, and does not produce an STDF DTR.
                 The debug text output is gated by the EnableDebugText 
                 datalog attribute. }
      @endrow
    @endtable
    @par Description
              
    Constructors for the class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.
    */
    DatalogText(const StringS &text = UTL_VOID, bool is_debug = false);
    /** See @ref DatalogText() */
    DatalogText(const DatalogText &);
    /**
    @par Synopsis
    
    - ~DatalogText();
    
    @par Description
            
    Virtual destructor for the class
              
    @par Context
              
    Used as part of the formatting of previously collected data.
    */
    virtual ~DatalogText();

    /** See @ref DatalogText(). This is the copy constructor. */
    DatalogText &operator=(const DatalogText &);

    /**
    @par Synopsis
    
    - testText = GetText();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ StringS of datalogged text }
      @endrow
    @endtable
    @par Description
              
    Gets the datalogged text string.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    output << TData.GetText() << endl;
    @endcode
    */
    const StringS &GetText() const;
    /**
    @par Synopsis
    
    - isDebug = GetIsDebug()
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool True if debug }
      @endrow
    @endtable
    @par Description
              
    Returns true if the string is from DLOG.DebugText, otherwise,
    return false (DLOG.Text).
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
void TextData::
FormatASCII(bool fail_only_mode, std::ostream &output)
{
	if (fail_only_mode == false) {
		if (TData.GetIsDebug() == false) {
			if (GetLastFormatEvent() != DatalogMethod::Text)
                		output << endl;
			output << TData.GetText() << endl;
		}
		else if (GetDebugEnable()) {
			if (GetLastFormatEvent() != DatalogMethod::Text)
                		output << endl;
			output << "DEBUG TEXT: " << TData.GetText() << endl;
		}
	}
}    
    @endcode
    */
    bool GetIsDebug() const;
private:
    bool IsDebug;
    StringS Text;			// User text string
};

// ***************************************************************************** 

/** 
@par Description

The DatalogGeneric class is used to collect an array of variables for a 
generic record, such as when DLOG.Generic() is executed.
*/
/** @brief Defines "DatalogGeneric" APIs */
class DatalogGeneric : public DatalogBaseUserData 
{
public:
    /**
    @par Synopsis
    
    - DatalogGeneric(data = UTL_VOID);
    - DatalogGeneric(const DatalogGeneric &);
    - DatalogGeneric &operator=(const DatalogGeneric &);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ArrayOfBasicVar &data }
         @cell{ I }
         @cell{ Arbitrary generic data to be logged. }
      @endrow
    @endtable
    @par Description
              
    Constructors for the class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
    
    @endcode
    */
    DatalogGeneric(const ArrayOfBasicVar &data = UTL_VOID);
    /** See @ref  DatalogGeneric() */
    DatalogGeneric(const DatalogGeneric &);
    /**
    @par Synopsis
    
    - ~DatalogGeneric();
    
    @par Description
            
    Virtual destructor for the class.
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    */
    virtual ~DatalogGeneric();

    /** See @ref DatalogGeneric(), this is the copy constructor.*/
    DatalogGeneric &operator=(const DatalogGeneric &);

    /**
    @par Synopsis
    
    - data = GetData();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ ArrayOfBasicVar Datalogged data }
      @endrow
    @endtable
    @par Description
              
    Gets the datalog data from and execution of DLOG.Generic().
              
    @par Context
              
    Used as part of the formatting of previously collected data.

    @par Examples
              
    @code
void GenericData::
FormatASCII(bool fail_only_mode, std::ostream &output)
{
	const ArrayOfBasicVar &Arr = GData.GetData();    
    @endcode
    */
    const ArrayOfBasicVar &GetData() const;

private:
    ArrayOfBasicVar Data;		// User generic information, each element can represent any of the SV types
};
/** @} */

// ***************************************************************************** 

/**
@{
@ingroup DatalogDataAPIs
@par Description

The DatalogData class is used to collect and hold datalog information that the user wants to log.
It is the base class for all datalogger Data classes, which in turn are parents to
the per-event collection and formatter classes.        
*/
/** @brief Defines "DatalogData" APIs */
class DatalogData 
{
public:
    /**
    @par Synopsis
    
    - DatalogData();
    
    @par Description
            
    Constructor for the class.
              
    @par Context
              
    Used as part of the collection of runtime datalog data.

    @par Examples
              
    @code
    
    @endcode
    */
    DatalogData();
    /**
    @par Synopsis
    
    - ~DatalogData();
    
    @par Description
            
    Virtual destructor for the class.
              
    @par Context
              
    Used as part of the collection of runtime datalog data.
    */
    virtual ~DatalogData();

    /**
    @par Synopsis
    
    - Format(format, fail_only_mode, output);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char *format }
         @cell{ I }
         @cell{ Name of the format to be used as the output choice
                 as selected by the user in the datalog setup panel. }
      @endrow
      @startrow
         @cell{ bool fail_only_mode }
         @cell{ I }
         @cell{ Whether or not the datalog output is filtered to display only failing tests }
      @endrow
      @startrow
         @cell{ std::ostream &output }
         @cell{ I }
         @cell{ Stream to print the output to. }
      @endrow
    @endtable
    @par Description
    
    The virtual Format API must be implement by the datalog method library for 
    every event supported by the library.
              
    @par Context
              
    Used as part of the formatting of previously collected datalog data.

    @par Examples
              
    @code
void StartOfTestData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
	if (format != NULL) {
		if (format[0] == formats[ASCII_INDEX][0])
			FormatASCII(fail_only_mode, output);
		else if (format[0] == formats[STDFV4_INDEX][0])
			FormatSTDFV4(fail_only_mode, output);
		SetLastFormatEvent();
	}
}    
    @endcode
    */
    virtual void Format(const char *format, bool fail_only_mode, std::ostream &output) = 0;

    /**
    @par Synopsis
    
    - sites = &GetDlogSites();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ Sites }
      @endrow
    @endtable
    @par Description

    Gets the sites of the datalog record.

    @par Context
              
    Used as part of the formatting of previously collected datalog data.

    @par Examples
              
    @code
	Sites fsites = GetDlogSites();
    @endcode
    @par See also
    - GetTestName() 
    - GetBlockName() 
    */
    const Sites &GetDlogSites() const;
    /**
    @par Synopsis
    
    - testName = GetTestName();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ StringS test name }
      @endrow
    @endtable
    @par Description
              
    Gets the test name of the datalog record.
              
    @par Context
              
    Used as part of the formatting of previously collected datalog data.

    @par Examples
              
    @code
    const StringS &TN = GetTestName();
    @endcode
    @par See also
    -  GetDlogSites()
    -  GetBlockName()
    */
    const StringS &GetTestName() const;
    /**
    @par Synopsis
    
    - testBlock = GetBlockName();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ I }
         @cell{ StringS block name }
      @endrow
    @endtable
    @par Description
              
    Gets the name of the test block that was active for this datalog
	record.

    @par Context
              
    Used as part of the formatting of previously collected datalog data.

    @par Examples
              
    @code
    const StringS &BN = GetBlockName();
    @endcode
    @par See also
    - GetDlogSites()
    - GetTestName() 
    */
    const StringS &GetBlockName() const;
    /**
    @par Synopsis
    
    - dlog_time = GetDatalogTime();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ I }
         @cell{ time datalog event was created }
      @endrow
    @endtable
    @par Description
              
    Gets calendar time upon creation of the event.

    @par Context
              
    Used as part of the formatting of previously collected datalog data.
    Other standard methods can be used to obtain UTC time or local time.

    @par Examples
              
    @code
    time_t caltime = GetDatalogTime();
    @endcode
    @par See also
    - GetDlogSites()
    - GetTestName() 
    */
    time_t GetDatalogTime() const;
    /**
    @par Synopsis
    
    - AppendPinNameToTestText(Pins, TestText);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinML &Pins }
         @cell{ I }
         @cell{ StringS block name }
      @endrow
      @startrow
         @cell{ StringS &TestText }
         @cell{ O }
         @cell{ StringS TestText }
      @endrow
    @endtable
    @par Description
              
    Appends "/<pinName>" to the TestText.

    @par Context
              
    Used as part of the formatting of previously collected datalog data.

    @par Examples
              
    @code
    DatalogData::AppendPinNameToTestText(TSRInfo.PinName[ii], test_text);
    @endcode
    @par See also
    - GetTestName() 
    */
    static void AppendPinNameToTestText(const PinML &Pins, StringS &TestText);
    /** See @ref AppendPinNameToTestText() */
    static void AppendPinNameToTestText(const StringS &pin_name, StringS &test_text);
private:
    DatalogData(const DatalogData &);
    DatalogData &operator=(const DatalogData &);

    //! Unison internal data object that does the real work.
    UTLDatalogData *utlData;
};
/** @} */
/** @} */

}

