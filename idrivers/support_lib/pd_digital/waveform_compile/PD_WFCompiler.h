#pragma once
// ***************************************************************************** 
// PD_WFCompiler.h

#include "PD_ResourceAllocator.h"
#include "UTL_ModelSupport.h"

namespace PD {

class WFCompiler;        // forward reference
class WFCompilerSlice;   // forward reference
class WFCGroup;          // forward reference
class AliasGroup;        // forward reference
class PinModeRow;        // forward reference
class ResAllocator;      // forward reference
class ResAllocatorSlice; // forward reference

// ***************************************************************************** 
// Global constants

const int NumWFFormats = 1;
const int WFNormal = 0;
const int NStrobes = 4;

// ***************************************************************************** 

class WFTAliasGroupId { 
public:
    WFTAliasGroupId();
    WFTAliasGroupId(unsigned int id);
    WFTAliasGroupId(unsigned int wftnameid, int aliasgroupid);
    WFTAliasGroupId(const WFTAliasGroupId &);
    ~ WFTAliasGroupId();

    WFTAliasGroupId &operator=(const WFTAliasGroupId &);
    // returns index into the array or negative 1 (-1)
    operator int() const;

    // return valid WFTNameId or UTLBaseWrapper::InvalidID
    unsigned int GetWFTNameId() const;
    // return valid AliasGroupId or negative 1 (-1)
    int GetAliasGroupId() const;
private:
    int ID;
    static std::vector<std::pair<unsigned int, int> > LUTable;
};

// ***************************************************************************** 

struct PDCellRecord { 
    int WFTAliasGroup;      // ID of PD::WFTAliasGroupId 
    int64_t AliasUsage;     // Bit field of indexes into AliasGroup 
    int WFRowId;            // ID of WaveformTable Row 
    int LSBits;             // Bitfield of important Low Speed usage 
 
    PDCellRecord(); 
    PDCellRecord &operator=(const PDCellRecord &ot);
    bool operator==(const PDCellRecord &ot) const;
    bool operator!=(const PDCellRecord &ot) const;
    void Set(int aliasgroup, unsigned int wftref, int wfrowid, int lsbits); 
    bool PatUsageCompatible(const PDCellRecord &) const;
    void Zap();             // clears all members to zero 
    bool Valid() const;     // checks if AliasUsage is greater than zero 
};
// ***************************************************************************** 

const char *GetWFFormatName(int fmt);
enum PD_Marker { 
    IOE,
    STB,
    NMarkers,           // needed for sizing arrays
    NoMarker = NMarkers, // Used for no state and period marker
 };
const char *GetMarkerName(PD_Marker mk);
const char *GetMarkerUserName(PD_Marker mk);

class WaveformData : public UTL_BaseWaveformData {
public:
    WaveformData();
    WaveformData(const WaveformData &);
    ~WaveformData();

    WaveformData operator=(const WaveformData &);

    // Set the marker information in, will return false if the waveform is invalid.
    bool SetEvents(const UTL_StateType *events, PD_Marker *markers, int num_events, int ls_bits);
    // Access of the information
    PD_Marker GetMarker(int index) const;
    int GetLSBits() const;
    void DebugDump(FILE *fptr, int indent) const;
private:
    std::vector<PD_Marker> Markers;
    int LSBits;
};

// ***************************************************************************** 

enum PD_WAGAttributes {
    WA_None    =    0x000000,
    WA_Logic   =    0x1000000,
    WA_KAP     =    0x4000000,
    WA_PatMask =    (WA_Logic | WA_KAP),
    WA_IsDash  =    0x8000000
};

enum PD_PinModeSettings { 
    PM_CmpPat,
    PM_CmpOff,
    PM_LdOff,
    PM_LdActiveLoad,
    PM_LdRLoad,
    PM_NumSettings
};

// ***************************************************************************** 

class WFCompilerManager {
public: 
    WFCompilerManager(); 
    ~WFCompilerManager();
  
    // access to WFCompiler, create as needed 
    WFCompiler *GetWFCompiler(unsigned int id, bool create = true); 
    // interface to events, will create WFCompiler as needed 
    bool ProcessEvent(unsigned int id, UTL_WFC_EXEC_EVENTS event, int data1 = -1, intptr_t data2 = -1); 
    // Access to Active WFCompiler 
    WFCompiler *GetActiveWFCompiler() const; 
 
    // access to default hardware type 
    static int GetHardwareType();
    // get a iPinML filter for the PD hardware types
    static utl_HWAttr GetHardwareTypes();
    // Interface for digital driver to report hardwareType
    static void ReportHWTypes(const std::vector<int> &hwtypes);
    // Generation of Translation Tables - requires at least one 
    // valid hardware type before it will build.
    static bool GenerateTranslationTables(); 
    // Access to TranslationTables 
    const UTL_WaveformLib *GetTranslationTable(bool is_compare);
    // Task under DebugDump event 
    void DebugDump(FILE *file, int indent) const; 
    // Debug Dump of Translation Table
    void DumpTranslationTable(bool is_compare, FILE *fp, int indent);
    // singleton access 
    static WFCompilerManager *instance();
    // Method to support SyncToActiveSite functionality
    void SyncToActiveSites(); 
    void ResetEnableMask();
    void UpdateSetActivePins(const LTXC::Core::Resource& tpRes);
    void UpdateSetCompareMode(const LTXC::Core::Resource& tpRes, bool flag);

    friend class PD::WFCompiler;
private: 
    // Active WFCompiler 
    WFCompiler *ActiveWFCompiler; 
    // To track enabled resources for SyncToActiveSites
    LTXC::Core::Resource EnableMask;
    // To track currently synched sites for SyncToActiveSites
    LTXC::Cosmos::BitMask SynchedSites;
    // Array of WFCompilers indexed by GetID() of UTLWFCompilerSupport
    static std::vector<WFCompiler *> WFComps; 
    // Array of Translation Tables, drive and compare 
    static std::vector<UTL_WaveformLib *> &TransTables();

    static void RemoveWFCompiler(unsigned int id);
    WFCompilerManager(const WFCompilerManager &);                 //no object copies
    WFCompilerManager &operator = (const WFCompilerManager &);    //no object assignments
}; 

// ***************************************************************************** 

class WFCompiler { 
public: 
    WFCompiler(unsigned int id); 
    ~WFCompiler(); 
    // Access to member information
    unsigned int GetID() const; 
    UTLWFCompilerSupport GetGenericCompiler() const;
    int GetNumSlices() const; 
    WFCompilerSlice *GetSlice(int index);    // can return NULL
    int FindSliceIndex(const UTLDigitalSlice &slice) const;

    // Returns the largest pgid plus 1
    int GetNumPgids() const;
    // Given pgid index, returns true if pgid is in WFCompiler Pins.
    // This will return false on NullPin pins.
    bool IsValidPgid(int pin) const;

    // Execute WFCompiler event 
    bool ProcessEvent(UTL_WFC_EXEC_EVENTS event, int data1 = -1, intptr_t data2 = -1); 
    // Task under RESOLVE event 
    bool Resolve(); 
    // Task under COMPILE event 
    bool Compile(); 
    // Task under EXECUTE event 
    bool Execute(); 
    // Task under TestPins event 
    bool ProcessTestPins(); 
    // Task under Compile Info event 
    bool CompileInfo(int pgid) const; 
    // Task under Timing Validate event 
    bool TimingValidate(int indent, bool show_header) const; 
    // Task under DebugDump event 
    void DebugDump(FILE *file, int indent) const;  

    // Resource Manager that represents my data 
    ResAllocator *GetResouceAllocator() const; 
    // Will return index of first Slice reported 
    int SetBoardSlice(int board_index, int slice_index); 
    // return Compiler's index into Resource Allocator
    int GetWFCompilerId() const;
    // Unit test access to PinModeRows
    const PinModeRow *GetPinModeRow(int pin) const;
    int GetPinModeRowIndex(int pin) const;
    // Return a PD specific signature of the PinMode usage
    int GetPinModeSignature(int pgid) const;
    // return PatternSetup name 
    UTL::StringS GetParentName() const; 
    // return resource representing WFCompiler pins across slices
    const LTXC::Core::Resource& GetWFCResource() const;
    // Error formatting routines
    std::string FormatCompressVarianceError(int lookup_id, const std::vector<double> &vals) const;
private: 
    // Same id as UTLWFCompilerSupport and PatternSetup::GetIdentifier 
    unsigned int ID; 
    // Waveform Compiler handle from ResAllocator
    int WFCompId;
    // Transaction count for incremental changes 
    int TransactionCount; 
    // Per slice compiler 
    std::vector<WFCompilerSlice *> Slices; 
    // Indexed by pin pgid number, true if the Pin is used in any slice
    std::vector<bool> ValidPins;
    // Indexed by board segment number, contains Slice index 
    std::vector<int> BoardSlice; 
    // Memory for PinMode Cache
    std::vector<unsigned int> PMCache;
    // PinMode Resources per setting
    std::vector<LTXC::Core::Resource> PMRes;
    // Arbitrary index, contains master slot and board set that shares setup
    std::vector<std::pair<int, std::set<int> > > UniqueSlotUsage;
    // True if Hardware Multisite is used
    bool IsHWMS;
    // PinMode based data arbitrarily indexed
    std::vector<PinModeRow *> PMRows;
    // Indexed by pgid, contains index into PMRows
    std::vector<int> PMRowByPgid;
    // Channel hash values
    unsigned int ChHash1;
    unsigned int ChHash2;
    // Composite high-speed resource of WFCompilerSlice
    LTXC::Core::Resource WFCResource;
    // Non Pattern based resources
    LTXC::Core::Resource NonPatternRes;

    bool failLoopBack;

    // Initial setup and incremental update of WFCompiler structure 
    bool SetupWFCompiler();
    // Validate pin usage
    bool ValidatePinUsage(bool force_rebuild, bool &complete_change);
    bool ResyncPinModes();
    bool ResolvePinModes();
    bool ExecutePinModes();


    friend class WFCompilerSlice;
    friend class PinModeRow;
    WFCompiler(const WFCompiler &);
    WFCompiler &operator=(const WFCompiler &);
};
 
// ***************************************************************************** 
// PD::WFCompilerSlice Class 
// The WFCompilerSlice class represents an UTLDigitalSlice (domain id and data ratio) of the parent WFCompiler. The domain id represents a 
// domain in the MTD (multiple time domains) feature. The data ratio represents an integer frequency ratio within a Pattern section. 
// This is a support class of the WFCompiler class. 

class WFCompilerSlice { 
public: 
    WFCompilerSlice(WFCompiler &parent, int slice_index, const UTLDigitalSlice &slice); 
    ~WFCompilerSlice();

    // return UTLWFCompilerSupport ID of parent 
    unsigned int GetID() const; 
    // return Compiler's index into Resource Allocator
    int GetWFCompilerId() const;
    // return UTLDigitalSlice for this Slice
    const UTLDigitalSlice &GetSlice() const;
    // return PatternSetup slice index for this Slice
    int GetSliceIndex() const;

    // Initial setup and incremental update of WFCompiler structure 
    bool SetupWFCompiler(); 
    // Task under RESOLVE event 
    bool Resolve(); 
    // Task under COMPILE event 
    bool Compile(); 
    // Task under EXECUTE event 
    bool Execute(); 
    // Task under Compile Info event 
    bool CompileInfo(int nslices, int pgid) const; 
    // Task under Timing Validate event 
    bool TimingValidate(int indent = 0) const; 
    // Task under DebugDump event 
    void DebugDump(FILE *file, int indent) const; 
 
    // Will return true if pgid is part of this Slice 
    bool IsValidPgid(int pgid) const; 
    // Will return master pin pgid or -1 if pgid is not valid 
    int GetMasterPin(int pgid) const; 
    // return PatternSetup name 
    UTL::StringS GetParentName() const; 
    // Resource Manager related to my Slice 
    ResAllocatorSlice *GetResourceAllocator() const;
    // Get the Domain Name for the Slice
    UTL::StringS GetDomainName() const;

    // Used to reset the AliasGroups on a specified pin
    void ClearAliasGroups(int pin);
    // Unit test access to PinModeRows
    const PinModeRow *GetPinModeRow(int pin) const;
    // Return a PD specific signature of the PinMode usage
    int GetPinModeSignature(int pgid) const;
    // Return timing values - indexed by gcellid then by PD_Marker - Period in NoMarker slot
    bool GetTiming(int pin, std::vector<std::vector<UTL::FloatM> > &timing, std::vector<int> &ls_bits) const;
    // Unit test access to WFCGroups
    int GetNumGroups() const;
    const WFCGroup *GetGroup(int groupIdx) const;
    // Unit test access to AliasGroups
    int GetNumAliasGroups(int pin) const;
    const AliasGroup *GetGroup(int pin, int aliasgroupIdx) const;
    // Unit test access to MCL handles
    int GetPeriodMCLHandle() const;
    int GetMarkerMCLHandle() const;
    void ResetMCLs();
    // Get compressed expressions if applicable, return -1 otherwise
    int GetCompressedPeriod(int pltsa) const;
    int GetCompressedTiming(int pin, int mk, int lts) const;
    // Error formatting routines
    std::string FormatCompressVarianceError(int lookup_id, const std::vector<double> &vals) const;
private: 
    // Back pointer to parent 
    WFCompiler &Parent; 
    // Parent ID number
    unsigned int ID;
    // slice information 
    int SliceIndex; 
    UTLDigitalSlice Slice; 
    // Pin information, indexed by pgid 
    std::vector<bool> ValidPins; 
    // Master pin lookup - indexed by pgid, contains master pgid 
    std::vector<int> MasterPins; 
    // WFCGroup based data indexed by WFCGroup index or mapped to  UTLWFCGroupSupport ID 
    std::map<unsigned int, WFCGroup *> Groups; 
    // AliasGroupId based data, indexed by pgid, then by WFTAliasGroupId
    std::vector<std::vector<PD::AliasGroup *> > AliasGroups;
    // MasterCellList handles 
    int PeriodMCLHandle; 
    int MarkerMCLHandle; 
    // Expression to use with MCLs for TG_MASK
    int ZeroExprId;
    // Format Table load information - indexed by master pin, contains memory to be written to TG_FMT
    std::vector<std::vector<unsigned int> > FormatTableData;
    // map of RegisterBus UId to array of pairs with index into FormatTableData and Resource
    std::map<int, std::vector<std::pair<int, LTXC::Core::Resource> > > FormatTableRes;
    // map of RegisterBus UId to scatter buffer (one per segment)
    std::map<int, LTXC::Core::DmaScatterBuffer *> FormatTableDma; 
    // Compressed TS info, indexed by PLTSA, contains set of Period LocalExprIds and resolved LocalExprId
    std::vector<std::pair<std::set<int>, int> > CompressedPeriodIds;
    // Indexed by pin, then by LTSA, then by marker, contains set of LocalExprIds and resolve LocalExprId
    std::map<int, std::vector<std::vector<std::pair<std::set<int>, int> > > > CompressedMarkerIds;    
 
    // container for central strobe expressions. indexed by cstb index(0-3) and then timesets(0-63)
    std::vector<std::vector<UTL::Expression> > CStbExprs;

    // Track if this slice has been modified by ResourceAllocator::ExecPrep
    int64_t TransactionTracker;

    // Private methods 
    bool ValidateInputs(); 
    bool ResyncWFCGroups();
    bool ResolveWFCGroups(); 
    bool ResyncAliasGroups();
    bool ResolveAliasGroups(); 
    bool ResolveGWids();
    bool ProcessAliasGroups(const ResAllocatorSlice &RAS);
    bool ProcessPeriodMCL(const ResAllocatorSlice &RAS); 
    bool ProcessPinMCL(const ResAllocatorSlice &RAS); 
    void Zap();
    void PrintPinInfo(int pin, bool in_tval, int indent = 1) const;
    void PrintGWidInfo(int indent = 1) const;
    void ResolveCompression();

    friend class WFCompiler;
    WFCompilerSlice();
    WFCompilerSlice(const WFCompilerSlice &);
    WFCompilerSlice &operator=(const WFCompilerSlice &);
};


// ***************************************************************************** 
// The WFCGroup class stores all PD specific data and provides the service for tasks
// that are specific to WFTRef (UTLWFCGroupSupport) such as periods and clocks.
// This is a support class of the WFCompilerSlice class. 

class WFCGroup { 
public: 
    WFCGroup(unsigned int id, WFCompilerSlice &parent); 
    ~WFCGroup(); 
 
    // Return the UTLWFTNameSupport for this instance
    UTLWFTNameSupport GetWFTName() const;

    // Resolve Task 
    bool ResolvePeriods(); 
    // Get the local Period expression for this WFCGroup
    int GetLocalExprId() const;
    // Get period value 
    double GetPeriod() const; 
    // Reset the class to initial state for incremental update 
    void Zap(); 
    // Returns true if periods is dash "-"
    bool IsPeriodDash() const;
    void DebugDump(FILE *file, int indent = 0) const; 
private: 
    // ID of the UTLWFCGroupSupport this class represents 
    unsigned int ID; 
    // Parent WFCompilerSlice class that created me 
    WFCompilerSlice &Parent; 
    // Expression from the user
    UTL::Expression UserPeriod;
    // Input string for Expression so we can see it change
    std::string UserPeriodStr;
    // Expression ID for local expression created for Master Clock feature.
    int LocalExprId;
    bool IsDash; 
 
    WFCGroup();
    WFCGroup(const WFCGroup &);
    WFCGroup &operator=(const WFCGroup &);
}; 

// ***************************************************************************** 
// The AliasGroup class stores all PD specific data and provides service for tasks 
// that are specific to pins for UTLCCellSupport and AliasGroupId. This is a 
// support class of the WFCompilerSlice class. 

enum AliasGroupStatus {
    AliasGroupNoStatus = 0,
    AliasGroupSetup = 0x1,          // Indicates the CompositeCells were submitted
    AliasGroupResolved = 0x2,       // Indicates the AliasUsage is up to date
    AliasGroupBuilt = 0x4,          // Indicates the Expressions were figured out
    AliasGroupAllResolve = (AliasGroupSetup | AliasGroupResolved | AliasGroupBuilt)
};

class AliasGroup { 
public: 
    AliasGroup(int alias_group_id, int pin, WFCompilerSlice &parent, bool is_dash = false); 
    AliasGroup(const AliasGroup &);
    ~AliasGroup(); 

    AliasGroup &operator=(const AliasGroup &);
    bool operator==(const AliasGroup &) const;
    bool operator!=(const AliasGroup &) const;

    // Get the status of the object
    AliasGroupStatus GetStatus() const;
    // Resolve waveform usage and find choices
    bool Resolve();
    // Finish the resolve using per pin LSBit choice
    bool Build(int lsbit);
    // Return the WFTAliasGroupId this class represents
    int GetWFTAliasGroupId() const;
    // Return the bit field for the low speed modes
    int GetLSBits() const;
    // Get signature of PinMode plus any additions
    int GetLSSignature() const;
    // Return the local expression id for specified Marker or -1 when the
    // marker should be masked.
    int GetLocalExprId(PD_Marker which) const;
    // returns PD_PatAttributes representing usage
    int GetPatUsage() const;
    // return true if WFT this represents is period dash
    bool IsPeriodDash() const;

    // Set the Composite Cells for the group
    void AddCompositeCell(unsigned int id);
    // Get the set of Composite Cells for the group
    const std::set<unsigned int> &GetCompositeCells() const;
    // Append FormatTable data for hardware load
    bool AppendFormatData(std::vector<unsigned int> &fmt_data, const std::vector<int> &pat_lookup, bool &has_dash) const;
    // Error formatting routines
    std::string FormatCompressVarianceError(int mk, double value) const;
    // Set Central Strobe Expr for this group
    void SetCSTBExpr(UTL::Expression expr, int index);
    // Get Central Strobe index for this group
    int GetCSTBIndex() const;
    // Get Central Strobe Exprs for this group
    UTL::Expression GetCSTBExpr() const;
    

    void DebugDump(FILE *file, int indent = 0) const; 
private: 
    // Pointer back to parent Slice object 
    WFCompilerSlice &Parent; 
    // Pin index for me
    int Pin;
    // AliasGroup status bits
    AliasGroupStatus Status;
    // WFTAliasGroupId (AliasGroupId,WFTNameId) this class represents
    int WFTAliasGroup;
    // Alias indexes in AliasGroup as a bit field
    int64_t AliasUsage;
    // Low speed mode choices
    int LSBits;
    // Low speed mode choice for pin
    int LSBitUsed;
    // Low speed Signature plus additions
    int LSSignature;
    // Array of CompositeCells (ID for UTLCCellSupport IDs) this represents
    std::set<unsigned int> CCells;
    // Translation Table index for Compare
    int WaveformLU;
    // Union of timing expressions, assigned to hardware index
    UTL::Expression MergedExprs[NMarkers];
    // Allocated expressions for each user expression
    int LocalExprIds[NMarkers];
    // Pattern types using this AliasGroup, Logic, Scan, KAP
    int PatUsage;
    // True if parent WFT is dash alias
    bool DashWFT;
    // Central Strobe Index
    int CSTBIndex;
    // Central Strobe Expressions
    UTL::Expression CSTBExpr;
    

    void SetStatusBit(int bit);
    void ResetStatusBit(int bit);

    AliasGroup();
};
 
// ***************************************************************************** 
// The PinModeRow class stores all local data and provides service for tasks that are
// specific to UTLPinModeInfoSupport. This is a support class of the WFCompilerSlice class. 

class PinModeRow { 
public: 
    PinModeRow(unsigned int id, WFCompiler &parent); 
    ~PinModeRow(); 
 
    // Get the ID of the UTLPinModeInfoSupport
    unsigned int GetID() const;
    // Get the pins used on this row
    const UTL::PinML &GetPins() const;
    // Compare for functional change
    bool HasChanged(const PinModeRow &ot) const;
    // Validate usage
    bool Validate(); 
    // Resolve the register settings
    bool Resolve();
    // Report the pins for this PMRow
    void ReportPins(const std::set<int> &pins);
    // Build up Pinmode resources
    void Build(std::vector<LTXC::Core::Resource> &pmres);
    // Return a PD specific signature of the PinMode usage
    int GetPinModeSignature() const;
    // Return a string representing the user mode setup
    std::string GetUserDesc() const;

    void DebugDump(FILE *file, int indent = 0) const; 
private: 
    // Pointer back to parent object 
    WFCompiler &Parent; 
    // ID of UTLPinModeInfoSupport class 
    unsigned int ID;
    // Pin group for loading information
    std::set<int> PinSet;
    UTL::PinML Pins;
    // Cache of PinModeRow values, transferred on Validate
    UTL::PINMODE_COMPARE Compare;
    UTL::PINMODE_LOAD Load;
    bool IsDirty;
 
    PinModeRow();
    PinModeRow(const PinModeRow &);
    PinModeRow &operator=(const PinModeRow &); 
}; 
}; // End PD namespace 
