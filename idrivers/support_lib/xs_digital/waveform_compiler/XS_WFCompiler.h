#pragma once
// ***************************************************************************** 
// XS_WFCompiler.h

#include "XS_ResourceAllocator.h"
#include <vector>
#include <set>
#include <map>
#include <Vx6_Attr.hxx>


namespace XS {

class WFCompiler; 			// forward reference
class WFCompilerSlice; 		// forward reference
class WFCGroup; 			// forward reference
class AliasGroup; 			// forward reference
class PinModeRow; 			// forward reference
class ResAllocator;			// forward reference
class ResAllocatorSlice;	// forward reference
 
// ***************************************************************************** 
// Global constants

const int NumAsyncClocks = 4;			// maximum number of Async clocks from use model
const int MaxPeriodValues = NumAsyncClocks + 1;	// one for the period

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

struct XSCellRecord { 
    int WFTAliasGroup;   	// ID of XS::WFTAliasGroupId 
    int64_t AliasUsage;  	// Bit field of indexes into AliasGroup 
    int WFRowId;	     	// ID of WaveformTable Row 
    int LSBits;	     		// Bitfield of important Low Speed usage 
 
    XSCellRecord(); 
    XSCellRecord &operator=(const XSCellRecord &ot);
    bool operator==(const XSCellRecord &ot) const;
    bool operator!=(const XSCellRecord &ot) const;
    void Set(int aliasgroup, unsigned int wftref, int wfrowid, int lsbits); 
    void Zap();	     			// clears all members to zero 
    bool Valid() const;  		// checks if AliasUsage is greater than zero 
    PinConfig GetConfig() const;	// returns PinConfig from within LSBits
};

// ***************************************************************************** 

enum XS_Marker {
    tgD1,
    tgD2,
    tgD3,
    tgD4,
    tgR1,
    tgR2,
    tgR3,
    tgR4,
    NMarkers,		// needed for sizing arrays below
    NoMarker = NMarkers
};
const char *GetMarkerName(int mk);
const char *GetMarkerUserName(int mk);

// ***************************************************************************** 

enum MSD_EventTypes {
    MSD_InvalidEvent = 0,
    MSD_DriveDataLow = 1,
    MSD_DriveDataHigh,
    MSD_CompareDataLow,
    MSD_CompareDataHigh,
    MSD_CompareDataMidBand,
    MSD_CompareDataValid,
    MSD_CompareMask,
    MSD_RepeatLastDataState,
    MSD_NumWFEvents,
    MSD_DSPSend = MSD_NumWFEvents,
    MSD_DSPCompare,
    MSD_RegSend,
    MSD_RegSendInvert,
    MSD_RegCompare,
    MSD_RegCompareInvert,
    MSD_EndEvents
};

enum MSD_EdgeType {
    MSD_ET_Unknown,
    // Drive DataEdge types
    MSD_ET_DriveData,
    MSD_ET_DriveReturn,
    MSD_ET_DrivePrecede,
    MSD_ET_DriveData2,
    // Drive IOEdge types
    MSD_ET_DriveIOStart,
    MSD_ET_DriveIOReturn,
    // Compare IOEdge types
    MSD_ET_CompareIOStart,
    MSD_ET_CompareIOReturn,
    // Compare DataEdge types
    MSD_ET_CompareData,
    MSD_ET_CompareClose,
    MSD_ET_MAX_EdgeType
};
const char *GetUserEdgeName(MSD_EdgeType etype);

enum DriverState {
    ImpliedDriverOn,
    DriverOn,
    LastDriverState
};

enum MarkerType {
    DriveOnTime,
    DrivePrecedeTime,
    DriveDataTime,
    DriveReturnTime,
    DriveOffTime,
    CompareDataTime,
    CompareReturnTime
};

enum PeriodType {
    T0Period,
    T0Frequency,
    C0Period,
    C0Frequency
};

enum WFCompilerFilter {
    TSF_PatGen1 =	0x00100000,		// FX1, FX-HV
    TSF_PatGen2_4CM =	0x00200000,		// FX2, FX-HS 4 channel mode
    TSF_PatGen2_8CM =	0x00300000,		// FX2, FX-HS 8 channel mode
    TSF_PatGen1_2_4CM = 0x00400000,		// FX1, FX-HV, FX2, FX-HS, 4 channel mode
    TSF_MASK = 		0x00F00000,
};

enum DR_EdgeTypes {
    DR_Off,				// Start Drive and Compare IO
    DR_On,
    DR_NumIO,
    DR_NoAction = DR_NumIO,	// Start of Drive only
    DR_Low,
    DR_High,
    DR_Data,
    DR_DataNot,
    DR_Data2,
    DR_Data2Not,
    DR_Data3,
    DR_Data3Not,
    DR_Combined,			// Combined drive and on events
    DR_OnLow = DR_Combined,
    DR_OnHigh,
    DR_OnData,
    DR_OnDataNot,
    DR_NumEdgeTypes
};

enum CP_EdgeTypes {
    CP_NoAction,
    CP_CELow,			// Edges
    CP_CEHigh,
    CP_CEData,
    CP_CEDataNot,
    CP_CEData2,
    CP_CEData2Not,
    CP_CEData3,
    CP_CEData3Not,
    CP_CEFloat,
    CP_CEValid,
    CP_NumSingle,
    CP_CWLow = CP_NumSingle,	// Windows
    CP_CWHigh,
    CP_CWData,
    CP_CWData2,
    CP_CWFloat,
    CP_CWValid,
    CP_CWClose,
    CP_NumEdgeTypes,
    CP_Off,				// Needed for IO in stream
    CP_On
};

enum LSModes {
    LS_Off,
    LS_Low,
    LS_High,
    LS_Pat2,				// D2R2
    LS_Pat3,				// D3R1
    LS_Pat4,				// EWM and D4R0
    NumLSModes
};

const char *GetLSModesName(const LSModes &mode, bool is_hd = false);

const int LSWFAll = (1 << NumLSModes) - 1;

enum IOModes {
    IO_None,
    IO_Bidirect,
    IO_Input,
    IO_Output,
    NumIOModes
};

enum AliasAttributes {
    AADrive =		0x001,			// Drive Alias or CCell
    AACompare =		0x002,			// Compare Alias or CCell
    AAScanIn =		0x004,			// Input scan
    AAScanOut = 	0x008,			// Output can
    AAScanMask =	(AAScanIn | AAScanOut),			// Scan bits
    AADSPIn =		0x010,			// Input DSP send
    AADSPOut =		0x020,			// Output DSP send
    AADSPMask =		(AADSPIn | AADSPOut),			// DSP send bits
    AAREGIn =		0x040,			// Input REG send
    AAREGOut = 		0x080,			// Output REG send
    AAREGMask =		(AAREGIn | AAREGOut),			// REG send bits
};

class WavesetId {
public:
    WavesetId();
    WavesetId(unsigned int info);
    WavesetId(int wftagid, int data, int direction);
    WavesetId(const WavesetId &ot);
    ~WavesetId();

    WavesetId &operator=(const WavesetId &ot);
    operator unsigned int() const;

    bool operator==(const WavesetId &ot) const;
    bool operator!=(const WavesetId &ot) const;

    void SetData(int data);					// will assign data value
    void SetDirection(int dir);					// will assign direction (UTLAliasMapSupport::UTLAliasDirection)
    void SetWFTAliasGroupId(int wftagid);			// will assign WFTAliasGroupId

    int GetData() const;					// will return data value
    int GetDirection() const;					// will return direction (UTLAliasMapSupport::UTLAliasDirection)
    int GetWFTAliasGroupId() const;				// will return WFTAliasGroupId
    int GetDataAndDirection() const;				// will return data and direction without WFTAliasGroupId

    bool SameDataAndDirection(const WavesetId &ot) const;	// will return true if the data and direction are the same

    bool Valid() const;
    void Zap();

private:
    unsigned int Word;
};

// ***************************************************************************** 

struct XSWavesetInfo {
    WavesetId Waveset;			// Data, direction, and WFTAliasGroupId
    unsigned int Flags;			// Scan, DSP send, REG send, etc.
    std::set<unsigned int> GCells;	// Set of GCells this represents

    XSWavesetInfo();
    bool operator==(const XSWavesetInfo &ot) const;
    bool operator!=(const XSWavesetInfo &ot) const;
    void Zap();
    bool Valid() const;			// looks for Direction set in AliasInfo
};

// ***************************************************************************** 

struct MSDValidAlias {
    int AliasMapData;                                       // Data for matching with AliasMap
    UTLAliasMapSupport::UTLAliasDirection AliasMapDir;      // Direction for matching with AliasMap
    UTLAliasMapSupport::UTLAliasSource AliasMapSource;      // Pattern source for matching with AliasMap
    MSD_EventTypes Event;                                   // MSD specific event type
    const char *EventName;                                  // String name of event type
    bool ValidForInput;                                     // true if Alias is valid for input cycle
    bool ValidForOutput;                                    // true if Alias is valid for output cycle
    bool ValidForBidirect;                                  // true if Alias is valid for bidirect cycle
    bool ValidForKeepAlive;                                 // true if Alias is valid for KAP
    int Data0or1;                                           // Data orientation of Alias, either 0 or 1
    int PatData;                                            // Pattern data for MSD hardware mode
    int PatSelect;                                          // Pattern select data for CPM memory
};

// ***************************************************************************** 

class WaveformData : public UTL_BaseWaveformData {
    public:
        WaveformData();
        WaveformData(const WaveformData &);
        ~WaveformData();

        bool SetEvents(const UTL_StateType *Arr, const MSD_EdgeType *edge_types, int num_events, int ndata, int lsmodes, IOModes iomode);
        int GetLSModes() const;
        MSD_EdgeType GetEdgeType(int num) const;

        void DebugDump(FILE *file = stdout, int indent = 0) const;
    private:
        std::vector<MSD_EdgeType> EdgeTypes;
        int NData;
        int LSModes;
        IOModes IOMode;
};

// ***************************************************************************** 

class WFCompilerManager {
public: 
    enum TTTypes {
        HW_Drive,                               // 16 pin table for Drive
        HW_Compare,                             // 16 pin table for Compare
        HD_Drive,                               // 32 pin table for Drive
        HD_Compare,                             // 32 pin table for Compare
        X4_Drive,                               // evX4 table for Drive
        X4_Compare,                             // evX4 table for Compare
        X8_Drive,                               // evX4 table for Drive
        X8_Compare,                             // evX4 table for Compare
        NUM_TTTypes
    };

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
		// get a iPinML filter for the XS hardware types
    static utl_HWAttr GetHardwareTypes();
		// Generation of Translation Tables - requires at least one 
		// valid hardware type before it will build.
    static bool GenTranslationTables(const std::vector<int> &hwtypes); 
		// Get user name of TranslationTable
    static const char *GetTranslationTableName(TTTypes type);
		// Access to TranslationTables 
    const UTL_WaveformLib &GetTranslationTable(TTTypes type);
		// Debug Dump of Translation Table
    void DumpTranslationTable(TTTypes type, FILE *fp, int indent);
		// singleton access 
    static WFCompilerManager *instance();
    friend class XS::WFCompiler;
private: 
		// Active WFCompiler 
    WFCompiler *ActiveWFCompiler; 
		// Array of WFCompilers indexed by GetID() of UTLWFCompilerSupport
//    static std::vector<WFCompiler *> WFComps; 
    static std::vector<WFCompiler *>& GetWFComps(); 
		// Array of Translation Tables, drive and compare 
//    static std::vector<UTL_WaveformLib *> TranslationTables;
    static std::vector<UTL_WaveformLib *>& GetTranslationTables();
		// representative hardware type ids - future support for addition XS instruments 
    static std::vector<int> HardwareTypes;
		// Translation Table names
    static std::vector<std::string> TransTableNames;

    static void RemoveWFCompiler(unsigned int id);
    WFCompilerManager(const WFCompilerManager &); 			//no object copies			 
    WFCompilerManager &operator = (const WFCompilerManager &);  	//no object assignments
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
    WFCompilerSlice *GetSlice(int index);				// can return NULL
    int FindSliceIndex(const UTLDigitalSlice &slice) const;

		// Returns the largest pgid plus 1
    int GetNumPgids() const;
		// Given pgid index, returns true if pgid is in WFCompiler Pins.
		// This will return false on NullPin pins.
    bool IsValidPgid(int pin) const;
		// Get the interpretted PinConfig for specified pin
    PinConfig GetPinConfig(int pin) const;

	// Execute WFCompiler event 
    bool ProcessEvent(UTL_WFC_EXEC_EVENTS event, int data1 = -1, intptr_t data2 = -1); 
	// Task under RESOLVE event 
    bool Resolve(bool update); 
	// Task under POST_RESOLVE event 
    bool PostResolve(bool update);     
	// Task under COMPILE event 
    bool Compile(bool update); 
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
    ResAllocator *GetResourceAllocator() const; 
	// Will return index of first Slice reported 
    int SetBoardSlice(int board_index, int slice_index); 
        // return Compiler's index into Resource Allocator
    int GetWFCompilerId() const;
	// Return LS attribute for specified pin. Will fault if the
	// pin is not within 0 >= pin < NumPgids.
    Vx6_Attr &GetLSAttr(int pin) const;
	// Return a XS specific signature of the PinMode usage
    int GetPinModeSignature(int pgid) const;
	// Unit test access to PinModeRows
    const PinModeRow *GetPinModeRow(int pin) const;
	// Unit test access to PMRowByPgid
    int GetPinModeRowIndex(int pin) const;
	// return PatternSetup name 
    const char *GetParentName() const; 
	// Clear the Low Speed Stored States
    void ClearLSSS();
        // Returns true if specified pin is marked for FX2 HW issue
    bool HasFX2HWIssue(int pin) const;
	// Expression programmed to 0s
    const UTL::Expression GetT0Expr() const;
	// Return if we have real pins
    bool HasXSPins() const;
	// Indexed by pin, contains mux partner pin number or -1 if mux is not enabled on pin.
    const std::vector<int> &GetMuxPartners() const;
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
    std::vector<PinConfig> PinConfigs;
	// Indexed by board segment number, contains Slice index 
    std::vector<int> BoardSlice; 
	// PinMode based data arbitrarily indexed
    std::vector<PinModeRow *> PMRows;
	// Indexed by pgid, contains index into PMRows
    std::vector<int> PMRowByPgid;
	// Attribute array for pins
    std::vector<Vx6_Attr> LSAttrs;
	// Array of Ids for stored states, 3 groups (Drive, Compare, CompareOff) of ev_MaxSite (all possible sites) Ids
    std::vector<int> SSIds;
	// PinGroup identifying FX2 pins in HW mode
    UTL::PinML HWFX2Pins;
	// Id for a global expression used as a filler in MCL
    int T0ExprId;
	// True if HWMS is used
    bool IsHWMS;
	// True if there are any real pins
    bool HasRealPins;
	// indexed by pin, contains mux partner
    std::vector<int> MuxPartners;
         // pgid   HWMode
    std::map<int, WFCHWModes> GlobalHWModesMap;

        //PreResolve WFCompiler to calculate per pin hw mode and submit to resource allocator
    bool PreResolve();	
	// Initial setup and incremental update of WFCompiler structure 
    bool SetupWFCompiler();
	// Validate pin usage
    bool ValidatePinUsage(bool &need_rebuild);
    bool ResyncPinModes();
    bool ResolvePinModes();
    bool ExecutePinModes(bool load_ss = true);
    WFCHWModes CalculateHWMode(int pin) const;
    bool RebuildBoardInfo();
    bool ResolveHWMode();

    friend class WFCompilerSlice;
    WFCompiler(const WFCompiler &);								// Disable 
    WFCompiler &operator=(const WFCompiler &);				// Disable 
};
 
// ***************************************************************************** 
// XS::WFCompilerSlice Class 
// The WFCompilerSlice class represents an UTLDigitalSlice (domain id and data ratio) of the parent WFCompiler. The domain id represents a 
// domain in the MTD (multiple time domains) feature. The data ratio represents an integer frequency ratio within a Pattern section. 
// There is no hardware based frequency modes in XS1 so the data ratio feature can only be accomplished by using separate sections. 
// This is a support class of the WFCompiler class. 

class WFCompilerSlice {
public: 
    WFCompilerSlice(WFCompiler &parent, int slice_index, const UTLDigitalSlice &slice); 
    ~WFCompilerSlice();

	// return UTLWFCompilerSupport ID of parent 
    unsigned int GetID() const; 
        // return Compiler's index into Resource Allocator
    int GetWFCompilerId() const;
	// Get my parent
     WFCompiler &GetParent() const;
	// return UTLDigitalSlice for this Slice
    const UTLDigitalSlice &GetSlice() const;
	// return PatternSetup slice index for this Slice
    int GetSliceIndex() const;

	// Initial setup and incremental update of WFCompiler structure 
    bool SetupWFCompiler(); 
	// Task under RESOLVE event 
    bool Resolve(bool update); 
	// Task under COMPILE event 
    bool Compile(bool update); 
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
    const char *GetParentName() const; 
	// Resource Manager related to my Slice 
    ResAllocatorSlice *GetResourceAllocator() const;
        // Get the Domain Name for the Slice
    const char *GetDomainName() const;

	// Returns period value based on id of UTLWFTNameSupport and clock number (0 - 4)
    double GetPeriod(unsigned int wftnameid, int clock) const;
	// Returns the union of all the LSBit selections
    int GetLSBitUnion(int pin) const;
	// Return timing values - indexed by gcellid then by XS_Marker - Period in NoMarker slot
    bool GetTiming(PinConfig conf, int pin, std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const;
	// Unit test access to WFCGroups
    int GetNumGroups() const;
    const WFCGroup *GetGroup(int groupIdx) const;
	// Clear out AliasGroups for a pin that is changing
    void ClearAliasGroups(int pin);
	// Unit test access to AliasGroups
    int GetNumAliasGroups(int pin) const;
    const AliasGroup *GetGroup(int pin, int aliasgroupIdx) const;
	// Unit test access to MCL handles
    int GetPeriodMCLHandle() const;
    int GetMarkerMCLHandle() const;
	// Get compressed expressions if applicable, return -1 otherwise
    int GetCompressedPeriod(int pltsa, int clock) const;
    int GetCompressedTiming(int pin, int wfc, int mk, int lts) const;
	// Will return a set of AliasGroups that were compressed together for this pin, optionally scoped by marker
    std::set<int> GetCompressAliasGroups(int pin, int wfc, int lts, int mk = -1) const;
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
	// Union of the Configs from all pins. Used by Groups.
    PinConfig OverallConfig;
	// Pin configuration and validity, indexed by pgid 
    std::vector<PinConfig> PinConfigs; 
	// Master pin lookup - indexed by pgid, contains master pgid 
    std::vector<int> MasterPins; 
	// WFCGroup based data indexed by WFCGroup index or mapped to  UTLWFCGroupSupport ID 
    std::map<unsigned int, WFCGroup *> Groups; 
	// AliasGroupId based data, indexed by pgid, then by WFTAliasGroupId
    std::vector<std::vector<XS::AliasGroup *> > AliasGroups;
	// Union of LSBit choices by pin
    std::vector<int> LSBitUnion;
	// MasterCellList handles 
    int PeriodMCLHandle; 
    int MarkerMCLHandle; 
	// Flag indicating the DASH is used
    bool HasDash; 
	// Resource transaction count at last resolve of RA
    unsigned int RA_Transaction;
	// Compressed TS info, indexed by PLTSA, then by clock, contains set of Period LocalExprIds and resolved LocalExprId
    std::vector<std::vector<std::pair<std::set<int>, int> > > CompressedPeriodIds;
	// Indexed by pin, then by LTSA, then by WFCTypes, then by marker, contains set of LocalExprIds and resolve LocalExprId
    std::map<int, std::vector<std::vector<std::vector<std::pair<std::set<int>, int> > > > > CompressedMarkerIds;
        //  pgid          WFCGroup  List of Aliases
    std::map<int, std::map<int , std::set<char> > > AliasUsageInfo;

		// Private methods 
    bool ValidateInputs(); 
    bool ResyncWFCGroups();
    bool ResolveWFCGroups(); 
    bool ResyncAliasGroups();
    bool ResolveAliasGroups(); 
    bool ProcessPeriodMCL(const ResAllocatorSlice &RAS); 
    bool ProcessPinMCL(const ResAllocatorSlice &RAS); 
    void Zap();
    void PrintPinInfo(int pin, bool in_tval, int indent = 1) const;
    void ResolveCompression();

    friend class WFCompiler;
    WFCompilerSlice();   					// Disable 
    WFCompilerSlice(const WFCompilerSlice &);  			// Disable 
    WFCompilerSlice &operator=(const WFCompilerSlice &);  	// Disable 
};


// ***************************************************************************** 
// The WFCGroup class stores all XS specific data and provides the service for tasks
// that are specific to WFTRef (UTLWFCGroupSupport) such as periods and clocks.
// This is a support class of the WFCompilerSlice class. 

class WFCGroup { 
public: 
    WFCGroup(unsigned int id, WFCompilerSlice &parent); 
    ~WFCGroup(); 
 
        // Return the UTLWFTNameSupport for this instance
    UTLWFTNameSupport GetWFTName() const;

	// Resolve Task 
    bool ResolvePeriods(int clock_mask); 
	// Get the number of clock edges available
    int GetNumClocks() const;
	// Get the local Period expression for this WFCGroup
    int GetLocalExprId(int clock) const;
	// Get period value 
    double GetPeriod(int clock) const; 
	// Reset the class to initial state for incremental update 
    void Zap(); 
	// returns true if I belong to a WFTRef "-"
    bool IsPeriodDash() const;
	 
    void DebugDump(FILE *file, int indent = 0) const; 
private: 
	// ID of the UTLWFCGroupSupport this class represents 
    unsigned int ID; 
	// Parent WFCompilerSlice class that created me 
    WFCompilerSlice &Parent; 
	// Expression from the user
    std::vector<UTL::Expression> UserPeriod;
	// Input string for Expression so we can see it change
    std::vector<std::string> UserPeriodStr;
	// Expression ID for local expression created for Master Clock feature.
    std::vector<int> LocalExprId;
	// Mask indicating which expressions are expected (each bit represents one index into the array)
    int ExprMask;
	// ID of WFTName I represent
    unsigned int WFTNameID;
	// Indicates "-" WFTRef
    bool PeriodDash;
	// state of the DisableCompression flag
    bool DisableComp;
 
 
    WFCGroup();						// Disable 
    WFCGroup(const WFCGroup &);				// Disable 
    WFCGroup &operator=(const WFCGroup &);		// Disable 
}; 

// ***************************************************************************** 
// The AliasGroup class stores all XS specific data and provides service for tasks 
// that are specific to pins for UTLCCellSupport and AliasGroupId. This is a 
// support class of the WFCompilerSlice class. 

enum AliasGroupStatus {
    AliasGroupNoStatus = 0,
    AliasGroupSetup = 0x1,			// Indicates the CompositeCells were submitted
    AliasGroupResolved = 0x2,			// Indicates the AliasUsage is up to date
    AliasGroupBuilt = 0x4,			// Indicates the Expressions were figured out

    AliasGroupAllResolve = (AliasGroupSetup | AliasGroupResolved | AliasGroupBuilt)
};

class AliasGroup {
public: 
    AliasGroup(PinConfig config, int alias_group_id, int pin, WFCompilerSlice &parent); 
    AliasGroup(PinConfig config, const AliasGroup &);
    virtual ~AliasGroup(); 

    AliasGroup &operator=(const AliasGroup &);
    bool operator==(const AliasGroup &) const;
    bool operator!=(const AliasGroup &) const;

	// Get my parent's parent
    WFCompilerSlice &GetParent() const;
	// Get the status of the object
    AliasGroupStatus GetStatus() const;
	// Return the WFTAliasGroupId this class represents
    int GetWFTAliasGroupId() const;
	// Return my pin
    int GetPin() const;
	// Set the Composite Cells for the group
    void AddCompositeCell(unsigned int id);
	// Get the set of Composite Cells for the group
    const std::set<unsigned int> &GetCompositeCells() const;
	// Reset the class to initial state for incremental update 
    virtual void Zap(); 

	// Resolve waveform usage and find choices
    virtual bool Resolve() = 0;
	// Return the bit field for the low speed modes
    virtual void GetLSBits(std::vector<int> &bits) const = 0;
	// Finish the resolve using per pin LSBit choice
    virtual bool Build(const std::vector<int> &lsbit) = 0;
	// Process the PinMCL information, usage is indexed by WFC_Type, then by LTSA and contains a set of WFTAliasGroupIds using the same LTSA
    virtual void ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done) = 0;
	// Print CompileInfo pin information
    virtual void PrintPinInfo(PinConfig conf, int lts, int indent, int &flags) const = 0;
	// Get the LTS Address for specified CCell, return marker mask for this CCell
    virtual int GetLTSA(PinConfig conf, unsigned int cellid, int &marker_mask) const = 0;
	// Resource Allocator has done its job, tell all the alias groups to update accordingly.
    virtual void FinishResolve() = 0;
	// Get timing values: indexed by lts, then XS_Marker with period value at NoMarker position
    virtual bool GetTiming(PinConfig conf, std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const = 0;

	// returns true if I belong to a WFTRef "-"
    bool IsPeriodDash() const;
	// Unsubmit a submitted AliasGroup
    void Unsubmit();

    void ResetStatusBit(int bit);
	// Get generic WFCompiler for my Parent
    UTLWFCompilerSupport GetGenericCompiler() const;
	// Get generic WFCGroup for my WFTRef
    UTLWFCGroupSupport GetWFCGroup() const;
    virtual void DebugDump(FILE *file, int indent = 0) const; 

    virtual int GetLocalExprId(WFCTypes conf, int lts, int mk) const = 0;
    virtual std::string FormatCompressVarianceError(WFCTypes conf, int lts, int mk, double val) const = 0; 

	// Cached AliasMap information, returns a map of UTLAliasInfo accessed by alias_id for specified AliasMap
    static const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &GetAliasMapInfo(unsigned int alias_map_id);
	// Cached AliasMap information, returns UTLAliasInfo for specified AliasMap and alias_id
    static const UTLAliasMapSupport::UTLAliasInfo &GetAliasInfo(unsigned int alias_map_id, int alias_id);
 	// Cached AliasMap alias to AliasMap alias_id lookup for specified AliasMap
    static const std::map<char, int> &GetAliasCharToId(unsigned int alias_map_id);
protected: 
	// Pointer back to parent Slice object 
    WFCompilerSlice &Parent; 
	// Config of this 
    PinConfig Conf;
	// Pin index for me
    int Pin;
	// AliasGroup status bits
    AliasGroupStatus Status;
	// WFTAliasGroupId (AliasGroupId,WFTNameId) this class represents
    int WFTAliasGroup;
	// Alias indexes in AliasGroup as a bit field
    int64_t AliasUsage;
	// Array of CompositeCells (ID for UTLCCellSupport IDs) this represents
    std::set<unsigned int> CCells;
	// Indicates WFTREF is for the dash (repeat)
    bool PeriodDash;
	// Last value of WFTableRow
    int WFTableRowId;

    virtual void VCopy(const AliasGroup &) = 0;
    virtual bool VCompare(const AliasGroup &) const = 0;
    void SetStatusBit(int bit);

private:
    AliasGroup();		// Disable 
        // This structure contains a cache of all the information for each alias_id
    static std::map<unsigned int, std::map<int, UTLAliasMapSupport::UTLAliasInfo> > AliasMapInfo;
    static std::map<unsigned int, std::map<char, int> > AliasCharLookup;
};
 
// ***************************************************************************** 
// The MSDHWAGInfo class contains the High Waveform (HW) AliasGroup functionality
// for running in MSD hardware mode. This is separate from the AliasGroup to be
// able to use it on both the MSDHW (homogeneous MSD HW) and MSDWD (mixed MSD HW
// and HD) classes.

class MSDHWAGInfo {
public:
    MSDHWAGInfo(AliasGroup &parent);
    MSDHWAGInfo(AliasGroup &parent, const MSDHWAGInfo &);
    ~MSDHWAGInfo();

    MSDHWAGInfo &operator = (const MSDHWAGInfo &);
    bool operator == (const MSDHWAGInfo &) const;
    bool operator != (const MSDHWAGInfo &) const;

        // Resolve waveform usage and find choices
    bool Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap);
	// Return the LSBits available
    int GetLSBits() const;
        // Finish the resolve using per pin LSBit choice
    bool Build(int lsbit, int pin);
	// Process the PinMCL information
    void ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done);
        // Reset the class to initial state for incremental update 
    void Zap();
	// Print CompileInfo pin information
    void PrintPinInfo(int lts, int indent, int &flags) const;
	// Get the LTS Address for specified CCell
    int GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const;
	// Resource Allocator has done its job, tell all the alias groups to update accordingly.
    void FinishResolve();
	// Get timing values: indexed by lts, then marker with period value at NoMarker position
    bool GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const;

    int GetLocalExprId(int lts, int mk) const;
    std::string FormatCompressVarianceError(int lts, int mk, double val) const; 
        
    void DebugDump(FILE *file, int indent = 0) const;
private:
	// Pointer back to AliasGroup parent
    AliasGroup &Parent;
	// Low speed mode choices
    int LSBits;
 	// Low speed mode choice for pin
    int LSBitUsed;
	// Translation Table index for Drive and Compare
    std::pair<int, int> WaveformLU;
	// Timing expressions - indexed by XS_Marker
    std::vector<UTL::Expression> MergedExprs;
	// Allocated expressions for each user expression, indexed by XS_Marker
    std::vector<int> LocalExprIds;
	// Register selections, indexed by XS_Marker * 2
    std::vector<int> Regs;
	// Event selections, indexed by XS_Marker * 2
    std::vector<UTL_StateType> Events;
	// Resolved MSD_EdgeType, indexed by XS_Marker * 2
    std::vector<MSD_EdgeType> EdgeTypes;
	// First LTSA of my group of LTSs
    int BaseLTSA;

    XS_Marker GetMarkerForEvent(MSD_EdgeType edge_type, MSD_EventTypes event_type, bool fx2_dvm = false);
    void DeepCopyLocalExprs(const std::vector<int> &ot_exprs);
    bool GetCompressedGroups(std::vector<const MSDHWAGInfo *> &groups, int lts = -1) const;
};

// ***************************************************************************** 
// The MSDHDAGInfo class contains the High Density (HD) AliasGroup functionality
// for running in MSD hardware mode. This is separate from the AliasGroup to be
// able to use it on both the MSDHD (homogeneous MSD HD) and MSDWD (mixed MSD HW
// and HD) classes.

class MSDHDAGInfo {
public:
    MSDHDAGInfo(AliasGroup &parent);
    MSDHDAGInfo(AliasGroup &parent, const MSDHDAGInfo &);
    ~MSDHDAGInfo();

    MSDHDAGInfo &operator = (const MSDHDAGInfo &);
    bool operator == (const MSDHDAGInfo &) const;
    bool operator != (const MSDHDAGInfo &) const;

        // Resolve waveform usage and find choices
    bool Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap);
	// Return the LSBits available
    int GetLSBits() const;
        // Finish the resolve using per pin LSBit choice
    bool Build(int lsbit, int pin);
	// Process the PinMCL information
    void ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done);
        // Reset the class to initial state for incremental update 
    void Zap();
	// Print CompileInfo pin information
    void PrintPinInfo(int lts, int indent, int &flags) const;
	// Get the LTS Address for specified CCell
    int GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const;
	// Resource Allocator has done its job, tell all the alias groups to update accordingly.
    void FinishResolve();
	// Get timing values: indexed by lts, then marker with period value at NoMarker position
    bool GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const;
        
    int GetLocalExprId(int lts, int mk) const;
    std::string FormatCompressVarianceError(int lts, int mk, double val) const; 

    void DebugDump(FILE *file, int indent = 0) const;
private:
	// Pointer back to AliasGroup parent
    AliasGroup &Parent;
	// Low speed mode choices
    int LSBits;
 	// Low speed mode choice for pin
    int LSBitUsed;
	// Translation Table index for Drive and Compare
    std::pair<int, int> WaveformLU;
	// Timing expressions, indexed by marker
    std::vector<UTL::Expression> MergedExprs;
	// Allocated expressions for each user expression
    std::vector<int> LocalExprIds;
	// Register selections, indexed by marker * 4
    std::vector<int> Regs;
	// Event selections, indexed by marker * 4
    std::vector<UTL_StateType> Events;
	// Resolved MSD_EdgeType, indexed by marker * 4
    std::vector<MSD_EdgeType> EdgeTypes;
	// First LTSA of my group of LTSs
    int BaseLTSA;

    XS_Marker GetMarkerForEvent(MSD_EdgeType edge_type, MSD_EventTypes event_type, int lsbit, bool has_io);
    void DeepCopyLocalExprs(const std::vector<int> &ot_exprs);
    bool GetCompressedGroups(std::vector<const MSDHDAGInfo *> &groups, int lts = -1) const;
};

// ***************************************************************************** 
// The MSDAliasGroup class provides the MSD handling for a pin. The pin can be
// either the 16 pin and or 32 pin config on a per site basis so this class
// needs to support both HW and HD.

class MSDAliasGroup : public AliasGroup {
public: 
    MSDAliasGroup(PinConfig config, int alias_group_id, int pin, WFCompilerSlice &parent); 
    ~MSDAliasGroup();

	// Resolve waveform usage and find choices
    virtual bool Resolve();
	// Return the bit field for the low speed modes
    virtual void GetLSBits(std::vector<int> &bits) const;
	// Finish the resolve using per pin LSBit choice
    virtual bool Build(const std::vector<int> &lsbit);
	// Process the PinMCL information
    virtual void ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done);
	// Reset the class to initial state for incremental update 
    virtual void Zap(); 
	// Print CompileInfo pin information
    virtual void PrintPinInfo(PinConfig conf, int lts, int indent, int &flags) const;
	// Get the LTS Address for specified CCell
    virtual int GetLTSA(PinConfig conf, unsigned int cellid, int &marker_mask) const;
	// Resource Allocator has done its job, tell all the alias groups to update accordingly.
    virtual void FinishResolve();
	// Get timing values: indexed by lts, then marker with period value at NoMarker position
    virtual bool GetTiming(PinConfig conf, std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const;

    virtual int GetLocalExprId(WFCTypes conf, int lts, int mk) const;
    virtual std::string FormatCompressVarianceError(WFCTypes conf, int lts, int mk, double val) const; 
        
    virtual void DebugDump(FILE *file, int indent = 0) const; 

	// Will return the associated MSDValidAlias for the specified alias_id within the specified AliasMap
    static const MSDValidAlias &GetValidAlias(unsigned int alias_map_id, int alias_id);
	// Will return the associated MSDValidAlias for the specified alias character within the specified AliasMap
    static const MSDValidAlias &GetValidAliasByAlias(unsigned int alias_map_id, char alias);
    friend class MSDHWAGInfo;
    friend class MSDHDAGInfo;
private:
    MSDHWAGInfo HWInfo;		// HW Mode specific data
    MSDHDAGInfo HDInfo;		// HD Mode specific data

    virtual void VCopy(const AliasGroup &);
    virtual bool VCompare(const AliasGroup &) const;
};

// ***************************************************************************** 
// The DIGHWAGInfo class contains the High Waveform (HW) AliasGroup functionality
// for running in VLSI hardware mode. This is separate from the AliasGroup to be
// able to use it on both the DIGHW (homogeneous DIG HW) and DIGWD (mixed DIG HW
// and HD) classes.

class DIGHWAGInfo {
public:
    DIGHWAGInfo(AliasGroup &parent);
    DIGHWAGInfo(AliasGroup &parent, const DIGHWAGInfo &);
    ~DIGHWAGInfo();

    DIGHWAGInfo &operator = (const DIGHWAGInfo &);
    bool operator == (const DIGHWAGInfo &) const;
    bool operator != (const DIGHWAGInfo &) const;

        // Resolve waveform usage and find choices
    bool Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap);
	// Return the LSBits available
    int GetLSBits() const;
        // Finish the resolve using per pin LSBit choice
    bool Build(int lsbit, int pin);
	// Process the PinMCL information
    void ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done);
        // Reset the class to initial state for incremental update 
    void Zap();
	// Print CompileInfo pin information
    void PrintPinInfo(int lts, int indent, int &flags) const;
	// Get the LTS Address for specified CCell
    int GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const;
	// Resource Allocator has done its job, tell all the alias groups to update accordingly.
    void FinishResolve();
	// Get timing values: indexed by lts, then marker with period value at NoMarker position
    bool GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const;
        
    int GetLocalExprId(int lts, int mk) const;
    std::string FormatCompressVarianceError(int lts, int mk, double val) const; 

    void DebugDump(FILE *file, int indent = 0) const;
private:
    struct InData {
        int DrWaveformLU;
        int CpWaveformLU;
        int CpStart;
	// Timing expressions - indexed by WFTableRow usage
        std::vector<UTL::Expression> MergedExprs;
	// Allocated expressions for each user expression, indexed by WFTableRow usage
        std::vector<int> LocalExprIds;
	// User events that were specified for each expression
        std::vector<UTL_StateType> Events;
	// Resolved MSD_EdgeType, indexed by WFTableRow usage
        std::vector<MSD_EdgeType> EdgeTypes;

        InData();
    };
    struct OutData {
        WavesetId Waveset;
	// Set of CCells assigned to me, because of Scan, DSP send, and REG send there can be multiple
        std::set<unsigned int> CCells;
	// Assigned LTS from Resource Allocator
        int LTS;
	// Attributes for this waveset
        int Flags;
	// Mask indicating marker usage
        int MarkerMask;
	// Index into InData, indexed by XS_Markers
        std::vector<int> InLoc;
	// Register selections, indexed by XS_Markers
        std::vector<int> Regs;
	// Resolved event selections, indexed by XS_Markers
        std::vector<UTL_StateType> Events;

        OutData();
        OutData(const OutData &);
        OutData &operator =(const OutData &);
    };
	// Pointer back to AliasGroup parent
    AliasGroup &Parent;
	// Low speed mode choices
    int LSBits;
 	// Low speed mode choice for pin
    int LSBitUsed;
	// Input data 
    InData WFIn;
	// Resolved information - each location is a unique LTS
    std::vector<OutData> LTSInfo;

    void DeepCopyLocalExprs(std::vector<int> &exprs, const std::vector<int> &ot_exprs);
    bool IsMasterGroup(int lts) const;
};

// ***************************************************************************** 
// The DIGHDAGInfo class contains the High Density (HD) AliasGroup functionality
// for running in VLSI hardware mode. This is separate from the AliasGroup to be
// able to use it on both the DIGHD (homogeneous DIG HD) and DIGWD (mixed DIG HW
// and HD) classes.

class DIGHDAGInfo {
public:
    DIGHDAGInfo(AliasGroup &parent);
    DIGHDAGInfo(AliasGroup &parent, const DIGHDAGInfo &);
    ~DIGHDAGInfo();

    DIGHDAGInfo &operator = (const DIGHDAGInfo &);
    bool operator == (const DIGHDAGInfo &) const;
    bool operator != (const DIGHDAGInfo &) const;

        // Resolve waveform usage and find choices
    bool Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap);
	// Return the LSBits available
    int GetLSBits() const;
        // Finish the resolve using per pin LSBit choice
    bool Build(int lsbit, int pin);
	// Process the PinMCL information
    void ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done);
        // Reset the class to initial state for incremental update 
    void Zap();
	// Print CompileInfo pin information
    void PrintPinInfo(int lts, int indent, int &flags) const;
	// Get the LTS Address for specified CCell
    int GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const;
	// Resource Allocator has done its job, tell all the alias groups to update accordingly.
    void FinishResolve();
	// Get timing values: indexed by lts, then marker with period value at NoMarker position
    bool GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const;
        
    int GetLocalExprId(int lts, int mk) const;
    std::string FormatCompressVarianceError(int lts, int mk, double val) const; 

    void DebugDump(FILE *file, int indent = 0) const;
private:
    struct InData {
        int DrWaveformLU;
        int CpWaveformLU;
        int CpStart;
	// Timing expressions - indexed by WFTableRow usage
        std::vector<UTL::Expression> MergedExprs;
	// Allocated expressions for each user expression, indexed set of WFTAliasGroups merged together, then by WFTableRow usage
        std::vector<int> LocalExprIds;
	// User events that were specified for each expression
        std::vector<UTL_StateType> Events;
	// Resolved MSD_EdgeType, indexed by WFTableRow usage
        std::vector<MSD_EdgeType> EdgeTypes;

        InData();
    };
    struct OutData {
        WavesetId Waveset;
	// Set of CCells assigned to me, because of Scan, DSP send, and REG send there can be multiple
        std::set<unsigned int> CCells;
	// Assigned LTS from Resource Allocator
        int LTS;
	// Attributes for this waveset
        int Flags;
	// Mask indicating marker usage
        int MarkerMask;
	// Index into InData, indexed by XS_Markers
        std::vector<int> InLoc;
	// Register selections, indexed by XS_Markers
        std::vector<int> Regs;
	// Resolved event selections, indexed by XS_Markers
        std::vector<UTL_StateType> Events;

        OutData();
        OutData(const OutData &);
        OutData &operator =(const OutData &);
    };
	// Pointer back to AliasGroup parent
    AliasGroup &Parent;
	// Low speed mode choices
    int LSBits;
 	// Low speed mode choice for pin
    int LSBitUsed;
	// Input data 
    InData WFIn;
	// Resolved information - each location is a unique LTS
    std::vector<OutData> LTSInfo;

    void DeepCopyLocalExprs(std::vector<int> &exprs, const std::vector<int> &ot_exprs);
    bool IsMasterGroup(int lts) const;
};

// ***************************************************************************** 
// The DIGAliasGroup class provides the VLSI handling for a pin. The pin can be
// either the 16 pin or the 32 pin config on a per site basis so this class
// needs to support both HW and HD.

class DIGAliasGroup : public AliasGroup { 
public: 
    DIGAliasGroup(PinConfig config, int alias_group_id, int pin, WFCompilerSlice &parent); 
    ~DIGAliasGroup();

	// Resolve waveform usage and find choices
    virtual bool Resolve();
	// Return the bit field for the low speed modes
    virtual void GetLSBits(std::vector<int> &bits) const;
	// Finish the resolve using per pin LSBit choice
    virtual bool Build(const std::vector<int> &lsbit);
	// Process the PinMCL information
    virtual void ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done);
	// Reset the class to initial state for incremental update 
    virtual void Zap(); 
	// Print CompileInfo pin information
    virtual void PrintPinInfo(PinConfig conf, int lts, int indent, int &flags) const;
	// Get the LTS Address for specified CCell
    virtual int GetLTSA(PinConfig conf, unsigned int cellid, int &marker_mask) const;
	// Resource Allocator has done its job, tell all the alias groups to update accordingly.
    virtual void FinishResolve();
	// Get timing values: indexed by lts, then marker with period value at NoMarker position
    virtual bool GetTiming(PinConfig conf, std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const;

    virtual int GetLocalExprId(WFCTypes conf, int lts, int mk) const;
    virtual std::string FormatCompressVarianceError(WFCTypes conf, int lts, int mk, double val) const; 

    virtual void DebugDump(FILE *file, int indent = 0) const; 
    friend class DIGHWAGInfo;
    friend class DIGHDAGInfo;
private:
    DIGHWAGInfo HWInfo;		// HW Mode specific data
    DIGHDAGInfo HDInfo;		// HW Mode specific data

    virtual void VCopy(const AliasGroup &);
    virtual bool VCompare(const AliasGroup &) const;
};

// ***************************************************************************** 
// The MSDHWPMInfo class provides PinModeRow operation for pins that are in the 
// MSD mode in the HW (High Waveform) mode. This is separate from PinModeRow
// because a DUT pin can contain both HW and HD usage on different sites and
// a group of pins can have the mixture between pins. Also a PinModeRow can
// span both the MSD and DIG modes.

class MSDHWPMInfo {
public:
    MSDHWPMInfo(PinModeRow &parent);
    ~MSDHWPMInfo();

	// Resolve the register settings
    bool Resolve();
	// Return a XS specific signature of the PinMode usage
    int GetPinModeSignature() const;

    void DebugDump(FILE *file, int indent = 0) const; 
private:
    PinModeRow &Parent;

    MSDHWPMInfo();						// Disable
    MSDHWPMInfo(const MSDHWPMInfo &);				// Disable
    MSDHWPMInfo &operator = (const MSDHWPMInfo &);		// Disable
};

// ***************************************************************************** 
// The MSDHDPMInfo class provides PinModeRow operation for pins that are in the 
// MSD mode in the HW (High Waveform) mode. This is separate from PinModeRow
// because a DUT pin can contain both HW and HD usage on different sites and
// a group of pins can have the mixture between pins. Also a PinModeRow can
// span both the MSD and DIG modes.

class MSDHDPMInfo {
public:
    MSDHDPMInfo(PinModeRow &parent);
    ~MSDHDPMInfo();

	// Resolve the register settings
    bool Resolve();
	// Return a XS specific signature of the PinMode usage
    int GetPinModeSignature() const;

    void DebugDump(FILE *file, int indent = 0) const; 
private:
    PinModeRow &Parent;

    MSDHDPMInfo();						// Disable
    MSDHDPMInfo(const MSDHDPMInfo &);				// Disable
    MSDHDPMInfo &operator = (const MSDHDPMInfo &);		// Disable
};

// ***************************************************************************** 
// The DIGHWPMInfo class provides PinModeRow operation for pins that are in the 
// MSD mode in the HW (High Waveform) mode. This is separate from PinModeRow
// because a DUT pin can contain both HW and HD usage on different sites and
// a group of pins can have the mixture between pins. Also a PinModeRow can
// span both the MSD and DIG modes.

class DIGHWPMInfo {
public:
    DIGHWPMInfo(PinModeRow &parent);
    ~DIGHWPMInfo();

	// Resolve the register settings
    bool Resolve();
	// Return a XS specific signature of the PinMode usage
    int GetPinModeSignature() const;

    void DebugDump(FILE *file, int indent = 0) const; 
private:
    PinModeRow &Parent;

    DIGHWPMInfo();						// Disable
    DIGHWPMInfo(const DIGHWPMInfo &);				// Disable
    DIGHWPMInfo &operator = (const DIGHWPMInfo &);		// Disable
};

// ***************************************************************************** 
// The DIGHDPMInfo class provides PinModeRow operation for pins that are in the 
// MSD mode in the HW (High Waveform) mode. This is separate from PinModeRow
// because a DUT pin can contain both HW and HD usage on different sites and
// a group of pins can have the mixture between pins. Also a PinModeRow can
// span both the MSD and DIG modes.

class DIGHDPMInfo {
public:
    DIGHDPMInfo(PinModeRow &parent);
    ~DIGHDPMInfo();

	// Resolve the register settings
    bool Resolve();
	// Return a XS specific signature of the PinMode usage
    int GetPinModeSignature() const;

    void DebugDump(FILE *file, int indent = 0) const; 
private:
    PinModeRow &Parent;

    DIGHDPMInfo();						// Disable
    DIGHDPMInfo(const DIGHDPMInfo &);				// Disable
    DIGHDPMInfo &operator = (const DIGHDPMInfo &);		// Disable
};

// ***************************************************************************** 
// The PinModeRow class stores all local data and provides service for tasks that are
// specific to UTLPinModeInfoSupport. This is a support class of the WFCompilerSlice class. 

class PinModeRow { 
public: 
    PinModeRow(unsigned int id, WFCompiler &parent, PinConfig config, int pgid); 
    ~PinModeRow(); 
 
	// Get the ID of the UTLPinModeInfoSupport
    unsigned int GetID() const;
	// Add another pin to the row
    void AddPin(int pgid);
	// Update the PinConfig for additional pins sharing this Row
    void UpdatePinConfig(PinConfig conf);
	// Compare for functional change
    bool HasChanged(const PinModeRow &ot) const;
	// Validate usage
    bool Validate(); 
	// Resolve the register settings
    bool Resolve();
	// Return a XS specific signature of the PinMode usage
    int GetPinModeSignature(PinConfig conf) const;
	// Return a string representing the user mode setup
    std::string GetUserDesc() const;
	// Transfer PinMode infor to specified Attribute class
    void ResolveBaselineLS(PinConfig conf, Vx6_Attr &LSAttr) const;
	// Returns true if pin is in mux mode
    bool IsMux() const;

    void DebugDump(FILE *file, int indent = 0) const; 
protected: 
	// Pointer back to parent Slice object 
    WFCompiler &Parent; 
	// ID of UTLPinModeInfoSupport class 
    unsigned int ID;
    UTL::PinML Pins;
    PinConfig Config;
    bool IsDirty;
    UTL::PINMODE_MUX Mux;
    UTL::PINMODE_DIFF Diff;
    UTL::PINMODE_DRIVE Drive;
    UTL::PINMODE_COMPARE Compare;
    UTL::PINMODE_LOAD Load;
    UTL::PINMODE_CLOCK Clock;
    MSDHWPMInfo MSDHWInfo;   
    MSDHDPMInfo MSDHDInfo;
    DIGHWPMInfo DIGHWInfo;   
    DIGHDPMInfo DIGHDInfo;
 
	// For mode specific classes to get my parent
    WFCompiler &GetWFCompiler() const;
    PinModeRow();														 
    PinModeRow(const PinModeRow &);									 
    PinModeRow &operator=(const PinModeRow &); 
    friend class MSDHWPMInfo;
    friend class MSDHDPMInfo;
    friend class DIGHWPMInfo;
    friend class DIGHDPMInfo;
};

};	// End XS namespace 

