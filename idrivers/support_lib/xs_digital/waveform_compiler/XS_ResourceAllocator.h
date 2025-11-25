#pragma once
// ***************************************************************************** 
// XS_ResourceAllocator.h
// There is an instanct of a Resource Allocator per Pattern Namespace definition.
// This class services and allocates tester resources for all PatternSetup objects
// that share the same Pattern Namespace.

#include "dev/UTL_ModelSupport.h"
#include <vector>
#include <set>
#include <map>

namespace XS {

class ResAllocator;		// forward declaration
class ResAllocatorSlice;	// forward declaration
class RA_CCellInfo;		// forward declaration
class RA_TimesetMap;		// forward declaration
class WFCompiler; 		// forward declaration
struct XSCellRecord;		// forward declaration
struct XSWavesetInfo;		// forward declaration

// ***************************************************************************** 

enum WFCHWModes {
    MSD_HW,				// MSD hardware mode
    DIG_HW,				// VLSI hardware mode
    EITHER_HW,    
    HFM4_HW,				// evX4 hardware mode (HS)
    HFM8_HW,				// evX8 hardware mode (HS)
    NumHWModes
};

enum WFCTypes {
    WFCT_MSDHW,				// MSD mode in 16 pin board configuration
    WFCT_MSDHD,				// MSD mode in 32 pin board configuration
    WFCT_DIGHW,				// VLSI mode in 16 pin board configuration
    WFCT_DIGHD,				// VLSI mode in 32 pin board configuration
    NumWFCTypes
};

enum RACompressionRules {
    RANoComp,				// No compression
    RASameWFT,				// Same WaveformTable or WaveformTable Row rule
    RAMutualEx1,			// Mutual exclusive rule with SameWFT
    RAByValue,				// Same content rule
    RAMutualEx2,			// Multual exclusive rule with ByValue
    RANumRules
};

const char *GetWFCTypesName(WFCTypes);
const char *GetWFCHWModeName(WFCHWModes);

enum PinConfig {
    BadPinConfig = -1,
    NoPinConfig = 0,
    MSDHW = (1 << WFCT_MSDHW),		// MSD mode in 16 pin board configuration
    MSDHD = (1 << WFCT_MSDHD),		// MSD mode in 32 pin board configuration
    MSDWD = (MSDHW | MSDHD),		// MSD mode in both 16 pin and 32 pin configuration
    DIGHW = (1 << WFCT_DIGHW),          // VLSI mode in 16 pin board configuration
    DIGHD = (1 << WFCT_DIGHD),		// VLSI mode in 32 pin board configuration
    DIGWD = (DIGHW | DIGHD),		// VLSI mode in both 16 pin and 32 pin configuration
    AllHW = (MSDHW | DIGHW),		// All HW modes
    AllHD = (MSDHD | DIGHD),		// All HD modes
    AllPinConfig = (AllHW | AllHD),
    NumPinConf
};

// ***************************************************************************** 
// Segment support. The following classes should be used for setting up the
// proper segment context. These should be declared on the stack in scope so
// they will get destructed (and release their context) upon any error exception.

// Slice Segment context
class SliceSegContext {
public:
    SliceSegContext(const UTLDigitalSlice &slice);
    SliceSegContext(const UTLDigitalSlice &slice, UTL::SITE site);
    ~SliceSegContext();
private:
    UTLDigitalSlice Slice;
    UTL::SITE Site;
    bool IsValid;
    SliceSegContext();						// Disable
    SliceSegContext(const SliceSegContext &);			// Disable
    SliceSegContext &operator = (const SliceSegContext &);	// Disable
};

// SITE Segment context
class SiteSegContext {
public:
    SiteSegContext(UTL::SITE site);
    ~SiteSegContext();
private:
    UTL::SITE Site;
    bool IsValid;
    SiteSegContext();						// Disable
    SiteSegContext(const SiteSegContext &);			// Disable
    SiteSegContext &operator = (const SiteSegContext &);	// Disable
};

// SegmentId context
class SegIdContext {
public:
    SegIdContext(unsigned int seg_id);
    ~SegIdContext();
private:
    unsigned int SegId;
    bool IsValid;
    SegIdContext();					// Disable
    SegIdContext(const SegIdContext &);			// Disable
    SegIdContext &operator = (const SegIdContext &);	// Disable
};

// PatSetup context, used for SUT, EUT, HUT
class PatSetupContext {
public:
    PatSetupContext(unsigned int patsetup_id);
    ~PatSetupContext();
private:
    unsigned int PatSetupId;
    bool IsValid;
    PatSetupContext();						// Disable
    PatSetupContext(const PatSetupContext &);			// Disable
    PatSetupContext &operator = (const PatSetupContext &);	// Disable
};

// Pattern Namespace context, used for Pattern Load
class PatNamespaceContext {
public:
    PatNamespaceContext(unsigned int ns_id);
    ~PatNamespaceContext();
private:
    unsigned int NamespaceId;
    bool IsValid;
    PatNamespaceContext();						// Disable
    PatNamespaceContext(const PatNamespaceContext &);			// Disable
    PatNamespaceContext &operator = (const PatNamespaceContext &);	// Disable
};

// Namespace Domain context, used for Pattern Load
class DomainSegContext {
public:
    DomainSegContext(int domain_id);
    ~DomainSegContext();
private:
    int DomainId;
    bool IsValid;
    DomainSegContext();						// Disable
    DomainSegContext(const DomainSegContext &);			// Disable
    DomainSegContext &operator = (const DomainSegContext &);	// Disable
};


// ***************************************************************************** 
// Segment Storage

class SegmentInfo {
public:
    SegmentInfo(bool is_namespace);
    virtual ~SegmentInfo();

	// Get Site Segment Id
    virtual unsigned int GetSiteSegId(UTL::SITE site) const = 0;
	// Get Slice Segment Id
    virtual unsigned int GetSliceSegId(const UTLDigitalSlice &slice) const = 0;
	// Get Site Segment Id within Slice
    virtual unsigned int GetSiteSegId(const UTLDigitalSlice &slice, UTL::SITE site) const = 0;
	// Get Domain Segment Id 
    virtual unsigned int GetDomainSegId(int domain_id) const = 0;
	// Get an array of individual Ids for allocation of Phys ids
    virtual bool StuffSegmentInfo(std::vector<unsigned int> &seg_ids, std::vector<std::set<int> > &boards) const = 0;
	// Build up segment info based on Object.  Will return true if all checks out
    virtual bool Build(unsigned int obj_id) = 0;
    
	// Get Object id that I represent
    unsigned int GetObjectId() const;
	// Get Segment Id for Object
    unsigned int GetObjectSegId() const;
	// Returns the number phy segments this consumes
    int GetNumPhySegments() const;
	// Is it PatSetup or PatternNamespace
    bool IsPatSetup() const;
	// Did the object build sucessfully.
    bool Valid() const;
	// Are we in HWMS mode?
    bool InHWMSMode() const;
        // Change HWMS mode
    void SetHWMSMode(bool ena);
	// Return a string with the information for the segment id
    virtual std::string IdStr(unsigned int seg_id) const;
protected:
    bool IsNamespace;
    unsigned int ObjId;
    unsigned int ObjectSegId;
	// Number of physical segments used by PatSetup
    int NumSegs;
    bool IsValid;
	// Current state of HWMS
    bool HWMSEnabled;
	// Index by Slice index then by SITE - contains segment id
    std::vector<std::vector<unsigned int> > SliceSegIds;
	// Index by Slice index then by SITE - contains set of boards
    std::vector<std::vector<std::set<int> > > Boards;
	// Indexed by SITE, contains id for all slices within SITE (HWMS)
    std::vector<unsigned int> SiteSegIds;
	// Slice to slice index lookup
    std::map<UTLDigitalSlice, int> Slice2Index;

    SegmentInfo();					// Disable
    SegmentInfo(const SegmentInfo &);			// Disable
    SegmentInfo &operator=(const SegmentInfo *);	// Disable
};

class PSSegmentInfo : public SegmentInfo {
public:
    PSSegmentInfo();
    virtual ~PSSegmentInfo();

	// Get Site Segment Id
    virtual unsigned int GetSiteSegId(UTL::SITE site) const;
	// Get Slice Segment Id
    virtual unsigned int GetSliceSegId(const UTLDigitalSlice &slice) const;
	// Get Site Segment Id within Slice
    virtual unsigned int GetSiteSegId(const UTLDigitalSlice &slice, UTL::SITE site) const;
	// Get Domain Segment Id  (returns InvalidID on PatSetup)
    virtual unsigned int GetDomainSegId(int domain_id) const;
	// Get an array of individual Ids for allocation of Phys ids
    virtual bool StuffSegmentInfo(std::vector<unsigned int> &seg_ids, std::vector<std::set<int> > &boards) const;
	// Build up segment info based on Object.  Will return true if all checks out
    virtual bool Build(unsigned int psid);
	// Return a string with the information for the segment id
    virtual std::string IdStr(unsigned int seg_id) const;
private:
	// Index by Slice index then by SITE - contains segment id
    std::vector<std::vector<unsigned int> > SliceSegIds;
	// Index by Slice index then by SITE - contains set of boards
    std::vector<std::vector<std::set<int> > > Boards;
	// Indexed by SITE, contains id for all slices within SITE (HWMS)
    std::vector<unsigned int> SiteSegIds;
	// Slice to slice index lookup
    std::map<UTLDigitalSlice, int> Slice2Index;

    PSSegmentInfo(const PSSegmentInfo &);			// Disable
    PSSegmentInfo &operator=(const PSSegmentInfo *);	// Disable
};

class NSSegmentInfo : public SegmentInfo {
public:
    NSSegmentInfo();
    virtual ~NSSegmentInfo();

	// Get Site Segment Id (returns InvalidID on Namespace)
    virtual unsigned int GetSiteSegId(UTL::SITE site) const;
	// Get Slice Segment Id
    virtual unsigned int GetSliceSegId(const UTLDigitalSlice &slice) const;
	// Get Site Segment Id within Slice (returns InvalidID on Namespace)
    virtual unsigned int GetSiteSegId(const UTLDigitalSlice &slice, UTL::SITE site) const;
	// Get Domain Segment Id 
    virtual unsigned int GetDomainSegId(int domain_id) const;
	// Get an array of individual Ids for allocation of Phys ids
    virtual bool StuffSegmentInfo(std::vector<unsigned int> &seg_ids, std::vector<std::set<int> > &boards) const;
	// Build up segment info based on Object.  Will return true if all checks out
    virtual bool Build(unsigned int nsid);
	// Return a string with the information for the segment id
    virtual std::string IdStr(unsigned int seg_id) const;
private:
	// Index by Slice index - contains segment id
    std::vector<unsigned int> SliceSegIds;
	// Index by Slice index - contains set of boards
    std::vector<std::set<int> > Boards;
	// Indexed by Domain index, contains id for all slices within Domain
    std::vector<unsigned int> DomainSegIds;
	// Slice to slice index lookup
    std::map<UTLDigitalSlice, int> Slice2Index;
	// DomainId usage so we configure it only once
    std::set<int> DomainUsed;

    NSSegmentInfo(const NSSegmentInfo &);			// Disable
    NSSegmentInfo &operator=(const NSSegmentInfo *);	// Disable
};

// ***************************************************************************** 
// The XS Resource Allocator Manager will be accessed via a singleton interface.  

class ResAllocatorManager {
public:  
    ResAllocatorManager();  
    ~ResAllocatorManager();  
  
	// return the number of ResourceAllocators
    static int GetNumResourceAllocators();
	// create as needed. Id is Pattern Namespace id.  
    static ResAllocator *GetResourceAllocator(unsigned int id, bool create = true);
	// singleton access  
    static ResAllocatorManager *instance();

	// segment control
	// Will configure the specified PatSetup and return true if there is enough resources
    static bool ConfigurePatSetup(unsigned int psid);
	// Will configure the specified Namespace and return true if there is enough resources
    static bool ConfigureNamespace(unsigned int nsid);
	// set/release the specified PatSetup for this section, allocate physical segments and enable all segments for the active section.
    bool SetPatSetup(unsigned int psid, bool ena);
	// Enable the segments of the Active PatSetup
    bool EnablePatSetup();
	// set/release the specified Pattern Namespace for this section, allocate physical segments and enable all segments for the active section.
    bool SetPatNamespace(unsigned int nsid, bool ena);
	// Enable/disable the segments of the specified site within the active PatSetup, active section.
    bool EnableSite(UTL::SITE site, bool ena);
	// Enable/disable the segments for all sites in the specified slice within the active PatSetup for active section.
    bool EnableSlice(const UTLDigitalSlice &slice, bool ena);
	// Enable/disable the segments of the specified site and slice within the active PatSetup, active section.
    bool EnableSite(const UTLDigitalSlice &slice, UTL::SITE site, bool ena);
	// Enable/disable the segments of the specified domain id within the active Namespace
    bool EnableDomain(int domain_id, bool ena);
	// Enable/disable the segment of specified segment id
    bool EnableSegmentId(unsigned int seg_id, bool ena);
	// Enable/disable hardware multisite config
    bool EnableHWMS(bool ena);
    
	// Get Segment id for overall PatSetup object (all Slices and sites). Will return UTLBaseWrapper::InvalidID 
	// if setup is invalid.
    static unsigned int GetSetupSegId(unsigned int psid);
	// Get Segment id for specified site. If in MTD will return id representing all Slices. If not in HWMS it
	// will return id representing all sites. Will return UTLBaseWrapper::InvalidID if setup or site is invalid.
    static unsigned int GetSetupSegId(unsigned int psid, UTL::SITE site);
	// Get Segment id for overall Slice. If in HWMS this will represent all sites. Will return UTLBaseWrapper::InvalidID
	// if setup or slice is invalid.
    static unsigned int GetSetupSegId(unsigned int psid, const UTLDigitalSlice &slice);
	// Get Segment id for site within Slice. If not in HWMS it will return id representing all sites. Will return
	// UTLBaseWrapper::InvalidID if setup or slice is invalid.
    static unsigned int GetSetupSegId(unsigned int psid, const UTLDigitalSlice &slice, UTL::SITE site);

	// Get Segment id for overall Namespace object (all Slices). Will return UTLBaseWrapper::InvalidID 
	// if namespace is invalid.
    static unsigned int GetNamespaceSegId(unsigned int nsid);
	// Get Segment id for specified Namespace and domain id. Will return UTLBaseWrapper::InvalidID if namespace
	// or domain_id are invalid.
    static unsigned int GetNamespaceSegId(unsigned int nsid, int domain_id);

	// Phy Segments are the values that go into SEGEN (minus the write protect bit)
	// Will return Phy Segment for specified Segment Id. Will return 0 if segment is not
	// currently installed into segment map.
    static int GetPhySegment(unsigned int segment_id);
	// Will return all segments for the PatSetup (bit field). Will return 0 if not in context.
    int GetPhySegment() const;
	// If HWMS is not used, will return the all sites segment for any site. Will return 0 if not in context.
    int GetPhySegment(UTL::SITE site) const;
	// If HWMS is used, will return all site segments (bit field).
    int GetPhySegment(const UTLDigitalSlice &slice) const;
	// If HWMS is not used, will return the all sites segment for any site. Will return 0 if not in context.
    int GetPhySegment(const UTLDigitalSlice &slice, UTL::SITE site) const;
	// Will return all domain_id segments (bit field)
    int GetPhySegment(int domain_id) const;

	// Will reset everything to default (all boards to SEGID 0, SEGEN 0xFFFF, etc). This is very atomic so only call it from
	// reset situations (or diagnostics).
    static void ResetSegments(int seg = 0);

	// testing access
    int GetCurrentPhySegment();
    int GetPhyStackSize();

    friend class XS::ResAllocator;
    friend class XS::WFCompiler;
private:
    static std::map<unsigned int, SegmentInfo *> &GetPSSegmentDB(); // called from XS_WFCompiler
    static std::map<unsigned int, SegmentInfo *> &GetNSSegmentDB(); // called from XS_WFCompiler

	// Contextual data
	// Currently active PatSetup information
    SegmentInfo *ActiveSegmentInfo;
	// So Namespace can be enabled while in PatSetup
    SegmentInfo *BackupSegmentInfo;
	// Stack for Current Phy setting
    std::vector<int> PhySetting;
    
    static bool AllocPhySegments(SegmentInfo *info);
    static void ReleasePhySegments(SegmentInfo *info);
    static void RemoveResourceAllocator(unsigned int id);
    ResAllocatorManager(const ResAllocatorManager &);  
    ResAllocatorManager &operator=(const ResAllocatorManager &);  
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
    XS::ResAllocatorSlice *GetSlice(int slice_index);  
	// const version for making queries  
    const ResAllocatorSlice *GetSlice(int slice_index) const;  
  
	// Prepare to Execute, get all software structures up to date  
    bool ExecPrep();  
	// Execute each section, load as needed into the hardware  
    bool Execute(int wfcomp);  
  
	// Get the Pattern Namespace class instance  
    UTLPatternNamespaceSupport GetNamespace() const;  

    void DebugDump(FILE *file, int indent) const;
private:  
	// Id of UTLPatternNamespaceSupport  
    unsigned int ID;  
 	// Id of T0Expr
    int T0ExprId;
	// Array of Waveform Compiler objects  
    std::vector<const WFCompiler *> WFComps;  
	// Array of Slice classes  
    std::vector<ResAllocatorSlice *> Slices;  
  
    ResAllocator();															  
    ResAllocator(const ResAllocator &);									  
    ResAllocator &operator=(const ResAllocator &);					  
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
    int Submit(int wfcomp, const XSCellRecord &info, const std::set<unsigned int> &gcells);
	// Remove information based off handle
    bool Unsubmit(int wfcomp, int wftaliasgroup);

	// Access to the assigned AliasMap
    const UTLAliasMapSupport GetAliasMap() const;
	// Access to the XSCellRecords
    const XSCellRecord &GetInfo(int wfcomp, int wftaliasgroup) const;
	// Access to the GCell usage information
    const std::map<unsigned int, std::pair<int, std::set<int> > > &GetGCellUsage();
	// Get the largest WFTAliasGroupId for Pin
    int GetMaxWFTAliasGroup() const;
	// will return true if this WFTAliasGroupId is used
    bool ValidWFTAliasGroup(int wftaliasgroup) const;

	// Get the PinConfig for this CCell
    PinConfig GetConfig() const;

	// Go through the CellInfo and add WFCellIds to specified set
    void AddWFCellUsage(std::set<int> &wfcellids);
	// Check WFCellId of CellInfo for each WFTRef identified and return false if they are incompatible
    bool WFCellsCompatible(const std::vector<int> &from_wftrefs, int to_wftref, const std::map<int, int> &wfcell_map);

    void DebugDump(FILE *file, int indent) const;
    friend class RA_HWLTSMap;
    friend class RA_HDLTSMap;
private:
	// Pointer to my parent
    const ResAllocatorSlice &Parent;
	// Pin pgid I represent
    int Pin;
	// AliasMap assignment from Pattern Namespace
    unsigned int AliasMapId;
	// Composite Cell info - WFTAliasGroup by WFCompiler index
    std::vector<std::vector<XSCellRecord> > CellInfo;
	// Indexed by gcell id, contains WFTAliasGroupId and WFCompiler indexes using this GCell
    std::map<unsigned int, std::pair<int, std::set<int> > > GCellUsage;
	// LTSA map - indexed by WFCTypes, then WFCompiler index, then GCell identifier - Valid only on DIG
    std::vector<std::vector<std::vector<int> > > PatData;
	// Pin configuration information
    PinConfig Config;
    bool PinConfigDirty;
	// Scan usage flag
    bool ScanUsed;
	// Dirty flag - Set any time information is submitted or unsubmitted
    bool IsDirty;
	// Transaction count for RA_TimesetMap to tell I've changed
    int TransactionCount;

    void UpdateLTSAMap(WFCTypes type, const std::vector<std::vector<std::map<char, int> > > &lookup);
    RA_CCellInfo();					// Disable
    RA_CCellInfo(const RA_CCellInfo &);			// Disable
    RA_CCellInfo &operator=(const RA_CCellInfo &);	// Disable
};

// ***************************************************************************** 
// Resource Allocator support class for Periods and GTS

class RA_PeriodMap {
public:
    RA_PeriodMap(ResAllocatorSlice &parent);
    ~RA_PeriodMap();

	// Submit Period Expressions for WFTName
    void Submit(int wfcomp, const UTLWFTNameSupport &wftname, const std::vector<UTL::Expression> &periods, const std::vector<int> &wftableids);
	// Unsubmit a WFTName
    bool Unsubmit(int wfcomp, const UTLWFTNameSupport &wftname);
	// Clear all submissions for a specified wfcompiler
    void Clear(int wfcomp);

	// Prepare to Execute, get all software structures up to date
    bool ExecPrep(const std::vector<RA_CCellInfo *> &cell_info);

	// Get global timesets assigned by WFTNameId
    const std::vector<int> &GetPLTSAs() const;

    void DebugDump(FILE *file, int indent) const;
private:
	// Pointer to my parent
    ResAllocatorSlice &Parent;
	// Overall configuration
    PinConfig Config;
	// Flag per WFCompiler index identifying input submitted
    std::vector<bool> WFCUsed;
	// Period information by WFTRef - indexed by UTLWFTNameSupport Id
	// and then by wfcompiler index, then by Period type
    std::vector<std::vector<std::vector<UTL::Expression> > > Periods;
	// WaveformTable usage by WFTRef - indexed by UTLWFTNameSupport Id
	// and then by wfcompiler index, contains 1 - n WaveformTable Ids
    std::vector<std::vector<std::vector<int> > > WFTableUsage;
	// Indexed by UTLWFTNameSupport Id, contains an array of numbers,
	// indexed by RACompressionRules representing compression matching.
    std::vector<std::vector<int> > CompressionMap;
	// Indexed by PLTSA, contains arbitrary array of UTLWFTNameSUpport Ids
    std::vector<std::vector<unsigned int> > PMap;
	// Indexed by UTLWFTNameSupport Id, contains physical PLTSA assignment
    std::vector<int> Assignments;
	// Chosen compression rule
    RACompressionRules Rule;
	// Indexed by UTLWFTNameSupport Id, true if it has changed since last ExecPrep
    std::vector<bool> WFTDirty;
	// WFTRef ID for Period DASH if defined, otherwise negative one
    int DashWFTRef;
	// Dirty flag, set upon Submit, Unsubmit, and Clear
    bool IsDirty;

    void SetupCompressionMap(const std::vector<int> &wft_usage, const std::vector<RA_CCellInfo *> &cell_info); 
    bool IncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info, int num_wfts, const std::vector<int> &wft_usage);
    bool FullResolve(const std::vector<RA_CCellInfo *> &cell_info, int num_wfts, const std::vector<int> &wft_usage);

    RA_PeriodMap();					// Disable
    RA_PeriodMap(const RA_PeriodMap &);			// Disable
    RA_PeriodMap &operator= (const RA_PeriodMap &);	// Disable
};

// ***************************************************************************** 
// RA_HWLTSMap class - Support class for DIGHW allocation of per pin LTSA.

class RA_HWLTSMap {
public:
    RA_HWLTSMap(ResAllocatorSlice &parent, int pin);
    ~RA_HWLTSMap();

	// Submit pin information, return data key
    int Submit(int wfcomp, const XSWavesetInfo &info);
	// Unsubmit a WFTName
    bool Unsubmit(int wfcomp, unsigned int waveset_id);
	// Clear all submissions for a specified wfcompiler
    void Clear(int wfcomp);

	// Prepare to Execute, get all software structures up to date
    bool ExecPrep(const std::vector<RA_CCellInfo *> &cell_info);

	// Get LTSA assignment for specified information
    int GetLTSA(int wfcomp, unsigned int waveset_id) const;

    void DebugDump(FILE *file, int indent) const;
    friend class ResAllocatorSlice;
private:
	// Pointer to my parent
    ResAllocatorSlice &Parent;
	// My pin number
    int Pin;
	// Contains lookup from WavesetId to array of submitted data per WFCompiler
    std::map<unsigned int, std::vector<XSWavesetInfo> > Data;
	// Contains lookup from WavesetId to LTSA value
    std::map<unsigned int, int> Assignments;
   	// LTSA assignements - indexed by WFTAliasGroupId, then WFCompiler index, contains alias to LTS lookup
    std::vector<std::vector<std::map<char, int> > > LTSAs;
	// Indexed by LTSA assignment, contains merged Flags and array of WavesetIds that are assigned to each location
    std::vector<std::pair<int, std::vector<unsigned int> > > VMap;
 	// Indexed by LTSA assignment, indicates incremental change
    std::vector<bool> DirtyFlags;
 	// Indexed by WavesetId, contains compression id
    std::map<unsigned int, int> CompressionMap;
	// Overall dirty flag
    bool IsDirty;
	// Flag to force FullResolve
    bool ForceFull;

    bool IncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info);
    bool FullResolve(const std::vector<RA_CCellInfo *> &cell_info, bool minimum_compression);
    void SetupCompressionMap(bool minimum_compression);
    bool Compatible(unsigned int ref, unsigned int ot) const;
    bool Exclusive(unsigned int ref, unsigned int ot) const;
};

// ***************************************************************************** 
// RA_HDLTSMap class - Support class for DIGHD allocation of per pin LTSA.

class RA_HDLTSMap {
public:
    RA_HDLTSMap(ResAllocatorSlice &parent, int pin);
    ~RA_HDLTSMap();

	// Submit pin information, return data key
    int Submit(int wfcomp, const XSWavesetInfo &info);
	// Unsubmit a WFTName
    bool Unsubmit(int wfcomp, unsigned int waveset_id);
	// Clear all submissions for a specified wfcompiler
    void Clear(int wfcomp);

	// Prepare to Execute, get all software structures up to date
    bool ExecPrep(const std::vector<RA_CCellInfo *> &cell_info);

	// Get LTSA assignment for specified information
    int GetLTSA(int wfcomp, unsigned int waveset_id) const;

    void DebugDump(FILE *file, int indent) const; 
    friend class ResAllocatorSlice;
private:
	// Pointer to my parent
    ResAllocatorSlice &Parent;
	// My pin number
    int Pin;
	// Contains lookup from WavesetId to array of submitted data per WFCompiler
    std::map<unsigned int, std::vector<XSWavesetInfo> > Data;
	// Contains lookup from WavesetId to LTSA value
    std::map<unsigned int, int> Assignments;
   	// LTSA assignements - indexed by WFTAliasGroupId, then WFCompiler index, contains alias to LTS lookup
    std::vector<std::vector<std::map<char, int> > > LTSAs;
	// Indexed by PLTSA assignment, contains WFTNameIds assigned to this slot
    std::map<int, std::set<unsigned int> > PLTSAInfo;
	// Indexed by PTSA then by LTSA assignment, contains merged Flags and array of WavesetIds that are assigned to each location
    std::vector<std::vector<std::pair<int, std::vector<unsigned int> > > > VMap;
 	// Indexed by PTSA then by LTSA assignment, indicates incremental change
    std::vector<std::vector<bool> > DirtyFlags;
 	// Indexed by WavesetId, contains compression id
    std::map<unsigned int, int> CompressionMap;
	// Overall dirty flag
    bool IsDirty;
	// Flag to force FullResolve
    bool ForceFull;

    bool IncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info);
    bool FullResolve(const std::vector<RA_CCellInfo *> &cell_info, bool minimum_compression);
    void SetupCompressionMap(bool minimum_compression);
    bool Compatible(unsigned int ref, unsigned int ot) const;
    bool Exclusive(unsigned int ref, unsigned int ot) const;
};

// ***************************************************************************** 
// The ResAllocatorSlice object is the main engine for the Resource Allocator 
// functionality. It has multiple sub-objects that provide storage and task 
// implementation based of different needs.  

class ResAllocatorSlice {  
public:  
    ResAllocatorSlice(ResAllocator &parent, int slice_index, const UTLDigitalSlice &slice);  
    ~ResAllocatorSlice();  
  
	// Get my parent  
    ResAllocator &GetParent() const;  
    const char *GetParentName() const;
	// Get my slice index  
    int GetSliceIndex() const;  
	// Get my DigitalSlice  
    const UTLDigitalSlice &GetSlice() const;  
	// Get the number of pins that I support
    int GetNumPins() const;
	// Check a pin to see if I support it
    bool ValidPin(int pin) const;
	// Return Overall config for Resource Allocator
    PinConfig GetConfig() const;
	// Return config for specified pin
    PinConfig GetPinConfig(int pin) const; 
  
	// Submit pin information, return wftaliasgroup  
    int Submit(int wfcomp, int pin, const XS::XSCellRecord &info, const std::set<unsigned int> &gcells);  
	// Unsubmit pin info by handle  
    bool Unsubmit(int wfcomp, int pin, int wftaliasgroup);  
	// Submit period information 
    void SubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname, const std::vector<UTL::Expression> &periods, const std::vector<int> &wftableids, bool disable_compression);  
	// Unsubmit period  
    bool UnsubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname);  
	// Submit DIG pin usage information
    void SubmitPinInfo(WFCTypes type, int pin, int wfcomp, const XSWavesetInfo &info);
	// Unsubmit DIG pin usage information
    void UnsubmitPinInfo(WFCTypes type, int pin, int wfcomp, unsigned int waveset_id);
        // Submit pin HW mode usage information
    void SubmitHWMode(int pin, int wfcomp, WFCHWModes hw_mode);    
	// Clear out CompositeCell and Period info for WFCompiler  
    void Clear(int wfcomp);  
  
        // Get HW mode by pgid
    WFCHWModes GetHWMode(int pin);	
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
	// Get the assigned Period LTSA based of WFTName  
    int GetPeriodLTSA(const UTLWFTNameSupport &wftname) const;  
	// Get LTSA assignment for specified information
    int GetLTSA(WFCTypes type, int pin, int wfcomp, unsigned int waveset_id);
  
		// return information for Pattern Load driver  
	// Get the assigned Period LTSAs by WFTNameId
    const std::vector<int> &GetPeriodLTSA() const;

	// Get the number of WFCompilers registered with parent
    int GetNumWFCompilers() const;
	// Get my Namespace object
    UTLPatternNamespaceSupport GetNamespace() const;
	// Return my Transaction Count
    unsigned int GetTransactionCount() const;
	// 
    bool GetDisableCompression(int wftref, int wfcompid) const;

    void DebugDump(FILE *file, int indent) const;

    unsigned int GetPatternDataTransactionCount() const { return PatternDataTransactionCount; }
    void    IncPatternDataTransactionCount() const { 
        ResAllocatorSlice* nonConstThis = (ResAllocatorSlice*)this; 
        nonConstThis->PatternDataTransactionCount++; 
    }

    friend class RA_HWLTSMap;
    friend class RA_HDLTSMap;
    friend class RA_CCellInfo;
private:  
	// Back pointer to parent  
    ResAllocator &Parent;  
	// slice information  
    int SliceIndex;  
    UTLDigitalSlice Slice;  
	// Overall Configuration
    PinConfig OverallConfig;
	// Config per pin
    std::vector<PinConfig> PinConfigs;
	// Period Map
    RA_PeriodMap PeriodMap;
	// Pin usage information   - indexed by pgid
    std::vector<RA_CCellInfo *> CCellInfo;  
	// Master pin lookup   - indexed by pgid, contains master pgid  
    std::vector<int> MasterPins;  
	// Master pin groups   - indexed by pgid, contains pingroup expression id  
    std::vector<int> MasterGroups;  
	// LTSMap for DIGHW per pin
    std::vector<RA_HWLTSMap *> DIGHWInfo;
	// LTSMap for DIGHD per pin
    std::vector<RA_HDLTSMap *> DIGHDInfo;
	// Expression id for Pins Expression
    int PinsExprId;
	// Overall dirty flag
    bool IsDirty;
	// PinConfig dirty flag
    bool PinConfigDirty;
	// Updated each time a resolve goes off
    unsigned int TransactionCount;  
	// Updated each time the LTSA map or period LTSA map is modified.
    unsigned int  PatternDataTransactionCount;
	// Indexed by WFTRef, contains 1 bit per WFCompiler where a 1 = disable compression for WFTRef
    std::vector<std::vector<int> > DisableComp;
        // pgid          wfcomp   HWMode
    std::map<int, std::map<int, WFCHWModes> >WFCompHWModesMap;    
	// Process MasterPin calculation  
    bool CalcMasterPins();  
    void ResolvePinConfigs();
    void SetPinsDirty(bool dirty, bool force_full);
	  
    ResAllocatorSlice();						// Disable  
    ResAllocatorSlice(const ResAllocatorSlice &);			// Disable  
    ResAllocatorSlice &operator=(const ResAllocatorSlice &);		// Disable  
};  
 
};	// End of namespace declaration.  




