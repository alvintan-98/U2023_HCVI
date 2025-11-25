/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @file 
/// @brief Defines digital pattern burst related model support objects and associated @ref ModelSupport APIs.
/// @ingroup ModelSupport
///
/// This file contains model support objects for accesing generic object definition related with
/// pattern burst objects and Model Support API providing access to the burst definition.
///
/// class UTLBurstExecSupport - Model support for burst execution model support
///
/// class UTLBurstLoaderSupport - Model support for burst loader model support
///
/// class UTLDigitalDlogSiteCache - Represents a single cycle datalog record
///
/// class UTLDigitalDlogSliceCache - Represents a set of Datalog cycles of single digital slice.
///
/// class UTLDigitalDlogCache - Access class for the DlogCache classes.
///
/// struct UTL_DigitalFailRecord - Represents single failure in UTLDigitalFailsCache.
///
/// class UTLDigitalFailsCache - Support class for simplifying generation of user fails data needed by DIGITAL.CaptureFailCycles() and DIGITAL.CaptureAllCycles() APIs.
///
/// class UTLMTDPatAllocator - General purpose multi-time-domain pattern allocator.

#include "UnisonApplicationDrivers.h"   // To include all unison application driver header files

#include "dev/UTLCommonBurstTypes.h"               // this needs to be here for STAND_ALONE to work
#include "dev/UTLCommonDigitalSupport.h"
#include "dev/UTLCommonPatTypes.h"
#include <vector>
#include <map>
#if !defined(STAND_ALONE)
#endif

// ---------------------------------------------------------------------------

/// @cond DoNotProcess
class UTLDigitalSlice;            // forward reference (declared in UTLCommonDigitalSupport.h)
class UTLDigitalSliceIter;        // forward reference (declared in UTLCommonDigitalSupport.h)
class UTLPatternNamespaceSupport; // forward reference (declared in UTLPatternSupport.h)
class UTLPatternSupport;          // forward reference (declared in UTLPatternSupport.h)
class UTLPatLabelSupport;         // forward reference (declared in UTLPatternSupport.h)
class UTLBurstExecSupport;        // forward reference (declared below)
class UTLBurstLoaderSupport;      // forward reference (declared below)
class UTLGlobalMemMgr;            // forward reference (declared in UTLBurstSupport.cpp)
/// @endcond

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLBurstExecSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// UTLBurstExecSupport class - Class for burst execution model support.
// ---------------------------------------------------------------------------

/// @brief %UTLBurstExecSupport class - Digital Model Support
///
/// The %UTLBurstExecSupport class is used to provide model support for
/// pattern burst execution definition in the physical driver.
///
/// @par Example
/// @code
/// void my_burst_object_task(const int burstExecId)
/// {
///     UTLBurstExecSupport BES(burstExecId);
///     int rows = BES.GetNumRows();
///     for (int ii = 0; ii < rows; ++ii) {
///         UTL_PB_ROW_STATUS_FLAGS ii_flag = BES.GetFlags(ii);
///         ...
///     }
///     ...
/// }
/// @endcode
class UTLBurstExecSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // Burst support: General object construction services
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of digital burst execution support objects.
    /// For normal usage, use the constructor with burst identifiers.
    UTLBurstExecSupport();

    /// Creates new digital burst execution support object given burst identifier.
    /// Burst identifier is used to scope the support operation.
    UTLBurstExecSupport(const unsigned int burstExecId);

    /// Copy constructor
    UTLBurstExecSupport(const UTLBurstExecSupport& ot);

    /// Assignment operator
    UTLBurstExecSupport& operator=(const UTLBurstExecSupport& ot);

    /// Destructor
    ~UTLBurstExecSupport();

    // ---------------------------------------------------------------------------
    // Burst support: General services
    // ---------------------------------------------------------------------------

    /// This method is used to return the parent burst object name.
    /// Returns UTL_VOID for invalid burst object.
    UTL::StringS GetName() const;

    /// This method is used to return the parent PatternSetup object name.
    /// Returns UTL_VOID for invalid burst object.
    UTL::StringS GetParentName() const;

    /// This method is used to return the parent burst object name in \<PatSetupName\>.\<BurstName\> format.
    /// Returns UTL_VOID for invalid burst object.
    UTL::StringS GetFullName() const;

    /// This method return the namespace for the burst object.
    /// Returns invalid UTLPatternNameSpace, for invalid burst object.
    const UTLPatternNamespaceSupport GetPatternNameSpace() const;

    /// This method returns the Burst Loader associated with this Exec object.
    /// Returns invalid UTLBurstLoaderSupport for invalid burst objects.
    const UTLBurstLoaderSupport GetLoader() const;

    /// This method will return the mode that the burst is executing in.
    /// This will return UTL_PB_INVALID if the context is not properly set.
    UTL_PB_BurstMode GetBurstMode() const;

    // ---------------------------------------------------------------------------
    // Burst support: Context services
    // ---------------------------------------------------------------------------

    /// This method return a UTLDigitalSliceIter representing the burst object.
    UTLDigitalSliceIter GetDigitalSliceIter() const;

    /// This method return information about how many digital slices the burst object contains.<br>
    /// Return value is valid (>= 1), for valid multi-time-domain burst object.<br>
    /// Return value is invalid (= 0), for non multi-time-domain or for invalid burst object.
    int GetNumDigitalSlices() const;

    /// This method return the number of domains within the burst object.<br>
    /// Return value = 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = 0, for invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDomains() const;

    /// This method return the domainIdx domain identifier within the burst object.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value = 0, for valid non multi-time-domain burst object.<br>
    /// Return value > 0, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainId(int domainIdx) const;

    /// This method return the domainIdx domain name within the burst object.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    UTL::StringS GetDomainName(int domainIdx) const;

    /// This method return the domain group name of the domainIdx domain within the burst object.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    UTL::StringS GetDomainGroupName(int domainIdx) const;

    /// This method return period ratio for the domainIdx domain within the burst object.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value = 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetPeriodRatio(int domainIdx) const;

    /// This method return domain ratio for the domainIdx domain within the burst object.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value = 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainRatio(int domainIdx) const;

    /// This method return the number of data ratio variation within the domainIdx domain of the burst object.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value >= 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDataRatio(int domainIdx) const;

    /// This method return the data ratio of the dataRatioIdx ratio within the domainIdx domain of the burst object.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx).<br>
    /// Return value >= 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDataRatio(int domainIdx, int dataRatioIdx) const;

    /// This method returns the slice information for the Reference Domain and DataRatio. The reference is calculated
    /// to be the highest DataRatio on the first Domain defined in the PatternSetup. If the Burst is invalid
    /// this method will return Domain 0 and DataRatio 0.
    UTLDigitalSlice GetReferenceSlice() const;
    
    /// This method returns the slice index for the Reference Domain and DataRatio. The reference is calculated
    /// to be the highest DataRatio on the first Domain defined in the PatternSetup. If the Burst is invalid
    /// this method will return negative 1 (-1).
    int GetReferenceSliceIndex() const;

    /// This method returns true if this burst is executing in hardware multisite. This information is also 
    /// available in GetBurstStatus() with the UTL_PB_HAS_HARDWARE_MULTISITE flag.
    bool HasHardwareMultisite() const;

    // ---------------------------------------------------------------------------
    // Burst support: Pin services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

    /// This method return all the Pins of the burst object (includes all domains and all their data ratios).<br>
    /// Return value is valid pins, for valid burst object.<br>
    /// Return value is invalid/empty pins, for invalid burst object.<br>
    /// Note: Not all pins will be valid/installed for the physical driver.
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins() const;

    /// This method return Pins of the given digital slice of the burst object.<br>
    /// Return value is valid pins, for valid digSlice context.<br>
    /// Return value is invalid/empty pins, for invalid digSlice context or for invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    ///       Not all pins will be valid/installed for the physical driver.
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins(const UTLDigitalSlice& digSlice) const;

    /// This method is used to get the scan pins used for the current burst.
    /// The returned scan pins are scoped to the given digital slice.<br>
    /// Note: Not all pins will be valid/installed for the physical driver.
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetScanPins(const UTLDigitalSlice& digSlice) const;

    /// This method is used to get the DSP pins used for the current burst.
    /// The returned DSP pins are scoped to the given digital slice.<br>
    /// Note: Not all pins will be valid/installed for the physical driver.
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetDspPins(const UTLDigitalSlice& digSlice, const UTL_DSP_TYPE dsp_type) const;

#endif // !defined(STAND_ALONE)

    /// This method return the digital slice context of the burst object which contains the given pin.
    /// Returns invalid digital slice, if burst object or pin is invalid.
    UTLDigitalSlice GetPinContext(int pin) const;

    // ---------------------------------------------------------------------------
    // Burst support: Definition services
    // ---------------------------------------------------------------------------

    /// This method return the number of execution rows within the burst definition.
    int GetNumRows() const;

    /// This method is used to return the Pattern support object for the given row.<br>
    /// The valid row value is: 0 <= row < GetNumRows().<br>
    /// Returns invalid Pattern support object, if burst or row identifier is not valid.
    UTLPatternSupport GetPattern(int row) const;

    /// This method is used to return the bit-field flag information (Enter, Exit, Contig, ...) for the given row.<br>
    /// The valid row value is: 0 <= row < GetNumRows().<br>
    /// Returns UTL_PB_ROW_VIRGIN, if burst or row identifier is not valid.
    UTL_PB_ROW_STATUS_FLAGS GetFlags(int row) const;

    /// This method is used to return entry label (if present) for the given row.<br>
    /// Returns invalid label otherwise.<br>
    /// The valid row value is: 0 <= row < GetNumRows().<br>
    /// This method should be used when GetFlags(row) contains UTL_PB_ROW_HAS_ENTRY_LABEL.
    UTLPatLabelSupport GetEntryLabel(int row) const;

    /// This method is used to return exit label (if present) for the given row.<br>
    /// Returns invalid label otherwise.<br>
    /// The valid row value is: 0 <= row < GetNumRows().<br>
    /// This method should be used when GetFlags(row) contains UTL_PB_ROW_HAS_EXIT_LABEL.
    UTLPatLabelSupport GetExitLabel(int row) const;

    // ---------------------------------------------------------------------------
    // Burst support: Execution modifier
    // ---------------------------------------------------------------------------

    /// This method is used to return the reference segment identifier.
    /// Valid only for multi-time-domain bursts.
    /// If reference segment is not defined, it returns the first segment identifier.
    int GetReferenceDomainId() const;

    /// This method is used to return the number of pattern rows to execute.
    int GetNumPatternRow() const;

    /// This method is used to return the burst modifier which identifies the serial pattern row to execute.<br>
    /// The valid return value range is: 0 <= GetPatternRow() < GetNumPatternRow().<br>
    /// Returns -1 to identify entire burst execution.
    int GetPatternRow() const;

    /// This method is used to return the burst modifier which identifies the ignore fail count from starting of the burst.<br>
    /// For the multi-time-domain user defines the ignore fail count with respect to the reference domain.<br>
    /// This method will use the given digital slice context to convert the referenced ignore fail count to it before returning.<br>
    /// Returns zero to identify no ignore count usage.
    int GetIgnoreCount(const UTLDigitalSlice& digSlice) const;          // this should be changed to unsigned int

    /// This method is used to return the burst modifier which identifies the stop on count from starting of the burst.<br>
    /// For the multi-time-domain user defines the stop on count with respect to the reference domain.<br>
    /// This method will use the given digital slice context to convert the referenced stop on count to it before returning.<br>
    /// Returns zero to identify no stop on count usage.
    int GetStopOnCount(const UTLDigitalSlice& digSlice) const;          // this should be changed to unsigned int

    /// This method is used to identify whether the burst is setup to terminate in keep alive pattern or not.<br>
    /// Use GetKeepAlivePattern() to identify the associated keep alive pattern.
    bool HasKeepAliveReference() const;

    /// This method is used to identify the keep alive pattern the burst is setup to terminate in.<br>
    /// Use HasKeepAliveReference() to identify whether the burst is associated with keep alive pattern or not.
    UTLPatternSupport GetKeepAlivePattern() const;

    // ---------------------------------------------------------------------------
    // Burst support: Datalog support
    // ---------------------------------------------------------------------------

    /// This method is used to identify the pattern, vector offset, time and scan bit (if appropriate), given the cycle count from starting of the burst.<br>
    /// Both inputs an output parameters are scoped to the given digital slice.
	bool GetUserInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, UTLPatternSupport& Pat, unsigned int& vec, double& time, int& scanBit, int& scanRegister) const;

    /// This method is used to identify the pattern, vector offset, cycle count, given the time from starting of the burst.<br>
    /// Both inputs an output parameters are scoped to the given digital slice.
    bool GetUserInfo(const UTLDigitalSlice& digSlice, const double time, UTLPatternSupport& Pat, unsigned int& vec, unsigned int& cycle) const;

    /// This method is used to identify the scan bit number, given the cycle count information.<br>
    /// Both inputs an output parameters are scoped to the given digital slice.
    bool GetScanInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, int& scanBit, int& scanRegister) const;

    /// This method returns the information about the expected execution, returns true if data available.<br>
    /// Under multi-time-domain the return value is for the reference segment.
    bool GetFullExecutionInfo(unsigned int& numCycles, UTL::Pattern& pat, unsigned int& vec) const;

    /// This method simulates the pattern execution for the specified digital slice and specified
    /// pattern row (-1 for full burst) and returns the total user cycles and the pattern and offset 
    /// that the execution ends on. The return status will be false if the burst is incomplete or 
    /// if the simulation is non deterministic.
    bool SimulateExecution(const UTLDigitalSlice &digSlice, int pat_row, unsigned int &numCycles, UTL::Pattern& pat, int &vec) const;

    /// This method sets the last burst cycle count for a site (Used by generic Search engine).<br>
    /// For failing burst it should be set to first failing test count.<br>
    /// For passing burst it should be set to final passing test count.<br>
    /// Note: Use GetLastBurstCycleCount() API to get the value.
    void SetLastBurstCycleCount(UTL::SITE site, unsigned int count);

    /// This method returns the last burst cycle count for a site.<br>
    /// For failing burst it returns the first failing test count.<br>
    /// For passing burst it returns the final passing test count.<br>
    /// Note: It returns the value set by SetLastBurstCycleCount() API.
    unsigned int GetLastBurstCycleCount(UTL::SITE site) const;

    // ---------------------------------------------------------------------------
    // Burst support: Other services
    // ---------------------------------------------------------------------------

    /// This method will return the sites that were active when the last pattern execution started.
    const UTL::Sites &GetBurstActiveSites() const;
    
    /// This method is used to return the status flags for the current burst definition.<br>
    /// Example of flags: UTL_PB_HAS_ENTRY_LABEL
    UTL_PB_STATUS_FLAGS GetBurstStatus() const;

    /// This method is used to set the error status for model interface event of pattern burst.<br>
    /// Note: Reset of error flag happens before the model interface property call is made.
    ///       Allowing physical driver to report the error state for the event.
    void SetErrorStatus(UTL_PB_EventType event);

    /// This method returns a transaction count indicating the resolve state of the object. The 
    /// code in the driver should cache this transaction count any time it rebuilds or resolves.
    /// Upon each execution the code in the driver should check to see if the count has changed.
    /// If the count has changed it indicates that the object has changed. If the count is the
    /// the same, the object has not changed. The first count returned will be 1 or greater.
    /// Until the object is in a valid state, the GetBurstStatus will return the UTL_PB_HAS_RESOLVE_ERROR
    /// bit high indicating an error in the object and the transaction count will return zero.
    int GetResolveTransactionCount() const;

    /// This method returns true if the current burst has JSRI or CJSRI micro-instructions. 
    bool HasJSRIUsage() const;
    
    // ---------------------------------------------------------------------------
    // Burst support: Static services
    // ---------------------------------------------------------------------------

    /// This method returns dirty flags for the Burst variables that can change during the
    /// run time execution. These variables are the optional parameters to the DIGITAL driver
    /// statements that start a Pattern execution, the Modifier parameters of the PatternBurst
    /// object, and the KeepAlive Pattern that is set by the DIGITAL driver.
    /// The following dirty flags are contained in the UTL_PB_RTVFlags enumeration:
    /// - UTL_PB_BURST_CHANGE - indicates the Burst has changed since last execution.
    /// - UTL_PB_TASK_CHANGE - indicates the DIGITAL task has changed since last execution.
    /// - UTL_PB_DLOG_CHANGE - indicates the Datalog setup has changed since last execution.
    /// - UTL_PB_IGNCNT_CHANGE - indicates the resolved Ignore count has changed since last execution.
    /// - UTL_PB_STPCNT_CHANGE - indicates the PatternBurst Stop count has changed since last execution.
    /// - UTL_PB_PATROW_CHANGE - indicates that PatternBurst single pattern row has changed since last execution.
    /// - UTL_PB_KAP_CHANGE - indicates the active KeepAlive Pattern has changed since last execution.
    /// - UTL_PB_CAPT_FF_CHANGE - indicates the Capture-First-Fail flag has changed since last execution.
    ///
    ///
    /// If the exact same burst is run twice in a row none of these flags will be the same on the second
    /// execution. A high on a bit indicates it has changed, a low indicates the parameter is the same.
    /// @par Example
    /// @code
    /// UTL_PB_RTVFlags dirty_flags = exec.GetRTVFlags();
    /// if (dirty_flags & UTL_PB_DLOG_CHANGE) { // datalog collection has changed
    ///    int num_fails = exec.GetActiveDatalogSize();
    ///    if (num_fails > 0) {                 // setup datalog collection
    ///        DIGITAL_COLLECT_MODE dlog_mode = exec.GetActiveDatalogMode();
    ///        ...
    ///    }
    ///    else {                               // disable datalog collection
    ///        ...
    ///    }
    /// }
    /// @endcode
    static UTL_PB_RTVFlags GetRTVFlags();

    /// This method returns the active or currently running Burst identifier. The identifier
    /// can be used to create a UTLBurstExecSupport instance or used to numerically tag and
    /// store data associated with the Burst. If there is not a valid burst active this method
    /// will return UTLBaseWrapper::InvalidID.
    ///
    /// @code
    /// UTLBurstExecSupport exec(UTLBurstExecSupport::GetActiveBurstId());
    /// if (exec.Valid()) {
    ///     ...
    /// }
    /// @endcode
    static unsigned int GetActiveBurstId();

    /// This method returns the method task number assigned by the DIGITAL driver upon execution. This
    /// number is implemented as an integer so new tasks can be added over time. Presently the following
    /// tasks are used:
    /// - 0 - StartPattern
    /// - 1 - ExecutePattern
    /// - 2 - TestPattern
    /// - 3 - CaptureFails
    /// - 4 - CaptureAll<br>
    /// If no task is currently active this method will return negative 1 (-1).
    static int GetActiveTask();

    /// This method returns the datalog collection mode currently being used. This setting is composed
    /// by the global datalog setting and the optional parameters to the StartPattern or TestPattern.
    /// - DIGITAL_COLLECT_PATTERN - collect only Pattern level information
    /// - DIGITAL_COLLECT_PIN_FAILS - collect Pattern and pin failing information
    /// - DIGITAL_COLLECT_ALL_PINS - collect Pattern and all Pin information
    static UTL::DIGITAL_COLLECT_MODE GetActiveDatalogMode();

    /// This method returns the number of failures to collect for datalog or for the end user. The
    /// number is the larger of the global datalog setting and the optional parameter to the StartPattern
    /// and TestPattern methods. If this value returns zero the datalog is disabled.
    static int GetActiveDatalogSize();

    /// This method returns true if all active sites of the JSRI label ID have the same value.
    /// It returns true if the JSRI address has not been set.
    static bool IsSingleValueJSRI();

    /// This method is used to get non per-site JSRI label. (used when IsSingleValueJSRI() == true)
    /// It returns the empty string ("") if the address has not been set.
    static UTL::StringS GetJSRILabel();

    /// This method is used to get per-site JSRI label. (used when IsSingleValueJSRI() == false)
    /// It returns the empty string ("") if the address has not been set.
    static UTL::StringS GetJSRILabel(UTL::SITE site);

    /// This method is used to get non per-site JSRI label ID (used when IsSingleValueJSRI() == true)
    /// It returns -1 if the address has not been set.
    static UTL::IntS GetJSRILabelId();

    /// This method is used to get per-site JSRI label ID (used when IsSingleValueJSRI() == false)
    /// It returns -1 if the address has not been set.
    static UTL::IntS GetJSRILabelId(UTL::SITE site);

    /// @cond DoNotProcess

    // Make the specified PatternBurst object the active burst, executed and update it as needed. Will
    // return the full Identifier of the burst upon success. Will return UTLBaseWrapper::InvalidID upon an error.
    static unsigned int ActivateBurst(const UTL::StringS& BurstName, const UTL::StringS& MethodName, int task, bool dlog_enable = false);
    static unsigned int ActivateBurst(const UTL::StringS& BurstName, const UTL::StringS& MethodName, int task, bool dlog_enable,
                unsigned int ignore_count, UTL::DIGITAL_COLLECT_MODE dlog_mode, int dlog_size);
    // Validates the specified PatternBurst object for the active context. Will
    // return the Identifier of the burst upon success. Will return UTLBaseWrapper::InvalidID upon an error.
    static unsigned int ValidateBurst(const UTL::StringS& BurstName, const UTL::StringS& MethodName);

    // Used to report Keep Alive Pattern (KAP) context.
    static unsigned int SetActiveKAP(const UTL::Pattern &pattern);

    // will return the current active KeepAlive pattern
    static UTL::Pattern GetActiveKAP();

    // Validates the specified Pattern for the active context
    static bool ValidatePattern(const UTL::StringS& PatName, const UTL::StringS& MethodName, int& PatternId);

    // Set/Get flag to force collecting the first failing cycle per site, regardless of whether datalogging
    // or data collection is enabled for a burst.  This applies to TestPattern, StartPattern, and ExecutePattern.
    // It is set by PlotTool to collect the first failing cycle per site for each location in the plot.
    static void SetCaptFirstFailCycle(bool flag);
    static bool GetCaptFirstFailCycle();

    // This method is used to set the JSRI address and label ID
    static void SetJSRIAddressAndLabelId(const UTL::StringM& Label, const UTL::IntM &labelIdM);

    // This method is used to get the multisite JSRI address. 
    // It returns the empty string ("") if the address has not been set.
    static UTL::StringM GetJSRIAddress();

    static unsigned int CalculateBurst(const UTL::StringS &Name, const UTL::StringS &MethodName, int task, bool enable_dlog);
    static unsigned int CalculateBurst(const UTL::StringS &Name, const UTL::StringS &MethodName, int task, bool enable_dlog, const UTL::DigitalBurstModes& Modes);
    static void ValidateAndActivateStartedDspControlRefs(unsigned int &burstId, UTL_ReferenceType type);
    static void ValidateConnectedSyncRef(const UTL::StringS &Name, int task, unsigned int &burstId);
    /// @endcond
};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLBurstLoaderSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTL_BL_EventType enum - Event/Task types used by Pattern burst loader model object
//
// Updates to this enum require a corresponding update to taskStrings in UTL_BurstLoader.cpp
//
// ---------------------------------------------------------------------------
/// Pattern burst loader events in model object used by @ref UTLBurstLoaderSupport model support object API
enum UTL_BL_EventType {
    UTL_BL_CONFIG,                        ///< Event type to notify parent of your configuration requirements
    UTL_BL_EVALUATE,                      ///< Pattern loader Evaluate task
    UTL_BL_ALLOCATE,                      ///< Pattern loader Allocate task
    UTL_BL_START_PATTERN_LOAD,            ///< Start of Pattern load task (for tester specific house-keeping)
    UTL_BL_END_PATTERN_LOAD,              ///< End of Pattern load task (for tester specific house-keeping)
    UTL_BL_DEALLOC_PID,                   ///< Deallocate of generic pattern identifier
    UTL_BL_DEALLOC_PMID,                  ///< Deallocate of generic contingous pattern block identifier
    UTL_BL_DEBUG_DUMP,                    ///< Pattern loader object dump for debug purpose
    UTL_BL_QUERY_CONTIG,                  ///< Query whether a pattern requires contiguous loading for multi-pattern burst definition
    UTL_BL_SUBMIT_PATTERN_INFO,           ///< Task to submit pattern information for the tester resource report
    UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY,   ///< Task to submit pattern type summary for the tester resource report
    UTL_BL_SUBMIT_PATTERN_RES_SUMMARY,    ///< Task to submit pattern resource summary for the tester resource report
    UTL_BL_SUBMIT_BURST_TYPE_SUMMARY,     ///< Task to submit burst type summary for the tester resource report
    UTL_BL_SUBMIT_BURST_RES_SUMMARY,      ///< Task to submit burst resource summary for the tester resource report
    UTL_BL_SUBMIT_FREE_USAGE_INFO,        ///< Task to submit free usage information for the tester resource report
    UTL_BL_SUBMIT_SERDES_BURST_INFO,      ///< Task to submit Serdes burst information for the tester resource report
    UTL_BL_SUBMIT_SERDES_BURST_SUMMARY,   ///< Task to submit Serdes burst summary information for the tester resource report
};


// ---------------------------------------------------------------------------
/// Pattern burst loader errors in model object used by @ref UTLBurstLoaderSupport model support object API
enum UTL_BL_ErrorStatus {
    UTL_BL_ERROR_EVALUATE,           ///< Error detected during burst evaluate
    UTL_BL_ERROR_ALLOCATE,           ///< Error detected during burst allocate
    UTL_BL_ERROR_ALLOCATE_CONTIG,    ///< Error detected during burst allocate contiguous
    UTL_BL_ERROR_DEALLOCATE_CONTIG,  ///< Error detected during burst deallocate contiguous
    UTL_BL_ERROR_ALLOCATE_PAT,       ///< Error detected during burst allocate pattern
    UTL_BL_ERROR_CHECK_LICENSE       ///< Error detected during burst license check
};

// ---------------------------------------------------------------------------

/// Pattern burst loader status flags in model object used by @ref UTLBurstLoaderSupport model support object API
enum UTL_BL_STATUS_FLAGS {
    UTL_BL_HAS_EVALUATE_ERROR     = 0x00000001,   ///< Error detected during burst loader evaluate
    UTL_BL_HAS_ALLOCATION_ERROR   = 0x00000002    ///< Error detected during burst loader allocation
};

// ---------------------------------------------------------------------------
// UTLBurstLoaderSupport class - Class for burst loader model support.
// ---------------------------------------------------------------------------

/// @brief %UTLBurstLoaderSupport class - Digital Model Support
///
/// The %UTLBurstLoaderSupport class is used to provide model support for
/// pattern burst loader in the physical driver.
///
/// @par Example
/// @code
/// void my_burst_object_task(const int burstLdrId)
/// {
///     UTLBurstLoaderSupport BLS (burstLdrId);
///     int numPats = BLS.GetNumPatterns();
///     for (int ii = 0; ii < numPats; ++ii) {
///         UTLPatternSupport ii_Pat = BLS.GetPattern(ii);
///         ...
///     }
/// }
/// @endcode
class UTLBurstLoaderSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // Burst loader support: General object construction services
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of digital burst loader support objects.
    /// For normal usage, use the constructor with burst identifiers.
    UTLBurstLoaderSupport();

    /// Creates new digital burst loader support object given burst identifier.
    /// Burst identifier is used to scope the support operation.
    UTLBurstLoaderSupport(const unsigned int burstLdrId);

    /// Copy constructor
    UTLBurstLoaderSupport(const UTLBurstLoaderSupport& ot);

    /// Assignment operator
    UTLBurstLoaderSupport& operator=(const UTLBurstLoaderSupport& ot);

    /// Destructor
    ~UTLBurstLoaderSupport();

    // ---------------------------------------------------------------------------
    // Burst loader support: General services
    // ---------------------------------------------------------------------------

    /// This method is used to return the parent burst object name.
    /// Returns UTL_VOID for invalid burst object.
    UTL::StringS GetName() const;

    /// This method is used to return the parent PatternSetup object name.
    /// Returns UTL_VOID for invalid burst object.
    UTL::StringS GetParentName() const;

    /// This method is used to return the parent burst object name in \<PatSetupName\>.\<BurstName\> format.
    /// Returns UTL_VOID for invalid burst object.
    UTL::StringS GetFullName() const;

    /// This method return the namespace for the parent burst object.
    /// Returns invalid UTLPatternNameSpace, for invalid burst object.
    const UTLPatternNamespaceSupport GetPatternNameSpace() const;

    // ---------------------------------------------------------------------------
    // Burst loader support: Context services
    // ---------------------------------------------------------------------------

    /// This method return a UTLDigitalSliceIter representing the burst object.
    UTLDigitalSliceIter GetDigitalSliceIter() const;

    /// This method return information about how many digital slices the burst loader object contains.<br>
    /// Return value is valid (>= 1), for valid multi-time-domain burst loader object.<br>
    /// Return value is invalid (= 0), for non multi-time-domain or for invalid burst loader object.
    int GetNumDigitalSlices() const;

    /// This method return the number of domains within the burst object.<br>
    /// Return value = 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = 0, for invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDomains() const;

    /// This method return the domainIdx domain identifier within the burst object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value = 0, for valid non multi-time-domain burst object.<br>
    /// Return value > 0, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainId(int domainIdx) const;

    /// This method return the domainIdx domain name within the burst object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().
    /// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    UTL::StringS GetDomainName(int domainIdx) const;

    /// This method return the domain group name of the domainIdx domain within the burst object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    UTL::StringS GetDomainGroupName(int domainIdx) const;

    /// This method return period ratio for the domainIdx domain within the burst object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value = 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetPeriodRatio(int domainIdx) const;

    /// This method return domain ratio for the domainIdx domain within the burst object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value = 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainRatio(int domainIdx) const;

    /// This method return the number of data ratio variation within the domainIdx domain of the burst object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// Return value >= 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDataRatio(int domainIdx) const;

    /// This method return the data ratio of the dataRatioIdx ratio within the domainIdx domain of the burst object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains().<br>
    /// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx).<br>
    /// Return value >= 1, for valid non multi-time-domain burst object.<br>
    /// Return value >= 1, for valid multi-time-domain burst object.<br>
    /// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDataRatio(int domainIdx, int dataRatioIdx) const;

    // ---------------------------------------------------------------------------
    // Burst support: Pin services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

    /// This method return all the Pins of the burst object (includes all domains and all their data ratios).<br>
    /// Return value is valid pins, for valid burst object.<br>
    /// Return value is invalid/empty pins, for invalid burst object.<br>
    /// Note: Not all pins will be valid/installed for the physical driver.
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins() const;

    /// This method return Pins of the given digital slice of the burst object.<br>
    /// Return value is valid pins, for valid digSlice context.<br>
    /// Return value is invalid/empty pins, for invalid digSlice context or for invalid burst object.<br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    ///       Not all pins will be valid/installed for the physical driver.
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins(const UTLDigitalSlice& digSlice) const;

    /// This method is used to get the scan pins used for the current burst.<br>
    /// The returned scan pins are scoped to the given digital slice.<br>
    /// Note: Not all pins will be valid/installed for the physical driver.
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetScanPins(const UTLDigitalSlice& digSlice) const;

    /// Returns a list of the scan gcellids that are used by the specified scan pin for the specified slice. This list is used by
    /// ScanResolve to determine if the aliases are being used for input or output data. This is needed to
    /// see if the data for input and output only pins can be merged.
        void GetScanGcellIds(const UTLDigitalSlice &digitalSlice, int scan_pgid, std::vector<int>& gcellids) const;

#endif //  !defined(STAND_ALONE)

    /// This method return the digital slice context of the burst object which contains the given pin.
    /// Returns invalid digital slice, if burst support object or pin is invalid.
    UTLDigitalSlice GetPinContext(int pin) const;

    // ---------------------------------------------------------------------------
    // Burst loader support: Definition services
    // ---------------------------------------------------------------------------

    /// This method return the number of pattern to load for the burst definition.
    int GetNumPatterns() const;

    /// This method is used to return the index Pattern support object to load.<br>
    /// The valid index value is: 0 <= index < GetNumPatterns().<br>
    /// Returns invalid Pattern support object, if burst or index identifier is not valid.
    UTLPatternSupport GetPattern(int index) const;

    /// This method is used to return the status flags for the burst definition.<br>
    /// Example of flag: UTL_PB_HAS_PER_SITE_EXECUTE
    UTL_PB_STATUS_FLAGS GetBurstStatus() const;

    /// Vector of PatternId/SyncReferenceId pair.
    typedef std::pair<int, int> PatSyncRefIdPair;

    /// This method returns a vector of PatternId/SyncReferenceId pairs used by the burst definition.
    std::vector< PatSyncRefIdPair > GetSyncReferences () const;

    /// This method returns a vector of DSPControlRefNames used by the burst definition.
    const std::vector<UTL::StringS> &GetDSPControlRefNames(UTL_ReferenceType type) const;
  
    /// This method returns a vector of DSPControlRefPins used by the burst definition.
    const std::vector<UTL::PinML> &GetDSPControlRefPins(UTL_ReferenceType type) const;
    
    // ---------------------------------------------------------------------------
    // Burst loader support: Other services
    // ---------------------------------------------------------------------------

    /// This method is used to return the status flags for the current burst loader definition.<br>
    /// Example of flags: UTL_BL_HAS_EVALUATE_ERROR
    UTL_BL_STATUS_FLAGS GetBurstLoaderStatus() const;

    /// This method is used to set the error status for the model interface burst loader.
    /// Note: Reset of error flag happens before the model interface property call is made
    ///       allowing the physical driver to report the error state.
    void SetErrorStatus(UTL_BL_ErrorStatus error);

    /// @brief Enumeration for UTLPatternTypeSummaryStruct and UTLPatternBurstTypeSummaryStruct sort order
    enum UTLPatternTypeSummaryOrder {
        UTL_PatTypeOrder_Logic,  ///< Logic type of pattern
        UTL_PatTypeOrder_Kap,    ///< Kap type of pattern
        UTL_PatTypeOrder_USeq,   ///< Microsequencer type of pattern
        UTL_PatTypeOrder_Scan    ///< Scan type of pattern (both Broadside and Scan vectors)
    };

    /// @brief Struct for submitting pattern information using SubmitPatternInfo() API of @ref UTLBurstLoaderSupport model support object
    struct UTLPatternInfoStruct {
        unsigned int    BurstLoaderId;   ///< LoaderId to report pattern information
        UTLDigitalSlice Slice;           ///< DomainId, DataRato information
        std::string     DigitalType;     ///< Digital Type information
        std::string     PatternType;     ///< Pattern Type (Logic, Scan, Kap, USeq)
        uint64_t        UserVectorCount; ///< User vector count information
        uint64_t        NumLocations;    ///< Number of resource locations consumed
        std::string     Comments;        ///< Instrument pattern specific comment
        unsigned int    SortOrder;       ///< Sort order for unique key combination
    };

    /// @brief Struct for submitting pattern type summary information using SubmitPatternTypeSummary() API of @ref UTLBurstLoaderSupport model support object
    struct UTLPatternTypeSummaryStruct {
        UTLDigitalSlice Slice;           ///< DomainId, DataRato information
        std::string     DigitalType;     ///< Digital Type information
        std::string     PatternType;     ///< Pattern Type (Logic, Scan, Kap, USeq)
        uint64_t        UserVectorCount; ///< User vector count information
        uint64_t        NumLocations;    ///< Number of resource locations consumed
        std::string     Comments;        ///< Instrument pattern specific comment
        UTLPatternTypeSummaryOrder SortOrder; ///< Sort order for unique key combination
    };

    /// @brief Struct for submitting pattern resource summary information using SubmitPatternResourceSummary() API of @ref UTLBurstLoaderSupport model support object
    struct UTLPatternResourceSummaryStruct {
        UTLDigitalSlice Slice;           ///< DomainId, DataRato information
        std::string     DigitalType;     ///< Digital Type information
        uint64_t        NumLocations;    ///< Number of resource locations consumed
        std::string     Comments;        ///< Instrument pattern specific comment
        unsigned int    SortOrder;       ///< Sort order for unique key combination
    };

    /// @brief Struct for submitting pattern burst type summary information using SubmitPatternBurstTypeSummary() API of @ref UTLBurstLoaderSupport model support object
    struct UTLPatternBurstTypeSummaryStruct {
        UTLDigitalSlice Slice;           ///< DomainId, DataRato information
        std::string     DigitalType;     ///< Digital Type information
        std::string     PatternType;     ///< Pattern Type (Logic, Scan, Kap, USeq)
        uint64_t        UserVectorCount; ///< User vector count information
        uint64_t        NumLocations;    ///< Number of resource locations consumed
        std::string     Comments;        ///< Instrument burst specific comment
        UTLPatternTypeSummaryOrder SortOrder; ///< Sort order for unique key combination
    };

    /// @brief Struct for submitting pattern burst resource summary information using SubmitPatternBurstResourceSummary() API of @ref UTLBurstLoaderSupport model support object
    struct UTLPatternBurstResourceSummaryStruct {
        UTLDigitalSlice Slice;           ///< DomainId, DataRato information
        std::string     DigitalType;     ///< Digital Type information
        uint64_t        NumLocations;    ///< Number of resource locations consumed
        std::string     Comments;        ///< Instrument burst specific comment
        unsigned int    SortOrder;       ///< Sort order for unique key combination
    };

    /// @brief Struct for submitting pattern free information using SubmitPatternFreeInfo() API of @ref UTLBurstLoaderSupport model support object
    struct UTLPatternFreeInfoStruct {
        UTLDigitalSlice Slice;           ///< DomainId, DataRato information
        std::string     DigitalType;     ///< Digital Type information
        std::string     PatternType;     ///< Pattern Type (Logic, Scan, Kap, USeq)
        uint64_t        UserVectorCount; ///< Available user vector count information
        uint64_t        NumLocations;    ///< Available number of resource locations
        std::string     Comments;        ///< Instrument specific comment
        unsigned int    SortOrder;       ///< Sort order for unique key combination
    };

    /// @brief Struct for submitting serdes burst informationo using SubmitSerdesBurstInfo() API of @ref UTLBurstLoaderSupport model support object
    struct  UTLSerdesBurstStruct {
        std::string     WaveformName;    ///< Waveform Name in the Serdes Sequence
        std::string     Instrument;      ///< Instrument Name
        uint64_t        SymbolSize     ; ///< Symbol Size
        uint64_t        NumBits;         ///< Number of bits used by the Waveform
        std::string     Comments;        ///< Instrument specific comment
        unsigned int    SortOrder;       ///< Sort order for unique key combination
    };


    /// Use this method to submit instrument specific pattern information for the tester resource report
    void SubmitPatternInfo(const UTLPatternInfoStruct&);

    /// Use this method to submit instrument specific serdes burst information for the tester resource report
    void SubmitSerdesBurstInfo(const UTLSerdesBurstStruct&);

    /// Use this method to submit instrument specific serdes burst summary information for the tester resource report
    void SubmitSerdesBurstSummary(const UTLSerdesBurstStruct&);

    /// Use this method to submit instrument specific pattern type summaries for the tester resource report
    static void SubmitPatternTypeSummary(const UTLPatternTypeSummaryStruct&);

    /// Use this method to submit instrument specific pattern resource summaries for the tester resource report
    static void SubmitPatternResourceSummary(const UTLPatternResourceSummaryStruct&);

    /// Use this method to submit instrument specific burst type summaries for the tester resource report
    void SubmitPatternBurstTypeSummary(const UTLPatternBurstTypeSummaryStruct&);

    /// Use this method to submit instrument specific burst resource summaries for the tester resource report
    void SubmitPatternBurstResourceSummary(const UTLPatternBurstResourceSummaryStruct&);

    /// Use this method to submit instrument specific pattern free memory information for the tester resource report
    void SubmitPatternFreeInfo(const UTLPatternFreeInfoStruct&);
};

// *****************************************************************************
// The following is a cache that is used to report datalog information that is
// collected by the digital patterns. The Physical digital driver receives two
// parameters from the generic driver that indicates collection mode (CollectMode)
// and max number of fail cycles (CollectSize) to collect. The digital driver is
// responsible for collecting this information for failing sites up to the size.
// If the mode and size are valid the driver should collect the pattern information
// for the end of the pattern burst and report a single entry. The cache is designed
// to grow with reported information and does not require information to be reported
// in any specific order. It is expected that each pattern burst no matter the type
// will initialize the cache using the Initialize method.

// @cond INTERNAL
class UTLDigitalDlogSliceCache; // forward reference

class UTLDigitalDlogMTDCache {
public:
    UTLDigitalDlogMTDCache();
    UTLDigitalDlogMTDCache(const UTLDigitalDlogMTDCache &);
    ~UTLDigitalDlogMTDCache();

    UTLDigitalDlogMTDCache &operator=(const UTLDigitalDlogMTDCache &);

    void Resize(int num_slices);
    void SetValues(int slice_index, unsigned int cycle, unsigned int vec, unsigned int source, int hdr_pgid = -1);
    const std::vector<unsigned int> &GetCycleCount() const;
    const std::vector<unsigned int> &GetVectorOffset() const;
    const std::vector<unsigned int> &GetSourceOffset() const;
    const std::vector<int> &GetHdrPgids() const;
private:
    std::vector<unsigned int> CycleCount;
    std::vector<unsigned int> VecOffset;
    std::vector<unsigned int> SourceOffset;
    std::vector<int> HdrPgids;
};
// @endcond

/// The %UTLDigitalDlogSiteCache site class represents a single cycle datalog record.
/// When the driver is stuffing the record, this will represent a single cycle for
/// the pins within a site of the Slice (fractional section) within the Physical
/// Digital driver. When the results are put together, this will represent a single
/// cycle at the Datalog level (synchronous Slices will be combined, Async slices
/// will be treated as independent records).
class UTLDigitalDlogSiteCache {
public:
    /// Default constructor.
    /// For normal usage, get instance of UTLDigitalDlogSiteCache using GetSiteRecord() API of @ref UTLDigitalDlogSliceCache datalog object.
    UTLDigitalDlogSiteCache();
    /// Copy constructor
    UTLDigitalDlogSiteCache(const UTLDigitalDlogSiteCache &);
    /// Destructor
    ~UTLDigitalDlogSiteCache();
    /// Assignment operator
    UTLDigitalDlogSiteCache &operator =(const UTLDigitalDlogSiteCache &);

    // accessors
    /// Returns true if the SetPatternInfo() API method was called after initialization, false otherwise
    bool Valid() const; 
    /// Returns pins part of the datalog record
    const UTL::PinML &GetPins() const;
    /// Returns Site of the datalog record
    UTL::SITE GetSite() const;
    /// Datalog record number
    int GetRecNum() const;
    // Will process SourceFile/SourceLine, will reset PinStatus and DlogChar, and
    // will reset ScanReg/ScanBit fields.
    /// Set pattern pass / fail datalog information using Cycle count, Pattern object, Source pattern vector location
        void SetPatternInfo(bool is_passing, unsigned int cycle, const UTL::Pattern &pat, unsigned int source_vec, int dataRatio);
    // This version does not have to query for source verctor and source line... they are pssed in.
    /// Set pattern pass / fail datalog information using Cycle count, Pattern object, Source pattern vector location, Source pattern line location
            void SetPatternInfo(bool is_passing, unsigned int cycle, const UTL::Pattern &pat, unsigned int source_vec, unsigned int source_line, int dataRatio);
    /// Set pattern pass / fail datalog information using Cycle count, Pattern object, Source pattern vector location, Source pattern file / line location
    void SetPatternInfo(bool is_passing, unsigned int cycle, const UTL::Pattern &pat, unsigned int source_vec, UTL::StringS sourceFile, unsigned int source_line, int dataRatio);
    /// Set pattern datalog scan vector / bit information
    void SetScanInfo(int scan_reg, int scan_bit);
	// For SetPinFail and SetPinStatus use the value returned from utl_PinSRec::GetPgid()
    /// Set pin fail status and datalog character. Use to submit failing pins only. Passes will be defaulted to a period indicating non compare pin.
    void SetPinFail(int pgid, char dlog_character); 
    /// Set pin fail status and datalog character. Use to submit failing pins only. Passes will be defaulted to a period indicating non compare pin.
    void SetPinStatus(int pgid, bool status, char dlog_character);
// @cond INTERNAL
private:
    bool ValidRec;
    bool IsPassing;
    UTL::SITE Site;
    int RecNum;
    UTL::PinML Pins;
    int HdrPgid;
    unsigned int CycleCount;
    UTL::Pattern PatternObj;
    unsigned int VecOffset;
    UTL::StringS SourceFile;
    unsigned int SourceLine;
    int ScanReg;
    int ScanBit;
    int NumPins;
    UTL::BoolS1D PinStatus;
    std::string DatalogChar;
    UTLDigitalDlogSliceCache *Parent;

    void Initialize(UTL::SITE site, int rec_num, const UTL::PinML &pins, UTLDigitalDlogSliceCache *parent);
    void FullCopy(const UTLDigitalDlogSiteCache &);
    void Merge(const std::vector<UTLDigitalDlogSiteCache *> &types);
    void MergeMTD(const std::vector<UTLDigitalDlogSiteCache *> &slice_data, const std::vector<std::vector<int> > &pin_lookup);
    friend class UTLDigitalDlogSliceCache;
    friend class UTLDigitalDlogCache;
    friend class UTL::UTL_DIGITAL;
// @endcond
};

/// The %UTLDigitalDlogSliceCache cache represents a set of Datalog cycles. Typically there will be a single
/// record for passing Bursts and up to the specified CollectSize number of records for failing Bursts. When
/// the driver is stuffing this class it will represent a single Slice (fractional section) for the Physical
/// driver that allocated it from the UTLDigitalDlogCache parent. For the result this will represent the set
/// of unique Datalog records. The site breakout is below this class.
class UTLDigitalDlogSliceCache {
public:
    /// Default constructor.
    /// For normal usage, get instance of UTLDigitalDlogSliceCache using GetDriverCache() API of @ref UTLDigitalDlogCache datalog object.
    UTLDigitalDlogSliceCache(int hw_type, const UTLDigitalSlice &slice);
    /// Destructor
    ~UTLDigitalDlogSliceCache();
    /// Initialize the cache. All the information will be inferred from the Burst RunTime Cache. This needs to be
    /// called even when the Datalog is disabled so the cache gets properly cleared.
    void Initialize(bool is_result_cache = false);
    /// Returns false if no records have been submitted or if cache was initilized for no collection.
    bool Valid() const;
    // accessors to global information
    /// Returns maximum number of datalog records collected. Set by run-time datalog collection setup.
    int GetMaxRecords() const;
    /// Active PatternSetup object in context.
    const UTL::PatternSetup GetPatternSetup() const;
    /// Active PatternBurst object in context (valid only for PatternBurst execution context).
    const UTL::PatternBurst GetPatternBurst() const;
    /// Active Pattern/Burst object name (valid for Pattern, Label and PatternBurst execution context).
    const UTL::StringS GetPatternBurstString() const;
    /// Active Pattern/Burst object pins for datalog.
    const UTL::PinML GetPatternPins() const;
    /// Active datalog collection mode setting. Programmed by run-time datalog setup.
    const UTL::DIGITAL_COLLECT_MODE GetCollectMode() const;
    /// Multisite result of the datalog cache based on posted fails.
    const UTL::TMResultM GetResult() const;
    /// Access the site record at specified location. Site must be within LoadedSites and rec_number
    /// must be greater or equal to zero and less than or equal to the GetMaxRecords field or a NULL
    /// will be returned. NULL will also be returned if collection was not enabled.
    UTLDigitalDlogSiteCache *GetSiteRecord(UTL::SITE site, int rec_number);
    /// Returns the hardware type associated with current datalog cache.
    int GetHardwareType() const;
    /// Returns the digital slice @ref UTLDigitalSlice associated with current datalog cache.
    const UTLDigitalSlice &GetSlice() const;
    /// API to set the per-site datalog overflow detection flag.
    /// The overflow flag should be set, if there are more functional fails than collected / posted.
    void SetFailOverflow(UTL::SITE site);
    /// Returns whether any fail overflow got registered.
    /// The overflow flag is set, if there are more functional fails than collected / posted.
    const UTL::BoolM &GetFailOverflow() const;
    /// Unique run-time transction count when datalog cache got last updated.
    int GetTransactionCount() const;
    /// The MTD (Multiple Time Domain) fields will be empty unless the burst was configured for
    /// MTD execution and then only on the ResultCache that combines the MTD information. Check
    /// the array returned from GetMTDSetup() and if not empty, the information from GetMTDRecord
    /// will be valid for each record for each site.
    const std::vector<UTLDigitalSlice> &GetMTDSetup() const;
    /// Returns domain name given digital slice inded.
    const UTL::StringS GetDomainName(int slice_index) const;
    /// Returns multi-time-domain (MTD) datalog cache record.
    const UTLDigitalDlogMTDCache &GetMTDRecord(UTL::SITE site, int rec_number); 
    /// Returns pin pgid to pin index lookup.
    const std::map<int, int> &GetPinLookup() const;
// @cond INTERNAL

    void StuffPatternInfo(UTL::DigitalPatternInfoStruct &rec);
    void StuffPatternPinInfo(UTL::DigitalPatternPinStruct &rec);
private:
    int HWType;
    UTLDigitalSlice Slice;
    UTL::StringS BurstName;
    UTL::PatternBurst Burst;
    int NumRecs; // MaxRecords + 1, -1 if fast initialize is used
    int NumAlloc; // Allocated number of records
    int NumSites;
    bool ValidTotals;
    int NumActualRecs; // Largest of all Active sites
    int RefSliceIndex;
    UTL::IntM RecTotals;
    UTL::PinML Pins;
    UTL::PatternSetup Setup;
    UTL::TMResultM Result;
    UTL::DIGITAL_COLLECT_MODE Mode;
    UTL::BoolM FailOverflow;
    std::vector<UTLDigitalDlogSiteCache *> SiteCache;                   // Number of loaded sites * NumRecs
    std::vector<UTLDigitalSlice> MTDSlice;                              // Valid only on ResultCache in MTD configuration
    std::vector<UTLDigitalDlogMTDCache> MTDCache;                       // Number of loaded sites * NumRecs - valid on ResultCache in MTD
    std::map<int, int> PinIndexLU;					// Indexed by Pgid, contains index into Pins variable
    UTL::UnsignedM1D NFailingPins;
    int DriverTC;                                                       // Transaction count representing UTL_PSBurstRTV

    void CalculateTotals();
    void SetFail(UTL::SITE site, int rec_num);
    void Realloc(int new_num_records);
    void FullCopy(const UTLDigitalDlogSliceCache &);
    void Merge(const std::vector<UTLDigitalDlogSliceCache *> &types);
    void MergeMTD(const std::vector<UTLDigitalDlogSliceCache *> &byslice);
    void ProcessEnhancedChars();
    friend class UTL::UTL_DIGITAL;
    friend class UTLDigitalDlogSiteCache;
    friend class UTLDigitalDlogCache;

    UTLDigitalDlogSliceCache();                                                 // disable
    UTLDigitalDlogSliceCache(const UTLDigitalDlogSliceCache &);                 // disable
    UTLDigitalDlogSliceCache & operator =(const UTLDigitalDlogSliceCache &);    // disable
// @endcond
};

/// The %UTLDigitalDlogCache class is the access class for the DlogCache classes. The drivers should
/// call the GetDriverCache() method to obtain a UTLDigitalDlogSliceCache instance that represents
/// their hardware type and the Slice they represent. 
class UTLDigitalDlogCache {
public:
    /// Called by drivers to obtain datalog cache to stuff given hardware type and @ref UTLDigitalSlice.
     UTLDigitalDlogSliceCache *GetDriverCache(int hw_type, const UTLDigitalSlice &);
    /// Called by DIGITAL.GetPatternInfo() and DIGITAL.GetPatternPinInfo() to read a composed cache.
    /// Will cause cache to be built if needed.
     UTLDigitalDlogSliceCache *GetResultCache();
 
    /// API to return singleton instance of UTLDigitalDlogCache.
     static UTLDigitalDlogCache *instance();
// @cond INTERNAL
private:
    int ResultTC;                                                       // Transaction count that is updated when result is processed
    std::map<int, std::map<UTLDigitalSlice, UTLDigitalDlogSliceCache *> > Caches;
    UTLDigitalDlogSliceCache *ResultCache;

     UTLDigitalDlogCache();                                             // don't let callers create me, used instance() method
     ~UTLDigitalDlogCache();                                            // don't let callers delete me
     UTLDigitalDlogCache(const UTLDigitalDlogCache &);                  // disable
     UTLDigitalDlogCache &operator=(const UTLDigitalDlogCache &);       // disable
// @endcond
    friend class DlogCacheGlobals;
};

// ***************************************************************************** 
/// @par
/// The UTLDigitalScanFailCache and UTLDigitalScanFailSliceCache classes are the scan equivalent to the 
/// UTLDigitalDlogCache and UTLDigitalDlogSliceCache classes. These classes are designed to store efficiently 
/// dense scan failures. If a driver is supporting the DIGITAL_COLLECT_SCAN collection mode the
/// UTLDigitalScanFailSliceCache class is what they use to submit their failures. The class collects:
/// Failures per site up to specified scan fail limit.
/// Total pin failures (from pin fail counters).
/// The standard digital hardware will have a deep fail log memory (usually doubles as the dsp capture memory)
/// that is used to collect dense fails. All that is needed is fail cycle counts with associated  fail pins (by pgid)
/// and the total number failures (reading pin fail counters) if available. The methods for creating the user
/// data structures will fill in the rest of the information by collecting information from the pattern burst
/// interpretter and from the pattern simulator.
/// The UTLDigitalScanFailCache provides the features of Mixed Digital and Multiple Time Domains. All the driver needs
/// is to access an instance of UTLDigitalScanFailSliceCache for their HardwareType and UTLDigitalSlice and report
/// their failures to them. These classes will put the rest together.

class UTLDigitalScanFailCache;		// forward reference
class UTL_PatternBurstExec;		// forward reference

class UTLDigitalScanFailSliceCache {
public:
    void AddTotalFails(UTL::SITE site, unsigned int fails);	// add total fails from your pins, typically from pin fail counters
    bool AddFail(UTL::SITE site, unsigned int cycle, int pgid);	// Add individual cycle - pin failures
#if !defined(STAND_ALONE)
    void SetHWTypes(const utl_HWAttr &types);
    const utl_HWAttr &GetHWTypes() const;
#endif

    void Initialize();						// will get ready for the next testing
    friend class UTL_PatternBurstExec;
    friend class UTLDigitalDlogCache;
    friend class UTLDigitalDlogSliceCache;
    friend class UTLDigitalScanFailCache;
private:
    UTLDigitalScanFailCache &Parent;				// my parent
    std::vector<unsigned int> NumFails;				// current number of fails per site
    std::vector<std::map<unsigned int, std::set<int> > > Fails;	// Indexed by site, then by fail cycle count, contains pgid numbers
#if !defined(STAND_ALONE)
    utl_HWAttr HWTypes;						// List of associated HWTypes - needed for translation to functional
#endif

    UTLDigitalScanFailSliceCache(UTLDigitalScanFailCache &parent);			// don't let callers create me 
    ~UTLDigitalScanFailSliceCache();							// don't let callers delete me
    UTLDigitalScanFailSliceCache(const UTLDigitalScanFailSliceCache &);                 // Disable
    UTLDigitalScanFailSliceCache &operator=(const UTLDigitalScanFailSliceCache &);      // Disable
};

class UTLDigitalScanFailCache {
public:

    static UTLDigitalScanFailCache *instance();

    UTLDigitalScanFailSliceCache *GetDriverCache(int hw_type, const UTLDigitalSlice &);
    void Initialize(unsigned int);				// will free up all the memory
    const unsigned int GetMaxFailCycles() const;
    const unsigned int GetNumFails(UTL::SITE site) const;

    bool ScanFailsAvailable() const;
    bool StuffScanFails(UTL::DigitalScanInfoStruct &rec);
    bool StuffNumFails(UTL::IntM &nfails);

    friend class UTLDigitalDlogCache;
    friend class UTLDigitalDlogSliceCache;
    friend class UTLDigitalScanFailSliceCache;
    friend class UTL_PatternBurstExec;
    friend class ScanCacheGlobals;
private:
    int TransactionCount;					// For tracking with UTL_GenBurstExec
    unsigned int MaxFailCycles;					// specified maximum number of fail cycles to collect 
    bool ValidTotals;						// identifies when the structure has changed
    bool ValidData;						// will be true if any fails were submitted
    int Section;						// for concurrent test
    std::vector<unsigned int> TotalFails;			// Indexed by site
    std::map<UTLDigitalSlice, std::map<int, UTLDigitalScanFailSliceCache *> > SliceCache;	// Indexed by slice, then hw_type
    std::set<int> AllFailPgids;

    bool GenerateScanRec(UTL::DigitalScanInfoStruct &rec);
    
    void ClearCaches();						// clean up my memory
    UTLDigitalScanFailCache(int section = 0);			// don't let callers create me (use instance method)
    ~UTLDigitalScanFailCache();					// don't let callers delete me
    UTLDigitalScanFailCache(const UTLDigitalScanFailCache &);            // Disable
    UTLDigitalScanFailCache &operator=(const UTLDigitalScanFailCache &); // Disable
};

class UTL_DRIVER;                       // forward reference

/// The %UTLDigitalFailsCache class is supplied for support of the DIGITAL.CaptureFailCycles()
/// and DIGITAL.CaptureAllCycles() methods. These methods collect dense fail information from
/// the tester in the form of failing cycle counts with pin failures for each. The
/// information is returned to the user in the form of DigitalPackedFailsStructArray 
/// structure. The structure can be packed one of two ways. On top of that complexity, 
/// there is the MTD feature, multiple sites, and some tester configurations can have 
/// multiple DigitalType drivers. So this cache is supplied to assist the physical 
/// driver writer with the complex steps such as transforming the fails to the user 
/// data structures. This is provided as a service and thus the driver writer is not 
/// required to use it.
class UTLDigitalFailsCache {
public:
    /// @brief Enumeration for %UTLDigitalFailsCache fail collection task
    enum DigitalFailTask {
        FailCycles,             ///< Capture Fail Cycles
        AllCycles,              ///< Capture All Cycles
        InvalidFailTask         ///< invalid
    };
    /// @brief Enumeration for identifying the fail collection data packing in %UTLDigitalFailsCache
    enum DigitalFailPack {
        PackByPins,             ///< Fail cycles on the outside, pin indexes on the inside
        PackByCycle,            ///< Pin indexes on the outside, fail cycles on the inside
        InvalidFailPack         ///< invalid
    };

    /// Default constructor.
    UTLDigitalFailsCache();
    /// Constructor normally used by physical driver identifying the fail task, pins, number of fails to collect and starting cycle.
    UTLDigitalFailsCache(DigitalFailTask task, const UTL::PinML &pins, unsigned int nfails, unsigned int start_cycle);
    /// Destructor
    ~UTLDigitalFailsCache();

    /// Returns array of UTL_DigitalFailRecord fail records collected
    UTLDigitalFailArray *GetArray(UTL_DRIVER &drv, int phase);
    /// This method is responsible for transforming / mergring the data collected by various digital type drivers into the user data structures.
    bool ProcessFails(DigitalFailPack pack, UTL::DigitalPackedFailsStructArray &results) const;
    /// This method is responsible for configuring the internal fail structures given fail task, pins, number of fails to collect and starting cycle information.
    bool Configure(DigitalFailTask task, const UTL::PinML &pins, unsigned int nfails, unsigned int start_cycle);
    /// This method is updates member TotalCycles with input cycles
    void SetTotalCycles(const std::vector<unsigned int> &cycles);

    /// Returns current task setup for the object
    DigitalFailTask GetTask() const;
    /// Returns number of fails setup for the object
    const unsigned int GetNumFails() const;
    /// Returns vector of digital slices setup for the object
    const std::vector<UTLDigitalSlice> &GetSlices() const;
    /// Returns vector of bool indicating whether the index'th slice needs to be processed for given pins setup
    const std::vector<bool> &GetValidSlice() const;
    /// Returns vector of start cycle counters per digital slice
    const std::vector<unsigned int> &GetStartCycle() const;
    /// Returns vector of double multipliers per digital slice based on their DomainRatio and DataRatio
    const std::vector<double> &GetSliceMulti() const;
    /// Returns reference digital slice multiplier
    double GetReferenceMulti() const;
// @cond INTERNAL
private:
        // A map of DigitalTypes, each with an array of phases (one for each pattern execution)
        // containing a UTLDigitalFailArray for the DigitalType drivers to stuff.
    DigitalFailTask Task;
    unsigned int NumFails;
    int NumPins;
    unsigned int WFComp;
    int ReferenceSliceIndex;
    double ReferenceMulti; // slice multiplier for the reference slice
    std::vector<UTLDigitalSlice> Slices;
    std::vector<bool> ValidSlice;
    std::vector<unsigned int> StartCycle;
    std::vector<double> SliceMulti;
    std::map<UTL_DRIVER *, std::vector<UTLDigitalFailArray *> > Fails;
    std::vector<int> SliceIndex;
    std::vector<unsigned int> TotalCycles;

    bool ProcessFailsByCycle(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const;
    bool ProcessFailsByPin(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const;
    bool ProcessAllByCycle(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const;
    bool ProcessAllByPin(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const;
    int SetSizes(UTL::DigitalPackedFailsStructArray &results) const;
    UTLDigitalFailsCache(const UTLDigitalFailsCache &);                                 // Disable
    UTLDigitalFailsCache &operator=(const UTLDigitalFailsCache &);                      // Disable
// @endcond
};

// -------------------------------------------------------------------------------------------
//                                 UTLMTDPatAllocator Class
// -------------------------------------------------------------------------------------------

/// The %UTLMTDPatAllocator class is a general purpose multi-time-domain pattern allocator.
/// The allocator provides basic management of typical pattern allocation on segment basis, including license configuration checks.
/// The consumer could creates an instance of this class or inherit and customize its APIs for managing unique memory per instrument.
/// The consumer is responsible for managing the Pid (PatternId) handle and use it various services provided by the allocator.
class UTLMTDPatAllocator {
    public:

        /// Default constructor, dose not do pattern memory licensing checks.
        UTLMTDPatAllocator();

        /// Constructor to use for pattern memory licensing checks. KeyName if the name of the license key
        /// for memory based licensing. vecKeySize is the size in vectors that corresponds
        /// to the license key, for example, for GX the keyname is "GX-M16M", and the vecKeySize
        /// is 16777216 (16M). To implement pattern memory license checking this constructor must be used and
        /// the bool licenseCheckEnable() virtual functions needs to be impelemented in the
        /// inheritted class and it needs to return true to enable the check..
        UTLMTDPatAllocator(std::string keyName, unsigned int vecKeySize);
        /// Destructor
        ~UTLMTDPatAllocator();

        /// Configure licensing with hardware-specific info for a given board type driver.  Also loads licensed
        /// number of boards per memory size from the license data file.  Must be called before requesting
        /// a memory allocation.  The segmentIds must contain the full set of segmentIds managed by the
        /// type driver.  The boardIds are those for a segmentId at the same std::vector location.  Similarly,
        /// the physSizes are those for the corresponding segments at the same std::vector location.
        bool ConfigureLicensing(bool isSim,
                                const std::vector<unsigned int>& segmentIds,
                                const std::vector<unsigned int>& boardIdPerSegment,
                                const std::vector<unsigned int>& physSizePerSegment,
                                int nSegsPerBoard = 1);

        /// Allocate a memory region that's located in the same place across a group of hardware
        /// segments (boards) given a vector of segmentIds, a required size, a pattern id (pid) to be used later
        /// as a handle, any modulo alignment required for a start address, and whether the allocation is
        /// to be performed upward from the bottom of memory (lowest address) or downward from the top of
        /// memory (highest address).  A mix of both upward and downward allocation can be performed, with the
        /// allocation request failing if there is no room between the two reserved areas for another
        /// memory region of the requested size.
        ///
        /// For an example, D96 instruments parallel memory is allocated from the bottom and scan memory from the top.
        /// This is not a requirement for instruments with Segment Order Tables.  However, to avoid memory
        /// fragmentation when using multi-time-domain patterns (including data ratio patterns), it is
        /// recommended that non-MTD patterns be allocated from the bottom of memory and MTD patterns
        /// be allocated from the top of memory.  This will keep non-MTD patterns tightly packed for best
        /// use of available memory.
        ///
        /// The optional pmid allows for pattern region allocation within a previously reserved pattern
        /// block which will contain contiguous patterns as required by D96, but not GX or MP instruments.
        ///
        /// @par Example code to build segmentId vector from a pin list
        ///
        /// @code
        /// void GetSegmentIds(const PinML& Pins, int hwType, std::vector<unsigned int>& segmentIds)
        /// {
        ///     segmentIds.clear();
        /// 
        ///     utl_IPinML iPins = UTL_GetInternalPinML(pins);
        ///     iPins.SetFilter(utl_HWAttr(hwType));
        ///     for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
        ///         unsigned int segmentId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
        ///         bool found = false;
        ///         int size = segmentIds.size();
        ///         for (int i = 0; i < size; i++) {
        ///             if (segmentId == segmentIds[i]) {
        ///                 found = true;
        ///                 break;
        ///             }
        ///         }
        ///         if (!found) {
        ///             segmentIds.push_back(segmentId);
        ///         }
        ///     }
        /// }
        /// @endcode
        virtual bool AllocPattern(const std::vector<unsigned int>& segmentIds, unsigned int size, int pid, 
                          int modulo = 1, bool fromTop = false, int pmid = 0);

        /// To deallocate a previously allocated memory region for a pattern id (pid)
        bool DeallocPattern(int pid);

        /// Get location and length for a specified pattern id (pid).  Also returns the segmentIds supplied
        /// when the pattern region was allocated.
        bool GetPatternInfo(int pid, unsigned int &location, unsigned int &length, 
                            std::vector<unsigned int>& segmentIds) const;

        /// Find a pattern id for a given physical location in a given hardware segment.
        /// Also returns the address offset into the pattern region containing the given location.
        /// In an MTD application, the same location address may be contained within different
        /// regions on different hardware segments, so the segmentId differentiates between them.
        int FindPid(unsigned int segmentId, unsigned int location, unsigned int &offset) const;

        /// get overall size of pattern memory for a given segment
        virtual unsigned int GetSize(unsigned int segmentId) const;

        /// get total number of free vectors for a given segment
        virtual unsigned int GetFreeSize(unsigned int segmentId) const;

        /// get largest free vectors for a given segment
        virtual unsigned int GetLargestFreeSize(unsigned int segmentId) const;

        // returns the largest free block across the segmentIds passed in. This is a block
        // which has the same startAddr and length on all the segments contained in the
        // segmentIds list.
        unsigned int GetLargestFreeBlock(std::vector <unsigned int> segmentIds, int modulo, bool fromTop);

        /// Return total used space, including free regions, but not the heap
        virtual unsigned int GetUsedSize(unsigned int segmentId) const;
        
        /// Convert allocated size to vectors (default: return value = size)
        virtual unsigned int ConvertAllocatedSizeToVectors(unsigned int size) const;

        // --------------------------------------------------------------------------------------
        // Future APIs, if required to support D96 type contiguous memory management
        // --------------------------------------------------------------------------------------

        /// Allocate space for an array of patterns in a contiguous block (pmid)
        bool AllocPatternBlock(const std::vector<unsigned int>& segmentIds, unsigned int size, int pmid,
                               int modulo = 1, bool fromTop = false);

        /// Deallocate a previously allocated array of patterns (pmid)
        bool DeallocPatternBlock(int pmid);

        /// Get information from specified pattern array id (pmid)
        bool GetPatternBlockInfo(int pmid, unsigned int &location, unsigned int &length,
                                 std::vector<unsigned int>& segmentIds) const;

        /// Return description of error incurred during alloc pattern.
        /// Error could range from licensing to running out of memory type.
        const char *GetErrorString() const;

        /// Return description of board licenses
        static void StuffLicenseInfo(std::string &str);

        /// Display the debug allocation information to supplied file pointer
        void DebugDump(FILE* fp, int indent) const;

	int GetMemKeysRequired() { return _memKeysRequired; }

        // Check allocated memory across all managed segments against available floating licenses.
        // Returns false if licenses are not adaquate to meet the allocation request.
        bool CheckLicenseUsage();


// @cond INTERNAL
    protected:

        virtual bool licenseCheckEnable();



    private:

        // no copies or assignments
        UTLMTDPatAllocator(const UTLMTDPatAllocator &);
        UTLMTDPatAllocator &operator= (const UTLMTDPatAllocator &);

	int GetNumVecKeysRequired();
        std::map<unsigned int /*segmentId*/, unsigned int /*boardId*/>  _segmentIdToBoardId;
        std::map<unsigned int /*segmentId*/, unsigned int /*physSize*/> _segmentIdToPhysSize;
        std::map<unsigned int /*boardId*/, int /*keyIdx*/>              _lastBoardKeyIdx;


        UTLGlobalMemMgr*                _globalMemMgr;
        bool                            _isSim;
        const char *errBuf;
        int                             _segmentsPerBoard;

	int                             _memKeysRequired;
        unsigned int                    _keyDenominationSize;
	std::string                     _vecLicenseName;

        static bool _loadLicenses;
        static bool _anyLicensedBoards;
// @endcond
};








