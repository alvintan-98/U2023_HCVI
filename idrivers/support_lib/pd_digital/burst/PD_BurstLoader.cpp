// *****************************************************************************
// PD_BurstLoader.cpp
// PatternBurst pattern load executive and pattern allocator
// *****************************************************************************
#include "PD_BurstLoader.h"
#include "PD_PatternExec.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "testerbus/resource/SiteHelper.h"
#include <cmath>

//#include <iomanip>

using namespace std;
using namespace LTXC;
using namespace PHX_PD3x;

namespace {
    // DebugDump() output assistant
    const char* Indent(int indent)
    {
        int spaces(indent < 0 ? 0 : indent*4);
        static char buffer[257];
        if (spaces > 256) spaces = 256;
        memset(buffer, ' ', spaces);
        buffer[spaces] = '\0';
        return buffer;
    }

    static PD_PatternLV *GetPatternLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport)
    {
        PD_PatternLV* pdPatLV = NULL;
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("PD"); // TODO non constant
        UTLPatternType pdPatType(PD_PAT, digitalTypeId, digSlice.GetDataRatio());
        UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, pdPatType);
        if (translv.Valid())
            pdPatLV = PD_PatternLVManager::Instance()->GetPatternLV(translv);

        return pdPatLV;
    }

    // *****************************************************************************
    // The PD_PatLoadInfo class is used to store allocation information for the
    // patterns in support of incremental changes. The class stores information that
    // indicates the last set of decisions made for allocation making it simple for
    // the next BurstLoader to determine what changed.
    struct PD_PLInfo {
    public:
        PD_PLInfo() : PatID(0), ParLoc(0), ParLen(0)
        { /* Intentionally left blank */ }

        PD_PLInfo(const PD_PLInfo &ot) :  PatID(ot.PatID), ParLoc(ot.ParLoc), ParLen(ot.ParLen)
        { /* Intentionally left blank */ }

        ~PD_PLInfo()
        { /* Intentionally left blank */ }

        PD_PLInfo &operator = (const PD_PLInfo &ot)
        {
            ParLoc = ot.ParLoc;
            ParLen = ot.ParLen;
            return *this;
        }

        int GetID() const { return PatID; }

        bool Valid() const { return ((ParLoc != 0) || (ParLen != 0)) ? true : false; }

        void Set(unsigned int parloc, unsigned int parlen)
        {
            ParLoc = parloc;
            ParLen = parlen;
        }
        bool Compare(unsigned int parloc, unsigned int parlen) const
        {
	    if ((ParLoc == parloc) && (parlen <= ParLen && (ParLen < 512 || (parlen >= ParLen - 512)))) // TODO get from Tim
                return true;
            return false;
        }

        int GetParLoc() const { return ParLoc; }

        int GetParLen() const { return ParLen; }

        void DebugDump(FILE* fp, int indent) const
        {
            fprintf(fp, "%sPD_PLInfo: PatID=%4d, ParLoc=%8d, ParLen=%8d\n", Indent(indent), PatID, ParLoc, ParLen);
        }

        friend class PD_PatLoadInfo;
    private:
        unsigned int ParLoc;
        unsigned int ParLen;
        int PatID;
        void SetID(int pid) { PatID = pid; }
    };

    class PD_PatLoadInfo {
    public:
        PD_PatLoadInfo() : NumPats(0), Pats()
        {
        }
        PD_PatLoadInfo(const PD_PatLoadInfo &ot) : NumPats(0), Pats()
        {
            *this = ot;
        }
        ~PD_PatLoadInfo()
        {
        }
        PD_PatLoadInfo &operator = (const PD_PatLoadInfo &ot)
        {
            NumPats = ot.NumPats;
            Pats = ot.Pats;
            return *this;
        }
        void SetNumPats(int pid)
        {
            if ((pid >= NumPats) && (pid > 0)) {
                int last_num = (NumPats > 0) ? NumPats : 1;
                NumPats = pid + 1;
                Pats.resize(NumPats);
                for (int ii = last_num; ii < NumPats; ii++)
                    Pats[ii].SetID(ii);
            }
        }
        int GetNumPats() const { return NumPats; }
        PD_PLInfo &GetInfo(int pid)
        {
            SetNumPats(pid);
            if ((pid > 0) && (pid < NumPats))
                return Pats[pid];
            return NIL;
        }
        const PD_PLInfo &GetInfo(int pid) const
        {
            if ((pid > 0) && (pid < NumPats))
                return Pats[pid];
            return NIL;
        }
        void DebugDump(FILE* fp, int indent) const
        {
            fprintf(fp, "%sStart of PD_PatLoadInfo::DebugDump()\n", Indent(indent));
            fprintf(fp, "%sNumPats=%d, Pats.size()=%zd\n", Indent(indent+1), NumPats, Pats.size());
            for (int index = 0; index < NumPats; ++index) {
                const PD_PLInfo &pinfo = GetInfo(index);
                if (pinfo.Valid()) {
                    pinfo.DebugDump(fp, indent+2);
                }
            }
            fprintf(fp, "%sEnd of PD_PatLoadInfo::DebugDump()", Indent(indent));
        }

        static PD_PLInfo NIL;
    private:
        int NumPats;
        vector<PD_PLInfo> Pats;
    };

    // Static instances of object for use
    PD_PLInfo PD_PatLoadInfo::NIL;
    static PD_PatLoadInfo PLInfo;

} // end of namespace

// ****************************************************************************
int PD_MTDPatternAllocator::m_nextFreePid = 0;
std::vector<int> PD_MTDPatternAllocator::m_freePidStack;
vector<unsigned int> PD_MTDPatternAllocator::m_UsedSegIds;
static int gCachedHWType = -1;
const int numWordsPerVec = 7;
const int numUserScanVecPerPvpgVec = 128; // TODO
utl_HWAttr &GetPDDigitalFilter(); // TODO

PD_MTDPatternAllocator::PD_MTDPatternAllocator() : UTLMTDPatAllocator(), m_hwType(-1)
{
    bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    std::vector<unsigned int> segIds;
    std::vector<unsigned int> phySizePerSegment;
    LoadPDSegmentIds(segIds, phySizePerSegment);
    ConfigureLicensing(isSim, segIds, segIds, phySizePerSegment, NUM_SEGMENTS); // TODO confirm we do not need licensing
    int reservePid = AllocPid();
}

PD_MTDPatternAllocator::~PD_MTDPatternAllocator()
{ /* Intentionally left blank */ }

PD_MTDPatternAllocator *PD_MTDPatternAllocator::Instance()
{
    static PD_MTDPatternAllocator *MyInstance = new PD_MTDPatternAllocator();
    return MyInstance;
}

bool PD_MTDPatternAllocator::licenseCheckEnable()
{
    return false; // TODO no memory licenses required for concept design, need to validate
}

void PD_MTDPatternAllocator::LoadPDSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment)
{
    segIds.clear();
    phySizePerSegment.clear();

    unsigned int vectorMemSize = 4194304;   // 4M of pattern memory in PD3x;

    LTXC::Core::SiteHelper setLoadedSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
    // Add all PHX_PD3x boards
    {
        LTXC::Core::Resource allPD(UTL_PHX_BOARD_NAME_PD3x);
        for (LTXC::Core::SegmentRsrcIter segItr(allPD); !segItr.atEnd(); ++segItr) {
            unsigned int id = segItr.getRegisterBus().getUid();
            segIds.push_back(id);
            // Get the MemSize attribute for the segment resource
            const Core::Resource::AttributeList &aSet(segItr.getFirstResourceItem().getAttribute("MemSize"));
            Core::Resource::AttributeList::const_iterator itr = aSet.begin();
            if (itr != aSet.end()) {
                vectorMemSize = atoi((*itr).c_str()) * (1024 * 1024);
            }
            phySizePerSegment.push_back(vectorMemSize);
        }
    }
}

void PD_MTDPatternAllocator::UpdateUsedSegmentIds(const utl_IPinML& iPins)
{
    m_UsedSegIds.clear();
    //cout << "PD_MTDPatternAllocator: Begin" << endl; // TODO remove debug
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
        unsigned int segmentId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
        bool found = false;
        for (std::vector<unsigned int>::iterator itr = m_UsedSegIds.begin(); itr != m_UsedSegIds.end(); ++itr) {
            if (segmentId == *itr) {
                found = true;
                break;
            }
        }
        if (!found) {
            //cout << "segmentId:" << segmentId << endl;
            m_UsedSegIds.push_back(segmentId);
        }
    }
    //cout << "PD_MTDPatternAllocator: End" << endl;
}
bool PD_MTDPatternAllocator::AllocPattern(const std::vector<unsigned int>& segmentIds, unsigned int numWords, int pid, int memoryWordsPerChunk, bool fromTop, int pmid)
{
    unsigned int numVectors = numWords/ 7;                // convert memory locations to vector locations
    unsigned int numVecsPerChunk = memoryWordsPerChunk/7; // convert memoryWordsPerChuck into vecs per chunk  ( 1 chunk is memory for 8 vecs (80ch) + uInst for 8 vecs) 
    return UTLMTDPatAllocator::AllocPattern(segmentIds, numVectors, pid, numVecsPerChunk, fromTop, 0);
}

bool PD_MTDPatternAllocator::AllocPattern(const utl_IPinML& pins, unsigned int numWords, int pid, int numModuloWords,  bool fromTop)
{
    UpdateUsedSegmentIds(pins); // updates m_UsedSegIds
    return AllocPattern(m_UsedSegIds, numWords, pid, numModuloWords, fromTop, 0);
}

// Get location and length for a specified pattern id (pid). Also returns the pins supplied
// when the pattern region was allocated.
bool PD_MTDPatternAllocator::GetPatternInfo(int pid, unsigned int &locationWords, unsigned int &lengthWords)
{
    std::vector<unsigned int> segmentIds; // unused
    unsigned int location = 0, length = 0;
    bool status = GetPatternInfo(pid, location, length, segmentIds);
    locationWords = location * 7;  // convert from vector locations to memory locations
    lengthWords = length * 7;      // convert from num vectors to num memory words 
    return (status);
}

// Find a pattern id for a given physical location on a given segment.
// Also returns the address offset into the pattern region containing the given location.
// In an MTD application, the same location address may be contained within more than one memory
// region.  The tester channel (pin) is required to distinguish between memory regions.
int PD_MTDPatternAllocator::FindPid(const utl_PinSRec& pin,  unsigned int vec_location, unsigned int &vec_offset) const
{
    unsigned int segId = pin.GetTesterBusResourceItem().getRegisterBus().getUid();
    return FindPid(segId, vec_location, vec_offset);
}

// get largest total number contiguous vectors that are free across all the segments required
// for the specified pins. This is essentially the intersection of all the free memory across
// all segments.
unsigned int PD_MTDPatternAllocator::GetLargestFreeSize(const utl_IPinML& pins) const
{
    ((PD_MTDPatternAllocator*)this)->UpdateUsedSegmentIds(pins); // updates m_UsedSegIds
    unsigned int freeSize = 0;
    for (std::vector<unsigned int>::const_iterator itr = m_UsedSegIds.begin(); itr != m_UsedSegIds.end(); ++itr) {
        unsigned int segFreeSize = GetLargestFreeSize(*itr);
        if (freeSize < segFreeSize) {
            freeSize = segFreeSize;
        }
    }
    return (freeSize);
}


// returns the largest free block across the segmentIds passed in. This is a block
// which has the same startAddr and length on all the segments contained in the
// segmentIds list.
unsigned int PD_MTDPatternAllocator::GetLargestFreeBlock(const utl_IPinML& pins, bool fromTop)
{
    ((PD_MTDPatternAllocator*)this)->UpdateUsedSegmentIds(pins); // updates m_UsedSegIds
    return UTLMTDPatAllocator::GetLargestFreeBlock(m_UsedSegIds, 8, fromTop);
} 


 // allocate a new pid; guaranteed to be unique for this type driver
int PD_MTDPatternAllocator::AllocPid()
{
    int pid;
    if (!m_freePidStack.empty()) {
        pid = m_freePidStack.back();
        m_freePidStack.pop_back();
    } else {
        pid = m_nextFreePid++;
    }
    return pid;
}

// free a pid for reuse
void PD_MTDPatternAllocator::FreePid(int pid)
{
    m_freePidStack.push_back(pid);
}

int PD_MTDPatternAllocator::GetHWType()
{
    if (m_hwType < 0)
        m_hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x);
    return m_hwType;
}

utl_HWAttr PD_MTDPatternAllocator::GetHWTypeAttr()
{
    return GetPDDigitalFilter();
}

void PD_MTDPatternAllocator::DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of PD_MTDPatternAllocator::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_freePidStack.size() = %zd\n", Indent(indent+1), m_freePidStack.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<int>::const_iterator citer = m_freePidStack.begin(); citer != m_freePidStack.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    fprintf(fp, "%sm_nextFreePid = %d\n", Indent(indent+1), m_nextFreePid);
    fprintf(fp, "%sm_UsedSegIds.size() = %zd\n", Indent(indent+1), m_UsedSegIds.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<unsigned int>::const_iterator citer = m_UsedSegIds.begin(); citer != m_UsedSegIds.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    UTLMTDPatAllocator::DebugDump(fp, indent+1);
    PLInfo.DebugDump(fp, indent+1);
    fprintf(fp, "%sEnd of PD_MTDPatternAllocator::DebugDump()\n", Indent(indent));
}

// *****************************************************************************

PD_BurstLoader::PD_BurstLoader(unsigned int id) : m_id(id)
{
    m_debugPrint = (getenv("PD_BURST_LOADER_DEBUG") != NULL); // TODO may get rid of the debug
}

PD_BurstLoader::PD_BurstLoader(const PD_BurstLoader &ot) : m_id(ot.m_id)
{
    m_debugPrint = (getenv("PD_BURST_LOADER_DEBUG") != NULL);
}

PD_BurstLoader::~PD_BurstLoader()
{ /* Intentionally left blank */ }

PD_BurstLoader &PD_BurstLoader::operator = (const PD_BurstLoader &ot)
{
    m_id = ot.m_id;
    return *this;
}


void PD_BurstLoader::ExecuteEvent(int event, unsigned int data)
{
    switch(event) {
    case UTL_BL_CONFIG:
        // Intentionally left blank
        break;
    case UTL_BL_ALLOCATE:
        AllocateBurst(); 
        break;
    case UTL_BL_DEALLOC_PID: {
        UTLPatternSupport patSupport(data); // data = TIPattern Pid
        if (patSupport.Valid()) {
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); dsIter++) {
                PD_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                if (patLV != NULL) {
                    int parPId = patLV->GetParPId();
                    if (parPId >= 0) {
                        PD_MTDPatternAllocator::Instance()->DeallocPattern(parPId);
                    }
                }
            }
        }
    }
    break;
    case UTL_BL_SUBMIT_PATTERN_INFO:
        SubmitPatternInfo();
        break;
    case UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY:
        SubmitPatternTypeSummary(data); // data = patSetupId
        break;
    case UTL_BL_SUBMIT_PATTERN_RES_SUMMARY:
        SubmitPatternResourceSummary(data); // data = patSetupId
        break;
    case UTL_BL_SUBMIT_BURST_TYPE_SUMMARY:
        SubmitPatternBurstTypeSummary();
        break;
    case UTL_BL_SUBMIT_BURST_RES_SUMMARY:
        SubmitPatternBurstResourceSummary(data); // data = patExecId
        break;
    case UTL_BL_SUBMIT_FREE_USAGE_INFO:
        SubmitPatternFreeInfo();
        break;
    case UTL_BL_DEBUG_DUMP:
        DebugDump(stdout, data); // data = indent
        break;
    default:
        break;
    }
}

// TODO augment
void PD_BurstLoader::DebugDump(FILE* fp, int indent) const
{
    fflush(fp);
    fprintf(fp, "%sStart of PD_BurstLoader::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_id = %d\n", Indent(indent+1), m_id);
    fprintf(fp, "%sEnd of PD_BurstLoader::DebugDump()\n", Indent(indent));
}

static int pd_GetNumSegs(const utl_IPinML &pins)
{
    std::set<int> segs;
    LTXC::Core::Resource res = pins.GetFilteredTesterBusResource();
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
        unsigned int id = segItr.getRegisterBus().getUid();
        segs.insert(id);
    }
    return segs.size();
}

// Allocate a pattern on a single digital slice.
void PD_BurstLoader::AllocatePattern(PD_PatternLV *patLV, UTLBurstLoaderSupport &ldr, UTLSrcPatVarSupport &pat)
{
    SitesContext sitesContext(LOADED_SITES_TYPE);

    int patternLVId = patLV->GetPatternLVId();
    PD_MTDPatternAllocator *PA = PD_MTDPatternAllocator::Instance();
    unsigned int pLoc = 0, pLen = 0;
    std::string errorStr;

    bool needAlloc = false, mayNeedDealloc = false;

    // get par pid for specified PatternLV
    int parPId = patLV->GetParPId();

    if (PA->GetPatternInfo(parPId, pLoc, pLen) == false)
        needAlloc = true;
    else
        mayNeedDealloc = true;

    unsigned int nLocalVecs = patLV->GetPatternSize();
    // Each PD3x FPGA parallel channel slice occupies 56 x 32-bit memory space, which contains 8 2-bit vector data of all 80 channels plus 8 vector instructions TODO get from Tim
    unsigned int parMemorySize = (((nLocalVecs + 8 - 1) / 8) * 8) * 7; // Allocate to next modulo 56 words memory // TODO validate with Tim

    PD_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
    if (pinfo.Compare(pLoc, parMemorySize) == false)
        needAlloc = true;
    if (needAlloc) {
        if (mayNeedDealloc) {
            PA->DeallocPattern(parPId);
            PA->FreePid(parPId);
            PD_PatternLVManager::Instance()->ResetParallelPatternPid(parPId);
        }

        parPId = PA->AllocPid();
        bool hasMTD = (ldr.GetNumDigitalSlices() > 1) ? true : false;
        if (m_debugPrint) {
            std::cout << "Pattern Burst " << (const char *)ldr.GetFullName() << " : pattern " << pat.GetName().c_str()
                      << " : LocalVecs " << nLocalVecs << " : MemorySizeToAlloc " << parMemorySize << " : ParPID " << parPId << std::endl;
        }
        //cout << "pat.GetPins():" << pat.GetPins() << endl;
        utl_IPinML parIPinML  = UTL_GetInternalPinML(pat.GetPins()); // TODO pat is aware of slice context. Need to verify this
        parIPinML.SetFilter(PA->GetHWTypeAttr());
        if (PA->AllocPattern(parIPinML, parMemorySize, parPId, 56, hasMTD) == false) {
            int num_segs = pd_GetNumSegs(parIPinML);
            char buff[8192];
            sprintf(buff, "Pattern Burst %s: Pattern allocation returned error \'%s\' for pattern %s!\nNeeded %d vectors, largest remaining contiguous block is %d vectors.\nPattern requires %d boards.",
                    (const char *)ldr.GetFullName(), EV_NS(PA->GetErrorString()), pat.GetName().c_str(), nLocalVecs,  PA->GetLargestFreeBlock(parIPinML, hasMTD), (int)(ceil(float(num_segs) / NUM_SEGMENTS)));
            ldr.DisplayError(PA->GetHWType(), UTLBaseWrapper::Critical, buff);
            ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
            PA->FreePid(parPId);
            return;
        }
        PA->GetPatternInfo(parPId, pLoc, pLen);
        patLV->SetParallelPID(parPId);
        patLV->MarkPatternForReload();
        patLV->SetParallelPhysicalAddress(pLoc);
        PD_PatternLVManager::Instance()->SetParallelPatternPid(parPId, patLV);

        PD_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
        pinfo.Set(pLoc, pLen);
    }
}

// The AllocateBurst method is called by the DigitalSetup Allocate method. Upon a pattern allocation it is expected
// that a physical address is reported back to the PatternLV object through the BurstLoader.
// For the PD pattern allocation, the software will load PV and KAP blocks as well as
// global indirect table (RPTi) sequentially. The order of the patterns to load in memory is managed by BurstLoader.
// The segment order list (SOT) AKA pattern play list will be loaded at the end of each pattern burst section.
// The vector modularity will be adjusted based on the types of boards installed. For PD3x, the start load
// address must be on modulo 8 user vector boundary for parallel pattern.
void PD_BurstLoader::AllocateBurst()
{
    UTLBurstLoaderSupport Ldr(m_id);
    if (Ldr.Valid()) {
        PD_MTDPatternAllocator *PA = PD_MTDPatternAllocator::Instance();
        int numPats = Ldr.GetNumPatterns();

        for (int ii = 0; ii < numPats; ii++) {
            UTLPatternSupport patSupport = Ldr.GetPattern(ii);
            if (patSupport.Valid()) {
                // We maintain a common pattern load address and allocated length for all boards in a slice.
                // A memory allocation request takes a board list and size, and guarantees that the allocated
                // region is at the same start address on all boards in the list.  Thus the segment order
                // tables for each board in a slice will have the same pattern start addresses.
                //
                // Each memory allocation request must supply a pattern ID (pid) that can later be used to
                // reference the allocated region.  Parallel regions are allocated separately from scan regions.
                // Each slice is associated with a unique PD_PatternLV instance, which carries the parallel pid
                // and scan pid that were used to allocate the corresponding parallel or scan memory region.
                //
                UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                for (dsIter.Begin(PD_MTDPatternAllocator::GetHWTypeAttr()); !dsIter.End(); dsIter++) {
                    PD_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                    if (patLV != NULL) {
                        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
                        if (srcPatSupport.Valid()) {
                            AllocatePattern(patLV, Ldr, srcPatSupport);
                        }
                    }
                }
            }
        }
    }
}

unsigned int GetNumLocations(PD_MTDPatternAllocator &patAlloc, PD_PatternLV &patLV)
{
    unsigned int numLocations(0);
    int pPID = patLV.GetParPId();
    if (pPID != -1) {
        unsigned int loc(0), len(0);
        patAlloc.GetPatternInfo(pPID, loc, len);
        numLocations = len / numWordsPerVec;
    }
    return numLocations;
}

void PD_BurstLoader::SubmitPatternInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if (!Ldr.Valid())
        return;

    PD_MTDPatternAllocator *patAlloc = PD_MTDPatternAllocator::Instance();
    if (patAlloc == NULL)
        return;

    UTLBurstLoaderSupport::UTLPatternInfoStruct patternInfo;
    patternInfo.BurstLoaderId = m_id;
    patternInfo.DigitalType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x)); // "PD"
    // TODO create helper method for this -> MPWFCompiler familyname

    UTLPatternSupport patSupport = Ldr.GetPattern(0);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice slice(*dsIter);
        PD_PatternLV* patLV = GetPatternLV(slice, patSupport);
        if (patLV == NULL)
            continue;

        patternInfo.Slice = slice;

        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
        UTLPatternType patType = srcPatSupport.GetPatternType();
        bool isKap = patType.GetPatternContent() == UTL_KAP_PAT;

        std::ostringstream patternType;
        if (isKap) patternType << "Kap";
        else       patternType << "Logic";

        unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
        if (numLocations > 0) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numLocations;
            patternInfo.Comments        = "Main";
            patternInfo.SortOrder       = 1;
            Ldr.SubmitPatternInfo(patternInfo);
        }

        unsigned int numUnresolvedJmpUsages = 0;
        unsigned int numJmpUsages(patLV->GetNumJumpCacheDestinations(slice, numUnresolvedJmpUsages));
        if ((numJmpUsages > 0) || (numUnresolvedJmpUsages > 0)) {
            std::ostringstream comments;
            comments <<  "Jump Micro-instruction Table";
            if (numUnresolvedJmpUsages > 0) {
                comments << " (" << numUnresolvedJmpUsages << " unresolved label";
                if (numUnresolvedJmpUsages > 1)
                    comments << "s)"; 
                else
                    comments << ")";
            }
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numJmpUsages;
            patternInfo.Comments        = comments.str();
            patternInfo.SortOrder       = 3;
            Ldr.SubmitPatternInfo(patternInfo);
        }
    }
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternTypeSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct> PatternTypeSummaryVector;

    // -------------------------------------------------------------------------
    void AddPatternTypeSummary(PatternTypeSummaryVector &patternTypeSummaryVector,
                               const UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct& patternTypeSummary)
    {
        for (int i(0); i < patternTypeSummaryVector.size(); ++i) {
            if (patternTypeSummaryVector[i].Slice       == patternTypeSummary.Slice &&
                patternTypeSummaryVector[i].DigitalType == patternTypeSummary.DigitalType &&
                patternTypeSummaryVector[i].PatternType == patternTypeSummary.PatternType &&
                patternTypeSummaryVector[i].Comments    == patternTypeSummary.Comments) 
                {
                    patternTypeSummaryVector[i].UserVectorCount += patternTypeSummary.UserVectorCount;
                    patternTypeSummaryVector[i].NumLocations    += patternTypeSummary.NumLocations;
                    return;
                }
        }
        patternTypeSummaryVector.push_back(patternTypeSummary); 
    }

}; // end namespace

void PD_BurstLoader::SubmitPatternTypeSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if (!digitalSetupSupport.Valid())
        return;

    PD_MTDPatternAllocator *patAlloc = PD_MTDPatternAllocator::Instance();
    if (patAlloc == NULL)
        return;

    UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct patternTypeSummary;
    patternTypeSummary.DigitalType = "PD"; // TODO
    patternTypeSummary.Comments    = "Main";

    PatternTypeSummaryVector patternTypeSummaryVector;
    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for (int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); dsIter++) {
            UTLDigitalSlice slice(*dsIter);
            PD_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if (patLV == NULL)
                continue;

            patternTypeSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;
            bool isLogic = !isKap; // TODO restructure
 
            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
            if (isLogic && numLocations > 0) {
                patternTypeSummary.PatternType     = "Logic";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;
            }
            else if (isKap && numLocations > 0) {
                patternTypeSummary.PatternType     = "Kap";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;
            }
        }
    }

    for (auto itr(patternTypeSummaryVector.begin()), etr(patternTypeSummaryVector.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternTypeSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternResourceSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct> PatternResourceSummaryVector;

    // -------------------------------------------------------------------------
    void AddPatternResourceSummarySum(PatternResourceSummaryVector &patternResourceSummaryVector,
                                      const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct& patternResourceSummary)
    { 
        for (int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if (patternResourceSummaryVector[i].Slice == patternResourceSummary.Slice) {
                patternResourceSummaryVector[i].NumLocations += patternResourceSummary.NumLocations; // sum them
                return;
            }
        }
        patternResourceSummaryVector.push_back(patternResourceSummary); 
    }

    // -------------------------------------------------------------------------
    void AddPatternResourceSummaryMax(PatternResourceSummaryVector &patternResourceSummaryVector,
                                       const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct& patternResourceSummary)
    { 
        for (int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if (patternResourceSummaryVector[i].Slice == patternResourceSummary.Slice) {
                if (patternResourceSummaryVector[i].NumLocations < patternResourceSummary.NumLocations)
                    patternResourceSummaryVector[i] = patternResourceSummary; // save the max
                return;
            }
        }
        patternResourceSummaryVector.push_back(patternResourceSummary); 
    }

}; // end namespace

void PD_BurstLoader::SubmitPatternResourceSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if (!digitalSetupSupport.Valid())
        return;

    PD_MTDPatternAllocator *patAlloc = PD_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct patternResourceSummary;
    patternResourceSummary.DigitalType = "PD"; // TODO

    PatternResourceSummaryVector patternResourceSummaryVectorMain;
    PatternResourceSummaryVector patternResourceSummaryVectorPatSel;
    PatternResourceSummaryVector patternResourceSummaryVectorJump;

    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for (int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            UTLDigitalSlice slice(*dsIter);
            PD_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if (patLV == NULL)
                continue;

            patternResourceSummary.Slice = slice;

            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
            if (numLocations > 0) {
                patternResourceSummary.NumLocations = numLocations;
                patternResourceSummary.Comments     = "Main";
                patternResourceSummary.SortOrder    = 1;
                AddPatternResourceSummarySum(patternResourceSummaryVectorMain, patternResourceSummary);
            }

            unsigned int numUnresolvedJmpUsages = 0;
            unsigned int numJmpUsages(patLV->GetNumJumpCacheDestinations(slice, numUnresolvedJmpUsages));
            if (numJmpUsages > 0) {
                std::ostringstream comments;
                comments <<  "Jump Micro-instruction Table (via pattern: " << patSupport.GetName() << ")";
                patternResourceSummary.NumLocations = numJmpUsages;
                patternResourceSummary.Comments     = comments.str();
                patternResourceSummary.SortOrder    = 3;
                AddPatternResourceSummaryMax(patternResourceSummaryVectorJump, patternResourceSummary);
            }
        }
    }

    for (auto itr(patternResourceSummaryVectorMain.begin()), etr(patternResourceSummaryVectorMain.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for (auto itr(patternResourceSummaryVectorPatSel.begin()), etr(patternResourceSummaryVectorPatSel.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for (auto itr(patternResourceSummaryVectorJump.begin()), etr(patternResourceSummaryVectorJump.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternBurstTypeSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct> PatternBurstTypeSummaryVector;

    // ---------------------------------------------------------------------------
    void AddPatternBurstTypeSummary(PatternBurstTypeSummaryVector &patternBurstTypeSummaryVector,
                                    const UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct& patternBurstTypeSummary)
    { 
        for(int i(0); i < patternBurstTypeSummaryVector.size(); ++i) {
            if (patternBurstTypeSummaryVector[i].Slice == patternBurstTypeSummary.Slice && patternBurstTypeSummaryVector[i].PatternType == patternBurstTypeSummary.PatternType) {
                    patternBurstTypeSummaryVector[i].UserVectorCount += patternBurstTypeSummary.UserVectorCount;
                    patternBurstTypeSummaryVector[i].NumLocations    += patternBurstTypeSummary.NumLocations;
                    return;
                }
        }
        patternBurstTypeSummaryVector.push_back(patternBurstTypeSummary); 
    }

}; // end namespace

void PD_BurstLoader::SubmitPatternBurstTypeSummary() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if (!Ldr.Valid())
        return;

    PD_MTDPatternAllocator *patAlloc = PD_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct patternBurstTypeSummary;
    patternBurstTypeSummary.DigitalType = "PD"; // TODO
    patternBurstTypeSummary.Comments    = "Main";

    PatternBurstTypeSummaryVector patternBurstTypeSummaryVector;

    std::set<PD_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for (int index = 0; index < numPats; index++) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); dsIter++) {
            UTLDigitalSlice slice(*dsIter);
            PD_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if (patLV == NULL)
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if (itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstTypeSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;
            bool isLogic = !isKap; // TODO restructure

            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
            if (isLogic && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "Logic";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
            }
            else if (isKap && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "Kap";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
            }
        }    
    }

    for (auto itr(patternBurstTypeSummaryVector.begin()), etr(patternBurstTypeSummaryVector.end()); itr != etr; ++itr) 
        Ldr.SubmitPatternBurstTypeSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternBurstResourceSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct> PatternBurstResourceSummaryVector;

    // ---------------------------------------------------------------------------
    void AddPatternBurstResourceSummarySum(PatternBurstResourceSummaryVector &patternBurstResourceSummaryVector,
                                           const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
    { 
        for (int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if (patternBurstResourceSummaryVector[i].Slice == patternBurstResourceSummary.Slice) {
                patternBurstResourceSummaryVector[i].NumLocations += patternBurstResourceSummary.NumLocations; // sum them
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

    // ---------------------------------------------------------------------------
    void AddPatternBurstResourceSummaryMax(PatternBurstResourceSummaryVector &patternBurstResourceSummaryVector,
                                           const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
    { 
        for (int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if (patternBurstResourceSummaryVector[i].Slice == patternBurstResourceSummary.Slice) {
                if (patternBurstResourceSummaryVector[i].NumLocations < patternBurstResourceSummary.NumLocations)
                    patternBurstResourceSummaryVector[i] = patternBurstResourceSummary; // save the max
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

}; // end namespace

void PD_BurstLoader::SubmitPatternBurstResourceSummary(unsigned int patExecId) const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if (!Ldr.Valid())
        return;

    PD_MTDPatternAllocator *patAlloc = PD_MTDPatternAllocator::Instance();
    if (patAlloc == NULL)
        return;

    PD_PatternExec &patExec = PD_PatternExecMgr::getInstance()->getPatternExec(patExecId);

    UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct patternBurstResourceSummary;
    patternBurstResourceSummary.DigitalType = "PD"; // TODO

    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorMain;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorPatSel;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorJump;

    std::set<PD_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for (int index = 0; index < numPats; index++) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); dsIter++) {
            UTLDigitalSlice slice(*dsIter);
            PD_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if (patLV == NULL)
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if (itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstResourceSummary.Slice = slice;
            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));

            if(numLocations > 0) {
                patternBurstResourceSummary.NumLocations = numLocations;
                patternBurstResourceSummary.Comments     = "Main";
                patternBurstResourceSummary.SortOrder    = 1;
                AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVectorMain, patternBurstResourceSummary);
            }

            unsigned int numJmpUsages(patExec.GetJmpJsrTableSizeForSlice(slice));
            if(numJmpUsages > 0) {
                patternBurstResourceSummary.NumLocations = numJmpUsages;
                patternBurstResourceSummary.Comments     = "Jump Micro-instruction Table (max 32)";
                patternBurstResourceSummary.SortOrder    = 3;
                AddPatternBurstResourceSummaryMax(patternBurstResourceSummaryVectorJump, patternBurstResourceSummary);
            }
        }
    }

    for (auto itr(patternBurstResourceSummaryVectorMain.begin()), etr(patternBurstResourceSummaryVectorMain.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for (auto itr(patternBurstResourceSummaryVectorPatSel.begin()), etr(patternBurstResourceSummaryVectorPatSel.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for (auto itr(patternBurstResourceSummaryVectorJump.begin()), etr(patternBurstResourceSummaryVectorJump.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);
}

void PD_BurstLoader::SubmitPatternFreeInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if (!Ldr.Valid())
        return;

    PD_MTDPatternAllocator *patAlloc = PD_MTDPatternAllocator::Instance();
    if (patAlloc == NULL)
        return;

    UTLBurstLoaderSupport::UTLPatternFreeInfoStruct patternFreeInfo;
    patternFreeInfo.DigitalType = "PD"; // TODO

    UTLDigitalSliceIter dsIter = Ldr.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); dsIter++) {
        UTLDigitalSlice slice(*dsIter);
        patternFreeInfo.Slice = slice;

        utl_IPinML iPinML = UTL_GetInternalPinML(Ldr.GetPins(slice));
        iPinML.SetFilter(GetPDDigitalFilter());
        const LTXC::Core::Resource& sliceFilteredRsrc = iPinML.GetFilteredTesterBusResource();
        if (sliceFilteredRsrc.empty())
            continue;

        uint64_t numLocations(patAlloc->GetLargestFreeSize(iPinML));
        uint64_t userVectorCount(numLocations/slice.GetDataRatio());

        patternFreeInfo.PatternType     = "Logic, Kap";
        patternFreeInfo.UserVectorCount = userVectorCount;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "Largest single contiguous block";
        patternFreeInfo.SortOrder       = 1;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);
    }
}
