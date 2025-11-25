/*
  Description:  This file is the header file for the UTL_TimingResolver class
  Created:      06/10/2010 Henk Zantman
  Source:       /vobs/objects/models/model_objects/UTL_TimingResolver.cpp
*/

#pragma once
#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

// UOX this was include to get the enums/structs from BaseTimingResolver
#include <UTL_BaseTimingResolver.hxx>
#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif // SYMTAB_HXX

#ifndef EV_DIGITALBASE_HXX
#include <EV_DigitalBase.hxx>
#endif

#ifndef STATUSDATA_HXX
#include <StatusData.hxx>
#endif
#include "TransactionCounter.h"
#include "UTLPatSetupSupport.h"
#include "UTL_ExprContextID.h"
#include "TimesetArray.hxx" // data structures which support timing validate

// Forward reference. Defined in /vobs/src/include/PatSetup.hxx
class EVO_PatSetup;
typedef unsigned16 LocalExprId;
#define EVw_LocalExprName "evTR"

enum UTL_TimingResolverEdit {
    UTL_TRE_PIN_MODES = 1,
    UTL_TRE_TIMESET = 2,
    UTL_TRE_PATTERN = 3,
    UTL_TRE_INSTRUMENT_TIMESET = 4
};

// Timing Resolver status bit-field flag enumeration
enum UTL_TimingResolverStatus {
    UTL_TRS_VIRGIN_STATE              = 0x00000000,
    UTL_TRS_INITIAL_STATE             = 0x00000001,
    UTL_TRS_NEEDS_STAGE1              = 0x00000002,
    UTL_TRS_NEEDS_STAGE2              = 0x00000004,
    UTL_TRS_EXTERNAL_ERROR            = 0x00010000,
    UTL_TRS_HAS_ERRORS                = 0x00020000,
    UTL_TRS_RESOLVE_ALL               = ( UTL_TRS_NEEDS_STAGE1 |
                                          UTL_TRS_NEEDS_STAGE2               )
};

// Timing Resolver events
enum UTL_TimingResolverEvents {
    UTL_TRE_SETUP,                      // setup the timing resolvers
    UTL_TRE_RESOLVE_LOW_SPEED,
    UTL_TRE_RESOLVE_HIGH_SPEED_PERIODS,
    UTL_TRE_RESOLVE_HIGH_SPEED_MARKERS,
    UTL_TRE_COMPILE_PERIODS,
    UTL_TRE_COMPILE_MARKERS,
    UTL_TRE_LOAD,
    UTL_TRE_TEST_PINS,
    UTL_TRE_GET_TIMING_DATA,
    UTL_TRE_GET_TIMING_PERIOD_DATA,
    UTL_TRE_DEBUG_DUMP,
    UTL_TRE_TIMING_VALIDATE,
    UTL_TRE_COMPILE_INFO,
    UTL_TRE_RESET_CACHE_TIMING,
    UTL_TRE_RESET_CACHE_CLOCK
};

typedef std::map <int, UTL_CompositeCell> gcellToCompositeCellMap;
typedef std::map <int, gcellToCompositeCellMap > pinGcellToCompositeCellMap;  // map from pgid to gcells to alias records
typedef std::map <int, std::vector<UTL_CompositeCell> > pinGcellToCompositeCellVector;  // map from pgid to vector of alias records


// ---------------------------------------------------------------------------
// Class : EV_TRGroup
// Notes : This class contains the information specific to Groups used by
//         TimingResolver classes.
// ---------------------------------------------------------------------------
class UTL_TimingResolver; // forward decl

class UTL_TRPins {
public:
    UTL_TRPins(const UTL_TimingResolver *trPtr, const EVO_PatSetup *psPtr);
    ~UTL_TRPins();

	// Get the total number of Digital Slices for the PatternSetup
    int GetNumSlices() const;
	// Return the DomainId and stuff the Data Ratio based on specified slice index
    int GetSliceInfo(int slice_index, int &data_ratio) const;
	// Return the pins for the specified slice index
    const EV_Pgid GetSlicePins(int slice_index) const;
	// Return the slice index based on the DigitalSlice information
    int GetSliceIndex(int domain_id, int data_ratio) const;
	// Get an expression for a specified pin pgid
    Expr *GetPinExpression(int pin);
	// Get the Master Clock Mask variable
    int GetMasterClockMask() const;

private:
    const UTL_TimingResolver *Parent;			// Parent UTL_TimingResolver
    const EVO_PatSetup *PatSetup;			// Parent PatSetup object
    EV_Pgid PatSetupPins;				// Pingroup representing all pins in the PatternSetup;
    std::vector<int> SliceInfo;				// Indexed by sliced index, contains DomainId and DataRatio
    std::map<int, int> SliceLU;				// Fast lookup for DomaindId / DataRatio to be looked up
    std::vector<EV_Pgid> SlicePins;
    ExprShallowArray PinExprs;
    int MasterClockMask;				// Mask indicating DigitalTypes used by this PatternSetup
    bool IsDirty;
    
    void Rebuild() const;				// Rebuild the internal data structure, const so it can be called in services

    UTL_TRPins();					// default constructor - not implemented
    UTL_TRPins(const UTL_TRPins &);			// copy constructor - not implemented
    UTL_TRPins &operator = (const UTL_TRPins &);	// copy operator - not implemented
    friend class UTL_TimingResolver;
};

class UTL_TRGroup// : public BaseSharedObject
{
public:
    // ---------------------------------------------------------------------------
    // Public method(s) of the class
    // ---------------------------------------------------------------------------

    // ---------------------------------------------------------------------------
    // Constrcutor of Base timing resolver group
    //   trPtr - Pointer to parent timing resolver
    //   psPtr - Pointer to the pattern setup object
    //   tsPtr - Pointer to the timeset object
    //   tsWFTNameId - WFTNameId for the group
    // ---------------------------------------------------------------------------
    UTL_TRGroup (const UTL_TimingResolver *trPtr, const EVO_PatSetup *psPtr, 
		 const EV_WFTid &wftId, int slice_index);

    // ---------------------------------------------------------------------------
    // Destructor
    // ---------------------------------------------------------------------------
    ~UTL_TRGroup ();

    // ---------------------------------------------------------------------------
    // Returns the parent timing resolver object
    // ---------------------------------------------------------------------------
    const UTL_TimingResolver *GetTimingResolver () const;

    // ---------------------------------------------------------------------------
    // Returns the parent pattern setup object
    // ---------------------------------------------------------------------------
    EVO_PatSetup *GetPatSetup () const;

    // ---------------------------------------------------------------------------
    // Used to dump the object contents under shmem command
    // ---------------------------------------------------------------------------
    void DebugDump (FILE *fout, int indent) const;

    // ---------------------------------------------------------------------------
    // Public API of the class EV_Base_TRGroup
    // ---------------------------------------------------------------------------

    // ---------------------------------------------------------------------------
    // Sets the group id of the current group in parent timing resolver
    // ---------------------------------------------------------------------------
    void SetGroupId (int group_id);

    // ---------------------------------------------------------------------------
    // Returns the group id of the current group in parent timing resolver
    // ---------------------------------------------------------------------------
    int GetGroupId () const;

    // ---------------------------------------------------------------------------
    // Returns the WFTNameId for the current group
    // ---------------------------------------------------------------------------
    const EV_WFTNameId GetWFTNameId () const;

    // ---------------------------------------------------------------------------
    // Returns the WFTid associated with current group
    // ---------------------------------------------------------------------------
    const EV_WFTid GetWftId () const;

    // ---------------------------------------------------------------------------
    // Returns the pattern requirement information for the current group
    // ---------------------------------------------------------------------------
    const EVP_PatRefReqTable *GetCellIdTable () const;

    // ---------------------------------------------------------------------------
    // Resolve of the group.
    //   - Validate the pattern inputs with the timeset definitions
    // ---------------------------------------------------------------------------
    bool ResolveGroup ();
    //
    // Get the gcell requirements for this group and add them to the map
    bool ResolveGroupPatternRequirements (pinGcellToCompositeCellMap &gcellRequirements, std::set<int> &gwidRequirements);

    // ---------------------------------------------------------------------------
    // Resolve of the periods.
    //   - Validate the period inputs with the timeset definitions
    // ---------------------------------------------------------------------------
    bool ResolvePeriods ();

    // ---------------------------------------------------------------------------
    // Set/Reset the DashPeriod special handling flag
    // ---------------------------------------------------------------------------
    void SetDashPeriodHandling (bool dash_period_flag);

    // ---------------------------------------------------------------------------
    // Get the DashPeriod special handling flag
    // ---------------------------------------------------------------------------
    bool GetDashPeriodHandling () const;

    // ---------------------------------------------------------------------------
    // Get the Execution Mode for the current group
    // ---------------------------------------------------------------------------
    int GetDataRatio () const;

    const UTL_TRGroupPeriod &GetGroupPeriod() const;

private:
    // ---------------------------------------------------------------------------
    // Private member(s) of the class
    // ---------------------------------------------------------------------------
    // Points to the parent timing resolver object
    const UTL_TimingResolver* TimingResolverPtr;
    // Points to the object whose timing resolver contains this object
    EVO_PatSetupPtr PatSetupPtr;
    // Requirements from the pattern system
    EV_WFTid WftId;
    // Which index in the array of groups in the parent timing resolver am I?
    int GroupId;
    // Used for special groups created for Dash Period exception handling
    bool DashPeriodHandling;
    // Used to identify the execution mode of the current group.
    EVP_ExecutionMode ExecMode;
    // Group period
    UTL_TRGroupPeriod grpPer;
    // Slice index
    int SliceIndex;
    // ---------------------------------------------------------------------------
    // Private method(s) of the class
    // ---------------------------------------------------------------------------

    // ---------------------------------------------------------------------------
    // Copy constrcutor (not implemented)
    // ---------------------------------------------------------------------------
    UTL_TRGroup (const UTL_TRGroup& other);

    // ---------------------------------------------------------------------------
    // Assignemnt operator (not implemented)
    // ---------------------------------------------------------------------------
    UTL_TRGroup &operator= (const UTL_TRGroup &other);

};

// ---------------------------------------------------------------------------
// Class : UTL_TimingResolver
// ---------------------------------------------------------------------------
class UTL_TimingResolver// : public BaseSharedObject
{
public:
    UTL_TimingResolver (const EVO_PatSetup *patSetupPtr);
    ~UTL_TimingResolver ();
    EVO_PatSetup *GetParentPatSetup () const;
    void DebugDump (FILE *fout, int indent) const;

    // Status Routines
    void ResetStatusBit (UTL_TimingResolverStatus bit);
    void SetStatusBit (UTL_TimingResolverStatus bit);
    bool IsStatusBitNotSet (UTL_TimingResolverStatus bit) const;
    bool IsStatusBitSet (UTL_TimingResolverStatus bit) const;
    UTL_TimingResolverStatus GetStatusBits () const;

    // ---------------------------------------------------------------------------
    bool ExecPrep (bool displayError = false);       // Prepare the timing resolver for execution
    bool ExecPrep_Stage1 (bool displayError = false);
    bool ExecPrep_Stage1b (bool displayError = false);
    bool ExecPrep_Stage2 (bool displayError = false);
    bool Execute ();// Do the execution of timing resolver (loading of hardware for its setup)

    // This context is mainly used for execution of the SSMcl
    bool ContextHasChanged(int cxtId = -1) const; // true if the context Id does not match the last loaded context Id
    void SetLastLoadedContext(int cxtId = -1); // set the current context Id as the loaded context Id
    int  GetLastLoadedContext() const;
    int  GetCurrentFlowNodeContext() const;

    bool MaskUntestedPins (int32 pins_under_test);// Mask the pins which are not under test. 
                                                  // Only pins_under_test are enabled.

    // ---------------------------------------------------------------------------
    // Called by the physical driver, reports compiled timing used by debug tools
    // ---------------------------------------------------------------------------
    void SetTimingData (int pin, int alias_id, int edge_index, const Expr *expr, UTL_StateType state_type);

    // ---------------------------------------------------------------------------
    // Create a composite cell on the fly for debug tool usage. Warning: since this
    // is only for debug tool usage, only some of the fields have valid values.
    // ---------------------------------------------------------------------------
    UTL_CompositeCell MakeCompositeCell(int pin_pgid, int gcellid) const;

    // ---------------------------------------------------------------------------
    // API used by PatternDebug Tool to get the timing information for each GCell
    // ---------------------------------------------------------------------------
    bool GetTimingInfoPerGCell (EV_Pgid pin, const VIntArray &pin_gcells, EVw_TimesetArray &pin_timesets) const;


    // ---------------------------------------------------------------------------
    // Return the DomainId and stuff the Data Ratio based on specified slice index
    // ---------------------------------------------------------------------------
    int GetSliceInfo(int slice_index, int &data_ratio) const;

    // ---------------------------------------------------------------------------
    // Return the pins for the specified slice index
    // ---------------------------------------------------------------------------
    const EV_Pgid GetSlicePins(int slice_index) const;

    // ---------------------------------------------------------------------------
    // Return the slice index based on the DigitalSlice information
    // ---------------------------------------------------------------------------
    int GetSliceIndex(int domain_id, int data_ratio) const;

    // ---------------------------------------------------------------------------
    // Get an expression for a specified pin pgid
    // ---------------------------------------------------------------------------
    Expr *GetPinExpression(int pin);

    // ---------------------------------------------------
    //	Top level function for timing validation
    // ---------------------------------------------------
    struct PatternTransition
    {
        std::string m_patName;
        int m_from;
        int m_to;
        int m_trVec;
        PatternTransition (std::string patName, int from, int to, int trVec) :
            m_patName(patName), m_from(from), m_to(to), m_trVec(trVec) {}
    };

    typedef std::vector<PatternTransition> PatternTransitionArray;
    typedef std::map<int, PatternTransitionArray > PatternTransitionTable;
    PatternTransitionTable patternTransitions;                                    // UDIG, HELP: Is this member used?
    void AddTransition (int pin, std::string patName, int from, int to, int trVec);

    bool TimingValidate  (EVW_TValOutputMode mode, EVC_HeaderType header_type, unsigned int indent) const;
    bool GetCompileInfo (const EV_Pgid &pgid) const; // Do tester resource report

    // ---------------------------------------------------
    //	Error count support
    // ---------------------------------------------------
    int IncrementErrorCount(int hw_type);
    int GetErrorCount(int hw_type) const;
private:
    EVO_PatSetupPtr ParentPatSetup; // Pointer to the parent PatSetup object whose member I am
    //
    // All unique groups needed to resolve
    std::vector<std::map<int, UTL_TRGroup*> > m_groupMaps; // map from WFTId to pointer to its group
    //
    // Map from pin -> gcell -> UTL_CompositeCell
    pinGcellToCompositeCellMap m_gcellRequirements; 
    // Map from pin -> vector<UTL_CompositeCell>
    pinGcellToCompositeCellVector m_gcellRequirementsLookup; 
    std::set<int> m_gwidRequirements; 
    // map from pgid to master/slave group id. Identifies pins with common requirements
    std::map <int, int> m_pinToMasterSlaveGroupMap; 

    // Static member for storing the EVW_EdgeType for each unique FormatIds.
    // 2D array to maintain the EVW_EdgeType for each unique FormatIds.
    // 1st index is FormatId, 2nd index is EdgeIndex within that FormatId.
    // Contents is the EVW_EdgeType enum.
    static VInt2dArray FormatEdgeTypeArray;

    // Status flag of the timing resolver
    UTL_TimingResolverStatus TimingResolverStatus;

    std::map<int, EV_Mcl*> m_MclList; // map from MCLHandle to Mcl
    int m_nextMclHandle; // used to generate unique IDs for MCLs

    // Array of expressions that I created, which are local to current functional resolver
    ExprShallowArray AllocExprs;

    // We need two expression for BasePeriods, one for PTS, one for the TPA
    LocalExprId BasePeriodIdPTS;
    LocalExprId BasePeriodIdTPA;

    // Pin and Slice information
    UTL_TRPins TRPins;

    // WFCompiler Care pins - hardware type by list of pins
    std::set<int> CarePins;
    int CarePinTransactionCount;
    LocalExprId CarePinExpr;

    UTL_ExprContextID *exprContextIdPtr; // tracks expression usage by the current TimingResolver
    UTL::Sites sitesAtLastLoad;      // Active sites at the time of the last load
    int loadedContextId;              // context under which timing was loaded last
//    static EVP_TValInfoArray UTL_CachedTVInfo; // cached transition info for access from the hw driver
    static bool UTL_TVInfoValid;               // valid flag for UTL_CachedTVInfo

    LTXC::TransactionTracker          m_ExecPrep_Stage1TT;
    LTXC::TransactionTracker          m_ExecPrep_Stage1bTT;    
    LTXC::TransactionTracker          m_ExecPrep_Stage2TT;

    std::vector<std::set<unsigned int> > PatSelIdByDomain;
    std::vector<std::set<unsigned int> > PatSelIdBySlice;
    std::vector<std::set<unsigned int> > DirIdByDomain;
    std::vector<std::set<unsigned int> > DirIdBySlice;
    bool CheckCombinedIds;
    std::map<int, int> ErrorCounts;

    // ---------------------------------------------------------------------------
    // Private method(s) of the class
    // ---------------------------------------------------------------------------

    // ---------------------------------------------------------------------------
    // Copy constrcutor (not implemented)
    // ---------------------------------------------------------------------------
    UTL_TimingResolver (const UTL_TimingResolver& other);

    // ---------------------------------------------------------------------------
    // Assignemnt operator (not implemented)
    // ---------------------------------------------------------------------------
    UTL_TimingResolver &operator= (const UTL_TimingResolver &other);

    // ---------------------------------------------------------------------------
    // Method used to call UTL_TimingResolverEvent for process TR events
    // ---------------------------------------------------------------------------
    void NotifyEvent (UTL_WFC_EXEC_EVENTS event, int data1 = -1, int data2 = -1);
    bool SetupTimingResolver ();     // Setup of the timing resolver (1st step for resolver)
    bool ResolveGroups ();           // Group Resolve of the timing resolver (2nd step for resolver)
    void GenerateMasterPinLookups(); // Find pins that can be grouped into master/slave relationships and assign
                                     // an ID to each group of pins

    void ValidatePinModesResolveError ();                  // Generate error message for ValidatePinModes
    void ValidatePinModesMissingDefinitionError (int pin); // Generate error message for ValidatePinModes
    bool ValidatePins ();           // validate pins for correct definition
    bool ValidatePinModes ();       // validate pin modes for correct definition
    bool ValidateTimeSets ();       // Validate TimeSets for correct definition
    bool ResolvePeriods ();         // Period resolve (submit to PeriodAllocator)
    bool BuildExprContextId ();
    bool MakeReadyInstrumentRows ();// generate the MCL for InstrumentRows
    //
    bool Load ();// Download to tester the various attribute information for all the pins.
    bool LoadPinModes (); // Download to tester the pin mode attribute info

    void AddCarePin(int pin);

    //
    // API for Model Interface. Note: Some of the APIs to implement the model interface
    // are on the PatternSetup or other objects.
    int GetMaskUntestedPins () const; // Returns the cached Masked Pins
    int GetPinRequirementsId (int pin); // get the pin requiremens ID used for Master/Slave computations
    int NumGroups (int slice_index = 0) const; // Returns the number of unique groups to resolve.
    const UTL_TRGroup *GetTRGroup (int group_index, int slice_index = 0) const; // Returns the group object by index
    int GetNumCompositeCell (int pin) const; // Get the number of CompositeCell for the pin
    const UTL_CompositeCell &GetCompositeCell (int pin, int alias_rec_index) const; // Get the const CompositeCell for the pin
    const UTL_CompositeCell *FindCompositeCell (int pin, int gcellid, int &slot) const;  // Find CCell based on gwid id for specified pin

    void GetPatSelIds(int domain_id, std::set<unsigned int> &ids) const;
    void GetPatSelIds(int domain_id, int data_ratio, std::set<unsigned int> &ids) const;
    void GetDirIds(int domain_id, std::set<unsigned int> &ids) const;
    void GetDirIds(int domain_id, int data_ratio, std::set<unsigned int> &ids) const;
    void UpdateCombinedIds();
    //
    // MCL methods
    int AllocateMclHandle(); // create a new Mcl and return the handle
    void DeallocateMclHandle(int mclHandle); // destroy mcl for the given handle
    void ResetMCL(int mclHandle); // zap the mcl at the given handle
    EV_Mcl* GetMcl(int mclHandle); // return the mcl at the given handle
    //
    // Timing validate transition info methods
    bool GetTransition(int pin, int index, std::string &patName, int &from, int &to, int &trVec) const; // returns the from/to transition for specified pin and transition index
    int GetNumTransitions(int pin) const; // returns the number of from/to transitions for the specified pin.
    //
    // Expression methods
    // Returns the local expression for the specified local_expr_id.
    Expr *GetLocalExpr (int local_expr_id) const;

    // Allocates/creates the local expression of 'type' and returns its local_expr_id.
    int AllocLocalExpr (ExprFundementalType type, const char *ExprName = NULL);

    // Allocates/creates the local expression of type "S" and returns its local_expr_id.
    int AllocLocalExpr (bool Named = false, const char *ExprName = NULL);

    // Allocates/creates the local expression of type "S", associated with BasePeriod expression
    // and returns its local_expr_id.
    int AllocLocalExpr (const Expr *user_expr, bool Named = false, const char *ExprName = NULL);
    int AllocLocalExpr (const std::vector<const Expr *> &user_exprs, bool Named = false, const char *ExprName = NULL);
    void DeleteLocalExpr (int local_expr_id);// Deletes the local expression for the specified local_expr_id.

    friend class EVO_PatSetup;
    friend class UTL_TRGroup;
    friend class TestValidatePinModes;
    friend class UTLWFCompilerSupport;
    friend class UTLWFCGroupSupport;
    friend const UTL_TRGroup *utl_GetTRGroup(unsigned int id);
    friend const UTL_CompositeCell *utl_GetCCell(unsigned int id);
    friend const UTL_CompositeCell *utl_GetCCell(int pin, unsigned int id);
};

