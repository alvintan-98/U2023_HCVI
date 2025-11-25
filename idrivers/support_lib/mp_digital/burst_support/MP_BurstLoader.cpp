// *****************************************************************************
// MP_BurstLoader.cpp
// PatternBurst pattern load executive and pattern allocator
// *****************************************************************************
#include "MP_BurstLoader.h"
#include "MP_PatternExec.h"
#include "config/phx_mp1/MP1Globals.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SiteHelper.h"
#include <math.h>
#include <map>

using namespace std;
using namespace LTXC;

#define MP1_MEMORY_SIZE         0x40000000        //4G byte is 1G 32 bit word which translates to ~409M user vector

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

int hwType = -1;
int getHwType()
{
    if (hwType < 0)
        hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_MP1);
    return hwType;
}

static MP_PatternLV *GetPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport &patSupport)
{
    MP_PatternLV* mxPatLV = NULL;
    unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType mxPatType(MP_PAT, digitalTypeId, digSlice.GetDataRatio());

    UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, mxPatType);
    if ( translv.Valid() )
        mxPatLV = MP_PatternLVManager::Instance()->GetPatternLV(translv.GetID());

    return mxPatLV;
}

// *****************************************************************************
// The MP_PatLoadInfo class is used to store allocation information for the
// patterns in support of incremental changes. The class stores information that
// indicates the last set of decisions made for allocation making it simple for
// the next BurstLoader to determine what changed.
struct MP_PLInfo {
    public:
    MP_PLInfo() : PatID(0), ParLoc(0), ParLen(0), ScanLoc(0), ScanLen(0)
    {
    }
    MP_PLInfo(const MP_PLInfo &ot) :  PatID(ot.PatID), ParLoc(ot.ParLoc), ParLen(ot.ParLen), ScanLoc(ot.ScanLoc), ScanLen(ot.ScanLen)
    {
    }
    ~MP_PLInfo()
    {
    }

    MP_PLInfo &operator = (const MP_PLInfo &ot)
    {
        PatID   = ot.PatID;
        ParLoc  = ot.ParLoc;  ParLen  = ot.ParLen;
        ScanLoc = ot.ScanLoc; ScanLen = ot.ScanLen;
        return *this;
    }
    int GetID() const               { return PatID; }
    bool Valid() const              { return ((ParLoc != 0) || (ParLen != 0) || (ScanLoc != 0) || (ScanLen != 0)) ? true : false; }
    void SetPar(unsigned int parloc, unsigned int parlen)
    {
        ParLoc = parloc;
        ParLen = parlen;
    }
    void SetScan(unsigned int scanloc, unsigned int scanlen)
    {
        ScanLoc = scanloc;
        ScanLen = scanlen;
    }
    bool ParCompare(unsigned int parloc, unsigned int parlen) const
    {
        if ( (ParLoc != parloc) || (ParLen != parlen) )
            return false;
        return true;
    }
    bool ScanCompare(unsigned int scanloc, unsigned int scanlen) const
    {
        if ( (ScanLoc != scanloc) || (ScanLen != scanlen) )
            return false;
        return true;
    }
    int GetParLoc() const               { return ParLoc; }
    int GetParLen() const               { return ParLen; }
    int GetScanLoc() const              { return ScanLoc; }
    int GetScanLen() const              { return ScanLen; }

    void DebugDump(FILE* fp, int indent) const
    {
        fprintf(fp, "%sMP_PLInfo: PatID=%4d, ParLoc=%8d, ParLen=%8d, ScanLoc=%8d, ScanLen=%8d\n", Indent(indent), PatID, ParLoc, ParLen, ScanLoc, ScanLen);
    }

    friend class MP_PatLoadInfo;
    private:
    unsigned int ParLoc;
    unsigned int ParLen;
    unsigned int ScanLoc;
    unsigned int ScanLen;
    int PatID;

    void SetID(int pid)                 { PatID = pid; }
};

class MP_PatLoadInfo {
    public:
    MP_PatLoadInfo() : NumPats(0), Pats() { }
    ~MP_PatLoadInfo() { }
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
    MP_PLInfo &GetInfo(int pid)
    {
        SetNumPats(pid);
        if ( (pid > 0) && (pid < NumPats) )
            return Pats[pid];
        return NIL;
    }
    const MP_PLInfo &GetInfo(int pid) const
    {
        if ( (pid > 0) && (pid < NumPats) )
            return Pats[pid];
        return NIL;
    }

    void DebugDump(FILE* fp, int indent) const
    {
        fprintf(fp, "%sStart of MP_PatLoadInfo::DebugDump()\n", Indent(indent));
        fprintf(fp, "%sNumPats=%d, Pats.size()=%zd\n", Indent(indent+1), NumPats, Pats.size());
        for (int index = 0; index < NumPats; ++index) {
            const MP_PLInfo &pinfo = GetInfo(index);
            if (pinfo.Valid()) {
                pinfo.DebugDump(fp, indent+2);
            }
        }
        fprintf(fp, "%sEnd of MP_PatLoadInfo::DebugDump()\n", Indent(indent));
    }

    static MP_PLInfo NIL;

    private:
        // this implements a form of singleton; no copies and no assignment allowed
        MP_PatLoadInfo(const MP_PatLoadInfo &ot);
        MP_PatLoadInfo &operator= (const MP_PatLoadInfo &ot);

        int NumPats;
        vector<MP_PLInfo> Pats;
};
}// end of namespace


MP_PLInfo MP_PatLoadInfo::NIL;

static MP_PatLoadInfo PLInfo;

// ****************************************************************************
//

int MP_MTDPatternAllocator::_nextFreePid = 0;
std::vector<int> MP_MTDPatternAllocator::_freePidStack;

// convert between the number of user vectors in the pattern and the number of memory words 
// required to store the pattern in MP pattern memory
int MP_MTDPatternAllocator::
convertVectorsToMemoryLocations (int vectors) const
{
    // MP organizes pattern memory into blocks of 32 user vectors that require some number of words to store
    int memoryLocations = ceil((float)vectors/32) * wordsPer32Vectors;
    return memoryLocations;
}

int MP_MTDPatternAllocator::
convertMemoryLocationsToVectors (int memoryLocations) const
{
    // MP organizes pattern memory into blocks of 32 user vectors that require some number of words to store.
    // The memory locations are coming from the allocator and only full blocks of <wordsPer32Vectors> should
    // be used as input, so there's no need for rounding.
    int vectors = (memoryLocations / wordsPer32Vectors) * 32;
    return vectors;
}

bool MP_MTDPatternAllocator::
licenseCheckEnable()
{
    return true;
}

unsigned int MP_MTDPatternAllocator::
ConvertAllocatedSizeToVectors(unsigned int size) const
{
  return convertMemoryLocationsToVectors(size);
}

int MP_MTDPatternAllocator::
GetNumWordsPer32Vectors() const
{
    return wordsPer32Vectors;
}

MP_MTDPatternAllocator::
MP_MTDPatternAllocator() : UTLMTDPatAllocator("MP-M512M", 1<<29), wordsPer32Vectors(MP::RsrcAllocManager::GetOperationMode() == MP::Mode1066Mbit ? 52 : 84)
{
    bool isSim = Core::TesterBusIf().isSimMode();
    std::vector<unsigned int> segIds;
    std::vector<unsigned int> phySizePerSegment;
    LoadMPSegmentIds(segIds, phySizePerSegment);
    // MP has one segment per board, so just use segIds as the boardId
    ConfigureLicensing(isSim, segIds, segIds, phySizePerSegment);
}

MP_MTDPatternAllocator *MP_MTDPatternAllocator::Instance()
{
    static MP_MTDPatternAllocator *MyInstance = new MP_MTDPatternAllocator();
    return MyInstance;
}

bool MP_MTDPatternAllocator::GetPatternInfo(int pid, unsigned int &location, unsigned int &length) const
{
    std::vector<unsigned int> segmentIds;       // unused
    return UTLMTDPatAllocator::GetPatternInfo(pid, location, length, segmentIds);
}

int MP_MTDPatternAllocator::FindPid(const utl_PinSRec& pin,  unsigned int location, unsigned int &offset) const
{
    unsigned int segId = pin.GetTesterBusResourceItem().getRegisterBus().getUid();
    return UTLMTDPatAllocator::FindPid(segId, location, offset);
}

// get largest total number of free vectors across segments

unsigned int MP_MTDPatternAllocator::GetLargestFreeSize(const utl_IPinML& iPins) const
{
    std::set<unsigned int> segIds;
    for ( utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        unsigned int segmentId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
        segIds.insert(segmentId);
    }
    unsigned int freeSize = 0;
    for (std::set<unsigned int>::const_iterator itr = segIds.begin(), etr = segIds.end(); itr != etr; ++itr) {
        unsigned int segFreeSize = UTLMTDPatAllocator::GetLargestFreeSize(*itr);
        if (freeSize < segFreeSize) {
            freeSize = segFreeSize;
        }
    }
    return (freeSize);
}

//
// This function is used by the licensing code to determine the number of vectors in the pattern.
// Since MP is allocating the pattern in terms of memory locations, we need to convert from memory
// locations to vectors.
unsigned int MP_MTDPatternAllocator::GetUsedSize(unsigned int segmentId) const
{
    return convertMemoryLocationsToVectors (UTLMTDPatAllocator::GetUsedSize(segmentId));
}

// allocate a new pid; guarenteed to be unique for this type driver
int MP_MTDPatternAllocator::AllocPid()
{
    int pid;
    if (! _freePidStack.empty() ) {
        pid = _freePidStack.back();
        _freePidStack.pop_back();
    }
    else {
        pid = _nextFreePid++;
    }
    return pid;
}

// free a pid for reuse
void MP_MTDPatternAllocator::FreePid(int pid)
{
    _freePidStack.push_back(pid);
}

void MP_MTDPatternAllocator::LoadMPSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment)
{
        segIds.clear();
        phySizePerSegment.clear();
        //cout << "LoadMPSegmentIds:Begin" << endl;
        LTXC::Core::SiteHelper setLoadedSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
        Core::Resource allMP(UTL_PHX_BOARD_NAME_MP1);
        for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {
             unsigned int id = segItr.getRegisterBus().getUid();
             segIds.push_back(id);
             phySizePerSegment.push_back(MP1_MEMORY_SIZE);
             //cout << "id:" << id << endl;
        }
        //cout << "LoadMPSegmentIds: END" << endl;
}

void MP_MTDPatternAllocator::DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of MP_MTDPatternAllocator::DebugDump()\n", Indent(indent));
    fprintf(fp, "%swordsPer32Vectors = %d\n", Indent(indent+1), wordsPer32Vectors);
    fprintf(fp, "%s_nextFreePid = %d\n", Indent(indent+1), _nextFreePid);
    fprintf(fp, "%s_freePidStack.size() = %zd\n", Indent(indent+1), _freePidStack.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<int>::const_iterator citer = _freePidStack.begin(); citer != _freePidStack.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    UTLMTDPatAllocator::DebugDump(stdout, 1);
    PLInfo.DebugDump(fp, indent+1);
    fprintf(fp, "%sEnd of MP_MTDPatternAllocator::DebugDump()\n", Indent(indent));
}

// *****************************************************************************

bool MP_BurstLoader::_debugPrint = false;
bool MP_BurstLoader::_firstTime = true;

MP_BurstLoader::MP_BurstLoader(unsigned int id) : m_id(id)
{
    if (_firstTime) {
        _firstTime = false;
        _debugPrint = (getenv("MP_BurstLoaderDebug") != NULL);
    }
}

void MP_BurstLoader::ExecuteEvent(int event, unsigned int data)
{
    unsigned int patternId = 0;
    switch(event) {
        case UTL_BL_CONFIG:
            ConfigureBurst();
            break;
        case UTL_BL_ALLOCATE:
            AllocateBurst();
            break;
        case UTL_BL_DEALLOC_PID:
        {
            UTLPatternSupport patSupport(data); // data = TIPatternId
            if (patSupport.Valid()) {
                UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
                    MP_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                    if ( patLV != NULL ) {
                        int parPid = patLV->GetParallelPID();
                        if ( parPid >= 0 ) {
                            MP_MTDPatternAllocator::Instance()->DeallocPattern(parPid);
                        }
                        int scanPid = patLV->GetScanPID();
                        if ( scanPid >= 0 ) {
                            MP_MTDPatternAllocator::Instance()->DeallocPattern(scanPid);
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

void MP_BurstLoader::DebugDump(FILE* fp, int indent) const
{
    fflush (fp);
    fprintf(fp, "%sStart of MP_BurstLoader::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_id = %d\n",                            Indent(indent+1), m_id);
    fprintf(fp, "%sEnd of MP_BurstLoader::DebugDump()\n",   Indent(indent));
}

void MP_BurstLoader::GetBoardSet(const PinML& pins, std::set<unsigned int>& boardSet)
{
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    boardSet.clear();
    if (pins.GetNumPins() > 0) {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(utl_HWAttr(getHwType()));
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
            unsigned int boardId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
            boardSet.insert(boardId);
        }
    }
}

void MP_BurstLoader::GetBoardIds(const std::set<unsigned int>& boardSet, std::vector<unsigned int>& boardIds)
{
    boardIds.clear();
    for (std::set<unsigned int>::const_iterator brdIter = boardSet.begin(); brdIter != boardSet.end(); ++brdIter) {
        boardIds.push_back(*brdIter);
    }
} 

void MP_BurstLoader::GetMergedBoardSets(const UTLPatternSupport& patSupport,
                                        AllocRecordList& parAllocList, AllocRecordList& scanAllocList)
{
    parAllocList.clear();
    scanAllocList.clear();

    if (patSupport.Valid()) {

        AllocRecordList::iterator allocIter;
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();

        // determine merged board set for PARALLEL pins
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
   
            std::set<unsigned int> sliceBrdIds;
            std::set<unsigned int>::const_iterator sliceIdsIter;
            std::set<unsigned int>::const_iterator allocIdsIter;
    
            // Get boardIds of my hardware type for PARALLEL pins in this slice.  If set is empty, skip this slice.
            PinML sliceParPins = patSupport.GetPins(*dsIter);
            GetBoardSet(sliceParPins, sliceBrdIds);        // returned sliceBrdIds limited MP
            if (sliceBrdIds.empty())
                continue;
    
            // Compare this slice's board set against those for previously examined slices and
            // merge the two board sets if there is an overlap found.  Keep a record of the two slices
            // which share the board set and which will require joint memory allocation.  The slice
            // pair must be used to update the corresponding pair of MP_PatternLV objects with the
            // parallel pids used during allocation.
            bool overlapFound = false;
            for (allocIter = parAllocList.begin(); allocIter != parAllocList.end(); ++allocIter) {
                AllocRecord* allocRecord = *allocIter;
                std::set<unsigned int>& allocIds = allocRecord->_boardIdSet;
                for (allocIdsIter = allocIds.begin(); allocIdsIter != allocIds.end(); ++allocIdsIter) {
                    for (sliceIdsIter = sliceBrdIds.begin(); sliceIdsIter != sliceBrdIds.end(); ++sliceIdsIter) {
                        if (*allocIdsIter == *sliceIdsIter) {
                            // board overlap found between slices
                            overlapFound = true;
                            break;
                        }
                    }
                    if (overlapFound)
                        break;
                }
                if (overlapFound) {
                    // Add this slice's board Ids to an existing set of Ids from a prior slice.
                    // The std::set ignores insertion of already present entries.
                    for (sliceIdsIter = sliceBrdIds.begin(); sliceIdsIter != sliceBrdIds.end(); ++sliceIdsIter) {
                        allocIds.insert(*sliceIdsIter);
                    }
                    allocRecord->_slaveSlice = *dsIter;
                    break;
                }
            } // for (allocIter = parAllocList.begin(); allocIter != parAllocList.end(); ++allocIter)
            if (!overlapFound) {
                AllocRecord* allocRecord = new AllocRecord;
                allocRecord->_boardIdSet = sliceBrdIds;
                allocRecord->_slice = *dsIter;
                parAllocList.push_back(allocRecord);
            }
        } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )

        // determine merged board set for SCAN pins
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
    
            std::set<unsigned int> sliceBrdIds;
            std::set<unsigned int>::const_iterator sliceIdsIter;
            std::set<unsigned int>::const_iterator allocIdsIter;
    
            // Get boardIds of my hardware type for SCAN pins in this slice.  If set is empty, skip this slice.
            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
            if ( srcPatSupport.Valid() ) {
                PinML sliceScanPins = srcPatSupport.GetScanPins();
                GetBoardSet(sliceScanPins, sliceBrdIds);        // returned sliceBrdIds limited MP
                if (sliceBrdIds.empty())
                    continue;
    
                // Compare this slice's board set against those for previously examined slices and
                // merge the two board sets if there is an overlap found.  Keep a record of the two slices
                // which share the board set and which will require joint memory allocation.  The slice
                // pair must be used to update the corresponding pair of MP_PatternLV objects with the
                // scan pids used during allocation.
                bool overlapFound = false;
                for (allocIter = scanAllocList.begin(); allocIter != scanAllocList.end(); ++allocIter) {
                    AllocRecord* allocRecord = *allocIter;
                    std::set<unsigned int>& allocIds = allocRecord->_boardIdSet;
                    for (allocIdsIter = allocIds.begin(); allocIdsIter != allocIds.end(); ++allocIdsIter) {
                        for (sliceIdsIter = sliceBrdIds.begin(); sliceIdsIter != sliceBrdIds.end(); ++sliceIdsIter) {
                            if (*allocIdsIter == *sliceIdsIter) {
                                // board overlap found between slices
                                overlapFound = true;
                                break;
                            }
                        }
                        if (overlapFound)
                            break;
                    }
                    if (overlapFound) {
                        // Add this slice's board Ids to an existing set of Ids from a prior slice.
                        // The std::set ignores insertion of already present entries.
                        for (sliceIdsIter = sliceBrdIds.begin(); sliceIdsIter != sliceBrdIds.end(); ++sliceIdsIter) {
                            allocIds.insert(*sliceIdsIter);
                        }
                        allocRecord->_slaveSlice = *dsIter;
                        break;
                    }
                } // for (allocIter = scanAllocList.begin(); allocIter != scanAllocList.end(); ++allocIter)
                if (!overlapFound) {
                    AllocRecord* allocRecord = new AllocRecord;
                    allocRecord->_boardIdSet = sliceBrdIds;
                    allocRecord->_slice = *dsIter;
                    scanAllocList.push_back(allocRecord);
                }
            } // srcPatSupport.Valid()
        } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )
    }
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
void MP_BurstLoader::ConfigureBurst()
{
// TODO - need equivalent for SetContiguousPatternThreshold and SetMultisitePatternMode
//    UTLBurstLoaderSupport loaderSupport(ID);
//    if (loaderSupport.Valid()) {
//        loaderSupport.SetContiguousPatternThreshold(-1);
//        loaderSupport.SetMultisitePatternMode(true);
//    }
}

// Allocate parallel memory for a single pattern slice or pair of pattern slices that target one or more shared boards
bool MP_BurstLoader::AllocatePattern(const std::vector<unsigned int>& parBoardIds,
                                     const UTLDigitalSlice& slice,
                                     const UTLDigitalSlice& slaveSlice,
                                     const UTLPatternSupport& patSupport)
{
    SitesContext sitesContext(LOADED_SITES_TYPE);

    UTLBurstLoaderSupport ldr(m_id);
    if (!ldr.Valid())
        return false;
    MP_PatternLV* patLV = GetPatternLV(slice, patSupport);
    if (patLV == NULL)
        return false;
    UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
    if (!srcPatSupport.Valid())
        return false;

    if (_debugPrint) {
        printf("MP_BurstLoader: Requested allocation of parallel space for pattern \"%s\" for slice DomainId %d in burst \"%s\".\n",
               srcPatSupport.GetName().c_str(), slice.GetDomainId(), (const char *)ldr.GetFullName());
    }

    MP_MTDPatternAllocator *PA = MP_MTDPatternAllocator::Instance();
    unsigned int pLoc = 0, pLen = 0;
    std::string errorStr;

    bool needAlloc = false, mayNeedDealloc = false;
    int parPid  = patLV->GetParallelPID();

    if ( PA->GetPatternInfo(parPid, pLoc, pLen) == false ) {
        needAlloc = true;
        pLoc = pLen = 0;
    }
    else
        mayNeedDealloc = true;

    // For MP segment: (Tornado Pattern FPGA Functional Specification Rev. 0.133  Figure23: Parallel Vector Set Format)
    //   4 micro instructions per 32 user vectors
    //   84 memory locations contains 32_user_vectors plus IO Map and micro instruction's operand
    int seqInstrs = patLV->GetPatternSize() / 8;

    pLen = PA->convertVectorsToMemoryLocations(patLV->GetPatternSize());

    int patternLVId = patLV->GetPatternLVId();
    MP_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
    if ( pinfo.ParCompare(pLoc, pLen) == false )
        needAlloc = true;
    if ( needAlloc ) {
        if ( mayNeedDealloc ) {
            PA->DeallocPattern(parPid);
            PA->FreePid(parPid);
            MP_PatternLVManager::Instance()->ResetParallelPatternPid(parPid);

            if (_debugPrint)
                printf("MP_BurstLoader:     Freeing %u words starting at 0x%x (%u), using pid %d.\n", pLen, pLoc, pLoc, parPid);
        }

        parPid = PA->AllocPid();
        bool hasMTD = (ldr.GetNumDigitalSlices() > 1) ? true : false;
        if ( PA->AllocPattern(parBoardIds, pLen, parPid, 4 * PA->GetNumWordsPer32Vectors() , hasMTD) == false ) {
            utl_IPinML parIPinML  = UTL_GetInternalPinML(srcPatSupport.GetPins());
            parIPinML.SetFilter(utl_HWAttr(getHwType()));
            unsigned int dataRatio(slice.GetDataRatio());
            unsigned int freeSize(PA -> GetLargestFreeSize(parIPinML));   // memory words
            unsigned int freeVectors =  PA->convertMemoryLocationsToVectors(freeSize)/8;
                    
            char buff[8192];
            sprintf(buff, "Pattern Burst %s: Pattern allocation returned error \'%s\' for pattern %s! Needed %d vectors, largest remaining contiguous block is %d.",
                            (const char *)ldr.GetFullName(), EV_NS(PA->GetErrorString()), srcPatSupport.GetName().c_str(), seqInstrs, freeVectors);
            ldr.DisplayError(getHwType(), UTLBaseWrapper::Critical, buff);
            ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
            PA->FreePid(parPid);
            return false;
        }

        PA->GetPatternInfo(parPid, pLoc, pLen);
        patLV->SetParallelPID(parPid);
        patLV->MarkPatternForReload();
        patLV->SetParallelPhysicalAddress(pLoc);
        MP_PatternLVManager::Instance()->SetParallelPatternPid(parPid, patLV);

        MP_PatternLV* slavePatLV = GetPatternLV(slaveSlice, patSupport);
        if (slavePatLV != NULL) {
            slavePatLV->SetParallelPID(parPid);
            slavePatLV->MarkPatternForReload();
            slavePatLV->SetParallelPhysicalAddress(pLoc);
            MP_PatternLVManager::Instance()->SetParallelPatternPid(parPid, slavePatLV);
        }
        pinfo.SetPar(pLoc, pLen);

        if (_debugPrint)
            printf("MP_BurstLoader:     Reserved %u words starting at 0x%x (%u), using pid %d.\n", pLen, pLoc, pLoc, parPid);
    }
    else {
        if (_debugPrint)
            printf("MP_BurstLoader:     Previously allocated %u words starting at 0x%x (%u), using pid %d.\n", pLen, pLoc, pLoc, parPid);
    }
    return true;
}

// Allocate scan memory for a single pattern slice or pair of pattern slices that target one or more shared boards
bool MP_BurstLoader::AllocateScanPattern(const utl_IPinML& mpScanPins,
                                         const std::vector<unsigned int>& scanBoardIds,
                                         const UTLDigitalSlice& slice,
                                         const UTLDigitalSlice& slaveSlice,
                                         const UTLPatternSupport& patSupport)
{
    UTLBurstLoaderSupport ldr(m_id);
    if (!ldr.Valid())
        return false;
    MP_PatternLV* patLV = GetPatternLV(slice, patSupport);
    if (patLV == NULL)
        return false;
    UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
    if (!srcPatSupport.Valid())
        return false;

    if (_debugPrint) {
        printf("MP_BurstLoader: Requested allocation of scan space for pattern \"%s\" in burst \"%s\".\n",
            srcPatSupport.GetName().c_str(), (const char *)ldr.GetFullName());
    }

    MP_MTDPatternAllocator *PA = MP_MTDPatternAllocator::Instance();
    unsigned int sLoc = 0, sLen = 0;
    std::string errorStr;

    bool sNeedAlloc = false, sMayNeedDealloc = false;
    int scanPid = patLV->GetScanPID();

    if ( PA->GetPatternInfo(scanPid, sLoc, sLen) == false ) {
        sNeedAlloc = true;
        sLoc = sLen = 0;
    }
    else
        sMayNeedDealloc = true;

    int totalChainLength = srcPatSupport.GetPatternSize(UTL_ScanBlk);
    if (totalChainLength > 0) {
        // Amount of scan memory required is proportional to the number of scan pins on a board.
        // We use maximum number of scan pins on any single board to compute the allocated size across all boards
        int scanId = patLV->GetScanConfigId();
        MP_ScanSetup* scanSetup = MP_ScanSetup::getScanSetup(scanId);
        int maxNumScanPins(0);
        if (scanSetup != NULL) {
            maxNumScanPins = scanSetup->getMaxNumScanPins(); // 1,2,4,8,16,32,or 64
        }
        // following calculation was based on Tornado Pattern FPGA Functional Spec Rev 0.216 Fig 24
        sLen = maxNumScanPins * (ceil(totalChainLength * 2) / 64) * 2; // number of 32-bit words

        int patternLVId = patLV->GetPatternLVId();
        MP_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
        if ( pinfo.ScanCompare(sLoc, sLen) == false )
            sNeedAlloc = true;
        if ( sNeedAlloc ) {
            if (sMayNeedDealloc) {
                PA->DeallocPattern(scanPid);
                PA->FreePid(scanPid);
                MP_PatternLVManager::Instance()->ResetScanPatternPid(scanPid);

                if (_debugPrint)
                    printf("MP_BurstLoader:     Freeing %u words starting at 0x%x (%u), using pid %d.\n", sLen, sLoc, sLoc, scanPid);
            }

            scanPid = PA->AllocPid();
            bool hasMTD = (ldr.GetNumDigitalSlices() > 1) ? true : false;
            if ( PA->AllocPattern(scanBoardIds, sLen, scanPid, 4 * PA->GetNumWordsPer32Vectors(), hasMTD) == false ) {
                utl_IPinML scanIPinML  = UTL_GetInternalPinML(srcPatSupport.GetScanPins());
                scanIPinML.SetFilter(utl_HWAttr(getHwType()));
                unsigned int dataRatio(slice.GetDataRatio());
                unsigned int freeSize(PA -> GetLargestFreeSize(scanIPinML));
                unsigned int freeVectors = (((freeSize / (maxNumScanPins * 2)) * 64) / 2); // number of 32-bit words
                char buff[8192];
                sprintf(buff, "Pattern Burst %s: Scan pattern returned allocation error \'%s\' for pattern %s! Needed %d scan vectors (scan memory size %d), largest remaining contiguous block is %d.",
                    (const char *)ldr.GetName(), EV_NS(PA->GetErrorString()), srcPatSupport.GetName().c_str(), totalChainLength, sLen, freeVectors);
                ldr.DisplayError(getHwType(), UTLBaseWrapper::Critical, buff);
                ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
                PA->FreePid(scanPid);
                return false;
            }

            PA->GetPatternInfo(scanPid, sLoc, sLen);
            patLV->SetScanPID(scanPid);
            patLV->MarkPatternForReload();
            patLV->SetScanPhysicalAddress(sLoc);
            MP_PatternLVManager::Instance()->SetScanPatternPid(scanPid, patLV);

            MP_PatternLV* slavePatLV = GetPatternLV(slaveSlice, patSupport);
            if (slavePatLV != NULL) {
                slavePatLV->SetScanPID(scanPid);
                slavePatLV->MarkPatternForReload();
                slavePatLV->SetScanPhysicalAddress(sLoc);
                MP_PatternLVManager::Instance()->SetScanPatternPid(scanPid, slavePatLV);
            }
            pinfo.SetScan(sLoc, sLen);

            if (_debugPrint)
                printf("MP_BurstLoader:     Reserved %u words starting at 0x%x (%u), using pid %d.\n", sLen, sLoc, sLoc, scanPid);
        }
        else {
            if (_debugPrint)
                printf("MP_BurstLoader:     Previously allocated %u words starting at 0x%x (%u), using pid %d.\n", sLen, sLoc, sLoc, scanPid);
        }
    }
    return true;
}

// The AllocateBurst method is called by the DigitalSetup Allocate method. Upon a pattern allocation it is expected
// that a physical address is reported back to the PatternLV object through the BurstLoader.
// For the MP pattern allocation, the software will load PV, SV and KAP blocks sequentially. The order of the
// patterns to load in memory is managed by BurstLoader.
// The vector modularity will be adjusted based on the types of boards installed. For MP1 STGPAT, the start load
// address must be on a modulo-16 boundary.
void MP_BurstLoader::AllocateBurst()
{
    std::map<UTLDigitalSlice, int> globalScanSetupIds;

    UTLBurstLoaderSupport loaderSupport(m_id);
    if ( loaderSupport.Valid() ) {
        int NumPats = loaderSupport.GetNumPatterns();
        for (int ii = 0; ii < NumPats; ii++ ) {
            UTLPatternSupport patSupport = loaderSupport.GetPattern(ii);
            if (patSupport.Valid()) {

                // We maintain a common pattern load address and allocated length for all boards in a slice.
                // A memory allocation request takes a board list and size, and guarantees that the allocated
                // region is at the same start address on all boards in the list.  Thus the segment order
                // tables for each board in a slice will have the same pattern start addresses.
                //
                // Because Tornado can have two slices targeted for the same board (one slice with channels
                // in SDR mode and one slice with channels in DDR mode) we must allocate pattern memory across
                // all boards in both slices at the same time so the load address and length will be the same.
                // The segment order table for a board cannot have one start address for SDR channels on a
                // board and a different address for DDR channels on that board.
                //
                // Each memory allocation request must supply a pattern ID (pid) that can later be used to
                // reference the allocated region.  Parallel regions are allocated separately from scan regions.
                // Each slice is associated with a unique MP_PatternLV instance, which carries the parallel pid
                // and scan pid that were used to allocate the corresponding parallel or scan memory region.
                //
                // When memory is allocated for a Tornado slice pair, only a single pid will be used for both
                // slices and must be stored into the MP_PatternLV for both slices in the pair.
                //
                // Since there is only one period for a given board, this requires the pattern length for the
                // SDR channels of the slice pair to be exactly half the length of the DDR channels, even if the
                // slices are from loosely-coupled domains.  The way Tornado handles pattern storage for SDR
                // and DDR channels, each requires the same amount of physical pattern memory.
                //
                // To handle these requirements, traverse the slices and build a list of allocation records
                // that represent the set of allocations required.  For each slice, determine its board set.
                // If the board set intersects the board set for any already seen slice, combine the current
                // slice board set into the previous allocation record.  Otherwise, add a new allocation record
                // for the current slice.  Finally, traverse the set of allocation records and allocate
                // memory for each.  Before each memory allocation, obtain a pid from the global pid allocator
                // which will be used for that memory region, and then store the pid in the MP_PatternLV
                // for both of the slices that are spanned by a given allocation.

                // Build list of merged allocation records for the first pattern.  All other patterns in the
                // burst will share the same set of allocation records.  No need to keep rebuilding the set
                // for each pattern in the burst.

                // Get the set of merged board allocations for both parallel and scan pins in this pattern
                AllocRecordList     parAllocList;
                AllocRecordList     scanAllocList;
                GetMergedBoardSets(patSupport, parAllocList, scanAllocList);

                // Allocate parallel pattern memory for each allocation record.
                AllocRecordList::iterator allocIter;
                for (allocIter = parAllocList.begin(); allocIter != parAllocList.end(); ++allocIter) {
                    AllocRecord* allocRecord = *allocIter;
                    std::vector<unsigned int> parBoardIds;
                    GetBoardIds(allocRecord->_boardIdSet, parBoardIds);
                    AllocatePattern(parBoardIds, allocRecord->_slice, allocRecord->_slaveSlice, patSupport);

                    delete allocRecord;         // delete allocation records as they are consumed
                }

                // Accumulate the set of scan pins across slices for this pattern.  This will include
                // scan pins for all digital instrument types.  They will be filtered later to get the set
                // of MP-specific scan channels.
                PinML allScanPins;
                if (scanAllocList.size() > 0) {
                    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                    for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
                        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
                        if ( srcPatSupport.Valid() ) {
                            PinML scanPins = srcPatSupport.GetScanPins();
                            allScanPins += scanPins;
                            utl_IPinML mpScanPins = UTL_GetInternalPinML(scanPins);
                            mpScanPins.SetFilter(utl_HWAttr(getHwType()));

                            // If scan is used in the pattern, submit scan pins for the slice to the ScanSetup
                            // class.  The scan configuration resulting from the submitted scan pins is established for each
                            // slice in the scan pattern before it is loaded and also before a scan-based burst is executed.
                            int scanSetupId(-1);
                            if ( mpScanPins.GetNumPins() > 0 ) {
                                scanSetupId = MP_ScanSetup::submitScanSetup(*dsIter, mpScanPins, m_id);
                                MP_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                                if (patLV != NULL) {
                                    patLV->SetScanConfigId(scanSetupId);
                                }
                            }
                            // Verify that the scan pins are the same for all scan patterns in the burst.
                            std::map<UTLDigitalSlice, int>::iterator itr = globalScanSetupIds.find(*dsIter);
                            if(itr == globalScanSetupIds.end())
                                globalScanSetupIds[*dsIter] = scanSetupId;

                            if (scanSetupId != globalScanSetupIds[*dsIter]) {
                                char errMsg[1024];
                                sprintf(errMsg, "MP: Scan pins are not the same for all patterns in Burst \"%s\"",
                                        (const char *) loaderSupport.GetFullName());
                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                            }
                        }
                    }
                }

                // Allocate scan pattern memory for each allocation record.  If no scan, record list is empty.
                utl_IPinML allMpScanPins;
                if (scanAllocList.size() > 0) {
                    allMpScanPins = UTL_GetInternalPinML(allScanPins);
                    allMpScanPins.SetFilter(utl_HWAttr(getHwType()));
                } 

                for (allocIter = scanAllocList.begin(); allocIter != scanAllocList.end(); ++allocIter) {
                    AllocRecord* allocRecord = *allocIter;
                    std::vector<unsigned int> scanBoardIds;
                    GetBoardIds(allocRecord->_boardIdSet, scanBoardIds);
                    AllocateScanPattern(allMpScanPins, scanBoardIds, allocRecord->_slice, allocRecord->_slaveSlice, patSupport);
                    delete allocRecord;         // delete allocation records as they are consumed
                }
            }
        }
    }
}

unsigned int GetNumLocations(MP_MTDPatternAllocator *patAlloc, MP_PatternLV* patLV)
{
    unsigned int patLVPatSize(patLV->GetPatternSize());
    unsigned int numMemLocations(patAlloc->convertVectorsToMemoryLocations(patLVPatSize));
    unsigned int numLocations(patAlloc->convertMemoryLocationsToVectors(numMemLocations));
    return numLocations;
}

unsigned int GetNumIOSets(const UTLSrcPatVarSupport &srcPatSupport, const UTLDigitalSlice &slice)
{
    std::set<unsigned int> dirIdSupportSet;
    srcPatSupport.GetDirIdsBySlice(slice, dirIdSupportSet);
    return dirIdSupportSet.size();
}

void MP_BurstLoader::SubmitPatternInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    MP_MTDPatternAllocator *patAlloc = MP_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternInfoStruct patternInfo;
    patternInfo.BurstLoaderId = m_id;
    patternInfo.DigitalType   = "MP";

    UTLPatternSupport patSupport = Ldr.GetPattern(0);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice slice(*dsIter);
        MP_PatternLV* patLV = GetPatternLV(slice, patSupport);
        if ( patLV == NULL )
            continue;

        patternInfo.Slice = slice;

        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
        UTLPatternType patType = srcPatSupport.GetPatternType();
        bool isKap  = (patType.GetPatternContent() == UTL_KAP_PAT);
                
        std::ostringstream patternType;
        if(isKap) patternType << "Kap";
        else      patternType << "Logic";

        unsigned int numLocations(GetNumLocations(patAlloc, patLV));
        if(numLocations > 0) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numLocations;
            patternInfo.Comments        = "Main";
            patternInfo.SortOrder       = 1;
            Ldr.SubmitPatternInfo(patternInfo);
        }

        unsigned int numIOSets(GetNumIOSets(srcPatSupport, slice));
        if(numIOSets > 1) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numIOSets;
            patternInfo.Comments        = "IO Set";
            patternInfo.SortOrder       = 2;
            Ldr.SubmitPatternInfo(patternInfo);
        }

        unsigned int numJmpUsages(patLV->GetNumJumpDestinations());
        if(numJmpUsages > 0) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numJmpUsages;
            patternInfo.Comments        = "Jump Micro-instruction Table";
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

void MP_BurstLoader::SubmitPatternTypeSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    MP_MTDPatternAllocator *patAlloc = MP_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct patternTypeSummary;
    patternTypeSummary.DigitalType = "MP";
    patternTypeSummary.Comments    = "Main";

    PatternTypeSummaryVector patternTypeSummaryVector;
    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            MP_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternTypeSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isKap  = (patType.GetPatternContent() == UTL_KAP_PAT);
 
            std::ostringstream patternType;
            if(isKap) patternType << "Kap";
            else      patternType << "Logic";

            unsigned int numLocations(GetNumLocations(patAlloc, patLV));
            if(numLocations > 0) {
                patternTypeSummary.PatternType     = patternType.str();
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = isKap ? UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap : UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);;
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

void MP_BurstLoader::SubmitPatternResourceSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    MP_MTDPatternAllocator *patAlloc = MP_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct patternResourceSummary;
    patternResourceSummary.DigitalType = "MP";

    PatternResourceSummaryVector patternResourceSummaryVectorMain;
    PatternResourceSummaryVector patternResourceSummaryVectorIOSet;
    PatternResourceSummaryVector patternResourceSummaryVectorJump;

    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); ++dsIter) {
            UTLDigitalSlice slice(*dsIter);
            MP_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternResourceSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            unsigned int numLocations(GetNumLocations(patAlloc, patLV));
            if(numLocations > 0) {
                patternResourceSummary.NumLocations = numLocations;
                patternResourceSummary.Comments     = "Main";
                patternResourceSummary.SortOrder    = 1;
                AddPatternResourceSummarySum(patternResourceSummaryVectorMain, patternResourceSummary);
            }

            unsigned int numIOSets(GetNumIOSets(srcPatSupport, slice));
            if(numIOSets > 0) {
                patternResourceSummary.NumLocations = numIOSets;
                patternResourceSummary.Comments     = "IO Set";
                patternResourceSummary.SortOrder    = 2;
                AddPatternResourceSummaryMax(patternResourceSummaryVectorIOSet, patternResourceSummary);
            }

            unsigned int numJmpUsages(patLV->GetNumJumpDestinations());
            if(numJmpUsages > 0) {
                std::ostringstream comments;
                comments << "Jump Micro-instruction Table (via pattern: " << patSupport.GetName() << ")";
                patternResourceSummary.NumLocations = numJmpUsages;
                patternResourceSummary.Comments     = comments.str();
                patternResourceSummary.SortOrder    = 3;
                AddPatternResourceSummaryMax(patternResourceSummaryVectorJump, patternResourceSummary);
            }
        }
    }

    for(auto itr(patternResourceSummaryVectorMain.begin()), etr(patternResourceSummaryVectorMain.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for(auto itr(patternResourceSummaryVectorIOSet.begin()), etr(patternResourceSummaryVectorIOSet.end()); itr != etr; ++itr)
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

void MP_BurstLoader::SubmitPatternBurstTypeSummary() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    MP_MTDPatternAllocator *patAlloc = MP_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct patternBurstTypeSummary;
    patternBurstTypeSummary.DigitalType = "MP";
    patternBurstTypeSummary.Comments    = "Main";

    PatternBurstTypeSummaryVector patternBurstTypeSummaryVector;

    std::set<MP_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            MP_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if(itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstTypeSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;

            std::ostringstream patternType;
            if(isKap) patternType << "Kap";
            else      patternType << "Logic";

            unsigned int numLocations(GetNumLocations(patAlloc, patLV));
            if(numLocations > 0) {
                patternBurstTypeSummary.PatternType     = patternType.str();
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = isKap ? UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap : UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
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
            if( patternBurstResourceSummaryVector[i].Slice  == patternBurstResourceSummary.Slice) {
                if( patternBurstResourceSummaryVector[i].NumLocations < patternBurstResourceSummary.NumLocations)
                    patternBurstResourceSummaryVector[i] = patternBurstResourceSummary; // save the max
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

}; // end namespace

void MP_BurstLoader::SubmitPatternBurstResourceSummary(unsigned int patExecId) const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    MP_MTDPatternAllocator *patAlloc = MP_MTDPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    MP_PatternExec &patExec = MP_PatternExecMgr::getInstance()->getPatternExec(patExecId);

    UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct patternBurstResourceSummary;
    patternBurstResourceSummary.DigitalType = "MP";

    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorMain;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorIOSet;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorJump;

    std::set<MP_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); ++dsIter ) {
            UTLDigitalSlice slice(*dsIter);
            MP_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if(itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstResourceSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            unsigned int numLocations(GetNumLocations(patAlloc, patLV));
            if(numLocations > 0) {
                patternBurstResourceSummary.NumLocations = numLocations;
                patternBurstResourceSummary.Comments     = "Main";
                patternBurstResourceSummary.SortOrder    = 1;
                AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVectorMain, patternBurstResourceSummary);
            }

            unsigned int numIOSets(GetNumIOSets(srcPatSupport, slice));
            if(numIOSets > 0) {
                patternBurstResourceSummary.NumLocations = numIOSets;
                patternBurstResourceSummary.Comments     = "IO Set (max 256)";
                patternBurstResourceSummary.SortOrder    = 2;
                AddPatternBurstResourceSummaryMax(patternBurstResourceSummaryVectorIOSet, patternBurstResourceSummary);
            }

            unsigned int numJmpUsages(patExec.GetJmpTableSizeForSlice(slice));
            if(numJmpUsages > 0) {
                patternBurstResourceSummary.NumLocations = numJmpUsages;
                patternBurstResourceSummary.Comments     = "Jump Micro-instruction Table (max 12)";
                patternBurstResourceSummary.SortOrder    = 3;
                AddPatternBurstResourceSummaryMax(patternBurstResourceSummaryVectorJump, patternBurstResourceSummary);
            }
        }
    }

    for(auto itr(patternBurstResourceSummaryVectorMain.begin()), etr(patternBurstResourceSummaryVectorMain.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for(auto itr(patternBurstResourceSummaryVectorIOSet.begin()), etr(patternBurstResourceSummaryVectorIOSet.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for(auto itr(patternBurstResourceSummaryVectorJump.begin()), etr(patternBurstResourceSummaryVectorJump.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);
}

void MP_BurstLoader::SubmitPatternFreeInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    MP_MTDPatternAllocator *patAlloc = MP_MTDPatternAllocator::Instance();
    if (patAlloc == NULL)
        return;

    UTLBurstLoaderSupport::UTLPatternFreeInfoStruct patternFreeInfo;
    patternFreeInfo.DigitalType = "MP";

    UTLDigitalSliceIter dsIter = Ldr.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
        UTLDigitalSlice slice(*dsIter);
        patternFreeInfo.Slice = slice;

        utl_IPinML iPinML = UTL_GetInternalPinML(Ldr.GetPins(slice));
        iPinML.SetFilter(utl_HWAttr(getHwType()));
        const LTXC::Core::Resource& sliceFilteredRsrc = iPinML.GetFilteredTesterBusResource();
        if (sliceFilteredRsrc.empty())
            continue;

        unsigned int freeSize(patAlloc -> GetLargestFreeSize(iPinML)); // memory words
        uint64_t numLocations(patAlloc->convertMemoryLocationsToVectors(freeSize));
        uint64_t userVectorCount(numLocations/slice.GetDataRatio());

        patternFreeInfo.PatternType     = "Logic, Kap";
        patternFreeInfo.UserVectorCount = userVectorCount;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "Largest single contiguous block";
        patternFreeInfo.SortOrder       = 1;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);
    }
}

