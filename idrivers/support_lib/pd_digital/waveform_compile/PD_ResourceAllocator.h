#pragma once
// ***************************************************************************** 
// PD_ResourceAllocator.h
// There is an instanct of a Resource Allocator per Pattern Namespace definition.
// This class services and allocates tester resources for all PatternSetup objects
// that share the same Pattern Namespace.

#include "support_lib/pd_digital/pattern/PD_Opcode.h" // for PD_RPTiVecInfo

namespace PD {

class ResAllocator;         // forward declaration
class ResAllocatorSlice;    // forward declaration
class RA_RPTI;              // forward declaration
class RA_CCellInfo;         // forward declaration
class RA_AliasMap;          // forward declaration
class RA_TimesetMap;        // forward declaration
class WFCompiler;           // forward declaration
struct PDCellRecord;        // forward declaration

enum PDMarkerFlags {
    PDMarkerTSMask      = 0x0000FFFF, //Timeset mask
    PDMarkerCSTB0Flag   = 0x00010000, //TG_CSTB0 flag
    PDMarkerCSTB1Flag   = 0x00020000, //TG_CSTB1 flag
    PDMarkerCSTB2Flag   = 0x00040000, //TG_CSTB2 flag
    PDMarkerCSTB3Flag   = 0x00080000, //TG_CSTB3 flag
    PDMarkerKAPFlag     = 0x00100000, //this timeset is for KAP
    PDMarkerMaskSFlag   = 0x00200000, //Mask STB for this timeset
    PDMarkerMaskAFlag   = 0x00400000  //TG_MASK - do all timesets
};
const unsigned int PD_NumGTS = 64;
const unsigned int PD_NumLTS = 64;

// ***************************************************************************** 
// The PD Resource Allocator Manager will be accessed via a singleton interface.  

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
    static long double GetMarkerLSB()       { return MarkerLSB; }
    static long double GetMarkerMulti()     { return MarkerMulti; }
    static long double GetHalfMarkerLSB()   { return HalfMarkerLSB; }
    static long double GetPeriodLSB()       { return PeriodLSB; }
    static long double GetPeriodMulti()     { return PeriodMulti; }
    static long double GetHalfPeriodLSB()   { return HalfPeriodLSB; }
    static long double GetMinPeriod()       { return MinPeriod; }
    static long double GetMaxPeriod()       { return MaxPeriod; }
    static long double GetMarkerRetrigger() { return MarkerRetrigger; }
    static void UpdateMasterClock(const long double &ratio);
    // Submit a list of timesets, returns the tset number
    static int SubmitTimesets(const std::set<int> &list);
        // Return a list of timesets based on tset number
    static const std::set<int> &GetTimesets(int timeset);
    // MasterCellList support
    // Register name to MCL register id number - returns -1 if register is not found
    static int GetPDTimingReg(const char *reg_name);
    // return name of MCL register id number - returns "" if regiter id is not found 
    static const char *GetPDTimingRegName(int reg);
    // Execution callback for executing timing on PD
    static void ExecPDTiming(int reg, const utl_IPinML &pins, const UTL::FloatM &value, int timeset);
    // Stored State event handler
    static bool ProcessSSEvent(int task, unsigned int ssid);
    // All PD Resources, indexed by slot and then by segment where 0 is all segments, 1 = SEG1, 2 = SEG2, 3 = SEG3, 4 = SEG4
    static const std::vector<std::vector<LTXC::Core::Resource> > &GetAllPDResources();
    // All PD Resources, indexed by Core::Resource UId number
    static const std::map<int, LTXC::Core::Resource> &GetAllPDResourceByUid();
    // Concurrent Test support
    static void ReportPatSetup(int ProgSection, int PatSetupId);
    static const LTXC::Core::Resource &GetSegmentResources();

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
    // Array of ResAllocators indexed by GetID() of UTLPatternNamespaceSupport  
    std::vector<PD::ResAllocator *> ResAllocs; 
    // static members
    static long double MarkerLSB;                     // LSB of Markers - value around 1.25ns
    static long double MarkerMulti;                   // 1 over the LSB so FPU can use multiplication
    static long double HalfMarkerLSB;                 // Half of LSB of Markers
    static long double PeriodLSB;                     // LSB of Period - value around 9.7ps
    static long double PeriodMulti;                   // 1 over the LSB so FPU can use multiplication
    static long double HalfPeriodLSB;                 // Half of LSB of Period - value around 4.65ps
    static long double MinPeriod;                     // Minimum period 
    static long double MaxPeriod;                     // Maximum period 
    static long double MarkerRetrigger;               // Marker Retrigger 
    static long double MasterClockRatio;              // Current ratio of the master reference clock - default to 1.0
    static int CurrentSSId;                           // if >= 0 then we are currently recording StoredStates
    static std::vector<int> SSId2Index;               // indexed by StoredState ID, contains local index
    static std::vector<int> SSIdStack;                // Available localids that were deleted
    static std::vector<std::vector<SSContents> > SSContent;  // Content for StoredStates, indexed by ss index, contains callback info
    static std::vector<std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> > > SSDmaInfo;  // indexed by ss index then by Uid
    static std::vector<LTXC::Core::Resource> AllPDByPatSetup;  // Indexed by PatSetupId + 1, contains resources, location zero contains all segments
    static std::map<int, LTXC::Core::Resource> AllPDByUid;  // Map of Uid to Resource
    static std::vector<int> PatSetupBySection;          // Indexed by section number, contains PatSetupId
    static std::vector<std::vector<LTXC::Core::Resource> > AllPDBySlot;  // All PD Resources by slot, the (0 = board, 1 = seg1, 2 = seg2, 3 = seg3)

    static void CloseSS();
    void RemoveResourceAllocator(unsigned int id);
    ResAllocatorManager(const ResAllocatorManager &);  
    ResAllocatorManager &operator=(const ResAllocatorManager &);  

    // wfc pins
    std::vector<int> PgidToSignalIdVector;
    int SignalCount;
    std::vector<int> RemovedIds;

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
    PD::ResAllocatorSlice *GetSlice(int slice_index);  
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
// Resource Allocator support class for Repeat Indirect (RPTI) functionality.

class RA_RPTI {
public:
    RA_RPTI(const ResAllocatorSlice &parent);
    ~RA_RPTI();

    // Submit repeat values for a Pattern
    void Submit(const std::map<unsigned int, std::vector<PD_RPTiVecInfo> > &repeats);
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

    RA_RPTI();
    RA_RPTI(const RA_RPTI &);
    RA_RPTI &operator=(const RA_RPTI &);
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
    int Submit(int wfcomp, const PDCellRecord &info, const std::set<unsigned int> &gcells);
    // Remove information based off handle
    bool Unsubmit(int wfcomp, int wftaliasgroup);

    // Access to the PDCellRecords
    const PDCellRecord &GetInfo(int wfcomp, int wftaliasgroup) const;
    // Get the largest WFTAliasGroupId on the specified pin
    int GetMaxWFTAliasGroup(int pin) const;

    // Will process the PatternData table
    bool ExecPrep(const RA_AliasMap &);
    // Access for Pattern Load driver to get Pattern Data lookup.
    // Indexed by GCell ID, contains one of eight assignment.
    const std::vector<int> &GetPatternData() const;

    bool GetAliasInfo(unsigned int &amap, std::set<char> &alias_usage) const;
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
    std::vector<std::vector<PDCellRecord> > CellInfo;
    // GCell to WFTAliasGroup in index 0 and bits for each WFCompiler starting in index 1
    std::map<unsigned int, std::vector<int> > GCellInfo;
    // GCell to Format Table index - indexed by GCell ID
    std::vector<int> PatternData;
    // Dirty flag - Set any time information is submitted or unsubmitted
    bool IsDirty;
    // Transaction count for RA_TimesetMap to tell I've changed
    int TransactionCount;

    void SubmitGCells(int wfcomp, int wftaliasgroup, const std::set<unsigned int> &gcells);
    void UnsubmitGCells(int wfcomp, int wftaliasgroup);

    RA_CCellInfo();  // Disable
    RA_CCellInfo(const RA_CCellInfo &);  // Disable
    RA_CCellInfo &operator=(const RA_CCellInfo &);  // Disable
};

// ***************************************************************************** 
// Resource Allocator class for Pattern Format Table functionality

class RA_AliasMap {
public:
    enum AltDataFields {
        DASHUsed  = 0x40,       // Dash ("-") alias used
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

    void DebugDump(FILE *file, int indent) const;
    friend class RA_CCellInfo;
private:
    struct PD_AliasInfo {
         std::set<char> AliasUsage;  // A set so multiple Alias' can be combined
         int AltDataUsage;           // see AltDataFields enum above
         int Data;                   // For PD - 0, 1, 256, or 257
         int Direction;              // input = 1, output = 2, mask 3, bidirect = 4, repeat = 5
         int MasterRow;              // Secondary compression: -1 if master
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
    std::vector<PD_AliasInfo> AliasInfo;
        // Slot assignments, indexed same as AliasInfo, contains one of eight number
    std::vector<int> SlotAssignment;
    // Alias character to assigned Format Table index
    std::vector<int> AliasMapping;
    // Dirty flag
    bool IsDirty;
    // Number of WFCompilers in last resolve
    int NumWFComps;

    RA_AliasMap();
    RA_AliasMap(const RA_AliasMap &);
    RA_AliasMap &operator=(const RA_AliasMap &);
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
        std::vector<int> PLTSA;  // Indexed by WFCompiler index - contains period LTSA
        std::vector<std::vector<int> > LTSA;  // Indexed by WFCompiler index then by Pin - contains pin LTSA
        std::set<unsigned int> GWids;  // List of GWids pointing to this location
        bool IsDirty;  // Incremental edit dirty flag

        GTSInfo();
        GTSInfo(const GTSInfo &ot); 
        GTSInfo &operator=(const GTSInfo &ot);
        void Zap();
    };
    struct LTSAInfo {
        std::vector<std::vector<unsigned int> > PVMap;  // Indexed by period LTSA - contains a list of UTLWFTNameSupport Ids
        std::vector<int> PLTSA;  // Indexed by UTLWFTNameSupport Id  - contains period LTSA
        std::vector<std::vector<std::vector<int> > > LTSAMap;  // Indexed by Pin then by pin LTSA, contains a list of WFTAliasGroupIds
        std::vector<std::vector<int> > LTSA;  // Indexed by Pin then by WFTAliasGroupId - contains pin  LTSA
 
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

    RA_TimesetMap();
    RA_TimesetMap(const RA_TimesetMap &);
    RA_TimesetMap &operator=(const RA_TimesetMap &);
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
    int Submit(int wfcomp, int pin, const PD::PDCellRecord &info, const std::set<unsigned int> &gcells);  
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
    // Repeat Indirect info
    RA_RPTI RepeatI;
    // Pin usage information    indexed by pgid
    std::vector<RA_CCellInfo *> CCellInfo;  
    // Master pin lookup    indexed by pgid, contains master pgid  
    std::vector<int> MasterPins;  
    // Master pin groups    indexed by pgid, contains pingroup expression id  
    std::vector<int> MasterGroups;  
    // AliasMap information    indexed by pgid, valid only on master pins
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
  
    ResAllocatorSlice();
    ResAllocatorSlice(const ResAllocatorSlice &);
    ResAllocatorSlice &operator=(const ResAllocatorSlice &);
};  
 
}; // End of namespace declaration.  
