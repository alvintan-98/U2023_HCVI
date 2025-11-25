#pragma once
// ***************************************************************************** 
// GX_ResourceAllocator.h
// There is an instanct of a Resource Allocator per Pattern Namespace definition.
// This class services and allocates tester resources for all PatternSetup objects
// that share the same Pattern Namespace.

#include "dev/UTL_ModelSupport.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/hwaccess/Register.h"
#include "cosmlib/string_util/PooledString.h"
#include "support_lib/gx_digital/pattern/GX_Opcode.h"
#include "include/dev/UTL_BaseWrapper.h"
#include <vector>
#include <set>
#include <map>

namespace GX {

class ResAllocator;		// forward declaration
class ResAllocatorSlice;	// forward declaration
class RA_RPTI;			// forward declaration
class RA_CCellInfo;		// forward declaration
class RA_PatSelect;		// forward declaration
class RA_AliasMap;		// forward declaration
class RA_TimesetMap;		// forward declaration
class WFCompiler; 		// forward declaration
struct GXCellRecord;		// forward declaration

enum GXSpeedLicense {
    License50MHz,
    License100MHz,
    License200MHz,
    NumSpeedLicense
};

static const int GXMarkerTSMask =  	0x00FFFFFF;	// Area of modifier for timeset number
static const int GXMarkerKAPFlag = 	0x01000000;	// indicates this timeset is for KAP
static const int GXMarkerMaskDFlag = 	0x02000000;	// Mask DRV for this timeset
static const int GXMarkerMaskIFlag = 	0x04000000;	// Mask IOE for this timeset
static const int GXMarkerMaskSFlag = 	0x08000000;	// Mask STB for this timeset
static const int GXMarkerMaskAFlag = 	0x10000000;	// TG_MASK - do all timesets

// ***************************************************************************** 
// The GX Resource Allocator Manager will be accessed via a singleton interface.  

class ResAllocatorManager {  
public:  
    ResAllocatorManager();  
    ~ResAllocatorManager();  
  
	// return the number of ResourceAllocators
    int GetNumResourceAllocators() const;
	// create as needed. Id is Pattern Namespace id.  
    ResAllocator *GetResourceAllocator(unsigned int id, bool create = true);
    // external services
    const std::vector<int> &GetPgidToSignalIdVector() const;
    void UpdatePgidToSignalId();
	// singleton access  
    static ResAllocatorManager *instance();  

	// Resolution based on Master Clock
    static long double GetMarkerLSB()		{ return MarkerLSB; }
    static long double GetMarkerMulti()		{ return MarkerMulti; }
    static long double GetHalfMarkerLSB()	{ return HalfMarkerLSB; }
    static long double GetMinPeriod()		{ return MinPeriod; }
    static long double GetMaxPeriod()		{ return MaxPeriod; }
    static void UpdateMasterClock(const long double &ratio);
	// Submit a list of timesets, returns the tset number
    static int SubmitTimesets(const std::set<int> &list);
        // Return a list of timesets based on tset number
    static const std::set<int> &GetTimesets(int timeset);
	// MasterCellList support
		// Register name to MCL register id number - returns -1 if register is not found
    static int GetGXTimingReg(const char *reg_name);
   		// return name of MCL register id number - returns "" if regiter id is not found 
    static const char *GetGXTimingRegName(int reg);
		// Execution callback for executing timing on GX
    static void ExecGXTiming(int reg, const utl_IPinML &pins, const UTL::FloatM &value, int timeset);
		// Stored State event handler
    static bool ProcessSSEvent(int task, unsigned int ssid);
		// All GX Resources, indexed by slot and then by segment where 0 is all segments, 1 = SEG1, 2 = SEG2, 3 = SEG3
    static const std::vector<std::vector<LTXC::Core::Resource> > &GetAllGXResources();
		// All GX Resources, indexed by Core::Resource UId number
    static const std::map<int, LTXC::Core::Resource> &GetAllGXResourceByUid();
		// Concurrent Test support
    static void ReportPatSetup(int ProgSection, int PatSetupId);
    static const LTXC::Core::Resource &GetSegmentResources();
		// Speed License interface
		// Called to unregister all information for PatSetup, -1 indicates ResetAll (CCTest)
    static void ResetSpeedLicense(int PatSetupId);
		// Called to report license usage
    static void ReportSpeedLicenseInfo(int EncodedInfo, double Period);
		// Called to Test license. Will be called at end of each Mcl Execution
    static bool TestSpeedLicense();
    static int EncodeLicenseData(int PatSetupId, int SliceIndex, int NumSegs);

    friend class ResAllocator;
private:
    struct SSContents {
        int Param;
        LTXC::Core::Resource Res;
        int Timeset;
        UTL::FloatM Value;
        int Pgid;
        SSContents(int param, int pgid, const LTXC::Core::Resource &res, int timeset, const UTL::FloatM &value);
        SSContents(const SSContents &);
        SSContents &operator =(const SSContents &);
    };
    struct SLContents {		// Speed License contents
        int PatSetupId;		// PatternSetup for Slice
        int NumSegs;		// Number of segments for Slice
        int Num100MhzKeys;	// number of 100MHz SpeedLicense keys associated with Period
        double MinPeriod;	// Maximum period for Slice (all timesets)
    };
	// Array of ResAllocators indexed by GetID() of UTLPatternNamespaceSupport  
    std::vector<GX::ResAllocator *> ResAllocs; 
 	// static members
    static long double MarkerLSB;				// LSB of Markers and Period - value around 9.7ps
    static long double MarkerMulti;				// 1 over the LSB so FPU can use multiplication
    static long double HalfMarkerLSB;				// Half of LSB of Markers and Period - value around 4.65ps
    static long double MinPeriod;				// Minimum period - value around 5ns
    static long double MaxPeriod;				// Maximum period - value around 160us
    static long double MasterClockRatio;			// Current ratio of the master reference clock - default to 1.0
    static int CurrentSSId;					// if >= 0 then we are currently recording StoredStates
    static std::vector<int> SSId2Index;				// indexed by StoredState ID, contains local index
    static std::vector<int> SSIdStack;				// Available localids that were deleted
    static std::vector<std::vector<SSContents> > SSContent;	// Content for StoredStates, indexed by ss index, contains callback info
    static std::vector<std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> > > SSDmaInfo;	// indexed by ss index then by Uid
    static std::vector<LTXC::Core::Resource> AllGXByPatSetup;	// Indexed by PatSetupId + 1, contains resources, location zero contains all segments
    static std::map<int, LTXC::Core::Resource> AllGXByUid;	// Map of Uid to Resource
    static std::vector<int> PatSetupBySection;			// Indexed by section number, contains PatSetupId
    static std::vector<std::vector<LTXC::Core::Resource> > AllGXBySlot;	// All GX Resources by slot, the (0 = board, 1 = seg1, 2 = seg2, 3 = seg3)
    static std::vector<int> CachedSpeedLicenses;		// Indexed by GXSpeedLicense, contains num segments for each
    static std::map<int, SLContents> SpeedLicenseInfo;		// Map from PatSetup/SliceIndex to SLContents info 

    static void CloseSS();
    void RemoveResourceAllocator(unsigned int id);
    ResAllocatorManager(const ResAllocatorManager &);  
    ResAllocatorManager &operator=(const ResAllocatorManager &);  

    // wfc pins
    std::vector<int> PgidToSignalIdVector;
    int SignalCount;
    std::vector<int> RemovedIds;
    static int num100Mkeys;

}; 

// ***************************************************************************** 
// The ResAllocator class is a container and storage layer for the ResAllocatorSlice objects.  

class ResAllocator {  
public:  
    ResAllocator(unsigned int namespace_id);  
    ~ResAllocator();  
  
	// Submit a Waveform Compiler, return index  
    int SubmitWFCompiler(const WFCompiler &);  
	// Unsubmit a Waveform Compiler  
    bool UnsubmitWFCompiler(int index);  
	// Number of WFCompilers submitted  
    int GetNumWFCompilers() const;  
	// Return each WFCompiler
    const WFCompiler *GetWFCompiler(int index) const;
  
	// Get a Slice based off UTLDigitalSlice   - will allocate as needed  
    ResAllocatorSlice *GetSlice(const UTLDigitalSlice &);  
	// const version for making queries  
    const ResAllocatorSlice *GetSlice(const UTLDigitalSlice &) const;  
  
	// Get the number of Slices in this class  
    int GetNumSlices() const;
	// Get a Slice based off slice index - will allocate as needed  
    GX::ResAllocatorSlice *GetSlice(int slice_index);  
	// const version for making queries  
    const ResAllocatorSlice *GetSlice(int slice_index) const;  
  
	// Prepare to Execute, get all software structures up to date  
    bool ExecPrep();  
	// Execute each section, load as needed into the hardware  
    bool Execute(int wfcomp);  
  
	// Get the Pattern Namespace class instance  
    UTLPatternNamespaceSupport GetNamespace() const;  

       // Per-slice transaction count updated by ExecPrep
    int64_t GetSliceTransactionCount(int slice_index);

    void DebugDump(FILE *file, int indent) const;
private:  
	// Id of UTLPatternNamespaceSupport  
    unsigned int ID;  
	// Array of Waveform Compiler objects  
    std::vector<const WFCompiler *> WFComps;  
	// Array of Slice classes  
    std::vector<ResAllocatorSlice *> Slices;  
  
    ResAllocator();															  
    ResAllocator(const ResAllocator &);									  
    ResAllocator &operator=(const ResAllocator &);					  
}; 

// ***************************************************************************** 
// Resource Allocator support class for Pattern Select functionality.

class RA_PatSelect {
public:
    RA_PatSelect(const ResAllocatorSlice &parent);
    ~RA_PatSelect();

	// Prepare to Execute, get all software structures up to date
    bool ExecPrep();
	// Execute each section, load as needed into the hardware
    bool Execute(int wfcomp);

	// Get the assignments for the Pattern Load driver
    const std::vector<int> &GetAssignments() const;

    void DebugDump(FILE *file, int indent) const;
    friend class ResAllocatorSlice;
private:
	// Pointer to my parent
    const ResAllocatorSlice *Parent;
	// List of Pattern Select Ids
    std::set<unsigned int> PSelIds;
 	// Pattern Select Ids indexed by assignment location
    std::vector<unsigned int> PSelLocs;
	// Assigned locations indexed by PSelId. Invalid locations contain -1
    std::vector<int> Assignments;
	// Physical values for programming tester - pin by physical location index
    std::vector<std::vector<unsigned int> > PatSelValues;
	// map of RegisterBus UId to array of pairs with index into PatSelValues and Resource
    std::map<int, std::vector<std::pair<int, LTXC::Core::Resource> > > HWMapping;

    RA_PatSelect();					// Disable
    RA_PatSelect(const RA_PatSelect &);			// Disable
    RA_PatSelect &operator=(const RA_PatSelect &);	// Disable
};

// ***************************************************************************** 
// Resource Allocator support class for Repeat Indirect (RPTI) functionality.

class RA_RPTI {
public:
    RA_RPTI(const ResAllocatorSlice &parent);
    ~RA_RPTI();

	// Submit repeat values for a Pattern
    void Submit(const std::map<unsigned int, std::vector<GX_RPTiVecInfo> > &repeats);
	// Modify an existing repeat - return real location or -1 if location
	// is not used. Use a repeat value of zero in repeat to unsubmit. Use
	// a repeat of zero in orig_repeat to identify new vector.
    int Modify(unsigned int PatId, unsigned int repeat, unsigned int orig_repeat);

	// Returns the index for the specified repeat value or -1 if the location
        // is not found in the table.
    int Find(unsigned int PatId, unsigned int repeat) const;

    // Get the rpt value for the specified index of rptCount or 0xFFFFFFFF if index is not valid
    unsigned int GetRPTI(int repeat_index) const;

	// Prepare to Execute, get all software structures up to date
    bool ExecPrep();
	// Execute each section, load as needed into the hardware
    bool Execute(int wfcomp);

	// Access for real RPTI indexes
    const std::map<unsigned int, int> &GetAssignments() const;

    void DebugDump(FILE *file, int indent) const;
private:
	// Pointer to my parent
    const ResAllocatorSlice *Parent;
	// Repeat usage - indexed by repeat value, contains overall usage
    std::map<unsigned int, unsigned int> Usage;
	// New Repeat usage - indexed by repeat value, contains overall usage
    std::map<unsigned int, unsigned int> NewUsage;
	// Lookup for Patterns, indexed by repeat value, contains physical assignment
    std::map<unsigned int, int> Assignments;
	// Hardware information to be loaded into the tester - indexed by
	// assigned location. Contains zero if available
    std::vector<unsigned int> Repeats;
	// Dirty flag
    bool IsDirty;

    bool SetRepeat(unsigned int PatId, int loc, unsigned int repeat);

    RA_RPTI();					// Disable
    RA_RPTI(const RA_RPTI &);			// Disable
    RA_RPTI &operator=(const RA_RPTI &);	// Disable
};


// ***************************************************************************** 
// Resource Allocator support class for Composite Cell usage by the WFCompiler
// objects that report to this Resource Allocator.

class RA_CCellInfo {
public:
    RA_CCellInfo(int pgid, const ResAllocatorSlice &parent);
    ~RA_CCellInfo();

	// Checks if this info is compatible with another pins info
    bool operator==(const RA_CCellInfo &other) const;
    bool operator!=(const RA_CCellInfo &other) const;

	// Submit information, return index as handle
    int Submit(int wfcomp, const GXCellRecord &info, const std::set<unsigned int> &gcells);
	// Remove information based off handle
    bool Unsubmit(int wfcomp, int wftaliasgroup);

	// Access to the GXCellRecords
    const GXCellRecord &GetInfo(int wfcomp, int wftaliasgroup) const;
	// Get the largest WFTAliasGroupId on the specified pin
    int GetMaxWFTAliasGroup(int pin) const;

	// Will process the PatternData table
    bool ExecPrep(const RA_AliasMap &);
	// Access for Pattern Load driver to get Pattern Data lookup.
	// Indexed by GCell ID, contains one of eight assignment.
    const std::vector<int> &GetPatternData() const;

    bool GetAliasInfo(unsigned int &amap, std::set<char> &alias_usage, bool &scan_in, bool &scan_out) const;
	// Go through the CellInfo and return the union of the LSBits
    int GetLSSignature() const;
	// Go through the CellInfo for specified WFTAliasGroupId and return Clock usage by WFCompiler.
	// If specified WFTAliasGroupId is not used, the array will be empty.
    std::vector<unsigned char> GetClockUsage(int wftaliasgroup) const;
	// Translate format based clock usage to clock waveform values
    std::vector<unsigned char> GetCompressClockUsage(int data, const std::vector<unsigned char> &usage) const;

    void DebugDump(FILE *file, int indent) const;
    friend class RA_TimesetMap;
    friend class RA_AliasMap;
private:
	// Pointer to my parent
    const ResAllocatorSlice *Parent;
	// Pin pgid I represent
    int Pin;
	// AliasMap assignment from Pattern Namespace
    unsigned int AliasMapId;
	// Composite Cell info - WFTAliasGroup by WFCompiler index
    std::vector<std::vector<GXCellRecord> > CellInfo;
	// GCell to WFTAliasGroup in index 0 and bits for each WFCompiler starting in index 1
    std::map<unsigned int, std::vector<int> > GCellInfo;
	// GCell to Format Table index - indexed by GCell ID
    std::vector<int> PatternData;
	// Scan usage flag
    bool ScanUsed;
	// Dirty flag - Set any time information is submitted or unsubmitted
    bool IsDirty;
	// Transaction count for RA_TimesetMap to tell I've changed
    int TransactionCount;

    void SubmitGCells(int wfcomp, int wftaliasgroup, const std::set<unsigned int> &gcells);
    void UnsubmitGCells(int wfcomp, int wftaliasgroup);

    RA_CCellInfo();					// Disable
    RA_CCellInfo(const RA_CCellInfo &);			// Disable
    RA_CCellInfo &operator=(const RA_CCellInfo &);	// Disable
};

// ***************************************************************************** 
// Resource Allocator class for Pattern Format Table functionality

class RA_AliasMap {
public:
    enum AltDataFields {
        DSPSIUsed = 0x1,	// DSP send Input (drive) bit 0
        DSPSOUsed = 0x2,	// DSP send Output (compare) bit 0
        REGSIUsed = 0x4,	// REG send Input (drive) bit 0
        REGSOUsed = 0x8,	// REG send Output (compare) bit 0
        SCANIUsed = 0x10,	// SCAN Input (drive) bit 0
        SCANOUsed = 0x20,	// SCAN Output (compare) bit 0 and 1
        DASHUsed  = 0x40,       // Dash ("-") alias used
        SendUsed = (DSPSIUsed | DSPSOUsed | REGSIUsed | REGSOUsed)
    };
    RA_AliasMap(int master_pin, const ResAllocatorSlice &parent);
    ~RA_AliasMap();

    bool operator==(const RA_AliasMap &);
    bool operator!=(const RA_AliasMap &);

 	// Resolve Alias usage and insure it fits into the 8 format table locations, make assignments
    bool Resolve();
	// Prepare format table mapping
    bool ExecPrep(const RA_CCellInfo &, bool& modified);

	// Set the UTLAliasMapSupport assigned to this pin
    void SetAliasMap(unsigned int id);
	// Set the Alias usage, will be called for each WFTAliasMapId
    void SetUsage(const std::set<char> &alias_usage);
	// Indicate if this pin has GCells for scan_in or scan_out
    void SetScanUsage(bool scan_in, bool scan_out);


    void DebugDump(FILE *file, int indent) const;
    friend class RA_CCellInfo;
private:
    struct GX_AliasInfo {
         std::set<char> AliasUsage;		// A set so multiple Alias' can be combined
         int AltDataUsage;			// see AltDataFields enum above
         int Data;				// For GX - 0, 1, 256, or 257
         int Direction;				// input = 1, output = 2, mask 3, bidirect = 4, repeat = 5
         int MasterRow;				// Secondary compression: -1 if master
         std::vector<unsigned char> Clock;	// indexed by wfcomp, none = 0
         std::vector<unsigned char> HWClock;	// indexed by wfcomp, none = 0
    };

	// Pointer to my parent
    const ResAllocatorSlice *Parent;
	// Master pin pgid I represent
    int MasterPin;
	// ID of UTLAliasMapSupport for this pin
    unsigned int AliasMapId;
	// Union of Alias usage from RA_CCellInfo
    std::set<char> AliasUsage;
	// Array of structs used to compress Alias usage, indexed by slot
    std::vector<GX_AliasInfo> AliasInfo;
        // Slot assignments, indexed same as AliasInfo, contains one of eight number
    std::vector<int> SlotAssignment;
	// Alias character to assigned Format Table index
    std::vector<int> AliasMapping;
	// Is Clock mode used
    bool InClockMode;
	// Scan usage flags
    bool ScanInUsed;
    bool ScanOutUsed;
	// Dirty flag
    bool IsDirty;
	// Number of WFCompilers in last resolve
    int NumWFComps;

    RA_AliasMap();					// Disable
    RA_AliasMap(const RA_AliasMap &);			// Disable
    RA_AliasMap &operator=(const RA_AliasMap &);	// Disable
};

// ***************************************************************************** 
// Resource Allocator support class for GTS and LTS functionality.

class RA_TimesetMap {
public:
    RA_TimesetMap(const ResAllocatorSlice &parent);
    ~RA_TimesetMap();

	// Submit a GWid based of wfcompiler index
    bool SubmitGWids(int wfcomp, const std::set<unsigned int> &gwids);
	// Submit a Period Expression based on WFTName
    void SubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname, const UTL::Expression &period, bool disable_compression);
	// Unsubmit a Period
    bool UnsubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname);
	// Clear all submissions for a specified wfcompiler
    void Clear(int wfcomp);
	// Indicate an atomic change (such as change of MasterPins)
    void ForceFullResolve();

	// Prepare to Execute, get all software structures up to date
    bool ExecPrep(const std::vector<RA_CCellInfo *> &cell_info);

	// Get LTSAs assigned to a Pin
    const std::vector<int> &GetPLTSAs(int wfcomp) const;
	// Get LTSAs assigned to a Pin
    const std::vector<int> &GetLTSAs(int wfcomp, int master_pin) const;
	// Get global timesets assigned by GWid
    const std::vector<int> &GetGlobalTimesets() const;
	// Examines GWid content to see if pins have same AliasGroup usage through GWids 
    bool GWidCompatible(int pin1, int pin2) const;

    void DebugDump(FILE *file, int indent) const;
private:
    struct GTSInfo {
        std::vector<int> PLTSA;						// Indexed by WFCompiler index - contains period LTSA
        std::vector<std::vector<int> > LTSA;				// Indexed by WFCompiler index then by Pin - contains pin LTSA
        std::set<unsigned int> GWids;					// List of GWids pointing to this location
        bool IsDirty;							// Incremental edit dirty flag

        GTSInfo();
        GTSInfo(const GTSInfo &ot); 
        GTSInfo &operator=(const GTSInfo &ot);
        void Zap();
    };
    struct LTSAInfo {
        std::vector<std::vector<unsigned int> > PVMap;			// Indexed by period LTSA - contains a list of UTLWFTNameSupport Ids
	std::vector<int> PLTSA;						// Indexed by UTLWFTNameSupport Id  - contains period LTSA
        std::vector<std::vector<std::vector<int> > > LTSAMap;		// Indexed by Pin then by pin LTSA, contains a list of WFTAliasGroupIds
        std::vector<std::vector<int> > LTSA;				// Indexed by Pin then by WFTAliasGroupId - contains pin  LTSA
	
        LTSAInfo();
        LTSAInfo(const LTSAInfo &ot); 
        LTSAInfo &operator=(const LTSAInfo &ot);
    };
	// Pointer to my parent
    const ResAllocatorSlice *Parent;
	// List of unique GWids required and wfcompiler index usage
    std::map<unsigned int, std::vector<int> > GWids;
	// Flag per WFCompiler index identifying input submitted
    std::vector<bool> WFCUsed;
	// Period information by WFTRef - indexed by UTLWFTNameSupport ID
	// and then by wfcompiler index
    std::vector<std::vector<UTL::Expression> > Periods;
	// One bit per WFCompiler identifying if they want to disable compression for this WFTRef.
	// Indexed by UTLWFTNameSupport ID, contains an array of 32 bit flags, one per WFCompiler.
    std::vector<std::vector<unsigned int> > DisableCompression;
	// Sums of GWid usage by wfcompiler index
    std::vector<int> GWidSums;
	// List of usage - indexed by gwid_index and then by Pin
    std::vector<std::vector<int> > WFTAliasGroups;
	// Indexed by physical GTS, contains combined usage
    std::vector<GTSInfo> GMap;
	// Indexed by gwid_index - contains GTS assignment
    std::vector<int> GWidAssignments;
	// Indexed by WFCompiler index, contains LTSAInfo
    std::vector<LTSAInfo> LMap;
	// Indexed by UTLWFTNameSupport ID, contains Period GTS - works with current solution
    std::vector<int> PeriodGTSA;
	// Indexed by pin then by WFTAliasGroupId, contains Pin GTS - works with current solution
    std::vector<std::vector<int> > PinGTSA;
	// Dirty flag, set upon Submit, Unsubmit, and Clear
    bool IsDirty;
    bool NeedFullResolve;

    bool DoFullResolve(const std::vector<RA_CCellInfo *> &cell_info, bool disable_all_compression);
    bool DoFullLTSAResolve(const std::vector<RA_CCellInfo *> &cell_info, const std::vector<int> &pins, int &max_gwid, int &max_wft, 
                           std::set<unsigned int> &wfts, std::vector<std::vector<int> > &wftags, std::vector<LTSAInfo> &lmap);
    bool DoIncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info);
    void ResetOutput();
    static int FindGwidLoc(unsigned int gwid, const std::vector<GTSInfo> &gts);
	
    RA_TimesetMap();						// Disable
    RA_TimesetMap(const RA_TimesetMap &);			// Disable
    RA_TimesetMap &operator=(const RA_TimesetMap &);		// Disable
};

// ***************************************************************************** 
// The ResAllocatorSlice object is the main engine for the Resource Allocator 
// functionality. It has multiple sub-objects that provide storage and task 
// implementation based of different needs.  

class ResAllocatorSlice {  
public:  
    ResAllocatorSlice(const ResAllocator &parent, int slice_index, const UTLDigitalSlice &slice);  
    ~ResAllocatorSlice();  
  
	// Get my parent  
    const ResAllocator *GetParent() const;  
    UTL::StringS GetParentName() const;
	// Get my slice index  
    int GetSliceIndex() const;  
	// Get my DigitalSlice  
    const UTLDigitalSlice &GetSlice() const;  
	// Get the number of pins that I support
    int GetNumPins() const;
	// Check a pin to see if I support it
    bool ValidPin(int pin) const;
  
	// Submit pin information, return wftaliasgroup  
    int Submit(int wfcomp, int pin, const GX::GXCellRecord &info, const std::set<unsigned int> &gcells);  
	// Unsubmit pin info by handle  
    bool Unsubmit(int wfcomp, int pin, int wftaliasgroup);  
	// Submit period information 
    void SubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname, const UTL::Expression &period, bool disable_compression);  
	// Unsubmit period  
    bool UnsubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname);  
	// Clear out CompositeCell and Period info for WFCompiler  
    void Clear(int wfcomp);  
	// Submit GWid information, will resubmit as needed
    void SubmitGWids(int wfcomp, const std::set<unsigned int> &gwids);
  
	// Get Master Pin assignment by pgid  
    int GetMasterPin(int pin) const;  
	// Get Master Pin Expression by pgid   - created as needed  
    const UTL::Expression GetMasterPinExpr(int pin) const;
	// Get an Expression for the Pins of the Slice
    const UTL::Expression GetPinsExpr() const; 
	// Prepare to Execute, get all software structures up to date  
    bool ExecPrep();  
	// Execute each section, load as needed into the hardware  
    bool Execute(int wfcomp);  
  
		// Returned information for WFCompiler  
	// Get assigned marker LTSA for pin based on WFTAliasGroupId  
    int GetLTSA(int wfcomp, int pin, int wftaliasgroup) const;  
	// Get all assigned LTSAs for pin, indexed by WFTAliasGroupId  
    const std::vector<int> &GetLTSAs(int wfcomp, int pin) const;  
	// Get the assigned Period LTSA based of WFTName  
    int GetPeriodLTSA(int wfcomp, const UTLWFTNameSupport &wftname) const;  
  
		// return information for Pattern Load driver  
	// One of eight assignment indexed by GCell  
    const std::vector<int> &GetPatternData(int pin) const;  
	// Get global timesets assigned by GWid  
    const std::vector<int> &GetGlobalTimesets() const;  
	// Pattern Select addresses indexed by PSelId  
    const std::vector<int> &GetPatSelectAddr() const;  
	// RPTI addresses indexed by Pattern local index  
    const std::map<unsigned int, int> &GetRPTIAddr() const;  
	// Incremental Pattern edit service, use zero on repeat to clear a value. Use
	// zero on orig_repeat for new vectors.
    int ModifyRPTI(unsigned int PatId, unsigned int repeat, unsigned int orig_repeat);  
	// Get the rpt value for the specified index of rptCount or 0xFFFFFFFF if index is not valid
    unsigned int GetRPTI(int repeat_index) const;
	// Force full timing resolve
    void ForceFullTimingResolve();
	// Get the number of WFCompilers registered with parent
    int GetNumWFCompilers() const;
	// Get my Namespace object
    UTLPatternNamespaceSupport GetNamespace() const;


    int64_t GetPatternDataTransactionCount() const { return PatternDataTransactionCount; }
    void    IncPatternDataTransactionCount() const { 
        ResAllocatorSlice* nonConstThis = (ResAllocatorSlice*)this; 
        nonConstThis->PatternDataTransactionCount++; 
    }
    int64_t GetTransactionCount() { return TransactionCount; }

    void DebugDump(FILE *file, int indent) const;
private:  
	// Back pointer to parent  
    const ResAllocator *Parent;  
	// slice information  
    int SliceIndex;  
    UTLDigitalSlice Slice;  
	// GWid and Period information
    RA_TimesetMap TSMap;
	// Pattern Select info
    RA_PatSelect PatSelect;
	// Repeat Indirect info
    RA_RPTI RepeatI;
	// Pin usage information   - indexed by pgid
    std::vector<RA_CCellInfo *> CCellInfo;  
	// Master pin lookup   - indexed by pgid, contains master pgid  
    std::vector<int> MasterPins;  
	// Master pin groups   - indexed by pgid, contains pingroup expression id  
    std::vector<int> MasterGroups;  
	// AliasMap information   - indexed by pgid, valid only on master pins
    std::vector<RA_AliasMap *> AliasMaps;  
	// Expression id for Pins Expression
    int PinsExprId;
	// Overall dirty flag
    bool IsDirty;
 
    int64_t PatternDataTransactionCount;
    int64_t TransactionCount;
 
	// Process MasterPin calculation  
    bool CalcMasterPins();  
    bool ResolveAliasMaps();
    bool ResolvePatData();
    bool ResolvePatSel();
    bool ResolveRPTI();
	  
    ResAllocatorSlice();						// Disable  
    ResAllocatorSlice(const ResAllocatorSlice &);			// Disable  
    ResAllocatorSlice &operator=(const ResAllocatorSlice &);		// Disable  
};  
 
};	// End of namespace declaration.  

