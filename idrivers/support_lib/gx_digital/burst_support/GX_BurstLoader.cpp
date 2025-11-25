// *****************************************************************************
// GX_BurstLoader.cpp
// PatternBurst pattern load executive and pattern allocator
// *****************************************************************************
#include "GX_BurstLoader.h"
//#include "GX_ResourceAllocator.h"
#include "UTLDigitalSupport.h"
#include "config/phx_gx1/GX1Globals.h"
#include "GX_PatternExec.h"

#include "testerbus/resource/SiteHelper.h"
#include <XDB/Phoenix/derived/registers/PHX_GX1.h>
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <iomanip>

using namespace std;
using namespace GX;
using namespace GX_STGPAT;
using namespace LTXC;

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

    static GX_PatternLV *GetPatternLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport)
    {
        GX_PatternLV* gxPatLV = NULL;
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("GX");
        UTLPatternType gxPatType(GX_PAT, digitalTypeId, digSlice.GetDataRatio());
        UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, gxPatType);
        if ( translv.Valid() )
            gxPatLV = GX_PatternLVManager::Instance()->GetPatternLV(translv);

        return gxPatLV;
    }

    // *****************************************************************************
    // The GX_PatLoadInfo class is used to store allocation information for the
    // patterns in support of incremental changes. The class stores information that
    // indicates the last set of decisions made for allocation making it simple for
    // the next BurstLoader to determine what changed.
    struct GX_PLInfo {
    public:
        GX_PLInfo() : PatID(0), ParLoc(0), ParLen(0), ScanLoc(0), ScanLen(0)
        {
        }
        GX_PLInfo(const GX_PLInfo &ot) :  PatID(ot.PatID), ParLoc(ot.ParLoc), ParLen(ot.ParLen), ScanLoc(ot.ScanLoc), ScanLen(ot.ScanLen)
        {
        }
        ~GX_PLInfo()
        {
        }

        GX_PLInfo &operator = (const GX_PLInfo &ot)
        {
            ParLoc = ot.ParLoc;
            ParLen = ot.ParLen;
            ScanLoc = ot.ScanLoc;
            ScanLen = ot.ScanLen;
            return *this;
        }
        int GetID() const               { return PatID; }
        bool Valid() const              { return ((ParLoc != 0) || (ParLen != 0) || (ScanLoc != 0) || (ScanLen != 0)) ? true : false; }
        void Set(unsigned int parloc, unsigned int parlen, unsigned int scanloc = 0, unsigned int scanlen = 0)
        {
            ParLoc = parloc;
            ParLen = parlen;
            ScanLoc = scanloc;
            ScanLen = scanlen;
        }
        bool Compare(unsigned int parloc, unsigned int parlen, unsigned int scanloc = 0, unsigned int scanlen = 0) const
        {
	    if ( (ParLoc == parloc) && (parlen <= ParLen && (ParLen < 512 || (parlen >= ParLen - 512))) && (ScanLoc == scanloc) && (scanlen <= ScanLen && (ScanLen <512 || scanlen >= ScanLen-512)) )
                return true;
            return false;
        }
        int GetParLoc() const               { return ParLoc; }
        int GetParLen() const               { return ParLen; }
        int GetScanLoc() const              { return ScanLoc; }
        int GetScanLen() const              { return ScanLen; }
        void DebugDump(FILE* fp, int indent) const
        {
            fprintf(fp, "%sGX_PLInfo: PatID=%4d, ParLoc=%8d, ParLen=%8d, ScanLoc=%8d, ScanLen=%8d\n", Indent(indent), PatID, ParLoc, ParLen, ScanLoc, ScanLen);
        }

        friend class GX_PatLoadInfo;
    private:
        unsigned int ParLoc;
        unsigned int ParLen;
        unsigned int ScanLoc;
        unsigned int ScanLen;
        int PatID;

        void SetID(int pid)                 { PatID = pid; }
    };

    class GX_PatLoadInfo {
    public:
        GX_PatLoadInfo() : NumPats(0), Pats()
        {
        }
        GX_PatLoadInfo(const GX_PatLoadInfo &ot) : NumPats(0), Pats()
        {
            *this = ot;
        }
        ~GX_PatLoadInfo()
        {
        }
        GX_PatLoadInfo &operator = (const GX_PatLoadInfo &ot)
        {
            NumPats = ot.NumPats;
            Pats = ot.Pats;
            return *this;
        }
        void SetNumPats(int pid)
        {
            if ( (pid >= NumPats) && (pid > 0) ) {
                int last_num = (NumPats > 0) ? NumPats : 1;
                NumPats = pid + 1;
                Pats.resize(NumPats);
                for (int ii = last_num; ii < NumPats; ii++)
                    Pats[ii].SetID(ii);
            }
        }
        int GetNumPats() const              { return NumPats; }
        GX_PLInfo &GetInfo(int pid)
        {
            SetNumPats(pid);
            if ( (pid > 0) && (pid < NumPats) )
                return Pats[pid];
            return NIL;
        }
        const GX_PLInfo &GetInfo(int pid) const
        {
            if ( (pid > 0) && (pid < NumPats) )
                return Pats[pid];
            return NIL;
        }
        void DebugDump(FILE* fp, int indent) const
        {
            fprintf(fp, "%sStart of GX_PatLoadInfo::DebugDump()\n", Indent(indent));
            fprintf(fp, "%sNumPats=%d, Pats.size()=%zd\n", Indent(indent+1), NumPats, Pats.size());
            for (int index = 0; index < NumPats; ++index) {
                const GX_PLInfo &pinfo = GetInfo(index);
                if (pinfo.Valid()) {
                    pinfo.DebugDump(fp, indent+2);
                }
            }
            fprintf(fp, "%sEnd of GX_PatLoadInfo::DebugDump()", Indent(indent));
        }

        static GX_PLInfo NIL;
    private:
        int NumPats;
        vector<GX_PLInfo> Pats;
    };

    // Static instances of object for use
    GX_PLInfo GX_PatLoadInfo::NIL;
    static GX_PatLoadInfo PLInfo;


} // end of namespace

// ****************************************************************************
int GX_MTDPatternAllocator::m_nextFreePid = 0;
std::vector<int> GX_MTDPatternAllocator::m_freePidStack;
vector<unsigned int > GX_MTDPatternAllocator::m_UsedSegIds;
static int gCachedHWType = -1;
const int numWordsPerVec = 8;
const int numUserScanVecPerPvpgVec = 128;
const int numSegmentsPerBoard = 3;

GX_MTDPatternAllocator::GX_MTDPatternAllocator() : UTLMTDPatAllocator("GX-M16M", 1<<24), m_hwType(-1)
{
    bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    std::vector<unsigned int> segIds;
    std::vector<unsigned int> phySizePerSegment;
    LoadGXSegmentIds(segIds, phySizePerSegment);
    ConfigureLicensing(isSim, segIds, segIds, phySizePerSegment, numSegmentsPerBoard);
    int reservePid = AllocPid();
    // Reserving the first 256 vectors for FixtureCal.
    AllocPattern(segIds, 256 * 8, reservePid, 64, false);
}

GX_MTDPatternAllocator::~GX_MTDPatternAllocator()
{
}

GX_MTDPatternAllocator *GX_MTDPatternAllocator::Instance()
{
    static GX_MTDPatternAllocator *MyInstance = new GX_MTDPatternAllocator();
    return MyInstance;
}


int GX_MTDPatternAllocator::calculateScanMemSize(int numDspg, int numDspc, int chainLength)
{
    // Compute number of 32-bit words needed at 64-bit boundry for each scan channel
    int scanLength = (((chainLength * 2) + (64 - 1)) / 64) * 2;
    // Compute how many 32-bit words for single channel in each block
    int rowLength = 16 / numDspc;
    // Compute number of 512-bits (16 words) blocks to allocate
    int blockSize = numDspg * 16;
    // Compute memSize in terms of blockSize
    int memSize = ((scanLength + (rowLength - 1)) / rowLength) * blockSize;
    
    return memSize;
}

bool GX_MTDPatternAllocator::licenseCheckEnable()
{
    return true;
}

void GX_MTDPatternAllocator::LoadGXSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment)
{
    segIds.clear();
    phySizePerSegment.clear();

    unsigned int vectorMemSize = (unsigned int) GX_STGPAT::GX1_MEMORY_SIZE; // In terms of vectors

    LTXC::Core::SiteHelper setLoadedSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
    // Add all PHX_GX1 boards
    {
        LTXC::Core::Resource allGX(LTXC::UTL_PHX_BOARD_NAME_GX1);
        for (LTXC::Core::SegmentRsrcIter segItr(allGX); !segItr.atEnd(); ++segItr) {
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
    // Add all PHX_GX1_256 boards
    {
        LTXC::Core::Resource allGX(LTXC::UTL_PHX_BOARD_NAME_GX1_256);
        for (LTXC::Core::SegmentRsrcIter segItr(allGX); !segItr.atEnd(); ++segItr) {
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
    // Add all PHX_GX1_SPEARLET boards
    {
        LTXC::Core::Resource allGX(LTXC::UTL_PHX_BOARD_NAME_GX1_SPEARLET);
        for (LTXC::Core::SegmentRsrcIter segItr(allGX); !segItr.atEnd(); ++segItr) {
            unsigned int id = segItr.getRegisterBus().getUid();
            segIds.push_back(id);

            if (LTXC::Core::TesterBusIf().isSimMode() == false) {
                LTXC::Core::Register &reg = LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();
                reg.setRegisterBus(segItr.getRegisterBus());
                vectorMemSize = (((reg.read(LTXC::PHX_GX1::SEG1::STG::VLC_CSR) & LTXC::PHX_GX1::SEG1::STG::VLC_CSR_GB) >> LTXC::PHX_GX1::SEG1::STG::VLC_CSR_GB_OFFSET) << 25); // * 32M vectors (since allocation is in terms of vectors)
            }
            phySizePerSegment.push_back(vectorMemSize);
        }
    }
}

void GX_MTDPatternAllocator::GetSegmentIds(const utl_IPinML& iPins)
{
    m_UsedSegIds.clear();
    //cout << "GX_MTDPatternAllocator: Begin" << endl;
    for ( utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++ ) {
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
    //cout << "GX_MTDPatternAllocator: End" << endl;
}
bool GX_MTDPatternAllocator::AllocPattern(const std::vector<unsigned int>& segmentIds, unsigned int numWords, int pid, int numModuloWords, bool fromTop, int pmid)
{
    unsigned int numVectors = (numWords + 7) / 8;
    unsigned int numModuloVectors = (numModuloWords + 7) / 8;
    return UTLMTDPatAllocator::AllocPattern(segmentIds, numVectors, pid, numModuloVectors, fromTop, 0);
}

bool GX_MTDPatternAllocator::AllocPattern(const utl_IPinML& pins, unsigned int numWords, int pid, int numModuloWords,  bool fromTop)
{
    GetSegmentIds(pins);
    return AllocPattern(m_UsedSegIds, numWords, pid, numModuloWords, fromTop, 0);
}

// Get location and length for a specified pattern id (pid).  Also returns the pins supplied
// when the pattern region was allocated.
bool GX_MTDPatternAllocator::GetPatternInfo(int pid, unsigned int &locationWords, unsigned int &lengthWords)
{
    std::vector<unsigned int> segmentIds;       // unused
    unsigned int location = 0, length = 0;
    bool status = GetPatternInfo(pid, location, length, segmentIds);
    locationWords = location * 8;
    lengthWords = length * 8;
    return (status);
}

// Find a pattern id for a given physical location on a given segment.
// Also returns the address offset into the pattern region containing the given location.
// In an MTD application, the same location address may be contained within more than one memory
// region.  The tester channel (pin) is required to distinguish between memory regions.
int GX_MTDPatternAllocator::FindPid(const utl_PinSRec& pin,  unsigned int vec_location, unsigned int &vec_offset) const
{
    unsigned int segId = pin.GetTesterBusResourceItem().getRegisterBus().getUid();
    return FindPid(segId, vec_location, vec_offset);
}

// get largest total number of free vectors across segments
unsigned int GX_MTDPatternAllocator::GetLargestFreeSize(const utl_IPinML& pins) const
{
    ((GX_MTDPatternAllocator*)this)->GetSegmentIds(pins);
    unsigned int freeSize = 0;
    for (std::vector<unsigned int>::const_iterator itr = m_UsedSegIds.begin(); itr != m_UsedSegIds.end(); ++itr) {
        unsigned int segFreeSize = GetLargestFreeSize(*itr);
        if (freeSize < segFreeSize) {
            freeSize = segFreeSize;
        }
    }
    return (freeSize);
}

 // allocate a new pid; guaranteed to be unique for this type driver
int GX_MTDPatternAllocator::AllocPid()
{
    int pid;
    if (! m_freePidStack.empty() ) {
        pid = m_freePidStack.back();
        m_freePidStack.pop_back();
    } else {
        pid = m_nextFreePid++;
    }
    return pid;
}

// free a pid for reuse
void GX_MTDPatternAllocator::FreePid(int pid)
{
    m_freePidStack.push_back(pid);
}

int GX_MTDPatternAllocator::GetHWType()
{
    if ( m_hwType < 0)
        m_hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1);
    return m_hwType;
}

utl_HWAttr GX_MTDPatternAllocator::GetHWTypeAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

void GX_MTDPatternAllocator::DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of GX_MTDPatternAllocator::DebugDump()\n", Indent(indent));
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
    fprintf(fp, "%sEnd of GX_MTDPatternAllocator::DebugDump()\n", Indent(indent));
}

// *****************************************************************************

GX_BurstLoader::GX_BurstLoader(unsigned int id) : m_id(id)
{
    m_debugPrint = (getenv("GX_BURST_LOADER_DEBUG") != NULL);
}

GX_BurstLoader::GX_BurstLoader(const GX_BurstLoader &ot) : m_id(ot.m_id)
{
    m_debugPrint = (getenv("GX_BURST_LOADER_DEBUG") != NULL);
}

GX_BurstLoader::~GX_BurstLoader()
{
}

GX_BurstLoader &GX_BurstLoader::operator = (const GX_BurstLoader &ot)
{
    m_id = ot.m_id;
    return *this;
}


void GX_BurstLoader::ExecuteEvent(int event, unsigned int data)
{
    switch(event) {
    case UTL_BL_CONFIG:
        ConfigureBurst();
        break;
    case UTL_BL_ALLOCATE:
        AllocateBurst(); 
        break;
    case UTL_BL_DEALLOC_PID: {
        UTLPatternSupport patSupport(data); // data = TIPattern Pid
        if (patSupport.Valid()) {
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
                GX_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                if ( patLV != NULL ) {
                    int parPId = patLV->GetParPId();
                    if ( parPId >= 0 ) {
                        GX_MTDPatternAllocator::Instance()->DeallocPattern(parPId);
                    }
                    int scanPId = patLV->GetScanPId();
                    if ( scanPId >= 0 ) {
                        GX_MTDPatternAllocator::Instance()->DeallocPattern(scanPId);
                    }
                }
            } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )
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

void GX_BurstLoader::DebugDump(FILE* fp, int indent) const
{
    fflush (fp);
    fprintf(fp, "%sStart of GX_BurstLoader::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_id = %d\n", Indent(indent+1), m_id);
    fprintf(fp, "%sEnd of GX_BurstLoader::DebugDump()\n", Indent(indent));
}

static int gx_GetNumSegs(const utl_IPinML &pins)
{
    std::set<int> segs;
    LTXC::Core::Resource res = pins.GetFilteredTesterBusResource();
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
        unsigned int id = segItr.getRegisterBus().getUid();
        segs.insert(id);
    }
    return segs.size();
}

// The ConfigureBurst method is called at the beginning of the PSeq_loader Evaluate method. This event is
// used to configure the Pseq_loader with attributes that this tester supports. At present there is only
// two controls that need configuring:
// ContiguousThreadPatternThreshold:
//  This attribute is used to determine contiguous pattern loading. By default the PatternBurst expects
//  the hardware to be capable of seamlessly (no injected cycles) threading the pattern execution. In
//  the case that there is a minimum cycle execution required this setting will determine that threshold
//  for the internal Unison object. In the case that pattern threading is not supported, the value should
//  be set to a negative one (-1) which is the setting that the Diamond requires at present.
// MultisitePatternMode:
//  This attribute is used to determine if multisite pattern load is supported. This feature allows a user
//  to construct a per site pattern execution. The system software requires that each of the per site patterns
//  are constructed with the exact same amount of vectors and cycles and that the micro-instructions match. The
//  feature is used to coordinate a serial multisite match by caring on a single site at a time. The default for
//  this setting is true which is the setting that Diamond requires.
void GX_BurstLoader::ConfigureBurst()
{
// TODO - need equivalent for SetContiguousPatternThreshold and SetMultisitePatternMode
//    UTLBurstLoaderSupport Ldr(ID);
//    if (Ldr.Valid()) {
//        Ldr.SetContiguousPatternThreshold(-1);
//        Ldr.SetMultisitePatternMode(true);
//    }
}

// Allocate a pattern on a single digital slice.
void GX_BurstLoader::AllocatePattern(GX_PatternLV *patLV, UTLBurstLoaderSupport &ldr, UTLSrcPatVarSupport &pat)
{
    SitesContext sitesContext(LOADED_SITES_TYPE);

    int patternLVId = patLV->GetPatternLVId();
    GX_MTDPatternAllocator *PA = GX_MTDPatternAllocator::Instance();
    unsigned int pLoc = 0, pLen = 0, sLoc = 0, sLen = 0;
    std::string errorStr;

    bool needAlloc = false, mayNeedDealloc = false;
    bool sNeedAlloc = false, sMayNeedDealloc = false;

    // get par and scan pid for specified PatternLV
    int parPId = patLV->GetParPId();
    int scanPId = patLV->GetScanPId();

    if ( PA->GetPatternInfo(parPId, pLoc, pLen) == false )
        needAlloc = true;
    else
        mayNeedDealloc = true;
    if ( PA->GetPatternInfo(scanPId, sLoc, sLen) == false ) {
        sNeedAlloc = true;
        sLoc = sLen = 0;
    } else
        sMayNeedDealloc = true;

    unsigned int nLocalVecs = patLV->GetPatternSize();
    // Each STGPAT parallel channel slice occupies 64 x 32-bit memory space, which contains 8 3-bit vector data of all 64 channels plus 8 vector instructions
    unsigned int parMemorySize = (((nLocalVecs + 8 - 1) / 8) * 8) * 8; // Allocate to next modulo 64 words memory

    GX_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
    if ( pinfo.Compare(pLoc, parMemorySize, sLoc, sLen) == false )
        needAlloc = true;
    if ( needAlloc ) {
        if ( mayNeedDealloc ) {
            PA->DeallocPattern(parPId);
            PA->FreePid(parPId);
            GX_PatternLVManager::Instance()->ResetParallelPatternPid(parPId);
        }

        parPId = PA->AllocPid();
        bool hasMTD = (ldr.GetNumDigitalSlices() > 1) ? true : false;
        if ( m_debugPrint ) {
            std::cout << "Pattern Burst " << (const char *)ldr.GetFullName() << " : pattern " << pat.GetName().c_str()
                      << " : LocalVecs " << nLocalVecs << " : MemorySizeToAlloc " << parMemorySize << " : ParPID " << parPId << std::endl;
        }
        //cout << "pat.GetPins():" << pat.GetPins() << endl;
        utl_IPinML parIPinML  = UTL_GetInternalPinML(pat.GetPins());     // TBD pat is aware of slice context. Need to verify this
        parIPinML.SetFilter(PA->GetHWTypeAttr());
        if ( PA->AllocPattern(parIPinML, parMemorySize, parPId, 64, hasMTD) == false ) {
            int num_segs = gx_GetNumSegs(parIPinML);
            char buff[8192];
            sprintf(buff, "Pattern Burst %s: Pattern allocation returned error \'%s\' for pattern %s!\nNeeded %d micro instruction vectors (MemorySize:%d), largest remaining contiguous block is %d.\nPattern requires %5.2f boards.",
                    (const char *)ldr.GetFullName(), EV_NS(PA->GetErrorString()), pat.GetName().c_str(), nLocalVecs, parMemorySize, PA->GetLargestFreeSize(parIPinML), float(num_segs)/numSegmentsPerBoard);
            ldr.DisplayError(PA->GetHWType(), UTLBaseWrapper::Critical, buff);
            ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
            PA->FreePid(parPId);
            return;
        }
    }

    int scanVectorNum = pat.GetPatternSize(UTL_ScanBlk); // TODO: need to verify this is the user scan vector size of the whole pattern per chain
    if ( scanVectorNum > 0 ) {
        utl_IPinML scanIPinML = UTL_GetInternalPinML(pat.GetScanPins()); //     works in multiple slice setups.
        scanIPinML.SetFilter(PA->GetHWTypeAttr());
        // Amount of scan memory required is proportional to the number of scan pins on a segment.
        // We use maximum number of scan pins on any single segment to compute the allocated size across all segments
        GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(patLV->GetScanConfigId());
        int numDspg = 8; // defaults to max usage of DSPG (overwritten by ScanSetup)
        int numDspc = 8; // defualts to max usage of DSPC (overwritten by ScanSetup)
        if ( scanSetup ) {
            scanSetup->Resolve(); // Make sure its resolved
            numDspg = scanSetup->getDspgCount();
            numDspc = scanSetup->getDspcCount();
        }
        unsigned int scanMemorySize = GX_MTDPatternAllocator::calculateScanMemSize(numDspg, numDspc, scanVectorNum);
        scanMemorySize = ((scanMemorySize + 64 - 1) / 64) * 64; // Allocate to next modulo 64 words memory

        if (pinfo.Compare(pLoc, pLen, sLoc, scanMemorySize) == false)
            sNeedAlloc = true;
        if (scanMemorySize == 0)
            sNeedAlloc = false;
        if ( sNeedAlloc ) {
            if (sMayNeedDealloc) {
                PA->DeallocPattern(scanPId);
                PA->FreePid(scanPId);
                GX_PatternLVManager::Instance()->ResetScanPatternPid(scanPId);
            }
            scanPId = PA->AllocPid();
            bool hasMTD = (ldr.GetNumDigitalSlices() > 1) ? true : false;
            if ( m_debugPrint ) {
                std::cout << "Pattern Burst " << (const char *)ldr.GetFullName() << " : pattern " << pat.GetName().c_str()
                          << " : MemorySizeToAlloc " << scanMemorySize << " : ParPID " << scanPId << std::endl;
            }
            if (PA->AllocPattern(scanIPinML, scanMemorySize, scanPId, 64, hasMTD) == false ) {
                char buff[8192];
                sprintf(buff, "Pattern Burst %s: Scan pattern allocation returned error \'%s\' for pattern %s! Needed %d scan vectors(memory size: %d), largest remaining contiguous block is %d.",
                        (const char *)ldr.GetName(), EV_NS(PA->GetErrorString()), pat.GetName().c_str(), scanVectorNum, scanMemorySize, PA->GetLargestFreeSize(scanIPinML));
                ldr.DisplayError(PA->GetHWType(), UTLBaseWrapper::Critical, buff);
                ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
                PA->FreePid(scanPId);
                return;
            }
        }
    }

    if ( needAlloc ) {
        PA->GetPatternInfo(parPId, pLoc, pLen);
        patLV->SetParallelPID(parPId);
        patLV->MarkPatternForReload();
        patLV->SetParallelPhysicalAddress(pLoc);
        GX_PatternLVManager::Instance()->SetParallelPatternPid(parPId, patLV);
    }
    if ( sNeedAlloc && scanVectorNum > 0) {
        PA->GetPatternInfo(scanPId, sLoc, sLen);
        patLV->SetScanPID(scanPId);
        patLV->MarkPatternForReload();
        patLV->SetScanPhysicalAddress(sLoc);
        GX_PatternLVManager::Instance()->SetScanPatternPid(scanPId, patLV);
    }
    if ( needAlloc || sNeedAlloc ) {
        GX_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
        pinfo.Set(pLoc, pLen, sLoc, sLen);
    }
}

// The AllocateBurst method is called by the DigitalSetup Allocate method. Upon a pattern allocation it is expected
// that a physical address is reported back to the PatternLV object through the BurstLoader.
// For the GX pattern allocation, the software will load PV, SV, DSP, RSP, MSP and KAP blocks as well as
// global indirect table (RPTi) sequentially. The order of the patterns to load in memory is managed by BurstLoader.
// The segment order list (SOT) AKA pattern play list will be loaded at the end of each pattern burst section.
// The vector modularity will be adjusted based on the types of boards installed. For GX1 STGPAT, the start load
// address must be on modulo 8 user vector boundary for parallel pattern and modulo 16 scan vector boundary for scan pattern.
void GX_BurstLoader::AllocateBurst()
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( Ldr.Valid() ) {
        GX_MTDPatternAllocator *PA = GX_MTDPatternAllocator::Instance();
        int numPats = Ldr.GetNumPatterns();

        for ( int ii = 0; ii < numPats; ii++ ) {
            UTLPatternSupport patSupport = Ldr.GetPattern(ii);
            if ( patSupport.Valid() ) {
                // We maintain a common pattern load address and allocated length for all boards in a slice.
                // A memory allocation request takes a board list and size, and guarantees that the allocated
                // region is at the same start address on all boards in the list.  Thus the segment order
                // tables for each board in a slice will have the same pattern start addresses.
                //
                // Each memory allocation request must supply a pattern ID (pid) that can later be used to
                // reference the allocated region.  Parallel regions are allocated separately from scan regions.
                // Each slice is associated with a unique GX_PatternLV instance, which carries the parallel pid
                // and scan pid that were used to allocate the corresponding parallel or scan memory region.
                //
                PinML scanPins;
                UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                for ( dsIter.Begin(GX_MTDPatternAllocator::GetHWTypeAttr()); !dsIter.End(); dsIter++ ) {
                    GX_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                    if ( patLV != NULL ) {
                        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
                        if ( srcPatSupport.Valid() ) {
                            // PENDING: Should add only the GX Pins to the scanPins, as GetScanPins() could contain scan pins which includes DPIN and GX as they are in same digital slice.
                            scanPins += srcPatSupport.GetScanPins();    // accumulate scan pins across slices
                        }
                    }
                    else {
                        // Error condition. Missing GX Instrument Pattern Load Variation
                    }
                } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )

                // If scan is used in the pattern, submit scan pins for the entire pattern, not just
                // a single slice within the pattern.
                if ( scanPins.GetNumPins() > 0 ) {
                    int scanSetupId = GX_ScanSetup::submitScanSetup(scanPins);
                    GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(scanSetupId);
                    if ( scanSetup ) {
                        scanSetup->Resolve();
                    }
                    for ( dsIter.Begin(GX_MTDPatternAllocator::GetHWTypeAttr()); !dsIter.End(); dsIter++ ) {
                        GX_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                        if ( patLV != NULL ) {
                            patLV->SetScanConfigId(scanSetupId);
                        }
                    } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )
                }

                // Now that ScanConfig is created (if needed), we should be ready to allocate pattern
                // This is done after the ScanConfig, as its used to identify the Scan mode (X1, X2, X4, X8 for allocation)
                for ( dsIter.Begin(GX_MTDPatternAllocator::GetHWTypeAttr()); !dsIter.End(); dsIter++ ) {
                    GX_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                    if ( patLV != NULL ) {
                        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
                        if ( srcPatSupport.Valid() ) {
                            AllocatePattern(patLV, Ldr, srcPatSupport);
                        }
                    }
                    else {
                        // Error condition. Missing GX Instrument Pattern Load Variation
                    }
                } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )
            }
        } // for ( int ii = 0; ii < numPats; ii++ ) {
    }
}

unsigned int GetNumLocations(GX_MTDPatternAllocator &patAlloc, GX_PatternLV &patLV)
{
    unsigned int numLocations(0);
    int pPID = patLV.GetParPId();
    if (pPID != -1) {
        unsigned int loc(0), len(0);
        patAlloc.GetPatternInfo(pPID, loc, len);
        numLocations = len/numWordsPerVec;
    }
    return numLocations;
}

unsigned int GetNumPatSelect(const UTLSrcPatVarSupport &srcPatSupport, const UTLDigitalSlice &slice)
{
    std::set<unsigned int> patSelIdSupportSet;
    srcPatSupport.GetPatSelIdsBySlice(slice, patSelIdSupportSet);
    return patSelIdSupportSet.size();
}

void GetScanChainCountAndLocs(const UTLSrcPatVarSupport &srcPatSupport, GX_MTDPatternAllocator &patAlloc, GX_PatternLV &patLV, 
                              unsigned int &scanChainUserCount, unsigned int &scanChainNumLocs)
{
    scanChainUserCount = scanChainNumLocs = 0;
    int scanPatSize = srcPatSupport.GetPatternSize(UTL_ScanBlk); 
    scanChainUserCount = (scanPatSize == -1) ? 0 : scanPatSize;

    if ( scanChainUserCount > 0 ) {
        int scanPID = patLV.GetScanPId();
        if (scanPID != -1) {
            unsigned int loc(0), len(0);
            patAlloc.GetPatternInfo(scanPID, loc, len);
            scanChainNumLocs = len / numWordsPerVec;
        }
    }
}

void GX_BurstLoader::SubmitPatternInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternInfoStruct patternInfo;
    patternInfo.BurstLoaderId = m_id;
    patternInfo.DigitalType   = "GX";

    UTLPatternSupport patSupport = Ldr.GetPattern(0);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice slice(*dsIter);
        GX_PatternLV* patLV = GetPatternLV(slice, patSupport);
        if ( patLV == NULL )
            continue;

        patternInfo.Slice = slice;

        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
        UTLPatternType patType = srcPatSupport.GetPatternType();
        bool isScan = patType.GetPatternContent() == UTL_SCAN_PAT;
        bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;
        bool isUSeq = patType.GetPatternContent() == UTL_USEQ_PAT;

        std::ostringstream patternType;
        if(isKap)       patternType << "Kap";
        else if(isScan) patternType << "Scan (Broadside)";
        else if(isUSeq) patternType << "USeq";
        else            patternType << "Logic";

        unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
        if(numLocations > 0) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numLocations;
            patternInfo.Comments        = "Main";
            patternInfo.SortOrder       = 1;
            Ldr.SubmitPatternInfo(patternInfo);
        }

        unsigned int numPatSel = GetNumPatSelect(srcPatSupport, slice);
        if(numPatSel > 1) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numPatSel;
            patternInfo.Comments        = "Pattern Select";
            patternInfo.SortOrder       = 2;
            Ldr.SubmitPatternInfo(patternInfo);
        }

        if(!isUSeq) {
            unsigned int numUnresolvedJmpUsages = 0;
            unsigned int numJmpUsages(patLV->GetNumJumpCacheDestinations(slice, numUnresolvedJmpUsages));
            if ( (numJmpUsages > 0) || (numUnresolvedJmpUsages > 0) ) {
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

        if ( isScan ) {
            unsigned int scanChainUserCount, scanChainNumLocs;
            GetScanChainCountAndLocs(srcPatSupport, *patAlloc, *patLV, scanChainUserCount, scanChainNumLocs);
            if(scanChainNumLocs > 0) {
                patternInfo.PatternType     = "Scan (Chain)";
                patternInfo.UserVectorCount = scanChainUserCount;
                patternInfo.NumLocations    = scanChainNumLocs;
                patternInfo.Comments        = "Main";
                patternInfo.SortOrder       = 4;
                Ldr.SubmitPatternInfo(patternInfo);
            }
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
        for(int i(0); i < patternTypeSummaryVector.size(); ++i) {
            if( patternTypeSummaryVector[i].Slice       == patternTypeSummary.Slice &&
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

void GX_BurstLoader::SubmitPatternTypeSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct patternTypeSummary;
    patternTypeSummary.DigitalType = "GX";
    patternTypeSummary.Comments    = "Main";

    PatternTypeSummaryVector patternTypeSummaryVector;
    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            GX_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternTypeSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = patType.GetPatternContent() == UTL_SCAN_PAT;
            bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;
            bool isUSeq = patType.GetPatternContent() == UTL_USEQ_PAT;
            bool isLogic = !isScan && !isKap && !isUSeq;
 
            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
            if (isLogic && numLocations > 0) {
                patternTypeSummary.PatternType     = "Logic";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;
            }
            else if(isKap && numLocations > 0) {
                patternTypeSummary.PatternType     = "Kap";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;
            }
            else if(isUSeq && numLocations > 0) {
                patternTypeSummary.PatternType     = "USeq";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_USeq;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;
            }
            else if (isScan && numLocations> 0) {
                patternTypeSummary.PatternType     = "Scan (Broadside)";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;

                unsigned int scanChainUserCount, scanChainNumLocs;
                GetScanChainCountAndLocs(srcPatSupport, *patAlloc, *patLV, scanChainUserCount, scanChainNumLocs);
                if(scanChainNumLocs > 0) {
                    patternTypeSummary.PatternType     = "Scan (Chain)";
                    patternTypeSummary.UserVectorCount = scanChainUserCount;
                    patternTypeSummary.NumLocations    = scanChainNumLocs;
                    patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                    AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;
                }
            }
        }
    }

    for(auto itr(patternTypeSummaryVector.begin()), etr(patternTypeSummaryVector.end()); itr != etr; ++itr)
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
        for(int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if( patternResourceSummaryVector[i].Slice == patternResourceSummary.Slice) {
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
        for(int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if( patternResourceSummaryVector[i].Slice == patternResourceSummary.Slice) {
                if( patternResourceSummaryVector[i].NumLocations < patternResourceSummary.NumLocations)
                    patternResourceSummaryVector[i] = patternResourceSummary; // save the max
                return;
            }
        }
        patternResourceSummaryVector.push_back(patternResourceSummary); 
    }

}; // end namespace

void GX_BurstLoader::SubmitPatternResourceSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct patternResourceSummary;
    patternResourceSummary.DigitalType = "GX";

    PatternResourceSummaryVector patternResourceSummaryVectorMain;
    PatternResourceSummaryVector patternResourceSummaryVectorPatSel;
    PatternResourceSummaryVector patternResourceSummaryVectorJump;

    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); ++dsIter) {
            UTLDigitalSlice slice(*dsIter);
            GX_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternResourceSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = patType.GetPatternContent() == UTL_SCAN_PAT;
            bool isUSeq = patType.GetPatternContent() == UTL_USEQ_PAT;

            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
            if (isScan) {
                unsigned int scanChainUserCount, scanChainNumLocs;
                GetScanChainCountAndLocs(srcPatSupport, *patAlloc, *patLV, scanChainUserCount, scanChainNumLocs);
                numLocations += scanChainNumLocs;
            }
            if(numLocations > 0) {
                patternResourceSummary.NumLocations = numLocations;
                patternResourceSummary.Comments     = "Main";
                patternResourceSummary.SortOrder    = 1;
                AddPatternResourceSummarySum(patternResourceSummaryVectorMain, patternResourceSummary);
            }

            unsigned int numPatSel = GetNumPatSelect(srcPatSupport, slice);
            if(numPatSel > 0) {
                patternResourceSummary.NumLocations = numPatSel;
                patternResourceSummary.Comments     = "Pattern Select";
                patternResourceSummary.SortOrder    = 2;
                AddPatternResourceSummaryMax(patternResourceSummaryVectorPatSel, patternResourceSummary);
            }

            if(!isUSeq) {
                unsigned int numUnresolvedJmpUsages = 0;
                unsigned int numJmpUsages(patLV->GetNumJumpCacheDestinations(slice, numUnresolvedJmpUsages));
                if(numJmpUsages > 0) {
                    std::ostringstream comments;
                    comments <<  "Jump Micro-instruction Table (via pattern: " << patSupport.GetName() << ")";
                    patternResourceSummary.NumLocations = numJmpUsages;
                    patternResourceSummary.Comments     = comments.str();
                    patternResourceSummary.SortOrder    = 3;
                    AddPatternResourceSummaryMax(patternResourceSummaryVectorJump, patternResourceSummary);
                }
            }
        }
    }

    for(auto itr(patternResourceSummaryVectorMain.begin()), etr(patternResourceSummaryVectorMain.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for(auto itr(patternResourceSummaryVectorPatSel.begin()), etr(patternResourceSummaryVectorPatSel.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for(auto itr(patternResourceSummaryVectorJump.begin()), etr(patternResourceSummaryVectorJump.end()); itr != etr; ++itr)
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
            if( patternBurstTypeSummaryVector[i].Slice       == patternBurstTypeSummary.Slice &&
                patternBurstTypeSummaryVector[i].PatternType == patternBurstTypeSummary.PatternType)
                {
                    patternBurstTypeSummaryVector[i].UserVectorCount += patternBurstTypeSummary.UserVectorCount;
                    patternBurstTypeSummaryVector[i].NumLocations    += patternBurstTypeSummary.NumLocations;
                    return;
                }
        }
        patternBurstTypeSummaryVector.push_back(patternBurstTypeSummary); 
    }

}; // end namespace

void GX_BurstLoader::SubmitPatternBurstTypeSummary() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct patternBurstTypeSummary;
    patternBurstTypeSummary.DigitalType = "GX";
    patternBurstTypeSummary.Comments    = "Main";

    PatternBurstTypeSummaryVector patternBurstTypeSummaryVector;

    std::set<GX_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            GX_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if(itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstTypeSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = patType.GetPatternContent() == UTL_SCAN_PAT;
            bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;
            bool isUSeq = patType.GetPatternContent() == UTL_USEQ_PAT;
            bool isLogic = !isScan && !isKap && !isUSeq;

            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
            if(isLogic && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "Logic";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
            }
            else if(isKap && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "Kap";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
            }
            else if(isUSeq && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "USeq";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_USeq;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
            }
            else if (isScan && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "Scan (Broadside)";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);

                unsigned int scanChainUserCount, scanChainNumLocs;
                GetScanChainCountAndLocs(srcPatSupport, *patAlloc, *patLV, scanChainUserCount, scanChainNumLocs);
                if(scanChainNumLocs > 0) {
                    patternBurstTypeSummary.PatternType     = "Scan (Chain)";
                    patternBurstTypeSummary.UserVectorCount = scanChainUserCount;
                    patternBurstTypeSummary.NumLocations    = scanChainNumLocs;
                    patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                    AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
                }
            }
        }    
    }

    for(auto itr(patternBurstTypeSummaryVector.begin()), etr(patternBurstTypeSummaryVector.end()); itr != etr; ++itr) 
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
        for(int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if( patternBurstResourceSummaryVector[i].Slice == patternBurstResourceSummary.Slice) {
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
        for(int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if( patternBurstResourceSummaryVector[i].Slice == patternBurstResourceSummary.Slice) {
                if( patternBurstResourceSummaryVector[i].NumLocations < patternBurstResourceSummary.NumLocations)
                    patternBurstResourceSummaryVector[i] = patternBurstResourceSummary; // save the max
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

}; // end namespace

void GX_BurstLoader::SubmitPatternBurstResourceSummary(unsigned int patExecId) const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    GX_PatternExec &patExec = GX_PatternExecMgr::getInstance()->getPatternExec(patExecId);

    UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct patternBurstResourceSummary;
    patternBurstResourceSummary.DigitalType = "GX";

    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorMain;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorPatSel;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorJump;

    std::set<GX_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            GX_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if(itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstResourceSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = patType.GetPatternContent() == UTL_SCAN_PAT;
            bool isUSeq = patType.GetPatternContent() == UTL_USEQ_PAT;

            unsigned int numLocations(GetNumLocations(*patAlloc, *patLV));
            if(isScan) {
                unsigned int scanChainUserCount, scanChainNumLocs;
                GetScanChainCountAndLocs(srcPatSupport, *patAlloc, *patLV, scanChainUserCount, scanChainNumLocs);
                numLocations += scanChainNumLocs;
            }

            if(numLocations > 0) {
                patternBurstResourceSummary.NumLocations = numLocations;
                patternBurstResourceSummary.Comments     = "Main";
                patternBurstResourceSummary.SortOrder    = 1;
                AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVectorMain, patternBurstResourceSummary);
            }

            unsigned int numPatSel = GetNumPatSelect(srcPatSupport, slice);
            if(numPatSel > 0) {
                patternBurstResourceSummary.NumLocations = numPatSel;
                patternBurstResourceSummary.Comments     = "Pattern Select (max 256)";
                patternBurstResourceSummary.SortOrder    = 2;
                AddPatternBurstResourceSummaryMax(patternBurstResourceSummaryVectorPatSel, patternBurstResourceSummary);
            }

            if(!isUSeq) {
                unsigned int numJmpUsages(patExec.GetJmpJsrTableSizeForSlice(slice));
                if(numJmpUsages > 0) {
                    patternBurstResourceSummary.NumLocations = numJmpUsages;
                    patternBurstResourceSummary.Comments     = "Jump Micro-instruction Table (max 32)";
                    patternBurstResourceSummary.SortOrder    = 3;
                    AddPatternBurstResourceSummaryMax(patternBurstResourceSummaryVectorJump, patternBurstResourceSummary);
                }
            }
        }
    }

    for(auto itr(patternBurstResourceSummaryVectorMain.begin()), etr(patternBurstResourceSummaryVectorMain.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for(auto itr(patternBurstResourceSummaryVectorPatSel.begin()), etr(patternBurstResourceSummaryVectorPatSel.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for(auto itr(patternBurstResourceSummaryVectorJump.begin()), etr(patternBurstResourceSummaryVectorJump.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);
}

void GX_BurstLoader::SubmitPatternFreeInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
    if (patAlloc == NULL)
        return;

    UTLBurstLoaderSupport::UTLPatternFreeInfoStruct patternFreeInfo;
    patternFreeInfo.DigitalType = "GX";

    UTLDigitalSliceIter dsIter = Ldr.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
        UTLDigitalSlice slice(*dsIter);
        patternFreeInfo.Slice = slice;

        utl_IPinML iPinML = UTL_GetInternalPinML(Ldr.GetPins(slice));
        iPinML.SetFilter(GX::GXDigitalSupport::GetGXHWAttrFilter());
        const LTXC::Core::Resource& sliceFilteredRsrc = iPinML.GetFilteredTesterBusResource();
        if (sliceFilteredRsrc.empty())
            continue;

        uint64_t numLocations(patAlloc->GetLargestFreeSize(iPinML));
        uint64_t userVectorCount(numLocations/slice.GetDataRatio());

        patternFreeInfo.PatternType     = "Logic, Kap, Scan (Broadside), USeq";
        patternFreeInfo.UserVectorCount = userVectorCount;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "Largest single contiguous block";
        patternFreeInfo.SortOrder       = 1;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);

        if(slice.GetDataRatio() != 1)
            continue;

        patternFreeInfo.PatternType     = "Scan (Chain)";
        patternFreeInfo.UserVectorCount = userVectorCount * numUserScanVecPerPvpgVec;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "For a single scan pin";
        patternFreeInfo.SortOrder       = 2;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);
    }
}

//===================================================================================
// GX_ScanSupport
// Support class for Scan Pattern load on GX. Contains cached pin direction
// map per loaderid.
//===================================================================================
GX_ScanSupport::GX_ScanSupport(int ldrid):ID(ldrid), m_scanPgidToPinTypeDirty(true)
{
}


GX_ScanSupport::~GX_ScanSupport()
{
}


//===================================================================================
// GX_ScanSupportManager
// Manager to get the GX_ScanSupport class based on the LoaderId of the GX_BurstLoader.
//===================================================================================
GX_ScanSupportManager*  GX_ScanSupportManager::m_instance = NULL;
GX_ScanSupportManager::GX_ScanSupportManager()
{
}

GX_ScanSupportManager::~GX_ScanSupportManager()
{
    for (std::vector<GX_ScanSupport*>::iterator iter(m_Array.begin()); iter != m_Array.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_Array.clear();
}


