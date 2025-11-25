
//
#include <algorithm> // std::find
#include <map>
#include <math.h>      // exp2
#include "MP_PatternExec.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "UTL_CosmosExceptions.h"
#include "Profiler/Region_Timer.hxx"

#include "config/phx_mp1/MP1Globals.h"
#include "MP_PatHwAccess.h"
#include "MP_BurstLoader.h"
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

using namespace LTXC;
using namespace LTXC::MP;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {

    //---------------------------------------------------------------------

    // defined values for Segment Order Table fields

    const unsigned int noChgFailCapt            = 0x0 << 16;
    const unsigned int disableFailCapt          = 0x1 << 16;
    const unsigned int initOffFailCapt          = 0x2 << 16;
    const unsigned int initOnFailCapt           = 0x3 << 16;

    const unsigned int noChgDataCapt            = 0x0 << 18;
    const unsigned int disableDataCapt          = 0x1 << 18;
    const unsigned int initOffDataCapt          = 0x2 << 18;
    const unsigned int initOnDataCapt           = 0x3 << 18;

    const unsigned int noChgIgnFail             = 0x0 << 20;
    const unsigned int disableIgnFail           = 0x1 << 20;
    const unsigned int initOffIgnFail           = 0x2 << 20;
    const unsigned int initOnIgnFail            = 0x3 << 20;

    const unsigned int noChgSubRate             = 0x0 << 22;
    const unsigned int disableSubRate           = 0x1 << 22;
    const unsigned int initOffSubRate           = 0x2 << 22;
    const unsigned int initOnSubRate            = 0x3 << 22;

    const unsigned int segParallelType          = 0x1 << 24;
    const unsigned int segScanType              = 0x5 << 24;
    const unsigned int segEndFlag               = 0xe << 24;

    const unsigned int segPageAddrMask          = 0x3fffffff;
    const unsigned int segStartPageOffsetMask   = 0xf;
    const unsigned int segStopPageOffsetMask    = 0x7f;
    const unsigned int segJumpOffsetMask        = 0x3f;
    const unsigned int segJumpOffsetShift       = 8;
    const unsigned int segRepeatMask            = 0xffffff;
    const unsigned int segRepeatShift           = 8;

    const unsigned int segNumScanPinsMask       = 0x7f;
    const unsigned int segScanChainLengthMask   = 0xffffff;

    const int wrdsPerSegment = 4;               // num 32-bit words per segment table entry
    const int maxSOTSize = 1024;

    const int seqInstrPerCachePage = 128;       // num sequencer instructions per cache page
    const int seqNumVecStartOffsets = 16;       // num sequencer start instructions per cache page
    const int instrPerChunk = 4;

    const int maxNumJumpCaches = 12;

    const unsigned int fcCaptMask               = 0x40000000;
    const unsigned int dcCaptMask               = 0x80000000;
    const unsigned int captAddrMask             = 0x3fffffff;


    // const unsigned int maxFailCaptures          = 0x1fffffff; // LTXC::PHX_MP1::SEG1::PAT::CGEN_FAIL_LEN_VAL (536,870,911)
    const unsigned int maxFailCaptures          = 0x40000; // Arbitrary limit for reasonable DMD read. See SPR155425

    const bool useDma                           = true;         // use DMA to transfer memory buffers

    // keep track of the KAP pattern id by slice
    std::map <UTLDigitalSlice, int> cachedKapId;

    //---------------------------------------------------------------------

    // DebugDump() output assistant
    const char* Indent(int spaces)
    {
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

    void GetBoardIds(const utl_IPinML& iPins, std::vector<unsigned int>& boardIds)
    {
        boardIds.clear();
    
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
            unsigned int boardId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
            bool found = false;
            int size = boardIds.size();
            for (int i = 0; i < size; i++) {
                if (boardId == boardIds[i]) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                boardIds.push_back(boardId);
            }
        }
    }
};


// ------------------------------------------------------------------------------------------------
//                                      Class MP_ScanSetupList
// ------------------------------------------------------------------------------------------------
MP_ScanSetupList::
~MP_ScanSetupList() 
{
    if (delObjs) {
	std::vector<MP_ScanSetup *>::iterator siter;
	for (siter = setups.begin(); siter != setups.end(); siter++) {
	    MP_ScanSetup* mp_setup = *siter;
	    delete mp_setup;
	}
    }
    setups.clear();
}

MP_ScanSetupList MP_ScanSetup::_scanSetups(true);
MP_ScanSetupList MP_ScanSetup::_activeScanSetup(false); 

// ------------------------------------------------------------------------------------------------
//                                      Class MP_PatternExecMgr
// ------------------------------------------------------------------------------------------------


MP_PatternExecMgr* MP_PatternExecMgr::_instance = NULL;

MP_PatternExecMgr::
~MP_PatternExecMgr()
{
    for (std::map<unsigned int, MP_PatternExec *>::iterator iter = _patternExecs.begin(); iter != _patternExecs.end(); ++iter) {
        delete (*iter).second;
    }
    _instance = NULL;
}

// Return pointer to singleton
MP_PatternExecMgr* MP_PatternExecMgr::
getInstance()
{
    if (_instance == NULL) {
        _instance = new MP_PatternExecMgr();
        MP_PatternExec::Configure();		// figure out OperationMode and size variables
    }
    return _instance;
}

// Return a reference to an instance of MP_PatternExec for a burstId; create one if necessary
MP_PatternExec& MP_PatternExecMgr::
getPatternExec(unsigned int burstId)
{
    std::map<unsigned int, MP_PatternExec *>::iterator iter = _patternExecs.find(burstId);
    if (iter == _patternExecs.end()) {
        MP_PatternExec* patExec = new MP_PatternExec(burstId);
        _patternExecs[burstId] = patExec;
        return *patExec;
    }
    return *((*iter).second);
}

// ------------------------------------------------------------------------------------------------
//                                      Class MP_PatternExec
// ------------------------------------------------------------------------------------------------

// Debug printout control flags.  They're static so they can be set within the totalview
// debugger.  They should also be set if an appropriate environment variable is defined.
bool MP_PatternExec::_debugPrint = false;
bool MP_PatternExec::_firstTime = true;
int MP_PatternExec::chunkSize = 84;         // num words per 4 sequencer instructions, default to 800Mbit mode
int MP_PatternExec::cachePageSize = (seqInstrPerCachePage / instrPerChunk) * chunkSize;	// default to 800Mbit mode
unsigned int MP_PatternExec::SOTLoadAddrModulo        = 336;	// default to 800Mbit mode

// A PatternBurst is now embedded in a PatternSetup, so there is no sharing of a PatternExec instance
// across multiple PatternSetups.  Thus there is no need for a per-section cache of PatternExec data.
// The PatternExec instance (burstId) is unique per section.

MP_PatternExec::
MP_PatternExec(unsigned int burstId) :
    _burstId(burstId), _lastSetupIdx(-1), _scanSetupId(-1), _useSPMatch(false), _spMatchCmpDrv(false), _maxDataRatio(-1),
    _evaluateTransactionCount(-1), _allocateTransactionCount(-1), _burstExecSupport(burstId), _digSlices()
{
    if (_firstTime) {
       _firstTime = false;
       _debugPrint = (getenv("MP_PatternExecDebug") != NULL);
    }
}

MP_PatternExec::
~MP_PatternExec()
{
    for (std::vector<MP_PatternExec::BurstSetup *>::iterator iter = _burstSetups.begin(); iter != _burstSetups.end(); ++iter) {
        delete *iter;
    }
}

void MP_PatternExec::
Configure()
{
    chunkSize = MP::RsrcAllocManager::GetOperationMode() == Mode1066Mbit ? 52 : 84;
    SOTLoadAddrModulo = chunkSize * 4;
    cachePageSize = (seqInstrPerCachePage / instrPerChunk) * chunkSize;
}

unsigned int MP_PatternExec::
getSOTAddrModulo()
{
    return SOTLoadAddrModulo;
}


MP_PatternExec::BurstSetup* MP_PatternExec::
findBurstSetup(int idx) const
{
    return (idx >= 0 && idx < _burstSetups.size()) ? _burstSetups[idx] : NULL;
}

MP_PatternExec::BurstSetup* MP_PatternExec::
getBurstSetup(int idx)
{
    if (idx >= 0) {
        if (idx >= _burstSetups.size())
            _burstSetups.resize(idx + 1);
        if (_burstSetups[idx] == NULL)
            _burstSetups[idx] = new MP_PatternExec::BurstSetup(*this);
        return _burstSetups[idx];
    }
    return NULL;
}

// Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object
MP_PatternLV* MP_PatternExec::
getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport)
{
    MP_PatternLV* mpPatLV = NULL;

    if (!patSupport.Valid()) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP_PatternExec::getPatternLV(): Invalid UTLPatternSupport");
    }
    else {
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("MP");
        UTLPatternType mpPatType(MP_PAT, digitalTypeId, digSlice.GetDataRatio());

        UTLInstrPatVarSupport transLV = patSupport.GetTranslatedPatternVar(digSlice, mpPatType);
        if (transLV.Valid()) {
            mpPatLV = MP_PatternLVManager::Instance()->GetPatternLV(transLV.GetID());
        }

    }
    return mpPatLV;
}

unsigned int MP_PatternExec::
GetJmpTableSizeForSlice(const UTLDigitalSlice& slice)
{
    unsigned int jmpTableSize = 0;
    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    MP_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    std::vector<UTLDigitalSlice>::const_iterator dsIter;
    dsIter = std::find (_digSlices.begin(), _digSlices.end(), slice);
    if (dsIter != _digSlices.end ())
    {
        int dsIdx = std::distance<std::vector<UTLDigitalSlice>::const_iterator>(_digSlices.begin(), dsIter);
        MP_PatternExec::SliceSetup* sliceSetup = burstSetup->findSliceSetup(dsIdx);
        jmpTableSize = sliceSetup->_jmpTable.getSize();
    }
    return jmpTableSize;    
}

struct RowSlicePageInfo
{
    RowSlicePageInfo(unsigned int addr, unsigned int stvec, unsigned int spvec, bool lastSeg) 
        : startPageAddr(addr), startVec(stvec), stopVec(spvec), isLastSegment(lastSeg) {}

    unsigned int startPageAddr;
    unsigned int startVec;
    unsigned int stopVec;
    bool isLastSegment;
};

typedef std::pair<int,int> RowSlicePair;
typedef std::map<RowSlicePair, RowSlicePageInfo > PageInfo;
PageInfo pageInfo;

void SetPageInfo(const int row, const UTLDigitalSlice &slice, unsigned int startPageAddr, unsigned int startVec, unsigned int stopVec, bool isLastSegment)
{
    pageInfo.insert(std::make_pair(std::make_pair(row, (int)slice), RowSlicePageInfo(startPageAddr, startVec, stopVec, isLastSegment)));
}

bool GetPageInfo(const int row, const UTLDigitalSlice &slice, unsigned int &startPageAddr, unsigned int &startVec, unsigned int &stopVec, bool &isLastSegment)
{
    startPageAddr = 0;
    startVec = 0;
    stopVec = 0;
    isLastSegment = true;

    auto itr = pageInfo.find(std::make_pair(row, (int)slice));
    if(itr != pageInfo.end()) {
        startPageAddr = itr->second.startPageAddr;
        startVec = itr->second.startVec;
        stopVec = itr->second.stopVec;
        isLastSegment = itr->second.isLastSegment;
        return true;
    }
    return false;
}

// Extract jump table targets for a burst.  If single row execution is specified, the table will be
// built for the currently selected row.  Otherwise the jump table built will be for the entire burst.
bool MP_PatternExec::
buildJumpTable(MP_PatternExec::BurstSetup& burstSetup, int fromPatRow, int toPatRow)
{
    bool status = true;
    char errMsg[1000];

    StringS tempBurstName = _burstExecSupport.GetFullName();
    const char* burstName = tempBurstName;

    // Iterate through the patterns and build the Jump table data per slice
    for (int row = fromPatRow; row <= toPatRow; row++) {
        UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
        if (patSupport.Valid()) {

            StringS tempPatName = patSupport.GetName();
            const char* patName = tempPatName;

            // Iterate through the digital slices for each pattern.  Because the data rate will be
            // different for each slice, the number of tester vectors for each slice will be different,
            // as may be the pattern load address and any label offsets for each slice.
            int dsIdx = 0;
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                UTLDigitalSlice slice(*dsIter);
                if (!validDigitalSlice(slice)) continue;

                MP_PatternExec::SliceSetup* sliceSetup = burstSetup.getSliceSetup(dsIdx++);
                if (sliceSetup == NULL) {
                    sprintf(errMsg, "Internal error in MP_PatternExec::buildJumpTable(): Can't find slice setup for digital domain \"%s\", data ratio %d.",
                        (const char *) (slice.GetDomainName()), slice.GetDataRatio());
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                    status = false;
                    continue;
                }

                UTLSrcPatVarSupport fromSrcPatVar = patSupport.GetSourcePatternVar(slice);
                if (fromSrcPatVar.Valid()) {
                    UTLPatternSupport fromSrcPat = fromSrcPatVar.GetParent();
                    MP_PatternLV *fromPatLV = getPatternLV(slice, fromSrcPat);
                    if (fromPatLV) {
                        unsigned int fromPatLoadAddr = fromPatLV->GetParallelPhysicalAddress();
                        unsigned int startPageAddr(0);
                        unsigned int startVec(0);
                        unsigned int stopVec(0);
                        bool isLastSegment(true);
                        if(!GetPageInfo(row, slice, startPageAddr, startVec, stopVec, isLastSegment)) {
                            sprintf(errMsg, "Internal error in MP_PatternExec::buildJumpTable(): Can't get page info for digital domain \"%s\", data ratio %d.",
                                    (const char *) (slice.GetDomainName()), slice.GetDataRatio());
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                            status = false;
                            continue;
                        }

                        // Check if there is any branch microinstruction at the last 2 vectors of the burst segment
                        UTLPatternMicroInstrData invalidMicroData;
                        unsigned int invalidVec = -1;
                        if (fromPatLV->InvalidLastVector(stopVec, 2, invalidMicroData, invalidVec)) { 
                            std::stringstream msg;
                            msg << "Unable to execute pattern \"" << patName << "\" in burst \"" << burstName << ".\"" << std::endl;
                            msg << "The MP1 instrument does not support a pattern branch instruction on the last two vectors of any of the patterns within a pattern burst." << std::endl;
                            msg << "Pattern \"" << patName << "\" contains branch instruction "
                                << "\"" << invalidMicroData.GetInstStr() << "\" on vector " << invalidVec << "." << std::endl;

                            UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.str().c_str());
                            status = false;
                            continue;
                        } 

                        int numRefs = fromSrcPatVar.GetNumMicroInstrRefs();
                        if(numRefs == 0)
                            continue;

                        for (int refIdx = 0; refIdx < numRefs; refIdx++) {
                            int fromSrcOffset(-1), toSrcOffset(-1);
                            const char* refName(NULL);
                            UTL_MicroRefType refType;

                            UTLSrcPatVarSupport toSrcPatVar = fromSrcPatVar.GetMicroInstrRef(refIdx, refName, fromSrcOffset, toSrcOffset, refType);
                            if (!toSrcPatVar.Valid() || ((refType != UTL_MICRO_REF_JMP) && (refType != UTL_MICRO_REF_ENDLOOP_CPU)))
                                continue;

                            if((fromSrcOffset < startVec) || (fromSrcOffset > stopVec))
                                continue; // not our burst

                            // Get patternLV for "jump to" pattern
                            UTLPatternSupport toSrcPat = toSrcPatVar.GetParent();
                            MP_PatternLV* toPatLV = getPatternLV(slice, toSrcPat);

                            if (toPatLV == NULL) {
                                sprintf (errMsg, "Internal error in MP_PatternExec::buildJumpTable(): "
                                         "Unable to resolve Jmp information for Pattern \"%s\".", (const char *)(toSrcPat.GetName()));
                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                                status = false;
                            }
                            else {
                                // Validate that we are not jumping from one pattern to another.
                                if(fromPatLV != toPatLV) {
                                    std::stringstream msg;
                                    msg << "Unable to execute pattern \"" << patName << "\""
                                        << " in burst \"" << burstName << ".\"" << std::endl;
                                    msg << "The JMP or CJMP micro instruction on vector " << fromSrcOffset
                                        << " jumps to a label in a different pattern \"" << toPatLV->GetName() << "\""
                                        << " which is not allowed." << std::endl;
                                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.str().c_str());
                                    status = false;
                                    continue;
                                }
                                // Validate that we are not jumping from one burst to another.
                                if((toSrcOffset < startVec) || (toSrcOffset > stopVec)) {
                                    std::stringstream msg;
                                    msg << "Unable to execute pattern \"" << patName << "\""
                                        << " in burst \"" << burstName << ".\"" << std::endl;
                                    if(refType == UTL_MICRO_REF_JMP) { // JMP CJMP   
                                        msg << "The JMP or CJMP micro instruction on vector " << fromSrcOffset
                                            << " jumps to a label outside the vectors executed by this burst. This operation is not allowed." << std::endl;
                                    }
                                    else { // END_LOOP_CPU
                                        msg << "The LOOP_CPU and ENDLOOP_CPU micro instructions must be within the vectors executed by a burst." << std::endl;
                                        msg << "The LOOP_CPU on vector " << toSrcOffset
                                            << " or the ENDLOOP_CPU on vector " << fromSrcOffset
                                            << " violates this rule when the burst executes vectors " << startVec
                                            << " to " << stopVec << "." << std::endl;
                                    }
                                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.str().c_str());
                                    status = false;
                                    continue;
                                }
                                // Validate that we will execute at least the minimum number of vectors after the jump
                                // for patterns in the burst that are not the last or only one.
                                if(!isLastSegment) { 
                                    int numVectorsAfterJump(stopVec - toSrcOffset + 1);
                                    const int minNumVectors(128);
                                    if (numVectorsAfterJump < minNumVectors) {
                                        std::stringstream msg;
                                        msg << "Unable to execute pattern \"" << patName << "\""
                                            << " in burst \"" << burstName << ".\"" << std::endl;
                                        if(refType == UTL_MICRO_REF_JMP) { // JMP CJMP
                                            msg << "A pattern with JMP or CJMP micro instruction must execute a minimum of " << minNumVectors
                                                << " vectors after the jump-to label unless the pattern is the last or only pattern in a burst." << std::endl;
                                            msg << "The JMP or CJMP micro instruction on vector " << fromSrcOffset
                                                << " jumps to vector " << toSrcOffset
                                                << " which would only execute " << numVectorsAfterJump
                                                << " vectors to the stop vector " << stopVec << "." << std::endl;
                                        }
                                        else { // END_LOOP_CPU
                                            msg << "A pattern with a LOOP_CPU micro instruction must execute a minimum of " << minNumVectors 
                                                << " vectors after that micro instruction before transitioning to the next pattern."
                                                << " This rule applies to all patterns in a burst unless it is the last or the only pattern in a burst." << std::endl;
                                            msg << "The LOOP_CPU micro instruction on vector " << toSrcOffset
                                                << " would execute only " << numVectorsAfterJump
                                                << " vectors before reaching the last vector of \"" << patName << "\""
                                                << " at "  << stopVec << "." << std::endl;
                                        }
                                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.str().c_str());
                                        status = false;
                                        continue;
                                    }
                                }

                                // compute "jump to" page address and page offset
                                unsigned int jmpToInstrOffset = toSrcOffset - ((startVec/seqNumVecStartOffsets)*seqNumVecStartOffsets);
                                unsigned int jmpToPageAddr  = (jmpToInstrOffset/seqInstrPerCachePage)*cachePageSize + startPageAddr;
                                unsigned int jmpToPageOffset = jmpToInstrOffset % seqInstrPerCachePage;

                                // compute "jump from" SODIMM address
                                unsigned int chunkWrdOffset = (chunkSize - 4) + ((fromSrcOffset-1) % instrPerChunk);
                                unsigned int jmpFromAddr = fromPatLoadAddr + (((fromSrcOffset-1) / instrPerChunk) * chunkSize) + chunkWrdOffset;

                                // Note: the add function consolidates multiple jumps to the same target address
                                bool full = ! sliceSetup->_jmpTable.add(jmpFromAddr, jmpToPageAddr, jmpToPageOffset);
                                if (full) {
                                    sprintf (errMsg, "MP: More than %d Jmp targets in Burst \"%s\".", maxNumJumpCaches, burstName);
                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                                    status = false;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return status;
}

// Extract parallel and scan segment order tables for a burst.  If single row execution is specified,
// the tables will be built for the currently selected row.  Otherwise the tables will be for the entire burst.
bool MP_PatternExec::
buildSegmentOrderTables(MP_PatternExec::BurstSetup& burstSetup, int fromPatRow, int toPatRow)
{
    bool status = true;
    char errMsg[1000];

    const unsigned int jumpCacheOffset = 0;     // feature not used at this time
    const unsigned int rptCnt = 1;      // always execute segment only once
    const bool ignoreFail = true;       // always enable ignore fail, but initialize to Off (FAIL_OFF/ON instr. can toggle on/off)
    const bool subRate = true;          // always enable and use the REPDEC_RATE register to truly enable (value > 1).

    pageInfo.clear();
    MP_MTDPatternAllocator* patAlloc = MP_MTDPatternAllocator::Instance();
    StringS tempBurstName = _burstExecSupport.GetFullName();
    const char* burstName = tempBurstName;

    // Iterate through the patterns and build the Parallel Segment Order and Scan Segment Order tables per slice
    for (int row = fromPatRow; row <= toPatRow; row++) {
        bool lastSeg = (row == toPatRow);

        UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
        if (patSupport.Valid()) {
            StringS tempPatName = patSupport.GetName();
            const char *patName = tempPatName;

            // Iterate through the digital slices for each pattern.  Because the data rate will be
            // different for each slice, the number of tester vectors for each slice will be different,
            // as may the pattern load address and any label offsets for each slice.
            int dsIdx = 0;
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                UTLDigitalSlice slice(*dsIter);
                if (!validDigitalSlice(slice)) continue;

                MP_PatternLV* patLV = getPatternLV(slice, patSupport);
                if ( patLV == NULL ) {
                   continue;
                }
                MP_PatternExec::SliceSetup* sliceSetup = burstSetup.getSliceSetup(dsIdx++);
                if (sliceSetup == NULL) {
                    sprintf(errMsg, "Internal error in MP_PatternExec::buildSegmentOrderTables(): Can't find slice setup for digital domain \"%s\", data ratio %d.",
                        (const char *) (slice.GetDomainName()), slice.GetDataRatio());
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                    status = false;
                    continue;
                }

                // get resources (channels) in this slice that are of my instrument type
                PinML pins = _burstExecSupport.GetPins(slice);
                utl_IPinML iPins = UTL_GetInternalPinML(pins);
                iPins.SetFilter(utl_HWAttr(getHwType()));
                const Core::Resource myRsrcs(iPins.GetFilteredTesterBusResource());

                // build set of first channel per segment resources of my instrument type
                Core::Resource mySegRsrcs;
                Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
                for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
                    const Core::ResourceItem &rsrcItem(rsrcMgr.getResourceItem(segItr.getCurrIterMask().first()));
                    mySegRsrcs += rsrcItem;
                }

                sliceSetup->setResources(myRsrcs, mySegRsrcs);
                GetBoardIds(iPins, sliceSetup->_boardIds);

                // Get parallel pattern physical load address and length in terms of 32-bit words in the SODIMM
                // memory space.  The SODIMM load address may not be a multiple of 8, since SOTs may be mixed
                // between patterns in the SODIMM space, but the word length always will be modulo-8 for a pattern.
                unsigned int patLoadAddr(0xffffffff);
                unsigned int wrdLength(0xffffffff);         // unused
                int parPId = patLV->GetParallelPID();
                if (patAlloc->GetPatternInfo(parPId, patLoadAddr, wrdLength) == false) {
                    sprintf (errMsg, "Internal error in MP_PatternExec::buildSegmentOrderTables(): Unable to get load address/size for Pattern \"%s\" in Burst \"%s\".", patName, burstName);
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                    status = false;
                    continue;
                }

                unsigned int startPageAddr = patLoadAddr;
                unsigned int startVec = 0;
                bool hasEntryLabel(_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_ENTRY_LABEL);
                if (hasEntryLabel) {
                    // GetStartVector() returns a physical vector offset for the label.
                    startVec = _burstExecSupport.GetEntryLabel(row).GetStartVector(*dsIter);
                }
                startPageAddr += ((startVec / seqNumVecStartOffsets) * ((seqNumVecStartOffsets / instrPerChunk) * chunkSize));
                unsigned int startPageOffset = startVec % seqNumVecStartOffsets;

                unsigned int stopVec = 0;
                bool hasExitLabel(_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_EXIT_LABEL);
                if (hasExitLabel) {
                    // GetEndVector() returns a physical vector offset for the label.
                    stopVec = _burstExecSupport.GetExitLabel(row).GetEndVector(slice);
                }
                else {
                    // GetPatternSize() returns a physical length.
                    // PatternSize is always number of vectors in hardware so make stopVec user vector number.
                    stopVec = ((patLV->GetPatternSize()-8) / 8);
                }
                SetPageInfo(row, slice, startPageAddr, startVec, stopVec, lastSeg);

                unsigned int seqStopInstrOffset = stopVec - ((startVec/seqNumVecStartOffsets)*seqNumVecStartOffsets);
                unsigned int stopPageAddr  = (seqStopInstrOffset/seqInstrPerCachePage)*cachePageSize + startPageAddr;
                unsigned int stopPageOffset = seqStopInstrOffset % seqInstrPerCachePage; 

                // Validate that all table entries will execute at least the minimum number of vectors.
                int numVectorsForPat(stopVec - startVec + 1);
                if (lastSeg) {
                    const unsigned int minNumVectors(4);
                    if (numVectorsForPat < minNumVectors) {
                        std::stringstream msg;
                        msg << "Unable to execute burst \"" << burstName << "." << patName << "\"." << std::endl;
                        msg << "When a pattern is the last or only pattern in the burst then it requires a minimum of " << minNumVectors << " vectors." << std::endl;
                        msg << "Pattern \"" << patName << "\" executes only " << numVectorsForPat 
                            << (numVectorsForPat == 1 ? " vector " : " vectors ") 
                            << (hasEntryLabel ? "from entry label " : "from beginning ")
                            << (hasExitLabel ? "to exit label." : "to end.")
                            << std::endl;

                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.str().c_str());
                        status = false;
                    }
                }
                else {
                    const unsigned int minNumVectors(256);
                    if (numVectorsForPat < minNumVectors) {
                        std::stringstream msg;
                        msg << "Unable to execute burst \"" << burstName << "." << patName << "\"." << std::endl;
                        msg << "When a pattern is not the last or only pattern in the burst then it requires a minimum of " << minNumVectors << " vectors." << std::endl;
                        msg << "Pattern \"" << patName << "\" executes only " << numVectorsForPat
                            << (numVectorsForPat == 1 ? " vector " : " vectors ") 
                            << (hasEntryLabel ? "from entry label " : "from beginning ")
                            << (hasExitLabel ? "to exit label." : "to end.")
                            << std::endl;

                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.str().c_str());
                        status = false;
                    }
                }
                if(status == false)
                    continue;

                // record Parallel Segment
                if (sliceSetup->_parallelSegmentTable.addSegment(startPageAddr, startPageOffset,
                                                stopPageAddr, stopPageOffset,
                                                jumpCacheOffset, rptCnt,
                                                ignoreFail, subRate, lastSeg) == false) {
                    sprintf (errMsg, "MP: Number of patterns in Burst \"%s\" exceeds the maximum of %d.", burstName, maxSOTSize);
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                    status = false;
                }

                // if scan is used, record a Scan Segment entry
                int scanPId = patLV->GetScanPID();
                if (scanPId >= 0) {

                    // Get scan pattern physical load address and length in terms of 32-bit words in the SODIMM
                    // memory space.  The SODIMM load address may not be a multiple of 8, since SOTs may be mixed
                    // between patterns in the SODIMM space, but the word length always will be modulo-8 for a pattern.
                    unsigned int scanLoadAddr(0xffffffff);
                    unsigned int scanWrdLength(0xffffffff);         // unused
                    if (patAlloc->GetPatternInfo(scanPId, scanLoadAddr, scanWrdLength) == false) {
                        sprintf (errMsg, "Internal error in MP_PatternExec::buildSegmentOrderTables(): Unable to get scan load address/size for Pattern \"%s\" in Burst \"%s\".", patName, burstName);
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                        status = false;
                    }

                    MP_ScanSetup *scanSetup = MP_ScanSetup::getScanSetup(_scanSetupId);
                    // TODO: The scan numChains (numScanBuses) will vary per board/segment, so the loaded scan Segment Order
                    // Table must be unique per board.  Rather than keep a unique scan SOT per board at the SliceSetup
                    // level, the numChains value will be extracted from the Resolved scan setup and inserted in the
                    // Scan SOT as part of building the loadable SOT image.
                    unsigned int maxNumScanPins = (scanSetup != NULL) ? scanSetup->getMaxNumScanPins() : 0;

                    UTLSrcPatVarSupport srcPatVar = patSupport.GetSourcePatternVar(slice);
                    // We can use the generic scan chain length because the physical length will always match it.
                    unsigned int totalChainLength = srcPatVar.Valid() ? srcPatVar.GetPatternSize(UTL_ScanBlk) : 0;

                    if (sliceSetup->_scanSegmentTable.addSegment(scanLoadAddr, maxNumScanPins, totalChainLength, lastSeg) == false) {
                        sprintf (errMsg, "MP: Number of scan patterns in Burst \"%s\" exceeds the maximum of %d.", burstName, maxSOTSize);
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                        status = false;
                    }
                }
            }
        }
    }
    return status;
}

// Load the burst setup parallel and scan segment order tables to pattern memory.
bool MP_PatternExec::
loadSegmentOrderTables(MP_PatternExec::BurstSetup& burstSetup)
{
    bool status = true;

    // Iterate the slices and load the Parallel Segment Order and Scan Segment Order tables into pattern DRAM.
    bool loadFromTop = (_burstExecSupport.GetNumDigitalSlices() > 1) ? true : false;
    int numSlices = burstSetup._sliceSetups.size();
    for (int dsIdx = 0; dsIdx < numSlices; dsIdx++) {
        MP_PatternExec::SliceSetup* sliceSetup = burstSetup.findSliceSetup(dsIdx);
        if (sliceSetup == NULL) {
            char errMsg[1000];
            sprintf(errMsg, "Internal error in MP_PatternExec::loadSegmentOrderTables(): Can't find slice setup.");
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
            return false;
        }
        status &= sliceSetup->_parallelSegmentTable.loadToDRAM(sliceSetup->_boardIds, sliceSetup->_segResources, loadFromTop);
        status &= sliceSetup->_scanSegmentTable.loadToDRAM(sliceSetup->_boardIds, sliceSetup->_segResources, loadFromTop);
    }

    return status;
}

// Returns true, if digSlice is valid for the pattern burst (Note: Valid to use after Evaluate() call).
bool MP_PatternExec::
validDigitalSlice(const UTLDigitalSlice& digSlice) const
{
    return (std::find(_digSlices.begin(), _digSlices.end(), digSlice) != _digSlices.end());
}

// Validate burst constraints
bool MP_PatternExec::
Evaluate()
{
    Region_Timer rt("MP_PatternExec::Evaluate()", __FILE__, __LINE__, 0);
    StringS tempBurstName = _burstExecSupport.GetFullName();
    const char* burstName = tempBurstName;

    if (_debugPrint)
        printf("MP_PatternExec::Evaluate(): Burst \"%s\" (burstId 0x%x), this: %p\n", burstName, _burstId, this);	// 32_to_64_porting

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _evaluateTransactionCount) {
        if (_debugPrint)
            printf("    Skipping: Up-to-date\n");
        return true;
    }

    _digSlices.clear();
    // get the maximum data ratio across all slices; will be the same for single row execution
    _maxDataRatio = 1;
    UTLDigitalSliceIter dsIter = _burstExecSupport.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice digSlice = (*dsIter);
        const UTL::PinML slicePins = _burstExecSupport.GetPins(digSlice);
        utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
        iPins.SetFilter(utl_HWAttr(getHwType()));
        const LTXC::Core::Resource& sliceFilteredRsrc = iPins.GetFilteredTesterBusResource();
        if (sliceFilteredRsrc.any()) {
            _digSlices.push_back(digSlice); // Build list of valid digital slices to process
            int dataRatio = (digSlice).GetDataRatio();
            if (dataRatio > _maxDataRatio)
                _maxDataRatio = dataRatio;
        }
    }

    // Verify that the SPMatch mode is the same for all patterns in the burst.
    _useSPMatch = false;
    _spMatchCmpDrv = false;
    int numRows = _burstExecSupport.GetNumRows();
    for (int row = 0; row < numRows; row++) {
        UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
        if (patSupport.Valid()) {
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                if (!validDigitalSlice(*dsIter)) continue;
                UTLSrcPatVarSupport srcPatVar = patSupport.GetSourcePatternVar(*dsIter);
                if (srcPatVar.Valid()) {
                    MP_PatternLV* patLV = getPatternLV(*dsIter, patSupport);
                    if (patLV != NULL) {
                        MPSPMatchMode_t matchMode = patLV->GetSPMatchMode();
                        if(matchMode == MP_SPMatchNone) continue;
                        bool spMatchCmpDrv = (matchMode == MP_SPMatchCMP_DRV);
                        if(!_useSPMatch) {
                            _useSPMatch = true;
                            _spMatchCmpDrv = spMatchCmpDrv; // first one wins
                        }
                        else if(_spMatchCmpDrv != spMatchCmpDrv) {
                            char errMsg[1000];
                            sprintf(errMsg, "MP: SPMatch modes are not the same for all patterns in Burst \"%s\"", burstName);
                            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                            return false;
                        }
                    }
                }
            }
        }
    }

    _evaluateTransactionCount = transCount;
    return true;
}

// Returns true if this burst has DSP control references of a given type: DSP Send, DSP Capture, Register Send
bool MP_PatternExec::
hasDspControlRefs(UTL_ReferenceType type) const
{
    int numRows = _burstExecSupport.GetNumRows();
    for (int row = 0; row < numRows; row++) {
        UTLPatternSupport pat = _burstExecSupport.GetPattern(row);
        if (pat.Valid()) {
            UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();
            for (dsIter.Begin(getHwType()); !dsIter.End(); ++dsIter) {
                UTLSrcPatVarSupport srcPatVar = pat.GetSourcePatternVar(*dsIter);
                if (!srcPatVar.Valid())
                    return false;
                int numRefIndexs = srcPatVar.GetNumPinReferences(type);
                for (int refIndex = 0; refIndex < numRefIndexs; ++refIndex) {
                    const UTL::PinML refPins = srcPatVar.GetPinReferencePins(type, refIndex);
                    utl_IPinML iPins = UTL_GetInternalPinML(refPins);
                    iPins.SetFilter(getHwType());
                    const LTXC::Core::Resource& sliceFilteredRsrc = iPins.GetFilteredTesterBusResource();
                    if (sliceFilteredRsrc.any()) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Nothing to do.  Segment order table memory is allocated just before loading it in ExecPrep().
bool MP_PatternExec::
Allocate()
{
    Region_Timer rt("MP_PatternExec::Allocate()", __FILE__, __LINE__, 0);
    StringS tempBurstName = _burstExecSupport.GetFullName();
    const char* burstName = tempBurstName;

    if (_debugPrint)
        printf("MP_PatternExec::Allocate(): Burst \"%s\" (burstId 0x%x), this: %p\n", burstName, _burstId, this);		// 32_to_64_porting

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _allocateTransactionCount) {
        if (_debugPrint)
            printf("    Skipping: Up-to-date\n");
        return true;
    }

    // Obtain the scanSetupId for this burst, which is assigned by the BurstLoader.
    // Verify that the scanSetupId is the same for all scan patterns in the burst, which indirectly
    // checks that the set of scan pins is the same for all patterns in the burst.
    _scanSetupId = -1;
    int numRows = _burstExecSupport.GetNumRows();
    for (int row = 0; row < numRows; row++) {
        UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
        if (patSupport.Valid()) {
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                if (!validDigitalSlice(*dsIter)) continue;
                UTLSrcPatVarSupport srcPatVar = patSupport.GetSourcePatternVar(*dsIter);
                if (srcPatVar.Valid()) {
                    if (srcPatVar.GetPatternSize(UTL_ScanBlk) > 0) {    // pattern has scan
                        MP_PatternLV* patLV = getPatternLV(*dsIter, patSupport);
                        if (patLV != NULL) {
                            if (_scanSetupId < 0) {
                                _scanSetupId = patLV->GetScanConfigId();
                            }
                            else {
                                int scanSetupId = patLV->GetScanConfigId();
                                if (_scanSetupId != scanSetupId) {
                                    char errMsg[1000];
                                    sprintf(errMsg, "MP: Scan pins are not the same for all patterns in Burst \"%s\"", burstName);
                                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                                    return false;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (hasDspControlRefs(UTL_PAT_REF_Capture) && (!UTLRuntimeSupport::TestAndCheckoutLicense("DSP"))) {
        char errMsg[1000];
        sprintf(errMsg, "Pattern Execution of \"%s\" contains use of DSP capture feature but this tester does not have a DSP license.\nCannot continue.", burstName);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
        return false;        
    }
    _allocateTransactionCount = transCount;
    return true;
}

// Create a BurstSetup for this burst (or single row execution) if the PatternBurst transaction count
// has changed since the last time this method was called on the selected BurstSetup object.  Also
// rebuilds and reloads segment order tables to pattern memory.  Validates that overall burst usage
// doesn't exceed the maximum size for any table.
bool MP_PatternExec::
ExecPrep()
{
    Region_Timer rt("MP_PatternExec::ExecPrep()", __FILE__, __LINE__, 0);
    StringS tempBurstName = _burstExecSupport.GetFullName();
    const char* burstName = tempBurstName;
    bool status = true;

    if (_debugPrint)
        printf("MP_PatternExec::ExecPrep(): Burst \"%s\" (burstId 0x%x), this: %p\n", burstName, _burstId, this);		// 32_to_64_porting

    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;
    MP_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        char errMsg[1000];
        sprintf(errMsg, "Internal error in MP_PatternExec::ExecPrep(): Can't get burst setup for Burst \"%s\"", burstName);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
        return false;
    }

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == burstSetup->_execPrepTransactionCount) {
        if (_debugPrint)
            printf("    Skipping: Up-to-date\n");
        return true;
    }

    // delete any previous slice setup data, then build new slice setup data
    burstSetup->deleteSliceSetups();
    int fromPatRow = (patRow < 0) ? 0 : patRow;
    int toPatRow = (patRow < 0) ? _burstExecSupport.GetNumRows() - 1 : patRow;
    status = buildSegmentOrderTables(*burstSetup, fromPatRow, toPatRow);
    if (status == true) {
        status = buildJumpTable(*burstSetup, fromPatRow, toPatRow);
    }

    // load segment order tables to pattern memory
    if (status == true) {
        status = loadSegmentOrderTables(*burstSetup);
    }

    if (status == true) {
        burstSetup->_execPrepTransactionCount = transCount;
    }
    return status;
}

// Prepare registers to execute a burst, including address pointers to segment tables and loading of
// jump tables.  The burst is actually started later by sending a trigger from the global digital driver.
bool MP_PatternExec::
Execute()
{
    Region_Timer rt("MP_PatternExec::Execute()", __FILE__, __LINE__, 0);
    const char* burstName = (const char *)(_burstExecSupport.GetName());
    bool status = true;
    char errMsg[1000];

    if (_debugPrint)
        printf("MP_PatternExec::Execute(): Burst \"%s\" (burstId 0x%x), this: %p\n", burstName, _burstId, this);	// 32_to_64_porting

    // Run Evaluate(), Allocate(), and ExecPrep() in case an incremental edit of the pattern burst requires
    // updating the BurstSetup. This will do nothing (and return true) if the burst setup is already up to date.
    if (Evaluate() == false || Allocate() == false || ExecPrep() == false) {
        if (_debugPrint)
            printf("    Skipping: Evaluate(), Allocate(), or ExecPrep() failed\n");
        return false;
    }

    bool noException = false;
    try {

        // If scan is used, setup the scan configuration registers on all MP scan tester channels (across all digital slices).
        if (_scanSetupId >= 0) {
            MP_ScanSetup *scanSetup = MP_ScanSetup::getScanSetup(_scanSetupId);
            if (scanSetup == NULL) {
                sprintf(errMsg, "Internal error in MP_PatternExec::Execute(): Can't find scan setup for Burst \"%s\"", burstName);
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                status = false;
            }
            else {
                status &= scanSetup->Execute();
            }
        }

        int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
        if (patRow < -1) patRow = -1;
        MP_PatternExec::BurstSetup *burstSetup = findBurstSetup(patRow + 1);
        if (burstSetup == NULL) {
            sprintf(errMsg, "Internal error in MP_PatternExec::Execute(): Can't find burst setup for Burst \"%s\"", burstName);
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
            return false;
        }
    
        Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    
        // Iterate through the digital slices for this burst and set registers if they've changed since last programmed.
        MP_PatSeqHwAccess seqAccess;
        int dsIdx = 0;
        UTLDigitalSliceIter dsIter = _burstExecSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            if (!validDigitalSlice(*dsIter)) continue;

            // Setup hardware segments within a slice.  All slice resources are set the same.
            MP_PatternExec::SliceSetup* sliceSetup = burstSetup->getSliceSetup(dsIdx++);
            if (sliceSetup != NULL) {

                // Extract setup that depends on runtime modifiers; results are stored to SliceSetup data.
                status &= sliceSetup->extractRuntimeSetup(_burstExecSupport, *dsIter);

                for (Core::SegmentRsrcIter segItr(sliceSetup->_segResources); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    // Load hardware registers then start a cache prime operation.
                    // Note: the wait for the prime to complete is not done here because the wait is embedded
                    // in an EventFolder "Start" event request.
                    status &= sliceSetup->loadSetup(reg);

                    // If SPMatch is used set the SP Match mode.
                    if (_useSPMatch) {
                        if (_debugPrint) printf("MP_PatternExec::Execute(): Setting up SPMatchMode %s\n",
                                                _spMatchCmpDrv ? "CMP_DRV" : "CMP");
                        seqAccess.setSPMatchMode(reg, _spMatchCmpDrv);
                    }
                }
            }
            else {
                sprintf(errMsg, "Internal error in MP_PatternExec::Execute(): Can't find slice setup for digital domain \"%s\", data ratio %d.",
                    (const char *) ((*dsIter).GetDomainName()), (*dsIter).GetDataRatio());
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                status = false;
            }
        }

        // Wait for prime to be done on all MP instruments
        dsIdx = 0;
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            if (!validDigitalSlice(*dsIter)) continue;
            MP_PatternExec::SliceSetup* sliceSetup = burstSetup->getSliceSetup(dsIdx++);
            if (sliceSetup != NULL) {
                for (Core::SegmentRsrcIter segItr(sliceSetup->_segResources); !segItr.atEnd(); ++segItr) {
                    reg.setResource(segItr.getFirstResourceItem());
                    seqAccess.waitForPrimeDone(reg);
                }
            }
        }

        noException = true;
        if (_debugPrint)
            debugDump(stdout, 0);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}

// Dump member data and subordinate class member data
void MP_PatternExec::
debugDump(FILE *fp, int indent) const
{
    StringS tempBurstName = _burstExecSupport.GetFullName();
    const char* burstName = tempBurstName;
    fprintf(fp, "%sDump of MP_PatternExec for burst \"%s\" (burstId = 0x%x):\n", Indent(indent), burstName, _burstId);
    fprintf(fp, "%sLastSetupIdx = %d\n", Indent(indent+2), _lastSetupIdx);
    fprintf(fp, "%sScanSetupId = %d\n", Indent(indent+2), _scanSetupId);
    fprintf(fp, "%sUseSPMatch = %s\n", Indent(indent+2), (!_useSPMatch ? "false" : _spMatchCmpDrv ? "true. mode = CMP_DRV" : "true. mode = CMP"));
    fprintf(fp, "%sMaxDataRatio = %d\n", Indent(indent+2), _maxDataRatio);
    fprintf(fp, "%sEvaluate TransactionCount = %d\n", Indent(indent+2), _evaluateTransactionCount);
    fprintf(fp, "%sAllocate TransactionCount = %d\n", Indent(indent+2), _allocateTransactionCount);
    int ds_size = _digSlices.size();
    fprintf(fp, "%s_digSlices.size()  = %d, [", Indent(indent+2), ds_size);
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter) {
        UTLDigitalSlice ds = *dsIter;
        fprintf(fp, " (domainId = %d, dataRatio = %d)", ds.GetDomainId(), ds.GetDataRatio());
    }
    fprintf(fp, " ]\n");


    // dump burst setups / slice setups
    int size = _burstSetups.size();
    for (int i = 0; i < size; ++i) {
        if (_burstSetups[i] != NULL) {
            fprintf(fp, "%sDump of BurstSetup %d:\n", Indent(indent+2), i);
            _burstSetups[i]->debugDump(fp, indent+4); 
            fprintf(fp, "%sEnd Dump of BurstSetup %d\n", Indent(indent+2), i);  //SPR 161389 
        }
    }

    // dump scan setup, if applicable
    MP_ScanSetup *scanSetup = MP_ScanSetup::getScanSetup(_scanSetupId);
    if (scanSetup != NULL) {
        scanSetup->debugDump(fp, indent + 2);
    }
    fprintf(fp, "%sEnd Dump of MP_PatternExec (burstId = 0x%x):\n", Indent(indent), _burstId);
}

// ------------------------------------------------------------------------------------------------
//                                      Class MP_PatternExec::BurstSetup
// ------------------------------------------------------------------------------------------------

// Delete all contained SliceSetups
void MP_PatternExec::BurstSetup::
deleteSliceSetups()
{
    for (std::vector<MP_PatternExec::SliceSetup *>::iterator iter = _sliceSetups.begin(); iter != _sliceSetups.end(); ++iter) {
        delete *iter;
    }
    _sliceSetups.clear();
}

// Get pointer to an existing SliceSetup given an index.  Returns NULL if entry is not found.
MP_PatternExec::SliceSetup* MP_PatternExec::BurstSetup::
findSliceSetup(int idx) const
{
    return (idx >= 0 && idx < _sliceSetups.size()) ? _sliceSetups[idx] : NULL;
}

// Get pointer to a burstSetup given an index.  Creates an instance of SliceSetup if not found.
MP_PatternExec::SliceSetup* MP_PatternExec::BurstSetup::
getSliceSetup(int idx)
{
    if (idx >= 0) {
        if (idx >= _sliceSetups.size())
            _sliceSetups.resize(idx + 1);
        if (_sliceSetups[idx] == NULL)
            _sliceSetups[idx] = new MP_PatternExec::SliceSetup(_patternExec);
        return _sliceSetups[idx];
    }
    return NULL;
}

void MP_PatternExec::BurstSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sAllocate TransactionCount = %d\n", Indent(indent), _allocateTransactionCount);
    fprintf(fp, "%sExecPrep TransactionCount = %d\n", Indent(indent), _execPrepTransactionCount);

    int size = _sliceSetups.size();
    for (int i = 0; i < size; ++i) {
        if (_sliceSetups[i] != NULL)  {
            fprintf(fp, "%sDump of SliceSetup %d:\n", Indent(indent), i);
            _sliceSetups[i]->debugDump(fp, indent+2);
            fprintf(fp, "%sEnd Dump of SliceSetup %d\n", Indent(indent), i); //SPR 161389 
        }
    }
}

// ------------------------------------------------------------------------------------------------
//                                      Class MP_PatternExec::SliceSetup
// ------------------------------------------------------------------------------------------------

// Extract runtime modifier setup for a given slice
bool MP_PatternExec::SliceSetup::
extractRuntimeSetup(const UTLBurstExecSupport& burstExecSupport, const UTLDigitalSlice& slice)
{
    bool status = true;

    // set default setup values
    _useDatalog = false;
    _collectSize = 0;
    _useIgnoreCount = false;
    _ignoreCount = 0;
    _useStopOnCount = false;
    _stopOnCount = 0;
    _KAPStartAddr = 0;
    _KAPNumSeqInstr = 0;

    // extract values from test method API parameters
    UTL_PB_RTVFlags rtvFlags = burstExecSupport.GetRTVFlags();
    switch (UTLBurstExecSupport::GetActiveTask()) {
        
        case UTL_BURST_START:               // StartPattern()
        case UTL_BURST_TEST:                // TestPattern()
        {
            // Setup for data logging if needed
            _collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
            _useDatalog = (_collectSize > 0);

            // deliberate fall through
        }
        
        case UTL_BURST_EXEC:            // ExecutePattern()
        case UTL_BURST_CAP_FAIL:        // CaptureFailCycles()
        case UTL_BURST_CAP_ALL:         // CaptureAllCycles()
        {
            // Handle the optional IgnoreCount parameter.  UTLBurstExecSupport::GetIgnoreCount() returns
            // either the IgnoreCount specified in a named PatternSetup burst definition, or the IgnoreCount
            // given in an API call, which overrides the value in the burst definition.
            _useIgnoreCount |= ((rtvFlags & UTL_PB_IGNCNT_CHANGE) != 0);
            if (_useIgnoreCount) {
                _ignoreCount = burstExecSupport.GetIgnoreCount(slice);
                if (_ignoreCount < 0)
                    _ignoreCount = 0;
                if (_ignoreCount > 0) {
                    // value is rounded down and converted to sequencer cycles
                    _ignoreCount = _ignoreCount/8;
                }
            }
    
            // Handle the optional StopOnCount parameter, which comes from the PatternSetup burst definition.
            // StopOnCount only applies when these user APIs are used with a named burst (including those bursts
            // containing only a single pattern).  StopOnCount does not apply when these APIs are used with a
            // single named pattern.
            _useStopOnCount |= ((rtvFlags & UTL_PB_STPCNT_CHANGE) != 0);
            if (_useStopOnCount) {
                _stopOnCount = burstExecSupport.GetStopOnCount(slice);
                if (_stopOnCount < 0)
                    _stopOnCount = 0;
                if (_stopOnCount > 0) {
                    // value is rounded up and converted to sequencer cycles
                    _stopOnCount = (_stopOnCount+7)/8;
                }
            }

            if (_collectSize > maxFailCaptures) {
                char errMsg[256];
                sprintf (errMsg, "MP_PatternExec::extractRuntimeSetup() invalid parameters _collectSize (%d) > %d.", _collectSize, maxFailCaptures);
                UTL_ReportError(UTL_ERR_GENERIC_WARNING,errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                _collectSize = maxFailCaptures;
            }
        }
        break;

        default:
            break;
    }

    // If burst uses a keep-alive pattern, and the value has changed since last setup, then get the KAP start
    // address and number of vectors.  This can't be done in ExecPrep() because the user can change the
    // keep-alive pattern at any time in a test method via SetKeepAlivePattern().
    if (burstExecSupport.HasKeepAliveReference()) {
        UTLPatternSupport kaPatSupport = burstExecSupport.GetKeepAlivePattern();
        if (kaPatSupport.Valid()) {
            MP_PatternLV *patLV = MP_PatternExec::getPatternLV(slice, kaPatSupport);
            if (patLV != NULL) {
                // get KAP start address and number of sequencer instructions (user vectors / 8)
                _KAPNumSeqInstr = patLV->GetPatternSize() / 8;
                int pid = patLV->GetParallelPID();

                bool patInKA(false);
                utl_IPinML iPins = UTL_GetInternalPinML(burstExecSupport.GetPins(slice));
                iPins.SetFilter(utl_HWAttr(getHwType()));
                const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());
                if (mpRsrcs.any()) {
                    MP_PatSeqHwAccess seqAccess;
                    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
                    for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                        reg.setResource(segItr.getFirstResourceItem());
                        bool seqInKeepAlive = seqAccess.isSeqInKeepAlive(reg);
                        if(seqAccess.isSeqInKeepAlive(reg)) {
                            patInKA = true;
                            break;
                        }
                    }
                }

                if(patInKA == false) {
                    // Cache the KAP pattern 
                    cachedKapId[slice] = pid;
                }
                else {
                    // Check that the current KAP pattern matches the last cached one.
                    if(pid != cachedKapId[slice]) {
                        MP_PatternLV *cachedKapPatLV(MP_PatternLVManager::Instance()->GetParallelPatternPid(cachedKapId[slice]));
                        std::string kapPatName(patLV->GetName());
                        std::string cachedKapPatName((cachedKapPatLV != NULL) ? cachedKapPatLV->GetName() : "unknown");
                        std::string burstMode((burstExecSupport.GetBurstMode() == UTL_PB_BURST_OBJ) ? "burst" : "pattern");
                        std::string burstName(burstExecSupport.GetFullName());
                        std::stringstream msg;
                        msg << "Unable to execute " << burstMode
                            << " \"" << burstName << "\"."
                            << " While the MP instrument is in keep alive mode,"
                            << " the instrument does not support the ability to switch to a different"
                            << " keep alive pattern for a subsequent burst."
                            << " The previous burst terminated with keep alive pattern \"" << cachedKapPatName << "\","
                            << " while this burst is configured to terminate with keep alive pattern \"" << kapPatName << "\".";
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
                        status = false;
                    }
                }

                unsigned int kapNumWrds;    // unused
                if (MP_MTDPatternAllocator::Instance()->GetPatternInfo(pid, _KAPStartAddr, kapNumWrds) == false) {
                    std::string kapPatName(patLV->GetName());
                    std::string burstName(burstExecSupport.GetFullName());
                    char errMsg[1000];
                    sprintf (errMsg, "Internal error in MP_PatternExec::extractRuntimeSetup(): Unable to get load address/size for Keep-Alive Pattern \"%s\" in Burst \"%s\".", kapPatName.c_str(), burstName.c_str());
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                    status = false;
                }
            }
        }
        else {
            std::string burstName(burstExecSupport.GetFullName());
            char errMsg[1000];
            sprintf(errMsg, "MP: Burst \"%s\" uses STOP_KA, but no keep-alive pattern has been selected.", burstName.c_str());
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
            status = false;
        }
    }

    return status;
}

// Load a slice setup to the currently established resources for a single hardware segment (board).
// This function is thread-safe and can be multi-threaded with one thread per hardware segment.
bool MP_PatternExec::SliceSetup::
loadSetup(Core::Register &reg) const
{
    bool status = true;
    bool noException = false;
    try {
        MP_PatSeqHwAccess seqAccess;

        if (_useDatalog) {
            if (_debugPrint) printf("MP_PatternExec::Execute(): Setting up Datalog\n");
            status &= setupDatalogging(reg);
        }

        if (_useIgnoreCount) {
            if (_debugPrint) printf("MP_PatternExec::Execute(): Setting up IgnoreCount = %u\n", _ignoreCount);
            seqAccess.setIgnoreFailCount(reg, _ignoreCount);
        }
        
        if (_useStopOnCount) {
            if (_debugPrint) printf("MP_PatternExec::Execute(): Setting up StopCount = %u\n", _stopOnCount);
            seqAccess.setStopOnCount(reg, _stopOnCount);
        }

        // clear all cache load enable bits; only those caches used will be enabled by the following cache setups
        seqAccess.clearCacheLoadEnables(reg);
    
        // enable/disable keep-alive pattern based on whether _KAPNumSeqInstr > 0
        if (_KAPNumSeqInstr > 0) {
            if (_debugPrint) printf("MP_PatternExec::Execute(): Setting up Keep-Alive\n");
            seqAccess.setKeepAliveCacheLoadAddr(reg, _KAPStartAddr, _KAPNumSeqInstr);
        }
        seqAccess.setKeepAliveEnable(reg, _KAPNumSeqInstr > 0);

        // set segment order cache and jump cache pointers
        _parallelSegmentTable.setCacheLoadPtrs(reg);
        _scanSegmentTable.setCacheLoadPtrs(reg);
        _jmpTable.setCacheLoadPtrs(reg);
        _jmpTable.setVectorJmpIndexes(reg);
    
        // cache pointers are now setup, so issue the "prime directive"
        seqAccess.primeCaches(reg);

        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}

// Setup registers that apply to datalogging (data capture).  This will only be called if
// datalogging is enabled by the user.  All digital slices are setup the same for datalogging.
bool MP_PatternExec::SliceSetup::
setupDatalogging(Core::Register &reg) const
{
    bool noException = false;
    try {
        MP_PatCaptHwAccess captAccess;

        // flush any cached data from a previous capture so it won't show up at the beginning of this one
        captAccess.flushCaptCache(reg);

        // reset the capture subsystem
        captAccess.resetCaptStoreEngine(reg);

        // for datalog, always start fail capture at capture memory address zero
        captAccess.setFailCaptStartAddress(reg, 0);

        // for datalog, always capture cycles starting from the beginning of the burst
        captAccess.setCaptStartCycle(reg, 0);

        // set maximum number of failing cycles to capture
        captAccess.setFailCaptMaxSampleCount(reg, maxFailCaptures);

        // for datalog, never capture data inside a match loop
        captAccess.setCaptMatchCycleEnable(reg, false);

        // For datalog, conditionally capture both FC and DC, based on the SOT FC/DC enables and the
        // per-vector FC/DC enables.  If at any time both fail capture and data capture are dynamically
        // enabled, the hardware will give precedence to data capture, meaning that fail capture will
        // not be allowed for that cycle.
        // TODO: captAccess.setCaptQualifyModes(reg, MP_CAPT_FC_COND, MP_CAPT_DC_COND);
        captAccess.setCaptQualifyModes(reg, MP_CAPT_FC_COND, MP_CAPT_DC_COND);

        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return noException;
}

void MP_PatternExec::SliceSetup::
debugDump(FILE *fp, int indent) const
{
    _parallelSegmentTable.debugDump(fp, indent);
    _scanSegmentTable.debugDump(fp, indent);
    _jmpTable.debugDump(fp, indent);
    fprintf(fp, "%sResources = ", Indent(indent+2));
    std::cout << _resources << std::endl;
    fprintf(fp, "%sSegment Resources = ", Indent(indent+2));
    std::cout << _segResources << std::endl;
    fprintf(fp, "%sCollectSize = %d, Write register: %s\n", Indent(indent), _collectSize, _useDatalog ? "true" : "false");
    fprintf(fp, "%sIgnoreCount = %d, Write register: %s\n", Indent(indent), _ignoreCount, _useIgnoreCount ? "true" : "false");
    fprintf(fp, "%sStopOnCount = %d, Write register: %s\n", Indent(indent), _stopOnCount, _useStopOnCount ? "true" : "false");
    fprintf(fp, "%sKeep Alive Start Addr = 0x%x (%u)\n", Indent(indent), _KAPStartAddr, _KAPStartAddr);
    fprintf(fp, "%sKeep Alive Num Seq Instr = %u\n", Indent(indent), _KAPNumSeqInstr);
}

// ------------------------------------------------------------------------------------------------
//                                      Class MP_ParallelSegmentTable
// ------------------------------------------------------------------------------------------------

MP_ParallelSegmentTable::
~MP_ParallelSegmentTable()
{
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        delete _table[i];
    }
    if (_tablePatMemId >= 0) {
        MP_MTDPatternAllocator* patAlloc = MP_MTDPatternAllocator::Instance();
        if (patAlloc != NULL) {
            patAlloc->DeallocPattern(_tablePatMemId);
            patAlloc->FreePid(_tablePatMemId);
        }
    }
}

// Add segment table entry.  Max number of entries is 1024.  Returns false with no action if table is full.
bool MP_ParallelSegmentTable::
addSegment(unsigned int startPageAddr, unsigned int startPageOffset,
           unsigned int stopPageAddr, unsigned int stopPageOffset,
           unsigned int jumpCacheOffset, unsigned int repeatCnt,
           bool ignoreFail, bool subRate, bool lastSegment)
{
    if (_table.size() < maxSOTSize) {
        _table.push_back(new ParallelPatSegment(startPageAddr, startPageOffset, stopPageAddr, stopPageOffset,
                                                jumpCacheOffset, repeatCnt,
                                                ignoreFail, subRate, lastSegment));
        return true;
    }
    return false;
}

// load table into pattern DRAM memory (build memory image and load)
bool MP_ParallelSegmentTable::
loadToDRAM(const std::vector<unsigned int>& boardIds, const Core::Resource& resources, bool loadFromTop)
{
    Region_Timer rt( "MP_ParallelSegmentTable::loadToDRAM", __FILE__, __LINE__, 0 );

    bool status = true;
    int numPats = _table.size();
    if (numPats < 1)
        return status;          // nothing to do

    // build Segment Order Table buffer
    unsigned int numBufWrds = numPats * wrdsPerSegment;
    unsigned int buffer[numBufWrds];                    // put on stack; assumes size is reasonable
    unsigned int *buf = buffer;
    for (int i = 0; i < numPats; ++i) {
        ParallelPatSegment *seg = _table[i];

        if (seg != NULL) {
            unsigned int attr = 0;
            // Encode segment attributes on the first segment only.  Simply inherit those same setting on each
            // subsequent segment.  The inherit field attributes are 00, so do nothing to the 'attr' value
            // except on the first segment.
            if (i == 0) {
                attr |= initOnFailCapt | initOffDataCapt;
                attr |= (seg->_ignoreFail) ? initOffIgnFail : disableIgnFail;
                attr |= (seg->_subRate) ? initOnSubRate : disableSubRate;
            }

            *buf++ = seg->_startPageAddr & segPageAddrMask;

            unsigned int startPageOffset = seg->_startPageOffset & segStartPageOffsetMask;
            unsigned int jumpCacheOffset = (seg->_jumpCacheOffset & segJumpOffsetMask) << segJumpOffsetShift;
            *buf++ = startPageOffset | jumpCacheOffset | attr | segParallelType;

            *buf++ = seg->_stopPageAddr & segPageAddrMask;

            unsigned int stopPageOffset = seg->_stopPageOffset & segStopPageOffsetMask;
            unsigned int repeatCnt = (seg->_repeatCnt & segRepeatMask) << segRepeatShift;
            unsigned int lastSegment = seg->_lastSegment ? segEndFlag : 0;
            *buf++ = stopPageOffset | repeatCnt | lastSegment;
        }
        else {
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP_ParallelSegmentTable::loadToDRAM(): segment pointer is NULL");
            status = false;
        }
    }

    // Allocate pattern memory for table.
    MP_MTDPatternAllocator* patAlloc = MP_MTDPatternAllocator::Instance();
    _tablePatMemId = patAlloc->AllocPid();
    unsigned int neededSize = numBufWrds;
    bool status1 = patAlloc->AllocPattern(boardIds, neededSize, _tablePatMemId, MP_PatternExec::getSOTAddrModulo(), loadFromTop);
    if (status1 == false) {
        std::stringstream msg;
        msg << "MP_ParallelSegmentTable::loadToDRAM(): Pattern allocation returned error \'"
            << patAlloc->GetErrorString()
            << "\' for parallel segment order table.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
        status = false;
    }
    bool status2 = patAlloc->GetPatternInfo(_tablePatMemId, _tableLoadAddr, neededSize);
    if (status2 == false) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "MP_ParallelSegmentTable::loadToDRAM(): Unable to get pattern info for parallel segment order table.");
        status = false;
    }
    _tableNumEntries = numPats;

    bool noException = false;
    try {

        // write buffer to DRAM on instrument hardware segments (not pattern segments, as above)
        Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
        for (Core::SegmentRsrcIter segItr(resources); !segItr.atEnd(); ++segItr) {

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(segItr.getFirstResourceItem());
                    MP_PatMemHwAccess().loadBufferToPatMemory(reg, *buffer, numBufWrds, _tableLoadAddr, useDma);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt& err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }

        }
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}

// set cache load pointers; may throw exception from HwAccess layer
void MP_ParallelSegmentTable::
setCacheLoadPtrs(Core::Register& reg) const
{
    if (_tableNumEntries > 0)
        MP_PatSeqHwAccess().setParallelSegTableLoadAddr(reg, _tableLoadAddr, _tableNumEntries);
}

// dump member data
void MP_ParallelSegmentTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of MP_ParallelSegmentTable:\n", Indent(indent));
    fprintf(fp, "%sTablePatMemId = %d\n", Indent(indent+2), _tablePatMemId);
    fprintf(fp, "%sTableLoadAddr = 0x%x (%u)\n", Indent(indent+2), _tableLoadAddr, _tableLoadAddr);
    fprintf(fp, "%sTableNumEntries = %u\n", Indent(indent+2), _tableNumEntries);
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        if (_table[i] != NULL) {
            fprintf(fp, "%sSegment %d:\n", Indent(indent+2), i);
            fprintf(fp, "%sStartPageAddress = 0x%x (%u)\n", Indent(indent+4),
                _table[i]->_startPageAddr, _table[i]->_startPageAddr);
            fprintf(fp, "%sStartPageOffset = %u\n", Indent(indent+4), _table[i]->_startPageOffset);
            fprintf(fp, "%sStopPageAddress = 0x%x (%u)\n", Indent(indent+4),
                _table[i]->_stopPageAddr, _table[i]->_stopPageAddr);
            fprintf(fp, "%sStopPageOffset = %u\n", Indent(indent+4), _table[i]->_stopPageOffset);
            fprintf(fp, "%sJumpCacheOffset = %u\n", Indent(indent+4), _table[i]->_jumpCacheOffset);
            fprintf(fp, "%sRepeatCount = %u\n", Indent(indent+4), _table[i]->_repeatCnt);
            fprintf(fp, "%sIgnoreFail = %s\n", Indent(indent+4), _table[i]->_ignoreFail ? "true" : "false");
            fprintf(fp, "%sSubRate = %s\n", Indent(indent+4), _table[i]->_subRate ? "true" : "false");
            fprintf(fp, "%sLastSegment = %s\n", Indent(indent+4), _table[i]->_lastSegment ? "true" : "false");
        }
    }
    fprintf(fp, "%sEnd Dump of MP_ParallelSegmentTable\n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class MP_ScanSegmentTable
// ------------------------------------------------------------------------------------------------

MP_ScanSegmentTable::
~MP_ScanSegmentTable()
{
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        delete _table[i];
    }
    if (_tablePatMemId >= 0) {
        MP_MTDPatternAllocator* patAlloc = MP_MTDPatternAllocator::Instance();
        if (patAlloc != NULL) {
            patAlloc->DeallocPattern(_tablePatMemId);
            patAlloc->FreePid(_tablePatMemId);
        }
    }
}

// Add segment table entry.  Max number of entries is 1024.  Returns false with no action if table is full.
bool MP_ScanSegmentTable::
addSegment(unsigned int startAddr, unsigned int maxNumScanPins,
           unsigned int totalChainLength, bool lastSegment)
{
    if (_table.size() < maxSOTSize) {
        _table.push_back(new ScanPatSegment(startAddr, maxNumScanPins, totalChainLength, lastSegment));
        return true;
    }
    return false;
}

// load table into pattern DRAM memory (build memory image and load)
bool MP_ScanSegmentTable::
loadToDRAM(const std::vector<unsigned int>& boardIds, const Core::Resource& resources, bool loadFromTop)
{
    Region_Timer rt( "MP_ScanSegmentTable::loadToDRAM", __FILE__, __LINE__, 0 );

    bool status = true;
    int numPats = _table.size();
    if (numPats < 1)
        return status;          // nothing to do

    // build Segment Order Table buffer
    unsigned int numBufWrds = numPats * wrdsPerSegment;
    unsigned int buffer[numBufWrds];                    // put on stack; assumes size is reasonable
    unsigned int *buf = buffer;
    int tableNch(-1);
    for (int i = 0; i < numPats; ++i) {
        ScanPatSegment *seg = _table[i];

        if (seg != NULL) {
            *buf++ = seg->_startAddr;
            unsigned int maxNumScanPins = seg->_maxNumScanPins & segNumScanPinsMask;
            *buf++ = maxNumScanPins | segScanType;
            *buf++ = 0;
            unsigned int totalChainLength = seg->_totalChainLength & segScanChainLengthMask;
            unsigned int lastSegment = seg->_lastSegment ? segEndFlag : 0;
            *buf++ = totalChainLength | lastSegment;
            if(tableNch == -1)
                tableNch = maxNumScanPins;
            else if (tableNch != maxNumScanPins) {
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP_ScanSegmentTable::loadToDRAM(): maxNumScanPins mismatch");
                status = false;
            }
        }
        else {
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP_ScanSegmentTable::loadToDRAM(): segment pointer is NULL");
            status = false;
        }
    }

    _tableNch = 0;
    if(tableNch != -1)
        _tableNch = (unsigned int) tableNch;

    // Allocate pattern memory for table.
    MP_MTDPatternAllocator* patAlloc = MP_MTDPatternAllocator::Instance();
    _tablePatMemId = patAlloc->AllocPid();
    unsigned int neededSize = numBufWrds;
    bool status1 = patAlloc->AllocPattern(boardIds, neededSize, _tablePatMemId, MP_PatternExec::getSOTAddrModulo(), loadFromTop);
    if (status1 == false) {
        std::stringstream msg;
        msg << "MP_ScanSegmentTable::loadToDRAM(): Pattern allocation returned error \'"
            << patAlloc->GetErrorString()
            << "\' for scan segment order table.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
        status = false;
    }
    bool status2 = patAlloc->GetPatternInfo(_tablePatMemId, _tableLoadAddr, neededSize);
    if (status2 == false) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "MP_ScanSegmentTable::loadToDRAM(): Unable to get pattern info for scan segment order table.");
        status = false;
    }
    _tableNumEntries = numPats;

    bool noException = false;
    try {

        // write buffer to DRAM on instrument hardware segments (not pattern segments, as above)
        Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
        for (Core::SegmentRsrcIter segItr(resources); !segItr.atEnd(); ++segItr) {
            
            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(segItr.getFirstResourceItem());
                    // MP has just 1 hardware segment so do not need to adjust the number of scan pins 
                    // on a per-hardware-segment basis before writing to the segment memory.
                    MP_PatMemHwAccess().loadBufferToPatMemory(reg, *buffer, numBufWrds, _tableLoadAddr, useDma);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt& err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }

        }
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}

// set cache load pointers; may throw exception from HwAccess layer
void MP_ScanSegmentTable::
setCacheLoadPtrs(Core::Register& reg) const
{
    if (_tableNumEntries > 0)
        MP_PatSeqHwAccess().setScanSegTableLoadAddr(reg, _tableLoadAddr, _tableNumEntries, _tableNch);
}

// dump member data
void MP_ScanSegmentTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of MP_ScanSegmentTable:\n", Indent(indent));
    fprintf(fp, "%sTablePatMemId = %d\n", Indent(indent+2), _tablePatMemId);
    fprintf(fp, "%sTableLoadAddr = 0x%x (%u)\n", Indent(indent+2), _tableLoadAddr, _tableLoadAddr);
    fprintf(fp, "%sTableNumEntries = %u\n", Indent(indent+2), _tableNumEntries);
    fprintf(fp, "%sTableNumNch = %u\n", Indent(indent+2), _tableNch);
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        if (_table[i] != NULL) {
            fprintf(fp, "%sSegment %d:\n", Indent(indent+2), i);
            fprintf(fp, "%sStartAddress = 0x%x (%u)\n", Indent(indent+4), _table[i]->_startAddr, _table[i]->_startAddr);
            fprintf(fp, "%sMaxNumScanPins = %u\n", Indent(indent+4), _table[i]->_maxNumScanPins);
            fprintf(fp, "%sTotalChainLength = %u\n", Indent(indent+4), _table[i]->_totalChainLength);
            fprintf(fp, "%sLastSegment = %s\n", Indent(indent+4), _table[i]->_lastSegment ? "true" : "false");
        }
    }
    fprintf(fp, "%sEnd Dump of MP_ScanSegmentTable\n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class MP_JmpTable
// ------------------------------------------------------------------------------------------------

// Add table entry.  Max number of entries is 12.  Returns false with no action if table full.
// Supports multiple jump micro-instructions to the same target address by sharing the same jump
// target cache among them.
bool MP_JmpTable::
add(unsigned int jmpFromAddr, unsigned int jmpToPageAddr, unsigned int jmpToPageOffset)
{
    if (_jmpTargetToSrcMap.size() < maxNumJumpCaches) {
        // add empty JmpFromAddrList to map if not already present, otherwise, return reference to the JmpFromAddrList
        JmpFromAddrList& jmpFromAddrList = _jmpTargetToSrcMap[std::make_pair(jmpToPageAddr, jmpToPageOffset)];

        // Add "from" address to the list.  If the caller adds the same address to the list twice, it's harmless.
        jmpFromAddrList.push_back(jmpFromAddr);
        return true;
    }
    return false;
}

// set cache load pointers; may throw exception from HwAccess layer
void MP_JmpTable::
setCacheLoadPtrs(Core::Register& reg) const
{
    // caches are assigned in the order of increasing target addresses
    JmpTargetToSrcMap::const_iterator iter = _jmpTargetToSrcMap.begin();
    for (int cacheIdx = 4; iter != _jmpTargetToSrcMap.end(); ++iter, cacheIdx++) { // caches for Jumps are 4 to 15
        unsigned int jmpToPageAddr = iter->first.first;
        MP_PatSeqHwAccess().setJumpTableCacheLoadAddr(reg, jmpToPageAddr, cacheIdx, true);
    }
}

// Insert jump table index into "jmpFromAddr" parallel vector locations.  There's no need to
// remember/restore the previous vector index field values since they will be updated as part
// of setting up for each burst in which they participate.  May throw exception from HwAccess layer.
void MP_JmpTable::
setVectorJmpIndexes(Core::Register& reg) const
{
    // caches are assigned in the order of increasing target addresses
    JmpTargetToSrcMap::const_iterator iter = _jmpTargetToSrcMap.begin();
    for (int cacheIdx = 4; iter != _jmpTargetToSrcMap.end(); ++iter, cacheIdx++) { // caches for Jumps are 4 to 15
        unsigned int jmpToPageOffset = iter->first.second;
        unsigned int operand = ((cacheIdx & 0x1f) << 8) | (jmpToPageOffset & 0x7f);

        // insert cacheIdx and jump cache offset into each Jump micro-instruction
        JmpFromAddrList jmpFromAddrList = iter->second;
        JmpFromAddrList::const_iterator listIter = jmpFromAddrList.begin();
        for ( ; listIter != jmpFromAddrList.end(); ++listIter) {
            unsigned int jmpFromAddr = *listIter;
            MP_PatMemHwAccess().setOperand(reg, jmpFromAddr, operand);
        }
    }
}

unsigned int  MP_JmpTable::
getSize() const
{
    return _jmpTargetToSrcMap.size();
}

// dump member data
void MP_JmpTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of MP_JmpTable:\n", Indent(indent));

    JmpTargetToSrcMap::const_iterator iter = _jmpTargetToSrcMap.begin();
    for (int cacheIdx = 4; iter != _jmpTargetToSrcMap.end(); ++iter, cacheIdx++) { // caches for Jumps are 4 to 15
        unsigned int jmpToPageAddr = iter->first.first;
        unsigned int jmpToPageOffset = iter->first.second;
        fprintf(fp, "%sJump Cache %d: JmpToPageAddr = 0x%x (%u), JmpToPageOffset = %u\n",
            Indent(indent+2), cacheIdx, jmpToPageAddr, jmpToPageAddr, jmpToPageOffset);

        JmpFromAddrList jmpFromAddrList = iter->second;
        JmpFromAddrList::const_iterator listIter = jmpFromAddrList.begin();
        for ( ; listIter != jmpFromAddrList.end(); ++listIter) {
            unsigned int jmpFromAddr = *listIter;
            fprintf(fp, "%sJmpFromAddr = 0x%x (%u)\n", Indent(indent+4), jmpFromAddr, jmpFromAddr);
        }
    }
    fprintf(fp, "%sEnd Dump of MP_JmpTable\n", Indent(indent));
}

// FIXME remove this after it is added to UTLWFCompilerSupport
MP_WFCellType GetPinDirection(int wfcId, int pin, std::vector <int>& gcellids)
{
    MP_WFCellType pin_dir = MP_UNDEFINED;

    UTLWFCompilerSupport parent(wfcId);
    int num_ccells = parent.GetNumCCells(pin);
    for (int cIdx = 0; cIdx < num_ccells; ++cIdx) {
        const UTLCCellSupport &ccell = parent.GetCompositeCell(pin, cIdx);
        int gcellId = ccell.GetGCell().GetID();
        if (std::find(gcellids.begin(), gcellids.end(), gcellId) != gcellids.end()) {
            // gcellId found, so use its direction
            const UTLCCellSupport::UCellAliasInfoStruct cCellInfo = ccell.GetAliasInfo();
            UTLCCellSupport::UCellAliasDirEnum aliasDir = cCellInfo.AliasDirection;
            MP_WFCellType cell_dir = MP_UNDEFINED;
            switch(aliasDir) {
            case UTLCCellSupport::AM_DIR_INPUT:
                cell_dir = MP_INPUTCELL;
                break;
            case UTLCCellSupport::AM_DIR_OUTPUT:
            case UTLCCellSupport::AM_DIR_MASK:
                cell_dir = MP_OUTPUTCELL;
                break;
            }
            if (pin_dir == MP_UNDEFINED) {
                pin_dir = cell_dir;
            }
            else {
                if (((cell_dir == MP_INPUTCELL) && (pin_dir != MP_INPUTCELL)) ||
                    ((cell_dir == MP_OUTPUTCELL) && (pin_dir != MP_OUTPUTCELL))) {
                    // change the IO type to MP_BIDIRECTCELL
                    pin_dir = MP_BIDIRECTCELL;
                    break; // out of for (int cIdx = 0; ...) loop
                }
            }

        }
    }
    return pin_dir;
}


// ------------------------------------------------------------------------------------------------
//                                      Class MP_ScanSetup
// ------------------------------------------------------------------------------------------------

MP_ScanSetup::MP_ScanSetup(const UTLDigitalSlice &digSlice, const utl_IPinML& scanPins, int ldrId) : 
    _dirty(true), 
    _maxNumScanPins(0), 
    _scanPins(scanPins)
{
    // build the scan pins to pin type map, first get a list of the scan pin
    _scanPgidToPinType.clear();
    int digitalid = UTLTestProgSupport::GetActiveDigitalID();
    MP::WFCompiler* wfc = MP::WFCompilerManager::Instance()->GetWFCompiler(digitalid);
    if (wfc != NULL) {
        int wfcId = wfc->GetWFCId();
        UTLBurstLoaderSupport Ldr(ldrId);
        if (Ldr.Valid()) {
            UTLDigitalSliceIter dsIter = Ldr.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                utl_IPinMLIter pinItr = scanPins.Begin();
                for (pinItr = scanPins.Begin(NO_SITES); !pinItr.End(); pinItr++) {
                    int scan_pgid = (*pinItr).GetPgid();
                    std::vector<int> gcellids;
                    Ldr.GetScanGcellIds(digSlice, scan_pgid, gcellids);
                    MP_WFCellType pin_type = GetPinDirection(wfcId, scan_pgid, gcellids); // FIXME replace this after it is added to UTLWFCompilerSupport
                    _scanPgidToPinType[scan_pgid] = pin_type;
                }
            }
        }
    }    
}

MP_ScanSetup::~MP_ScanSetup() 
{ 
    clearChannelConfig(); 
}

void MP_ScanSetup::
clearChannelConfig()
{
    int size = _channelConfig.size();
    for (int i = 0; i < size; i++) {
        delete _channelConfig[i];
    }
    _channelConfig.clear();
}

MP_ScanSetup* MP_ScanSetup::
getActiveScanSetup() const
{
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if (sectionNum >= _activeScanSetup.getSetups().size()) {
        _activeScanSetup.getSetups().resize(sectionNum + 1, 0);
    }
    return _activeScanSetup.getSetups()[sectionNum];
}

void MP_ScanSetup::
setActiveScanSetup(MP_ScanSetup* activeScanSetup)
{
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if (sectionNum >= _activeScanSetup.getSetups().size()) {
        _activeScanSetup.getSetups().resize(sectionNum + 1, 0);
    }
    _activeScanSetup.getSetups()[sectionNum] = activeScanSetup;
}

//---------------------------------------------------------------
bool PinsAreEqual(const utl_IPinML& p1, const utl_IPinML& p2)
{
    return (UTL_GetPinMLFromPgid(p1.GetPgid()) == UTL_GetPinMLFromPgid(p2.GetPgid()));
}

// Adds a new MP_ScanSetup to the list of those managed and returns its setupId.  Called by the
// MP_BurstLoader to register a scan setup.  If an existing ScanSetup with the same scan pins is
// already being managed, the function returns the setupId of the existing setup.  The intent is
// that there be an instance of MP_ScanSetup for a pattern burst, not for each slice within a burst.
// The fact that a single Tornado instrument may be the target of up to two slices forces us to
// allocate per-instrument ScanBus resources for the entire burst, not just one slice at a time.
// Allocating each slice separately would result in both slices sharing the same scanBuses, which
// would be incompatible.  So the scanPins passed should those for the entire burst, not just a slice.
// The BurstLoader ID is used to get the WFCellTypes in the MP_ScanSetup constructor.
// 
int MP_ScanSetup::
submitScanSetup(const UTLDigitalSlice &digSlice, const utl_IPinML& scanPins, int ldrId)
{
    int size = _scanSetups.getSetups().size();
    for (int i = 0; i < size; i++) {
        if ((_scanSetups.getSetups()[i] != NULL) && (PinsAreEqual(_scanSetups.getSetups()[i]->_scanPins, scanPins))) {
            return i;
        }
    }
    _scanSetups.getSetups().push_back(new MP_ScanSetup(digSlice, scanPins, ldrId)); // a new setup is marked dirty so a Resolve happens on first use
    return size;
}

// retrieves the MP_ScanSetup instance for a scan setupId
MP_ScanSetup* MP_ScanSetup::
getScanSetup(unsigned int setupId)
{
    return (setupId >= 0 && setupId < _scanSetups.getSetups().size()) ? _scanSetups.getSetups()[setupId] : NULL;
}

// Returns the number of scan pins required for all boards based on the board that has the most
// scan pins used. This value will be  1, 2, 4, 8, 16, 32 or 64, which ever number is the best
// fit (for example, if max pins in 6, the value will be 8, if max pins is 20, the number will
// be 32, etc.
unsigned int MP_ScanSetup::
getMaxNumScanPins() 
{
    Resolve();
    return _maxNumScanPins;
}


// Assigns a scan bus and scan packet ID for each scan channel passed via submitScanSetup(pins, ldrId).
bool MP_ScanSetup::
Resolve()
{
    if (_dirty) {

        SitesContext sitesContext(LOADED_SITES_TYPE);

        // Assign a unique scanId to each user scan pin (same scanId for each site), and assign a per board
        // scan bus for each scan tester channel.  Up to 4096 scanIds are supported and up to 64 scan pins
        // per board are supported.

        const int maxScanPins = 64;
        const int maxScanIds = 4096;
        char errMsg[1000];

        std::map<int /*boardId*/, int /*nextBus*/> nextAvailScanBus;      // per board value, indexed by boardId

        // clear any previous Resolve results
        clearChannelConfig();
        _numScanBuses.clear();                  // effectively sets number per board to zero
        _pgidToScanIdLookup.clear();
        int maxPinsUsed = 0;

        // assign scanId and scanBus to each MP scan tester channel
        // Note: with mixed board types the scanId does NOT need to be unique across all board types.
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
            unsigned int scanId = 0;
            for (utl_IPinMLIter pinItr = _scanPins.Begin(*siteItr); !pinItr.End(); pinItr++, scanId++) {
                if (scanId >= maxScanIds) {
                    sprintf(errMsg, "MP: Can't use more than %d MP1 scan pins.", maxScanIds);
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                    return false;
                }

                // get next available scanBus on the board containing the tester channel
                const Core::ResourceItem &channelRsrc(pinItr->GetTesterBusResourceItem());
                unsigned int boardId = channelRsrc.getRegisterBus().getUid();
                unsigned int scanBus = nextAvailScanBus[boardId];  // auto added and set to zero if not already present
                nextAvailScanBus[boardId]++;
                if (scanBus +1 > maxScanPins) {
                    sprintf(errMsg, "MP: Can't use more than %d scan channels on a single MP1 board.", maxScanPins);
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                    return false;
                }
                _numScanBuses[boardId] = scanBus + 1;
                if (scanBus +1 > maxPinsUsed) {
                    maxPinsUsed = scanBus +1;
                }

                // add entry to pgid-to-scanId map
                int pgid = (*pinItr).GetPgid();
                _pgidToScanIdLookup[pgid] = scanId;

                // add entry to channel config vector; one entry per MP scan channel
                MP_WFCellType cell_type = _scanPgidToPinType[pgid];
                bool scanOut(false);
                switch(cell_type) {
                case MP_OUTPUTCELL: 
                    scanOut = true; break;
                case MP_INPUTCELL: 
                    scanOut = false; break;
                default:
                    sprintf(errMsg, "Internal error in MP_ScanSetup::Resolve(): Unexpected MP_WFCellType %d", cell_type);
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                    return false;
                }
                _channelConfig.push_back(new MP_ScanChannelSetup(channelRsrc, scanId, scanBus, scanOut));
            }
        }

        // convert the maxPinsUsed to the maxNumScanPins (1, 2, 4, 8, 16, 32 or 64)
        int bus_power = 0;
        maxPinsUsed--;
        while (maxPinsUsed > 0) {
            bus_power++;
            maxPinsUsed >>= 1;
        }
        _maxNumScanPins = exp2(bus_power);

        _dirty = false;
    }
    return true;
}

// Clears the existing hardware scan config, assigns (resolves) the scan config for the scan
// setup, and loads the new scan config into hardware.
bool MP_ScanSetup::
Execute()
{
    bool status = true;
    bool noException = false;
    try {
        if (getActiveScanSetup() != this) {
            status = Resolve();             // if necessary, resolve scan resource allocation
            if (status == true) {

                // get MP-specific scan resources
                const Core::Resource myRsrcs(_scanPins.GetFilteredTesterBusResource());
            
                // clear out any previous scan configuration setup on the involved boards
                MP_PatMemHwAccess patAccess;
                Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
                for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
                    reg.setResource(segItr.getFirstResourceItem());
                    patAccess.clearScanConfig(reg);
                }

                // load resolved setup to hardware by individually setting up each scan channel with the assigned ScanId and ScanBus
                int size = _channelConfig.size();
                for (int i = 0; i < size; i++) {
                    MP_ScanChannelSetup* chanSetup = _channelConfig[i];
                    if (chanSetup != NULL) {
                        Core::Resource rsrc = chanSetup->_rsrc;
                        unsigned int scanId = chanSetup->_scanId;
                        unsigned int scanBus = chanSetup->_scanBus;
                        bool scanOut = chanSetup->_scanOut;
                        reg.setResource(rsrc);
                        patAccess.setScanConfig(reg, scanId, scanBus, scanOut);
                    }
                    else {
                        return false;
                    }
                }
                setActiveScanSetup(this);           // records value for active concurrent section
            }
        }
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}

// dump member data
void MP_ScanSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of MP_ScanSetup:\n", Indent(indent));
    fprintf(fp, "%sDirty = %s\n", Indent(indent+2), _dirty ? "true" : "false");

    int size = _channelConfig.size();
    for (int i = 0; i < size; ++i) {
        if (_channelConfig[i] != NULL) {
            fprintf(fp, "%sChannel Config %d:\n", Indent(indent+2), i);
            fprintf(fp, "%sResources = ", Indent(indent+4));
            std::cout << _channelConfig[i]->_rsrc << std::endl;
            fprintf(fp, "%sScanId = %u, ScanBus = %u, ScanOut = %s\n", Indent(indent+4), _channelConfig[i]->_scanId,
                _channelConfig[i]->_scanBus, _channelConfig[i]->_scanOut ? "true" : "false");
        }
    }

    std::map<unsigned int, unsigned int>::const_iterator iter = _numScanBuses.begin();
    for (int i = 0; iter != _numScanBuses.end(); ++iter, i++) {
        unsigned int boardId = iter->first;
        unsigned int numScanBuses = iter->second;
        fprintf(fp, "%sBoardId %u: NumScanBuses = %u\n", Indent(indent+2), boardId, numScanBuses);
    }

    fprintf(fp, "%sEnd Dump of MP_ScanSetup\n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class MP_FailCaptureData
// ------------------------------------------------------------------------------------------------

// Read all fail capture data from hardware capture memory startAddr into local structures.
// During retrieval, merge cycles across boards in slicePins.
// Supports a mix of fail capture and data capture in capture memory, and will return only those entries
// marked "fail capture".
void MP_FailCaptureData::
retrieveCaptureData(const PinML& slicePins, unsigned int startAddr, unsigned int maxCycles_not_used)
{
    // channels without capture data behind them
    int nonDataChans[] = { 9, 11, 21, 23, 33, 35, 45, 47, 57, 59, 71, 83 };
    int nonDataChansSize = sizeof(nonDataChans) / sizeof(int);

    // convert slice pins to TesterBus resources of type MP (myRsrcs)
    utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
    iPins.SetFilter(utl_HWAttr(getHwType()));
    _myResources = iPins.GetFilteredTesterBusResource();

    if (MP_PatternExec::_debugPrint) std::cout << "MP_FailCaptureData::retrieveCaptureData(), _myResources: " << _myResources << std::endl;

    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    MP_PatCaptHwAccess captAccess;

    _failingResourcesByCycle.clear();
    _failingVectorsByCycle.clear();

    // For each segment (board) in _myResources, read back capture data beginning at the capture "startAddr."
    // Store the failing pin data in maps which accumulate fail data by cycle across segments.
    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        if (MP_PatternExec::_debugPrint) std::cout << "  Iter, *segItr: " << *segItr << std::endl;

        // insure capture cache is flushed to capture memory before trying to read the capture memory
        captAccess.flushCaptCache(reg);

        // Retrieve capture data from hardware for this board.
        //
        // Returned buffer data format:
        //      wrd0:  first captured cycle: vectorAddr
        //      wrd1:  first captured cycle: cycleNum
        //      wrd2:  first captured cycle: vector bits 31:0
        //      wrd3:  first captured cycle: vector bits 63:32  (optional, based on pin enables)
        //      wrd4:  first captured cycle: vector bits 71:64  (optional, based on pin enables)
        //      wrd5: second captured cycle: vectorAddr
        //      wrd6: second captured cycle: cycleNum
        //      wrd7: second captured cycle: vector bits 31:0
        //      wrd8: second captured cycle: vector bits 63:32  (optional, based on pin enables)
        //      wrd9: second captured cycle: vector bits 71:64  (optional, based on pin enables)
        //
        unsigned int numCycles = captAccess.getFailCaptSampleCount(reg);
        if (numCycles < 1)
            continue;

        reg.write(DCM_MAP_P, DCM_MAP_P_VEC_DATA_MD_WE); // capture data will have Vector Address and Cycle count information.

        int wrdsPerCycle = captAccess.getCaptWordsPerCycle(reg);
        unsigned int bufSize = numCycles * wrdsPerCycle;
        unsigned int* buffer = new unsigned int[bufSize];
        memset(buffer, 0, sizeof(unsigned int) * bufSize);


        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setResource(segItr.getFirstResourceItem());
                captAccess.getFailCaptureData(reg, startAddr, numCycles, buffer[0], bufSize, useDma);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt& err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
        

        const int boardChannels = 84;
        const Cosmos::BitMask &segMask(segItr.getCurrIterMask());

        // Transfer data from the segment readback buffer to maps that combine cycle results across segments.
        // The captured records are fail capture records.
        unsigned int* bufPtr = buffer;
        int failRecs = 0;
        for (unsigned int cycleIdx = 0; cycleIdx < numCycles; cycleIdx++) {

            unsigned int vectorAddr = *bufPtr++;

            if (MP_PatternExec::_debugPrint) {
                std::cout << "  cycleIdx " << std::setfill('0') << std::setw(4) << cycleIdx 
                          << ", vectorAddr 0x" << std::hex  << std::setw(8) << vectorAddr << std::dec
                          << std::setfill(' ')
                          << std::endl;
            }
            failRecs++;
            vectorAddr &= captAddrMask;
            unsigned int cycleNum = *bufPtr++;

            int chan = 0;
            int bitsPerWord = 8 * sizeof(unsigned int);
            for (int i = 0; i < wrdsPerCycle - 2; i++, bufPtr++) {
                int bit = 0;
                while (chan < boardChannels) {

                    // skip non-data channels that don't have any capture data
                    bool skipChan = false;
                    for (int k = 0; k < nonDataChansSize; k++) {
                        if (chan == nonDataChans[k]) {
                            skipChan = true;
                            break;
                        }
                    }
                    if (!skipChan) {

                        if (*bufPtr & (1 << bit)) {
                            Core::ResourceItem &chanRsrc(rsrcMgr.getResourceItem(segMask.first() + chan)); 
                            _failingResourcesByCycle[cycleNum] |= chanRsrc;
                        }
                        if (++bit >= bitsPerWord) {
                            chan++;
                            break;
                        }
                    }
                    chan++;
                }
            }
            _failingVectorsByCycle[cycleNum] = vectorAddr;
        }
        delete[] buffer;
    }
    if (MP_PatternExec::_debugPrint)
        debugDump(stdout, 0);
}

// Get the number of failing cycles stored in the local structures.
unsigned int MP_FailCaptureData::
getNumCapturedCycles(UTL::SITE site, std::vector<unsigned int> &cycleVec) const
{
    // get my resources for the given site
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    const Core::ResourceGroup &siteGroup(rsrcMgr.getSiteGroup(site));
    Core::Resource siteRsrcs(siteGroup);
    siteRsrcs &= _myResources;

    // Clear the content before filling with fresh data
    cycleVec.clear();

    // walk captured cycles and determine which contain one or more of my site resources
    unsigned int numCycles = 0;
    FailingResources::const_iterator iter = _failingResourcesByCycle.begin();
    for ( ; iter != _failingResourcesByCycle.end(); ++iter) {
        Core::Resource cycleSiteRsrcs(iter->second);
        cycleSiteRsrcs &= siteRsrcs;
        if (cycleSiteRsrcs.any()) {
            cycleVec.push_back(iter->first);
            numCycles++;
        }
    }
    return numCycles;
}

// Get data for the next failing cycle from the local structures.
bool MP_FailCaptureData::
getNextFailCycleData(unsigned int cycleNum, unsigned int& vectorAddr, Core::Resource& failingRsrcs)
{
    FailingResources::const_iterator failingResourcesIter = _failingResourcesByCycle.find(cycleNum);
    FailingVectors::const_iterator   failingVectorsIter   = _failingVectorsByCycle.find(cycleNum);

    if (failingResourcesIter != _failingResourcesByCycle.end()
     && failingVectorsIter != _failingVectorsByCycle.end()) {
        vectorAddr = failingVectorsIter->second;
        failingRsrcs = failingResourcesIter->second;
        return true;
    }
    return false;
}

// dump member data
void MP_FailCaptureData::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of MP_FailCaptureData:\n", Indent(indent));

    fprintf(fp, "%sCumulative Resources = ", Indent(indent+2));
    std::cout << _myResources << std::endl;

    fprintf(fp, "%sFailing Resources By Cycle:\n", Indent(indent+2));
    FailingResources::const_iterator rsrcIter = _failingResourcesByCycle.begin();
    for ( ; rsrcIter != _failingResourcesByCycle.end(); ++rsrcIter) {
        fprintf(fp, "%sCycle %d: Resources = ", Indent(indent+4), rsrcIter->first);
        std::cout << rsrcIter->second << std::endl;
    }

    fprintf(fp, "%sFailing Vector Addresss By Cycle:\n", Indent(indent+2));
    FailingVectors::const_iterator vecIter = _failingVectorsByCycle.begin();
    for ( ; vecIter != _failingVectorsByCycle.end(); ++vecIter) {
        fprintf(fp, "%sCycle %d: Vector Addr = 0x%x (%u)\n", Indent(indent+4),
            vecIter->first, vecIter->second, vecIter->second);
    }
    fprintf(fp, "%sEnd Dump of MP_FailCaptureData\n", Indent(indent));
}
