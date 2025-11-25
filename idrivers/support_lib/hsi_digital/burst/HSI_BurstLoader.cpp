// *****************************************************************************
// HSI_BurstLoader.cpp
// PatternBurst pattern load executive and pattern allocator
// *****************************************************************************
#include "HSI_BurstLoader.h"
#include "UTLDigitalSupport.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
// #include "HSI_PatternExec.h"

#include "testerbus/resource/SiteHelper.h"
#include "UTL_ModelInterface.h"

#include <iomanip>
#include <algorithm>    // std::find

using namespace UTL;
using namespace std;
using namespace LTXC;
using namespace Helios;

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

    static HSI_PatternLV *GetPatternLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport)
    {
        HSI_PatternLV* hsiPatLV = NULL;
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("HSI");
        UTLPatternType hsiPatType(HSI_PAT, digitalTypeId, digSlice.GetDataRatio());
        UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, hsiPatType);
        if ( translv.Valid() )
            hsiPatLV = HSI_PatternLVManager::Instance()->GetPatternLV(translv);

        return hsiPatLV;
    }


} // end of namespace

// ****************************************************************************
int HSIPatternAllocator::nextPid = 0;
std::vector<int> HSIPatternAllocator::freePidList;
const int numWordsPerVec = 8;
const int numSegmentsPerBoard = 3;

HSIPatternAllocator::HSIPatternAllocator()
{
}

HSIPatternAllocator::~HSIPatternAllocator()
{
    pidToPatInfo.clear();
}

HSIPatternAllocator *HSIPatternAllocator::Instance()
{
    static HSIPatternAllocator *MyInstance = new HSIPatternAllocator();
    return MyInstance;
}


int HSIPatternAllocator::Allocate(int patlvId, int size, int loopCount)
{
    int pid = AllocPid();
    HSIPatObjectData patInfo(patlvId, size, loopCount);
    pidToPatInfo[pid] = patInfo;
    return pid;
}

void HSIPatternAllocator::Deallocate(int pid)
{
    if (pid < 0) return;
    FreePid(pid);
    std::map<int, HSIPatObjectData>::iterator itr = pidToPatInfo.find(pid);
    if (itr != pidToPatInfo.end())
        pidToPatInfo.erase(itr);  // remove the entry for this pid
}

bool HSIPatternAllocator::PatternAllocated(int pid) const
{
    if (pid < 0) return false;

    HSIPatternAllocator* nonConstThis = (HSIPatternAllocator*)this;
    std::map<int, HSIPatObjectData>::const_iterator itr = pidToPatInfo.find(pid);
    if (itr != pidToPatInfo.end())
        return true;
    return false;
}
 
HSIPatObjectData& HSIPatternAllocator::GetPatternInfo(int pid)
{
   static HSIPatObjectData patInfo;
   std::map<int, HSIPatObjectData>::iterator itr = pidToPatInfo.find(pid);
   if (itr != pidToPatInfo.end())
       return pidToPatInfo[pid];
   return patInfo;
}


std::vector<int> HSIPatternAllocator::GetPatSlotsUsed(int pid, int segId, int subPatNum) const
{
    HSIPatternAllocator* nonConstThis = (HSIPatternAllocator*)this;
    static std::vector<int> emptyList;
    std::map<int, HSIPatObjectData>::const_iterator itr = pidToPatInfo.find(pid);
    if (itr != pidToPatInfo.end()) {
        HSIPatObjectData& patData = nonConstThis->pidToPatInfo[pid];
        if (subPatNum < patData.subPatUsage.size()) {
            SlotUsage& slotUsageData = patData.subPatUsage[subPatNum];
            
            std::map<int, std::vector<int>>::iterator segIter = slotUsageData.find(segId);
            if (segIter != slotUsageData.end()) {
                return  slotUsageData[segId];
            }
        }
    }
    return emptyList;
}

void HSIPatternAllocator::ClearSlotsUsed(int pid)
{
    std::map<int, HSIPatObjectData>::iterator itr = pidToPatInfo.find(pid);
    if (itr != pidToPatInfo.end()) {
        HSIPatObjectData& patData = pidToPatInfo[pid];
        for (std::vector<SlotUsage>::iterator subPatIter = patData.subPatUsage.begin(); subPatIter != patData.subPatUsage.end(); subPatIter++) {

            SlotUsage& subPatSlotUsage = *subPatIter;
            for (std::map<int, std::vector<int>>::iterator segIter = subPatSlotUsage.begin(); segIter != subPatSlotUsage.end(); segIter++) {
                // get all the patSlots used by this pattern and see if they are used by any other patterns
                int segId = segIter->first;
                std::vector<int>& patSlots = segIter->second;
                for (std::vector<int>::iterator patSlotIter = patSlots.begin(); patSlotIter != patSlots.end(); patSlotIter++) {
                    int patSlot = *patSlotIter;
                    if (patSlot >= 0) {
                        // search for this patSlot/segId in any other patterns, if found mark the pattern dirty and clear its patSlotUsage
                        // This will force the pattern to reload and update the slot usage
                        bool found = false;
                        for(std::map<int, HSIPatObjectData>::iterator patIter = pidToPatInfo.begin(); patIter != pidToPatInfo.end(); patIter++) {
                            int searchPid = patIter->first;
                            if (searchPid != pid) {
                                bool foundInSubPat = false;
                                HSIPatObjectData& searchPatData = pidToPatInfo[searchPid];
                                for (std::vector<SlotUsage>::iterator searchSubPatIter = searchPatData.subPatUsage.begin(); searchSubPatIter != searchPatData.subPatUsage.end() && foundInSubPat == false; searchSubPatIter++) {
                                    
                                    SlotUsage& searchSubPatSlotUsage = *searchSubPatIter;
                                    
                                    std::map<int, std::vector<int>>::iterator searchSegIter = searchSubPatSlotUsage.find(segId);
                                    if (searchSegIter != searchSubPatSlotUsage.end()) {
                                        std::vector<int>& searchPatSlots = searchSegIter->second;
                                        if (std::find(searchPatSlots.begin(), searchPatSlots.end(), patSlot) != searchPatSlots.end()) {
                                            // found a pattern using the same pattern slot/segId mark the pattern dirty and clear its slot usage
                                            HSI_PatternLV* patlv = HSI_PatternLVManager::Instance()->GetPatternLV(searchPid); 
                                            if (patlv !=  NULL)
                                                patlv->ForcePatternReload();
                                            searchSubPatSlotUsage.clear();
                                            foundInSubPat = true; // stop the subPatLoop
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            subPatSlotUsage.clear();
        }
        HSI_PatternLV* modPatlv = HSI_PatternLVManager::Instance()->GetPatternLV(pid); 
        if (modPatlv != NULL)
            modPatlv->ForcePatternReload();
    }
}


 // allocate a new pid; guaranteed to be unique for this type driver
int HSIPatternAllocator::AllocPid()
{
    int pid;
    if (! freePidList.empty() ) {
        pid = freePidList.back();
        freePidList.pop_back();
    } else {
        pid = nextPid++;
    }
    return pid;
}


int HSIPatternAllocator::GetPatInfo(int pid, int segId, std::map<int,long long>& bitsPerSlot, long long& memUsed)
{
    int numPatSlotsUsed =0;
    std::map<int, HSIPatObjectData>::iterator itr = pidToPatInfo.find(pid);
    memUsed = 0;
    if (itr != pidToPatInfo.end()) {
        HSIPatObjectData& patData = pidToPatInfo[pid];
        std::set<int> uniqueSlots;

        for (std::vector<SlotUsage>::iterator subPatIter = patData.subPatUsage.begin(); subPatIter != patData.subPatUsage.end(); subPatIter++) {

            SlotUsage& subPatSlotUsage = *subPatIter;
            for (std::map<int, std::vector<int>>::iterator segIter = subPatSlotUsage.begin(); segIter != subPatSlotUsage.end(); segIter++) {
                // get all the patSlots used by this pattern 
                int currentSegId = segIter->first;
                if (currentSegId == segId) {
                    std::vector<int>& patSlots = segIter->second;
                    for (std::vector<int>::iterator vIter = patSlots.begin(); vIter != patSlots.end(); vIter++) {
                        if (*vIter > 0) {
                            // unique slots this subPat, segId
                            uniqueSlots.insert(*vIter);
                        }
                    }
                    
                }
            }
        }

        // get the aize of all the slots used
        for (std::set<int>::iterator setIter = uniqueSlots.begin(); setIter != uniqueSlots.end(); setIter++) {
            int slot = *setIter;
            long long slotMemUsed = bitsPerSlot[slot];
            memUsed += slotMemUsed;
            numPatSlotsUsed++;
        }
    }
    return numPatSlotsUsed;
}


// free a pid for reuse
void HSIPatternAllocator::FreePid(int pid)
{
    HSIPatternAllocator::freePidList.push_back(pid);
}

int HSIPatternAllocator::GetHWType()
{
    static int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::Helios::UTL_HWTYPE_HSI2x_TX);
    return hwType;
}

utl_HWAttr HSIPatternAllocator::GetHWTypeAttr()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::Helios::UTL_HWTYPE_HSI2x_TX));
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}


void HSIPatternAllocator::DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of HSIPatternAllocator::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_freePidStack.size() = %zd\n", Indent(indent+1), freePidList.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<int>::const_iterator citer = freePidList.begin(); citer != freePidList.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    fprintf(fp, "%snextPid = %d\n", Indent(indent+1), nextPid);
    fprintf(fp, "%sEnd of HSIPatternAllocator::DebugDump()\n", Indent(indent));
}

// *****************************************************************************

HSI_BurstLoader::HSI_BurstLoader(unsigned int id) : m_id(id)
{
    m_debugPrint = (getenv("HSI_BURST_LOADER_DEBUG") != NULL);
}

HSI_BurstLoader::HSI_BurstLoader(const HSI_BurstLoader &ot) : m_id(ot.m_id)
{
    m_debugPrint = (getenv("HSI_BURST_LOADER_DEBUG") != NULL);
}

HSI_BurstLoader::~HSI_BurstLoader()
{
}

HSI_BurstLoader &HSI_BurstLoader::operator = (const HSI_BurstLoader &ot)
{
    m_id = ot.m_id;
    return *this;
}


bool HSI_BurstLoader::ExecuteEvent(int event, unsigned int data)
{
    bool status = true;
    switch(event) {
    case UTL_BL_CONFIG:
        break;
    case UTL_BL_ALLOCATE: 
        status = AllocateBurst(); 
        break;
    case UTL_BL_DEALLOC_PID: {
        UTLPatternSupport patSupport(data); // data = TIPattern Pid
        if (patSupport.Valid()) {
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
                HSI_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                if ( patLV != NULL ) {
                    int PId = patLV->GetPId();
                    if ( PId >= 0 ) {
                        HSIPatternAllocator::Instance()->Deallocate(PId);
                    }
                }
            } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )
        }
    }
    break;
    case UTL_BL_SUBMIT_PATTERN_INFO:
        SubmitPatternInfo();
        break;

    case UTL_BL_SUBMIT_SERDES_BURST_INFO:
        SubmitSerdesInfo();
        break;

    case UTL_BL_SUBMIT_SERDES_BURST_SUMMARY:
        SubmitSerdesSummary();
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
    return status;
}

void HSI_BurstLoader::DebugDump(FILE* fp, int indent) const
{
    fflush (fp);
    fprintf(fp, "%sStart of HSI_BurstLoader::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_id = %d\n", Indent(indent+1), m_id);
    fprintf(fp, "%sEnd of HSI_BurstLoader::DebugDump()\n", Indent(indent));
}

#if MAKE_HSI_DIGITAL
static int hsi_GetNumSegs(const utl_IPinML &pins)
{
    std::set<int> segs;
    LTXC::Core::Resource res = pins.GetFilteredTesterBusResource();
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
        unsigned int id = segItr.getRegisterBus().getUid();
        segs.insert(id);
    }
    return segs.size();
}
#endif // MAKE_HSI_DIGITAL

// Allocate a pattern on a single digital slice.
bool HSI_BurstLoader::AllocatePattern(HSI_PatternLV *patLV, UTLBurstLoaderSupport &ldr, UTLSrcPatVarSupport &pat, bool startOfSeq, bool endOfSeq)
{

    bool status = true;
    int patternLVId = patLV->GetPatternLVId();
    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    unsigned int pLoc = 0, pLen = 0;
    std::string errorStr;

    bool needAlloc = false;

    // get pid for specified PatternLV
    int PId = patLV->GetPId();

    if ( PA->PatternAllocated(PId) == false ) {
        needAlloc = true;
    }

    unsigned int nLocalVecs = patLV->GetPatternSize();
    int nloops = 0;
    if (needAlloc == false) {
        HSIPatObjectData& patInfo = PA->GetPatternInfo(PId);
        if (nLocalVecs != patInfo.patSize) {
            // the pattern size has changed, need to update the contents for this pid and
            // prepare to reload the pattern. Clear the SlotUsage the pattern is going to
            // be reloaded.
            patInfo.patSize = nLocalVecs;        
        }
    }
    else {
        PId = PA->Allocate(patternLVId, nLocalVecs, nloops);
    }


    if ( needAlloc ) {
        patLV->SetPID(PId);
    }
    else {

        UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();

        if  ((patLV->GetLoaderStatus() & HSI_NeedsDataLoad)) {
            // pattern data needs to be reloaded, delete the old pattern contents in the
            // Helios loader objects. Delete the UserWaveform and free pattern slots
            // to be reused.
            HSIPatObjectData& patInfo = PA->GetPatternInfo(PId);

            int subPatNum = 0;
            for (std::vector<SlotUsage>::iterator subPatIter = patInfo.subPatUsage.begin(); subPatIter != patInfo.subPatUsage.end(); subPatIter++) {
                
                SlotUsage& subPatSlotUsage = *subPatIter;

                std::map<int, std::vector<int>> dirtyPinSlots;
                const std::map<int, std::vector<int>>* slotUsage = NULL;

                // get the pattern slots to clear, if only vector data was modified only
                // clear the patSlots for the pins that are dirty.
                bool overwrite = false;  // overwrite data if size did not change
            
                if ((patLV->GetLoaderStatus() & HSI_NeedsPartialDataLoad)) {
                    std::vector<int> dirtyPins = patLV->GetDirtyPins();
                    overwrite = true;
                    
                    // create map which contains a list of dirty pin pser segid
                    for (std::map<int, std::vector<int>>::iterator siter = subPatSlotUsage.begin(); siter != subPatSlotUsage.end(); siter++) {
                        int segId = siter->first;
                        std::vector<int>& patSlotsUsed = siter->second;
                        int maxPins = patSlotsUsed.size();
                        // check to see if any of the pins in list list are dirtyPins
                        for (std::vector<int>::iterator dPinIter = dirtyPins.begin(); dPinIter != dirtyPins.end(); dPinIter++) {
                            int dirtyPin = *dPinIter;
                            if (dirtyPin < patSlotsUsed.size() && patSlotsUsed[dirtyPin] >-0) {
                                if (dirtyPinSlots.find(segId) == dirtyPinSlots.end()) {
                                    std::vector<int> slotsUsed(maxPins, -1);
                                    dirtyPinSlots[segId] = slotsUsed;
                                }
                                std::vector<int>& dirtySlotsUsed = dirtyPinSlots[segId];
                                dirtySlotsUsed[dirtyPin] = patSlotsUsed[dirtyPin];
                            }
                        }
                    }
                    slotUsage = &dirtyPinSlots;
                }
                else {
                    slotUsage = &subPatSlotUsage;
                }
                std::string patName;
                std::stringstream patNameStr;
                patNameStr << patLV->GetName() << "." << subPatNum;
                patNameStr >> patName;
                StringS patternName(patName.c_str());
                UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCE_DIG_DELETE_PAT_TASK, patternName, slotUsage, overwrite);
                SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
                subPatNum++;
            }
            PA->ClearSlotsUsed(PId);
        }
    }

    status = patLV->AddPatternToSequence(ldr.GetFullName(), startOfSeq, endOfSeq);

return status;
}


UTL_PROPERTY_MANAGER * HSI_BurstLoader::
GetSerderPropertyManager() 
{
    static UTL_PROPERTY_MANAGER *SerdesPMan = NULL;
    if (SerdesPMan == NULL) {
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager ();
        if (DM ==  NULL) {
            throw;
        }
        SerdesPMan = DM -> GetPropertyManager (SERDES_NAME);
        if (SerdesPMan == NULL) {
            throw;
        }
    }
    return SerdesPMan;
}


// The AllocateBurst method is called by the DigitalSetup Allocate method. Upon a pattern allocation it is expected
// that a pid HSI PatternLV object through the BurstLoader.
bool HSI_BurstLoader::AllocateBurst()
{
    bool allocateStatus = true;
    UTLBurstLoaderSupport Ldr(m_id);
    if ( Ldr.Valid() ) {

        const UTL::PinML burstPins = Ldr.GetPins();
        utl_IPinML iPins= UTL_GetInternalPinML(burstPins);
        iPins.SetFilter(HSIPatternAllocator::GetHWTypeAttr());


        StringS SequenceName = Ldr.GetFullName();
        UTL_WAVEFORM_MANAGER *serdesWMPtr(UTL_WAVEFORM_MANAGER::GetSERDESInstance());
        UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, SequenceName, false);
        if (sequence == NULL) {
            // Create new serdes sequence and add it to the serdes waveform manager
            sequence = new UTL_SERDES_SEQUENCE (SequenceName, burstPins, SERDES_DISPARITY_NONE, 32);
            serdesWMPtr -> Add (sequence);
        }

        
        UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();
        UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCE_DIG_ADD_SEQ_TASK, SequenceName, iPins);
        SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);

        
        HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
        int numPats = Ldr.GetNumPatterns();
        UTLPatternSupport keepAlivePat;

        int burstid = UTLBurstExecSupport::GetActiveBurstId();
        int numKapPats =0;
        if (burstid >=0) {
            UTL::Pattern kapPat =  UTLBurstExecSupport::GetActiveKAP();
            if (kapPat.Valid()) {
                int TIPatternId = kapPat.GetIdentifier();
                keepAlivePat = UTLPatternSupport(TIPatternId);
                numKapPats = 1;
            }
        }


        for ( int ii = 0; ii < numPats + numKapPats; ii++ ) {
            
            UTLPatternSupport patSupport;
            if (ii < numPats)
                patSupport = Ldr.GetPattern(ii);
            else
                patSupport = keepAlivePat;

            if ( patSupport.Valid() ) {
                UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                for ( dsIter.Begin(HSIPatternAllocator::GetHWTypeAttr()); !dsIter.End(); dsIter++ ) {
                    HSI_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                    if ( patLV != NULL ) {
                        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
                        if ( srcPatSupport.Valid() ) {
                            bool patAllocStatus = true;
                            patAllocStatus = AllocatePattern(patLV, Ldr, srcPatSupport, ii == 0,ii == (numPats+numKapPats-1));
                            if (patAllocStatus == false)
                                allocateStatus = false;
                        }
                    }
                    else {
                        // Error condition. Missing HSI Instrument Pattern Load Variation
                    }
                } // for ( dsIter.Begin(); !dsIter.End(); dsIter++ )
            }
        } // for ( int ii = 0; ii < numPats; ii++ ) {
    }
    return allocateStatus;
}


void HSI_BurstLoader::SubmitPatternInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    HSIPatternAllocator *patAlloc = HSIPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternInfoStruct patternInfo;
    patternInfo.BurstLoaderId = m_id;
    patternInfo.DigitalType   = "HSI";

    // get maxSlots for HSI2x boards
    long long totalMemoryUsed = 0;
    int totalPatSlotsUsed = 0;
    int maxSlots = 0;
    int segId = 0;
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_USAGE_DATA_TASK, totalMemoryUsed, totalPatSlotsUsed, maxSlots, segId);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

    // get the slot sizes 
    std::map<int, long long> bitsPerSlot;
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage2(UTL_SERDES_GET_PAT_SLOT_SIZES_TASK, segId, bitsPerSlot);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage2);


    UTLPatternSupport patSupport = Ldr.GetPattern(0);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice slice(*dsIter);
        HSI_PatternLV* patLV = GetPatternLV(slice, patSupport);
        if ( patLV == NULL )
            continue;
        
        patternInfo.Slice = slice;
        
        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
        UTLPatternType patType = srcPatSupport.GetPatternType();
        bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;
        
        std::ostringstream patternType;
        if(isKap)       patternType << "Kap";
        else            patternType << "Logic";
        
        unsigned int numLocations = patLV->GetPatternSize();
        if(numLocations > 0) {
            
            long long memUsed;
            int slotsUsed = patAlloc->GetPatInfo(patLV->GetPId(), segId, bitsPerSlot, memUsed);

            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = memUsed;
            patternInfo.Comments        = "Main";
            patternInfo.SortOrder       = 1;
            Ldr.SubmitPatternInfo(patternInfo);
            
            
            patternInfo.NumLocations    = slotsUsed;
            patternInfo.Comments        = "Pattern Slots";
            patternInfo.SortOrder       = 2;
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

void HSI_BurstLoader::SubmitPatternTypeSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    HSIPatternAllocator *patAlloc = HSIPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct patternTypeSummary;
    patternTypeSummary.DigitalType = "HSI";
    patternTypeSummary.Comments    = "Main";

    // get maxSlots for HSI2x boards
    long long totalMemoryUsed = 0;
    int totalPatSlotsUsed = 0;
    int maxSlots = 0;
    int segId = 0;
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_USAGE_DATA_TASK, totalMemoryUsed, totalPatSlotsUsed, maxSlots, segId);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

    // get the slot sizes 
    std::map<int, long long> bitsPerSlot;
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage2(UTL_SERDES_GET_PAT_SLOT_SIZES_TASK, segId, bitsPerSlot);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage2);

    PatternTypeSummaryVector patternTypeSummaryVector;
    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            HSI_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternTypeSummary.Slice = slice;

            long long memUsed;
            int slotsUsed = patAlloc->GetPatInfo(patLV->GetPId(), segId, bitsPerSlot, memUsed);

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isKap  = patType.GetPatternContent() == UTL_KAP_PAT;
            bool isLogic = patType.GetPatternContent() == UTL_LOGIC_PAT;
 
            unsigned int numLocations = patLV->GetPatternSize();
            if (numLocations > 0) {
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = memUsed;
                if (isLogic) {
                    patternTypeSummary.PatternType     = "Logic";
                    patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                }
                else if(isKap) {
                    patternTypeSummary.PatternType     = "Kap";
                    patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
                }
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
    void AddPatternResourcePatSlotSummarySum(PatternResourceSummaryVector &patternResourceSummaryVector,
                                       const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct& patternResourceSummary)
    { 
        for(int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if( patternResourceSummaryVector[i].Slice == patternResourceSummary.Slice &&
                patternResourceSummaryVector[i].Comments == patternResourceSummary.Comments) {
                patternResourceSummaryVector[i].NumLocations += patternResourceSummary.NumLocations; // sum them
                return;
            }
        }
        patternResourceSummaryVector.push_back(patternResourceSummary); 
    }

}; // end namespace

void HSI_BurstLoader::SubmitPatternResourceSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    HSIPatternAllocator *patAlloc = HSIPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct patternResourceSummary;
    patternResourceSummary.DigitalType = "HSI";

    PatternResourceSummaryVector patternResourceSummaryVectorMain;
    PatternResourceSummaryVector patternResourceSummaryVectorPatSlots;

    // get maxSlots for HSI2x boards
    long long totalMemoryUsed = 0;
    int totalPatSlotsUsed = 0;
    int maxSlots = 0;
    int segId = 0;
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_USAGE_DATA_TASK, totalMemoryUsed, totalPatSlotsUsed, maxSlots, segId);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

    // get the slot sizes 
    std::map<int, long long> bitsPerSlot;
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage2(UTL_SERDES_GET_PAT_SLOT_SIZES_TASK, segId, bitsPerSlot);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage2);

    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); ++dsIter) {
            UTLDigitalSlice slice(*dsIter);
            HSI_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternResourceSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isUSeq = patType.GetPatternContent() == UTL_USEQ_PAT;

            unsigned int numLocations = patLV->GetPatternSize();
            if(numLocations > 0) {


                long long memUsed;
                int slotsUsed = patAlloc->GetPatInfo(patLV->GetPId(), segId, bitsPerSlot, memUsed);

                patternResourceSummary.NumLocations = memUsed;
                patternResourceSummary.Comments     = "Main";
                patternResourceSummary.SortOrder    = 1;
                AddPatternResourceSummarySum(patternResourceSummaryVectorMain, patternResourceSummary);

                ostringstream slotMsg;
                slotMsg << "Pattern Slots (max " << maxSlots << "}";
                    

                patternResourceSummary.NumLocations    = slotsUsed;
                patternResourceSummary.Comments        = slotMsg.str();
                patternResourceSummary.SortOrder       = 2;
                
                AddPatternResourcePatSlotSummarySum(patternResourceSummaryVectorPatSlots, patternResourceSummary);

            }
        }
    }

    for(auto itr(patternResourceSummaryVectorMain.begin()), etr(patternResourceSummaryVectorMain.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for(auto itr(patternResourceSummaryVectorPatSlots.begin()), etr(patternResourceSummaryVectorPatSlots.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitSerdesBurstInfo
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLSerdesBurstStruct> SerdesBurstInfoVector;

    // ---------------------------------------------------------------------------
    void AddSerdesBurstInfo(SerdesBurstInfoVector  &serdesBurstInfoVector,
                                    const UTLBurstLoaderSupport::UTLSerdesBurstStruct& serdesBurstInfo)
    { 
        serdesBurstInfoVector.push_back(serdesBurstInfo); 
    }

}; // end namespace



void HSI_BurstLoader::SubmitSerdesInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    HSIPatternAllocator *patAlloc = HSIPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLSerdesBurstStruct serdesBurstInfo;
    serdesBurstInfo.Comments    = "Main";

    SerdesBurstInfoVector serdesBurstInfoVector;

    int numPats = Ldr.GetNumPatterns();
    StringS burstNameS = Ldr.GetName();
    if (numPats == 0 && burstNameS != UTL_VOID) {
        UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();

        // this is a Serdes burst, get the serdes resource information from runtimeManager
        int numWaveforms = 0;
        UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_NUM_WAVEFORMS_TASK, burstNameS, numWaveforms);
        SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

        for (int waveIndex = 0; waveIndex < numWaveforms; waveIndex++) {
            StringS waveformName;
            int slotsUsed = 0;
            int symbolSize = 0;
            long long numBits = 0;
            int maxSlots = 0;
            UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_WAVEFORM_INFO_TASK, burstNameS,waveIndex, waveformName, slotsUsed, symbolSize, maxSlots, numBits);
            SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

            serdesBurstInfo.WaveformName   = (const char*)waveformName;
            serdesBurstInfo.Instrument     = "HSI";
            serdesBurstInfo.SymbolSize     = symbolSize;
            serdesBurstInfo.NumBits        = numBits;
            serdesBurstInfo.Comments       = "Main";
            serdesBurstInfo.SortOrder      = 1;
            AddSerdesBurstInfo(serdesBurstInfoVector, serdesBurstInfo);

            ostringstream slotMsg;
            slotMsg << "Pattern Slots (max " << maxSlots << "}";

            serdesBurstInfo.Comments        = slotMsg.str();
            serdesBurstInfo.NumBits         = slotsUsed;
            serdesBurstInfo.SortOrder       = 2;
            AddSerdesBurstInfo(serdesBurstInfoVector, serdesBurstInfo);

        }
    }

    for(auto itr(serdesBurstInfoVector.begin()), etr(serdesBurstInfoVector.end()); itr != etr; ++itr)
        Ldr.SubmitSerdesBurstInfo(*itr);

}


void HSI_BurstLoader::SubmitSerdesSummary() const
{
    SerdesBurstInfoVector serdesBurstSummaryInfoVector;

    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    HSIPatternAllocator *patAlloc = HSIPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLSerdesBurstStruct serdesBurstInfo;
    serdesBurstInfo.Comments    = "Main";

    SerdesBurstInfoVector serdesBurstInfoVector;

    int numPats = Ldr.GetNumPatterns();
    StringS burstNameS = Ldr.GetName();
    long long totalBits = 0;
    int totalSlots = 0;
    int symbolSize = 0;
    int maxSlots;
    if (numPats == 0 && burstNameS != UTL_VOID) {
        UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();

        // this is a Serdes burst, get the serdes resource information from runtimeManager
        int numWaveforms = 0;
        UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_NUM_WAVEFORMS_TASK, burstNameS, numWaveforms);
        SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

        for (int waveIndex = 0; waveIndex < numWaveforms; waveIndex++) {
            StringS waveformName;
            int slotsUsed = 0;
            long long numBits = 0;
            UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_WAVEFORM_INFO_TASK, burstNameS,waveIndex, waveformName, slotsUsed, symbolSize,maxSlots, numBits);
            SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);
            totalBits += numBits;
            totalSlots += slotsUsed;


        }

        serdesBurstInfo.WaveformName   = "Summary of Seerdes Burst";
        serdesBurstInfo.Instrument     = "HSI";
        serdesBurstInfo.SymbolSize     = symbolSize;
        serdesBurstInfo.NumBits        = totalBits;
        serdesBurstInfo.Comments       = "Main";
        serdesBurstInfo.SortOrder      = 1;
        AddSerdesBurstInfo(serdesBurstInfoVector, serdesBurstInfo);

        ostringstream slotMsg;
        slotMsg << "Pattern Slots (max " << maxSlots << "}";
        
        serdesBurstInfo.Comments        = slotMsg.str();
        serdesBurstInfo.NumBits         = totalSlots;
        serdesBurstInfo.SortOrder       = 2;
        AddSerdesBurstInfo(serdesBurstInfoVector, serdesBurstInfo);

    }

    for(auto itr(serdesBurstInfoVector.begin()), etr(serdesBurstInfoVector.end()); itr != etr; ++itr)
        Ldr.SubmitSerdesBurstSummary(*itr);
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

void HSI_BurstLoader::SubmitPatternBurstTypeSummary() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    HSIPatternAllocator *patAlloc = HSIPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct patternBurstTypeSummary;
    patternBurstTypeSummary.DigitalType = "HSI";
    patternBurstTypeSummary.Comments    = "Main";


    // get maxSlots for HSI2x boards
    long long totalMemoryUsed = 0;
    int totalPatSlotsUsed = 0;
    int maxSlots = 0;
    int segId = 0;
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_USAGE_DATA_TASK, totalMemoryUsed, totalPatSlotsUsed, maxSlots, segId);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

    // get the slot sizes 
    std::map<int, long long> bitsPerSlot;
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage2(UTL_SERDES_GET_PAT_SLOT_SIZES_TASK, segId, bitsPerSlot);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage2);


    PatternBurstTypeSummaryVector patternBurstTypeSummaryVector;

    std::set<HSI_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            HSI_PatternLV* patLV = GetPatternLV(slice, patSupport);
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
            bool isLogic = patType.GetPatternContent() == UTL_LOGIC_PAT;
            
            unsigned int numLocations = patLV->GetPatternSize();
            if (numLocations > 0) {
                
                long long memUsed;
                int slotsUsed = patAlloc->GetPatInfo(patLV->GetPId(), segId, bitsPerSlot, memUsed);
                
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = memUsed;
                if(isLogic) {
                    patternBurstTypeSummary.PatternType     = "Logic";
                    patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                }
                else if(isKap) {
                    patternBurstTypeSummary.PatternType     = "Kap";
                    patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
                }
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
    void AddPatternBurstResourcePatSlotSummarySum(PatternBurstResourceSummaryVector &patternBurstResourceSummaryVector,
                                           const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
    { 
        for(int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if( patternBurstResourceSummaryVector[i].Slice == patternBurstResourceSummary.Slice &&
                patternBurstResourceSummaryVector[i].Comments == patternBurstResourceSummary.Comments) {
                patternBurstResourceSummaryVector[i].NumLocations += patternBurstResourceSummary.NumLocations; // sum them
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

}; // end namespace

void HSI_BurstLoader::SubmitPatternBurstResourceSummary(unsigned int patExecId) const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    HSIPatternAllocator *patAlloc = HSIPatternAllocator::Instance();
    if (patAlloc == NULL )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct patternBurstResourceSummary;
    patternBurstResourceSummary.DigitalType = "HSI";

    // get maxSlots for HSI2x boards
    long long totalMemoryUsed = 0;
    int totalPatSlotsUsed = 0;
    int maxSlots = 0;
    int segId = 0;
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_USAGE_DATA_TASK, totalMemoryUsed, totalPatSlotsUsed, maxSlots, segId);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

    // get the slot sizes 
    std::map<int, long long> bitsPerSlot;
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage2(UTL_SERDES_GET_PAT_SLOT_SIZES_TASK, segId, bitsPerSlot);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage2);




    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorMain;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorPatSlot;


 
    std::set<HSI_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns(); 
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            HSI_PatternLV* patLV = GetPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if(itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstResourceSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();

            unsigned int numLocations = patLV->GetPatternSize();
            if(numLocations > 0) {


                long long memUsed;
                int slotsUsed = patAlloc->GetPatInfo(patLV->GetPId(), segId, bitsPerSlot, memUsed);

                patternBurstResourceSummary.NumLocations = memUsed;
                patternBurstResourceSummary.Comments     = "Main";
                patternBurstResourceSummary.SortOrder    = 1;
                AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVectorMain, patternBurstResourceSummary);

                ostringstream slotMsg;
                slotMsg << "Pattern Slots (max " << maxSlots << "}";

                    
                patternBurstResourceSummary.NumLocations    = slotsUsed;
                patternBurstResourceSummary.Comments        = slotMsg.str();
                patternBurstResourceSummary.SortOrder       = 2;
                
                AddPatternBurstResourcePatSlotSummarySum(patternBurstResourceSummaryVectorPatSlot, patternBurstResourceSummary);

            }
        }
    }

    for(auto itr(patternBurstResourceSummaryVectorMain.begin()), etr(patternBurstResourceSummaryVectorMain.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for(auto itr(patternBurstResourceSummaryVectorPatSlot.begin()), etr(patternBurstResourceSummaryVectorPatSlot.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

}


void HSI_BurstLoader::SubmitPatternFreeInfo() const
{
    UTLBurstLoaderSupport Ldr(m_id);
    if ( !Ldr.Valid() )
        return;

    long long totalMemoryUsed = 0;
    int totalPatSlotsUsed = 0;
    int maxSlots = 0;
    int segId = 0;
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerderPropertyManager();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stUsage(UTL_SERDES_GET_USAGE_DATA_TASK, totalMemoryUsed, totalPatSlotsUsed, maxSlots, segId);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stUsage);

    UTLBurstLoaderSupport::UTLPatternFreeInfoStruct patternFreeInfo;

    patternFreeInfo.DigitalType   = "HSI";
    patternFreeInfo.PatternType     = "Logic, Kap";
    patternFreeInfo.UserVectorCount = 8589934592 - totalMemoryUsed;
    patternFreeInfo.NumLocations    = 8589934592 - totalMemoryUsed;
    patternFreeInfo.Comments        = "Main free";
    patternFreeInfo.SortOrder       = 1;
    Ldr.SubmitPatternFreeInfo(patternFreeInfo);


    patternFreeInfo.PatternType     = "Logic, Kap";
    patternFreeInfo.UserVectorCount = maxSlots - totalPatSlotsUsed;
    patternFreeInfo.NumLocations    = maxSlots - totalPatSlotsUsed;
    patternFreeInfo.Comments        = "Pattern slots free";
    patternFreeInfo.SortOrder       = 2;
    Ldr.SubmitPatternFreeInfo(patternFreeInfo);
    
}



























