#include "UTL_CosmosExceptions.h"
#include <Profiler/Region_Timer.hxx>

#include "../dsp_support/GX_DSPSendMgr.h"
#include "include/dev/UTLDigitalSupport.h"
#include "phx_event_folder_manager.h"
#include "GX_PatternExec.h"
#include "GX_BurstLoader.h"
#include "map"
#include "vector"
#include "GX1CalApplicator.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SiteHelper.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
//#include "CInstrumentManager.h"
#include "GX_CRCCalc.h"
#include "GX_PLId.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <algorithm>
#include <utility>
#include <boost/integer/common_factor.hpp>
#include "stgcore/licensing/server/InstanceContext.h"


//#define SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG 1

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace GX_OPCODE;
using namespace stgcore::Licensing;

namespace {
    //---------------------------------------------------------------------
    typedef UTL::SITE SiteNo;
    typedef uint32_t SegmentNo;

    const unsigned int maxFailCaptures           = 1024;   // 1023 fails, 1024 is used for overflow
    const unsigned int maxRestrictedFailCaptures = 16;     // 15 fails, 16 indicate overflow
    const unsigned int noChgHistCapt             = 0x0 << 16;
    const unsigned int disableHistCapt           = 0x1 << 16;
    const unsigned int initOffHistCapt           = 0x2 << 16;
    const unsigned int initOnHistCapt            = 0x3 << 16;

    const unsigned int noChgDataCapt             = 0x0 << 18;
    const unsigned int disableDataCapt           = 0x1 << 18;
    const unsigned int initOffDataCapt           = 0x2 << 18;
    const unsigned int initOnDataCapt            = 0x3 << 18;

    const unsigned int noChgIgnFail              = 0x0 << 20;
    const unsigned int disableIgnFail            = 0x1 << 20;
    const unsigned int initOffIgnFail            = 0x2 << 20;
    const unsigned int initOnIgnFail             = 0x3 << 20;

    const unsigned int segParallelType           = 0x1 << 24;   // table 9 pg38 FPGA
    const unsigned int segScanType               = 0x5 << 24;   // table 9 pg38 FPGA
    const unsigned int segEndFlag                = 0xe << 24;   // table 9 pg38 FPGA

    const unsigned int segRepeatMask             = 0xffff;      // PSOT repeat arg
    const unsigned int segNumChannelsMask        = 0x7f;        // DSPG SOT Nch
    const unsigned int segLoopCountMask          = 0xffffffff;  // DSPG SOT Loop Count for DSP, 0 for SCAN
    const unsigned int segLengthMask             = 0xffffff;    // DSPG SOT DSP Loop Length or SCAN Pattern Length
    const unsigned int histRamVecAddrMask        = 0x3FFFFFFF;  // HIST_PVPGADDR mask
    const int userVecsPerSeqInstr                = 8;
    const int wrdsPerSegment                     = 4;           // num 32-bit words per segment table entry   
    const int sotWrdsAllocModulo                 = 64;          // num 32-bit modulo words per segment order table
    const unsigned int StopOnFailFlag            = 0x1;
    const unsigned int StopOnCountFlag           = 0x2;
    const unsigned int IgnoreCountFlag           = 0x4;

    const int          minUserCycleCount         = 256;
    const int          minUserVecs               = 8;
    const int          minUserCycleCountAtEnd    = 192;
    const int          minVecsAfterBranch        = 2;
    const int       minUserVecsPerSinglePatBurst = 2;
    const unsigned int MAX_JMP_TABLE_SIZE        = 32;          // total 36 target caches from block 28 through 63 but for safety 32 cache will be allowed
    const unsigned int maxPVSOTLength            = 1024;
    const unsigned int maxDSPSOTLength           = 128;
    const unsigned int maxRSPSOTLength           = 128;
    const unsigned int maxMSPCacheLength         = 1024;
    const unsigned int waitTimeout               = 2e6;         // 2seconds
    const unsigned int numMSPGPerSegment         = 8;
    const unsigned int numDSPGPerSegment         = 8;
    //---------------------------------------------------------------------

    utl_HWAttr getHwTypeAttr()
    {
        return GX::GXDigitalSupport::GetGXHWAttrFilter();
    }        

    void GetSegmentIds(const utl_IPinML& iPins, int /* hwType */, std::vector<unsigned int>& segmentIds)
    {
        segmentIds.clear();
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
            unsigned int segmentId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
            bool found = false;
            for (std::vector<unsigned int>::iterator itr = segmentIds.begin(); itr != segmentIds.end(); ++itr) {
                if (segmentId == *itr) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                segmentIds.push_back(segmentId);
            }
        }
    }

    // DebugDump() output assistant
    const char* Indent(int indent)
    {
        static char buffer[257];
        if (indent > 64) indent = 64;
        memset(buffer, ' ', indent*4);
        buffer[indent*4] = '\0';
        return buffer;
    }


    const unsigned int GX1_MAX_CHAN_PER_DSPG = 8;
    enum GX1_DSPG_CHAN_ASSIGN_ENUM {
        GX1_MAX_NUM_CHAN_1_PER_DSPG = 1 * GX1_MAX_CHAN_PER_DSPG,
        GX1_MAX_NUM_CHAN_2_PER_DSPG = 2 * GX1_MAX_CHAN_PER_DSPG,
        GX1_MAX_NUM_CHAN_4_PER_DSPG = 4 * GX1_MAX_CHAN_PER_DSPG,
        GX1_MAX_NUM_CHAN_8_PER_DSPG = 8 * GX1_MAX_CHAN_PER_DSPG
    };
    // DSPG/Channel Select Mapping to set DAT_SEL_CFG
    // indexed by channel number and DSPG/DSPC
    const unsigned int GX1_DSPG_CHAN_ASSIGNMENT_1_CH_PER_DSPG[GX1_MAX_NUM_CHAN_1_PER_DSPG][2] =
                        {
                            {0, 0},
                            {1, 0},
                            {2, 0},
                            {3, 0},
                            {4, 0},
                            {5, 0},
                            {6, 0},
                            {7, 0}
                        };

    const unsigned int GX1_DSPG_CHAN_ASSIGNMENT_2_CH_PER_DSPG[GX1_MAX_NUM_CHAN_2_PER_DSPG][2] =
                        { // indexed by channel number and DSPG/DSPC
                            {0, 0}, {0, 4},
                            {1, 0}, {1, 4},
                            {2, 0}, {2, 4},
                            {3, 0}, {3, 4},
                            {4, 0}, {4, 4},
                            {5, 0}, {5, 4},
                            {6, 0}, {6, 4},
                            {7, 0}, {7, 4}
                        };

    const unsigned int GX1_DSPG_CHAN_ASSIGNMENT_4_CH_PER_DSPG[GX1_MAX_NUM_CHAN_4_PER_DSPG][2] =
                        { // indexed by channel number and DSPG/DSPC
                            {0, 0}, {0, 2}, {0, 4}, {0, 6},
                            {1, 0}, {1, 2}, {1, 4}, {1, 6},
                            {2, 0}, {2, 2}, {2, 4}, {2, 6},
                            {3, 0}, {3, 2}, {3, 4}, {3, 6},
                            {4, 0}, {4, 2}, {4, 4}, {4, 6},
                            {5, 0}, {5, 2}, {5, 4}, {5, 6},
                            {6, 0}, {6, 2}, {6, 4}, {6, 6},
                            {7, 0}, {7, 2}, {7, 4}, {7, 6}
                        };

    const unsigned int GX1_DSPG_CHAN_ASSIGNMENT_8_CH_PER_DSPG[GX1_MAX_NUM_CHAN_8_PER_DSPG][2] =
                        { // indexed by channel number and DSPG/DSPC
                            {0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7},
                            {1, 0}, {1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {1, 6}, {1, 7},
                            {2, 0}, {2, 1}, {2, 2}, {2, 3}, {2, 4}, {2, 5}, {2, 6}, {2, 7},
                            {3, 0}, {3, 1}, {3, 2}, {3, 3}, {3, 4}, {3, 5}, {3, 6}, {3, 7},
                            {4, 0}, {4, 1}, {4, 2}, {4, 3}, {4, 4}, {4, 5}, {4, 6}, {4, 7},
                            {5, 0}, {5, 1}, {5, 2}, {5, 3}, {5, 4}, {5, 5}, {5, 6}, {5, 7},
                            {6, 0}, {6, 1}, {6, 2}, {6, 3}, {6, 4}, {6, 5}, {6, 6}, {6, 7},
                            {7, 0}, {7, 1}, {7, 2}, {7, 3}, {7, 4}, {7, 5}, {7, 6}, {7, 7}
                        };

    int getNumDspgModules(uint32_t numPins)
    {
        static const int TABLE[65] = {
            /* [ 0] */ 0, 1, 2, 3, 4, 5, 6, 7, 8, 5,
            /* [10] */ 5, 6, 6, 7, 7, 8, 8, 5, 5, 5,
            /* [20] */ 5, 6, 6, 6, 6, 7, 7, 7, 7, 8,
            /* [30] */ 8, 8, 8, 5, 5, 5, 5, 5, 5, 5,
            /* [40] */ 5, 6, 6, 6, 6, 6, 6, 6, 6, 7,
            /* [50] */ 7, 7, 7, 7, 7, 7, 7, 8, 8, 8,
            /* [60] */ 8, 8, 8, 8, 8
        };
        return TABLE[numPins];
    }

    int getDspcMode(uint32_t numPins)
    {
        static const int TABLE[65] = {
            /* [ 0] */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
            /* [10] */ 1, 1, 1, 1, 1, 1, 1, 2, 2, 2,
            /* [20] */ 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
            /* [30] */ 2, 2, 2, 3, 3, 3, 3, 3, 3, 3,
            /* [40] */ 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
            /* [50] */ 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
            /* [60] */ 3, 3, 3, 3, 3
        };
        return TABLE[numPins];
    }
}; // end namespace

// ------------------------------------------------------------------------------------------------
//                                      Class GX_ParallelSegmentTable (Done)
// ------------------------------------------------------------------------------------------------

GX_ParallelSegmentTable::
~GX_ParallelSegmentTable()
{
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        delete _table[i];
    }
    if (_tablePatMemId > 0) {
        GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
        if (patAlloc) {
            patAlloc->DeallocPattern(_tablePatMemId);
            patAlloc->FreePid(_tablePatMemId);
        }
        _tablePatMemId = -1;
    }
}

// Add segment table entry.  Max number of entries is 1024.  Returns false with no action if table is full.
bool GX_ParallelSegmentTable::
addSegment(unsigned int startAddr, unsigned int stopAddr, unsigned int repeatCnt,
           bool histCapture, bool dataCapture, bool ignoreFail, bool lastSegment)
{                        
    bool status = false;
    if (_table.size() < maxPVSOTLength) {
        _table.push_back(new ParallelPatSegment(startAddr, stopAddr, repeatCnt, histCapture, dataCapture, ignoreFail, lastSegment));
        status = true;
    }
    return status;
}

// load table into pattern DRAM memory (build memory image and load)
bool GX_ParallelSegmentTable::
loadToDRAM(const utl_IPinML& pins, const Core::Resource &resources, bool loadFromTop)
{
    //Region_Timer rt( "GX_ParallelSegmentTable::loadToDRAM", __FILE__, __LINE__, 0 );
    bool status = true;

    // build Segment Order Table buffer if needed
    int numPats = _table.size();
    if (!numPats)
        return status;

    unsigned int numBufWrds = numPats * wrdsPerSegment;
    unsigned int buffer[numBufWrds];                    // put on stack; assumes size is reasonable
    unsigned int *buf = buffer;
    for (int i = 0; i < numPats; ++i) {
        ParallelPatSegment *seg = _table[i];

        if (seg != NULL) {
            // encode segment attributes
            unsigned attr = 0;
            if (i == 0) {
                if (seg->_histCapture)
                    attr = (initOnHistCapt | disableDataCapt);
                else if (seg->_dataCapture)
                    attr = (initOnDataCapt | disableHistCapt);
                attr |= (seg->_ignoreFail) ? initOnIgnFail : initOffIgnFail;
            }

            *buf++ = seg->_startAddr;
            *buf++ = (seg->_repeatCnt & segRepeatMask) | attr | segParallelType;
            *buf++ = seg->_stopAddr;
            *buf++ = seg->_lastSegment ? segEndFlag : 0;
        }
        else {
            UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            std::stringstream msg;
            msg << "Internal error: Parallel segment pointer is NULL for pattern burst \""
                << (const char *)(burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        }
    }

    // Allocate pattern memory for table.  
    GX_MTDPatternAllocator* patAlloc = GX_MTDPatternAllocator::Instance();
    unsigned int neededSize = ((numBufWrds + sotWrdsAllocModulo - 1) / sotWrdsAllocModulo) * sotWrdsAllocModulo; // Allocate to next sotWrdsAllocModulo modulo memory

    _tablePatMemId = patAlloc->AllocPid();
    bool status1 = patAlloc->AllocPattern(pins, neededSize, _tablePatMemId, sotWrdsAllocModulo, loadFromTop);
    if (status1 == false) {
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        std::stringstream msg;
        msg << "Failed to allocate parallel segment order table memory for burst \"" 
            << (const char *)(burstExecSupport.GetFullName()) << "\" due to the following errors: "
            << patAlloc->GetErrorString() << " "
            << "Needed to allocate parallel segment order table of size " << numPats << "(MemorySize : " << neededSize  << ").  "
            << "Largest remaining contiguous memory block is "
            << patAlloc->GetLargestFreeSize(pins) << ".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }
    bool status2 = patAlloc->GetPatternInfo(_tablePatMemId, _tableLoadAddr, neededSize);
    if (status2 == false) {
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        std::stringstream msg;
        msg << "Internal error: Unable to retrieve pattern load information for parallel segment order table "
            << "for pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\"  of digital type \"" << gxHWType << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }

    _tableLoadSize = numPats; 

    bool noException = false;
    try {
        // write buffer to DRAM on instrument hardware segments (not pattern segments, as above)
        LTXC::Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher push(hwc, resources);
        GX_PatMemHwAccess().loadBufferToPatMemory(hwc, *buffer, numBufWrds, _tableLoadAddr, true); // use DMA 
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}

// set cache load pointers; may throw exception from HwAccess layer
void GX_ParallelSegmentTable::
setCacheLoadPtrs(Core::HWContext& hwc) const
{
    GX_PatSeqHwAccess().setParallelSegTableLoadAddr(hwc, _tableLoadAddr / userVecsPerSeqInstr, _tableLoadSize);
}

void GX_ParallelSegmentTable::
setCacheLoadPtrs(Core::Register &reg) const
{
    GX_PatSeqHwAccess().setParallelSegTableLoadAddr(reg, _tableLoadAddr / userVecsPerSeqInstr, _tableLoadSize);
}


// dump member data
void GX_ParallelSegmentTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of GX_ParallelSegmentTable:\n", Indent(indent));
    fprintf(fp, "%s_tablePatMemId = %u\n", Indent(indent+1), _tablePatMemId);
    fprintf(fp, "%s_tableLoadAddr = %u\n", Indent(indent+1), _tableLoadAddr);
    fprintf(fp, "%s_tableLoadSize = %u\n", Indent(indent+1), _tableLoadSize); 
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        if (_table[i]) {
            fprintf(fp, "%s_table[%d]:\n", Indent(indent+1), i);
            fprintf(fp, "%s_startAddress = %u\n", Indent(indent+2), _table[i]->_startAddr);
            fprintf(fp, "%s_stopAddr     = %u\n", Indent(indent+2), _table[i]->_stopAddr);
            fprintf(fp, "%s_repeatCount  = %u\n", Indent(indent+2), _table[i]->_repeatCnt);
            fprintf(fp, "%s_histCapture  = %s\n", Indent(indent+2), _table[i]->_histCapture ? "true" : "false");
            fprintf(fp, "%s_dataCapture  = %s\n", Indent(indent+2), _table[i]->_dataCapture ? "true" : "false");
            fprintf(fp, "%s_ignoreFail   = %s\n", Indent(indent+2), _table[i]->_ignoreFail ? "true" : "false");       
            fprintf(fp, "%s_lastSegment  = %s\n", Indent(indent+2), _table[i]->_lastSegment ? "true" : "false");
        }
    }
    fprintf(fp, "%sEnd Dump of GX_ParallelSegmentTable\n", Indent(indent));
}


// ------------------------------------------------------------------------------------------------
//                                      Class GX_DspScanSegmentTable 
// ------------------------------------------------------------------------------------------------

GX_DspScanSegmentTable::~GX_DspScanSegmentTable()
{
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        delete _table[i];
    }
    if (_tablePatMemId > 0) {
        GX_MTDPatternAllocator *patAlloc = GX_MTDPatternAllocator::Instance();
        if (patAlloc) {
            patAlloc->DeallocPattern(_tablePatMemId);
            patAlloc->FreePid(_tablePatMemId);
        }
        _tablePatMemId = -1;
    }
}

// Add segment table entry.  Max number of entries is 1024.  Returns false with no action if table is full.
bool GX_DspScanSegmentTable::
addSegment(GX_SegmentType segmentType, unsigned int startAddr,  
           unsigned int numChannels,  // Number of channels in DSP block
           unsigned int length,  // pattern length for SCAN and loopLength for DSP and MSDSP
           unsigned int count,   // loop count for DSP and MSDSP, 0 for SCAN
           bool lastSegment)
{
    bool status = false;
    if (_table.size() < maxDSPSOTLength) {
        _table.push_back(new DspScanPatSegment(segmentType, startAddr, length, count, numChannels, lastSegment));
        status = true;
    }
    return status;
}

// load table into pattern DRAM memory (build memory image and load)
bool GX_DspScanSegmentTable::
loadToDRAM(const utl_IPinML& pins, const Core::Resource& resources, bool loadFromTop)
{
    //Region_Timer rt( "GX_DspScanSegmentTable::loadToDRAM", __FILE__, __LINE__, 0 );
    bool status = true;
    // build Segment Order Table buffer if needed
    int numPats = _table.size();
    if (!numPats)
        return status;

    unsigned int numBufWrds = numPats * wrdsPerSegment;   // 4 words per vector segment
    unsigned int buffer[numBufWrds];                    // put on stack; assumes size is reasonable
    unsigned int *buf = buffer;
    for (int i = 0; i < numPats; ++i) {
        DspScanPatSegment *seg = _table[i];
        if (seg != NULL) {
            *buf++ = seg->_startAddr;
            *buf++ = (seg->_numChannels & segNumChannelsMask) | segScanType; 
            *buf++ = seg->_loopCount;
            if (seg->_lastSegment)
                *buf++ = (seg->_loopOrPatternLength & segLengthMask) | segEndFlag;
            else 
                *buf++ = (seg->_loopOrPatternLength & segLengthMask);
        }
        else {
            UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            std::stringstream msg;
            msg << "Internal error: Scan segment pointer is NULL for pattern burst \""
                << (const char *)(burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        }
    }

    // Allocate pattern memory for table.  // DN TODO::: How does AllocPattern know what pins/brds to allocate
    GX_MTDPatternAllocator* patAlloc = GX_MTDPatternAllocator::Instance();
    unsigned int neededSize = ((numBufWrds + sotWrdsAllocModulo - 1) / sotWrdsAllocModulo) * sotWrdsAllocModulo; // Allocate to next sotWrdsAllocModulo modulo memory
    _tablePatMemId = patAlloc->AllocPid();
    bool status1 = patAlloc->AllocPattern(pins, neededSize, _tablePatMemId, sotWrdsAllocModulo, loadFromTop);
    if (status1 == false) {
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        std::stringstream msg;
        msg << "Failed to allocate scan segment order table memory for burst \"" 
            << (const char *)(burstExecSupport.GetFullName()) << "\" due to the following errors: "
            << patAlloc->GetErrorString() << " " 
            << "Needed to allocate parallel segment order table of size " << numPats << "(MemorySize : " << neededSize  << "). "
            << "Largest remaining contiguous memory block is "
            << patAlloc->GetLargestFreeSize(pins) << ".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }
    bool status2 = patAlloc->GetPatternInfo(_tablePatMemId, _tableLoadAddr, neededSize);
    if (status2 == false) {
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        std::stringstream msg;
        msg << "Internal error: Unable to retrieve pattern load information for scan segment order table "
            << "for pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }

    _tableLoadSize = numPats;

    bool noException = false;
    try {
        // write buffer to DRAM on instrument hardware segments (not pattern segments, as above)
        LTXC::Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher push(hwc, resources);
        GX_PatMemHwAccess().loadBufferToPatMemory(hwc, *buffer, numBufWrds, _tableLoadAddr, true); //  use DMA 
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}

// set cache load pointers; may throw exception from HwAccess layer
void GX_DspScanSegmentTable::
setCacheLoadPtrs(Core::HWContext& hwc) const
{
    // When there is no scan, or dsp sot, let dspmgr do the job
    if (_tableLoadSize)
        GX_PatSeqHwAccess().setDspScanSegTableLoadAddr(hwc, _tableLoadAddr/userVecsPerSeqInstr, _tableLoadSize);
}


void GX_DspScanSegmentTable::
setCacheLoadPtrs(Core::Register &reg) const
{
    // When there is no scan, or dsp sot, let dspmgr do the job
    if (_tableLoadSize)
        GX_PatSeqHwAccess().setDspScanSegTableLoadAddr(reg, _tableLoadAddr/userVecsPerSeqInstr, _tableLoadSize);
}

// dump member data
void GX_DspScanSegmentTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of GX_DspScanSegmentTable:\n", Indent(indent));
    fprintf(fp, "%s_tablePatMemId = %u\n", Indent(indent+1), _tablePatMemId);
    fprintf(fp, "%s_tableLoadAddr = %u\n", Indent(indent+1), _tableLoadAddr);
    fprintf(fp, "%s_tableLoadSize = %u\n", Indent(indent+1), _tableLoadSize);
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        if (_table[i]) {
            fprintf(fp, "%s_table[%d]:\n", Indent(indent+1), i);
            fprintf(fp, "%s_segmentType = %d\n",  Indent(indent+2), _table[i]->_segmentType);
            fprintf(fp, "%s_startAddress = %u\n", Indent(indent+2), _table[i]->_startAddr);
            fprintf(fp, "%s_loopOrPatternLength = %u\n", Indent(indent+2),  _table[i]->_loopOrPatternLength);
            fprintf(fp, "%s_loopCount = %u\n", Indent(indent+2), _table[i]->_loopCount);
            fprintf(fp, "%s_numChannels = %u\n", Indent(indent+2), _table[i]->_numChannels);
            fprintf(fp, "%s_lastSegment = %s\n", Indent(indent+2), _table[i]->_lastSegment ? "true" : "false");
        }
    }
    fprintf(fp, "%sEnd Dump of GX_DspScanSegmentTable\n", Indent(indent));
}


//******************************************************************************************
//  class ModiStreamBuffer -- uncompressed VectorLoadData for loading OPC and uncompressed data
//      representing the compressed pattern loading image 
//  Update from GX_ulVld class from GX_PatternLV.h to fit with jump/jsr microinstruction update
//******************************************************************************************
class ModiStreamBuffer
{
public:
    ModiStreamBuffer();
   ~ModiStreamBuffer() {};
   void addData( unsigned int modAddr, unsigned int writeLsbMask, unsigned int modLsbValue, unsigned int writeMsbMask, unsigned int modMsbValue );
   void endData();
   int load(Core::HWContext &hwc);
   int load(Core::Register &reg);

   unsigned int getDataCount() { return totalCount; }
private:
   unsigned int header;
   unsigned int data[GX_STGPAT::OPC_LOAD_ENUM::NUM_WORD_MODI_OPC_DATA_BUF];
   unsigned int footer;
   unsigned int crc32;
   unsigned int *dptr;
   unsigned int totalCount;
};

ModiStreamBuffer::ModiStreamBuffer() :
        header( GX_STGPAT::MODI_STRM_KW ),
        footer( GX_STGPAT::END_STRM_KW << GX_STGPAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::PAR_SHIFT ),
        totalCount( 0 )
{
    GX_CRCCalc::initCRC(crc32);
    dptr = data;
}


void ModiStreamBuffer::addData( unsigned int modAddr, unsigned int writeLsbMask, unsigned int modLsbValue, unsigned int writeMsbMask, unsigned int modMsbValue )
{
    *(++dptr) = modAddr;
    *(++dptr) = writeLsbMask;
    *(++dptr) = writeMsbMask;
    *(++dptr) = modLsbValue;
    *(++dptr) = modMsbValue;
    totalCount++;
}

void ModiStreamBuffer::endData()
{
    totalCount = (totalCount - 1) & GX_STGPAT::VLD_STREAM_VEC_LEN;
    data[0] = totalCount | (header << GX_STGPAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::PAR_SHIFT);
    *(++dptr) = footer;
    unsigned int count = (dptr - data) + 1;
    GX_CRCCalc::calcCRC32_posix(crc32, (unsigned char *)data, (count * sizeof(unsigned int)));
    *(++dptr) = crc32;
}

int ModiStreamBuffer::load(Core::HWContext &hwc)
{
    GX_PatMemHwAccess pMemAcc;
    int count = dptr - &data[0];
    if ( count ) {
        GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
        GX_PatternLV::callbackVldTest(data, count+1);
        // write to hw
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(rtr.getFirstResourceItem());
                    pMemAcc.loadStreamToPatMemory(reg, data[0], count+1, true);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt &err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
        }
    }
    return true;
}


int ModiStreamBuffer::load(Core::Register &reg)
{
    GX_PatMemHwAccess pMemAcc;
    int count = dptr - &data[0];
    if ( count ) {
        GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
        GX_PatternLV::callbackVldTest(data, count+1);
        // write to hw
        pMemAcc.loadStreamToPatMemory(reg, data[0], count+1, true);
    }
    return true;
}


// ------------------------------------------------------------------------------------------------
//                                      Class GX_JmpJsrTable (Done)
// ------------------------------------------------------------------------------------------------
GX_JmpJsrTable::GX_JmpJsrTable()
{
    clear();
}

GX_JmpJsrTable::~GX_JmpJsrTable()
{
    if (_modiVld)
        delete _modiVld;
    clear();
}

// clear table
void GX_JmpJsrTable::
clear()
{
    lastUsedIndex = -1; 
    _modiVld = 0;
    _jmpToTable.clear();
    for (int i = 0; i < _jmpFromTable.size(); i++) {
        JmpJsrFromData *frmDat = _jmpFromTable[i];
        delete frmDat;
    }
    _jmpFromTable.clear();
}

// Add table entry.  Max number of entries is 32.  Returns false with no action if table full.
// Prior to calling this method, all the jmpToAddr + toLabelOffset are already sorted in the ascending order
// therefore, if the combination of this addr is not found in the list, then need to traverse back the list to find it nearest 
// multiple of 8 addr, if the subrlen fix within the remaining of this blk, then use it and update offset based on current cache addr
// if subrLen is > remain len but <= remainLen + 128 then use this remain and add another cache blk.  if it go beyond one extra cache
// then open new cache blk, mark new cache addr with it original boundary 8 addr, use this blk + another one
bool GX_JmpJsrTable::                                                   
add(unsigned int jmpFromAddr, unsigned int fromLabelOffset, unsigned int jmpToAddr, unsigned int subrLen, unsigned int opCode)
{
    bool foundTo = false;
    bool foundFrom = false;
    bool isJump = (opCode == CondJump) ? true : false;
    bool status = true; // asuume everything is ok

    int cacheIndex = (_jmpToTable.size() > 0) ? _jmpToTable.size() - 1 : -1;
    bool isShort = true;

    // Jmp/JSr microinstruction actually happen at 1 vector earlier--> so minus 1 from fromLabelOffset
    unsigned int jmpFromLabelOffset = fromLabelOffset - 1;
    unsigned int jmpToCacheAddr = ((jmpToAddr/userVecsPerSeqInstr)*userVecsPerSeqInstr);    
    unsigned int jmpToCacheOffset =  (opCode == CondJSRM) ? jmpToAddr : (jmpToAddr - jmpToCacheAddr);
    unsigned int requestedLen = subrLen;

    // Prior to calling this add function, the jmpToAddr are already sorted in ascending order.  Therefore the last item in
    // the _jmpToTable should be <= to jmpToCacheAddr.  Therefore only need to check with the last item in the list, 
    // if it already exists then check if it come from the same jumpFromAdress, if it is the same then dont
    // do anything, otherwise check for more
    if (cacheIndex >= 0) {
        if (_jmpToTable[cacheIndex].first == jmpToCacheAddr) {
            foundTo = true;
            for (int j = 0; j < _jmpFromTable.size() && !foundFrom; j++)
            {
                if ((_jmpFromTable[j]->_jmpFromPatStartHWVecAddr == jmpFromAddr) && 
                    (_jmpFromTable[j]->_jmpFromLabelOffset == jmpFromLabelOffset))
                    foundFrom = true;
            }
        }
    }
    // if the jmpToAddress does not exist in the table yet,
    if (!foundTo || !foundFrom ) {  
        // if JSRM, dont add information to _jmpToTable list, so no need to updata cacheIndex 
        if (opCode == CondJSRM) {
            cacheIndex = -1;
        } else { 
            if (isJump) { // if JMP and not in _jmpToTable list, then one new cache block need to be added 
                if (!foundTo) {
                    // one new cache block is needed so check if it is ok to add one more
                    if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE) 
                        status = false;
                    cacheIndex++;
                }
            } else {
                // if JSR then it's more complicated
                // Check the latest address cache block, to see if it is the closest multiply 8 address of this jmpToCacheAddr and 
                // still have space for this JSR then use it
                if (_jmpToTable.size()) {  
                    // if this is the short subroutin and the last cache still fit then use it
                    if (jmpToAddr + requestedLen <= _jmpToTable[cacheIndex].first + CACHE_BLOCK_SIZE){
                        foundTo = true;  // no need to add any new cache
                    } else {
                        // this is for sure a long subroutin: 
                        // calculate new offset based on cache start addr
                        unsigned int curOffset = jmpToAddr - _jmpToTable[cacheIndex].first;
                        // check if part of it can fit in to this cache (with offset < 8) and part will need one
                        // more cache, then change it status to LONG and one new block is added; otherwise continue
                        // down to take care
                        if (curOffset < 8) {
                            // Definitly need one more cache, check if we still have available cache
                            if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE) 
                                status = false;
                            isShort = false;  // used this to determine if one more cache is needed 
                            foundTo = true;
                        }
                    }
                    // Update data based on latest cache
                    if (foundTo) {
                        if (jmpToAddr >= _jmpToTable[cacheIndex].first) {  // this is a short subroutine
                        jmpToCacheAddr = _jmpToTable[cacheIndex].first;
                        jmpToCacheOffset = jmpToAddr - jmpToCacheAddr;
                    }
                        else {    // this is not a short subroutine so look at previous cache index and cache address
                            jmpToCacheAddr = _jmpToTable[cacheIndex-1].first;
                            jmpToCacheOffset = jmpToAddr - jmpToCacheAddr;
                            _jmpFromTable.push_back(new JmpJsrFromData(jmpFromAddr, jmpFromLabelOffset, cacheIndex-1, opCode, jmpToCacheOffset, false));
                            return status;
                        }
                    }
                }
                // if not exist yet 
                if (!foundTo) { // then this cache block is completly new
                    // since more block is needed so check if it is ok to add one more
                    if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE) 
                        status = false;
                    // new cache block add, then update cacheIndex to store
                    cacheIndex++;
                    // Check if this is a long subroutine then one more block will be needed
                    if (requestedLen > CACHE_BLOCK_SIZE) {
                        if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE)
                            status = false;
                        isShort = false;
                    }
                }
            }
        }
        _jmpFromTable.push_back(new JmpJsrFromData(jmpFromAddr, jmpFromLabelOffset, cacheIndex, opCode, jmpToCacheOffset, isShort)); 
        if (cacheIndex >= 0) {
            if (!foundTo)
                _jmpToTable.push_back(std::make_pair(jmpToCacheAddr, cacheIndex));
            // if it need to use existing block + another new one
            if (!isShort) {
                cacheIndex++;
                // use this cache block so just add new opcode operand data
                _jmpToTable.push_back(std::make_pair(jmpToCacheAddr + CACHE_BLOCK_SIZE, cacheIndex));
            }
            if (cacheIndex > lastUsedIndex) {
                lastUsedIndex = cacheIndex;
            }
        }
    }
    return status;  
}

bool GX_JmpJsrTable::getCacheIndex(unsigned int jmpToAddr, unsigned int subrLen, bool *isShort, unsigned int *index, unsigned int *offset)
{
    bool found = false;
    unsigned int jmpToCacheAddr = (jmpToAddr/userVecsPerSeqInstr)*userVecsPerSeqInstr;
    unsigned int jmpToCacheOffset =  jmpToAddr - jmpToCacheAddr;

    *index = -1;
    *isShort = true;
    int jumpToTableSize(_jmpToTable.size());
    for (int i = 0; i < jumpToTableSize && !found; i++) {
        if (jmpToCacheAddr == _jmpToTable[i].first)
        {
            found = true;
            *index = _jmpToTable[i].second;
            *offset = jmpToCacheOffset;
            if (((i+1) < jumpToTableSize) && (*offset < 8 && subrLen >= CACHE_BLOCK_SIZE) && (_jmpToTable[i+1].first == jmpToCacheAddr + CACHE_BLOCK_SIZE))
                *isShort = false;        
        }
        else if ((jmpToAddr >= _jmpToTable[i].first) && (jmpToAddr + subrLen <= _jmpToTable[i].first + CACHE_BLOCK_SIZE))
        {
            found = true;
            *index = _jmpToTable[i].second;
            *offset = jmpToAddr - _jmpToTable[i].first;
        } else if (((i+1) < jumpToTableSize) && (jmpToCacheOffset < 8 && subrLen >= CACHE_BLOCK_SIZE) && (_jmpToTable[i+1].first == jmpToCacheAddr + CACHE_BLOCK_SIZE)) {
                *isShort = false;
                *index = i;
                *offset = jmpToCacheOffset;
                found = true;
        }
    }
    return found;
}

// set cache load pointers; may throw exception from HwAccess layer
void GX_JmpJsrTable::
setCacheLoadPtrs(Core::HWContext& hwc) const
{
    int i;
    int _jmpToTable_size = (_jmpToTable.size() >= MAX_JMP_TABLE_SIZE) ? MAX_JMP_TABLE_SIZE : _jmpToTable.size();
    if (_jmpToTable_size == 0) return;
    unsigned int addrBuffer[MAX_JMP_TABLE_SIZE];
    for (i = 0; i < _jmpToTable_size; ++i) 
        addrBuffer[i] = (_jmpToTable[i].first & LTXC::PHX_GX1::SEG1::STG::SEQ_GOTO_PTR_ADR) | LTXC::PHX_GX1::SEG1::STG::SEQ_GOTO_PTR_EN; 
    for (i = _jmpToTable_size; i < MAX_JMP_TABLE_SIZE; ++i) 
        addrBuffer[i] = 0;
    GX_PatSeqHwAccess().setJumpTableCacheLoadAddr(hwc, *addrBuffer, true);
}                  
   
                                                    
void GX_JmpJsrTable::
setCacheLoadPtrs(Core::Register &reg) const
{
    int i;
    int _jmpToTable_size = (_jmpToTable.size() >= MAX_JMP_TABLE_SIZE) ? MAX_JMP_TABLE_SIZE : _jmpToTable.size();
    if (_jmpToTable_size == 0) return;
    unsigned int addrBuffer[MAX_JMP_TABLE_SIZE];
    for (i = 0; i < _jmpToTable_size; ++i) 
        addrBuffer[i] = (_jmpToTable[i].first & LTXC::PHX_GX1::SEG1::STG::SEQ_GOTO_PTR_ADR) | LTXC::PHX_GX1::SEG1::STG::SEQ_GOTO_PTR_EN; 
    for (i = _jmpToTable_size; i < MAX_JMP_TABLE_SIZE; ++i) 
        addrBuffer[i] = 0;
    GX_PatSeqHwAccess().setJumpTableCacheLoadAddr(reg, *addrBuffer);
}
                                                       
void GX_JmpJsrTable::
buildModiStream() 
{                          
    if (_jmpFromTable.size() == 0) return;
    if (!_modiVld) {
        _modiVld = new ModiStreamBuffer();
        for ( int i = 0; i < _jmpFromTable.size(); i++) {
            unsigned int startAddr = ((_jmpFromTable[i]->_jmpFromPatStartHWVecAddr)/GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE) * GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE; 
            unsigned int labelOffset = _jmpFromTable[i]->_jmpFromLabelOffset;
            unsigned int opcode  = _jmpFromTable[i]->_opCode;
            unsigned int cache_index = _jmpFromTable[i]->_jmpToCacheIndex;
            unsigned int offset = _jmpFromTable[i]->_jmpToCacheOffset;
            // operand : isShort:15 jumpTarget cache index :13:8  offset 6:0
            unsigned int operand = 0;
            if (opcode == CondJump) {
                operand = (cache_index << 8) | (offset & 0x7);
            } else if (opcode == CondJSR) {
                operand = (_jmpFromTable[i]->_isShort << 15) | (cache_index << 8) | (offset & 0x7F);
            } else // opcode == CondJSRM
                operand = offset & 0x3FF; // 1023
            _modiVld->addData(startAddr+labelOffset, 0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, (opcode << GX_STGPAT::OPCODE_SHIFT_BIT) | operand);
        }
        _modiVld->endData();
    }
}
                                                       

// Insert jump table index into "jmpFromAddr" parallel vector locations.  There's no need to
// remember/restore the previous vector index field values since they will be updated as part
// of setting up for each burst in which they participate.  May throw exception from HwAccess layer.
void GX_JmpJsrTable::
setVectorJmpIndexes(Core::HWContext& hwc) 
{                          
    if (_jmpFromTable.size() == 0) return;
    //Region_Timer rt("GX_JmpJsrTable::setVectorJmpIndexes()", __FILE__, __LINE__, 0);
    _modiVld->load(hwc);

}

void GX_JmpJsrTable::
setVectorJmpIndexes(Core::Register &reg) 
{                          
    if (_jmpFromTable.size() == 0) return;
    //Region_Timer rt("GX_JmpJsrTable::setVectorJmpIndexes()", __FILE__, __LINE__, 0);
    _modiVld->load(reg);

}


// dump member data
void GX_JmpJsrTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of GX_JmpJsrTable:\n", Indent(indent));
    fprintf(fp, "%slastUsedIndex = %d", Indent(indent+1), lastUsedIndex);
    int i;
    fprintf(fp, "\n");
    fprintf(fp, "%s_JmpFromTable:\n", Indent(indent+1));
    for ( i = 0; i < _jmpFromTable.size(); i++) {
        unsigned int jmpFrAddr = _jmpFromTable[i]->_jmpFromPatStartHWVecAddr/8 + _jmpFromTable[i]->_jmpFromLabelOffset;
        fprintf(fp, "%s_JmpFromTable[%2d]: _jmpFromAddress= 0x%08x (%8u) _jmpToCacheIndex = %2d _jmpToCacheOffset = %2d with _opCode = %s _isShort = %s\n",
                Indent(indent+2), i, jmpFrAddr, jmpFrAddr, _jmpFromTable[i]->_jmpToCacheIndex, _jmpFromTable[i]->_jmpToCacheOffset, (_jmpFromTable[i]->_opCode==CondJump) ? "JMP" : (_jmpFromTable[i]->_opCode== CondJSR) ? "JSR" : "JSRM", _jmpFromTable[i]->_isShort ? "Yes" : "No");
    }
    fprintf(fp, "%s_JmpToTable:\n", Indent(indent+1));
    for (i = 0; i < _jmpToTable.size(); i++) {
        fprintf(fp, "%s_jmpToTable[%2d] cache index: %2d, cache addr = 0x%08x (%8u)\n", Indent(indent+2), i, _jmpToTable[i].second, _jmpToTable[i].first, _jmpToTable[i].first);
    }
    fprintf(fp, "%sEnd Dump of GX_JmpJsrTable\n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class GX_PatternExecMgr (done)
// Singleton class that creates / delivers instances of GX_PatternExec for a given burstId
// ------------------------------------------------------------------------------------------------

GX_PatternExecMgr* GX_PatternExecMgr::_instance = NULL;
std::vector<GX_ScanSetup *> GX_ScanSetup::_activeScanSetup;

// Debug printout control flags.  They're static so they can be set within the totalview
// debugger.  They should also be set if an appropriate environment variable is defined.
bool GX_PatternExec::_debugPrint = false;
bool GX_PatternExec::_captureAll = false;
bool GX_PatternExec::_singleThread = false;
bool GX_PatternExec::_stopOnFail = false;

GX_PatternExecMgr::
~GX_PatternExecMgr()
{
    for (std::map<unsigned int, GX_PatternExec *>::iterator iter = _patternExecs.begin(); iter != _patternExecs.end(); ++iter) {
        delete (*iter).second;
    }
}

// Return pointer to singleton
GX_PatternExecMgr* GX_PatternExecMgr::
getInstance()
{
    if (_instance == NULL) {
        _instance = new GX_PatternExecMgr();
        // Initialize the class members one time
        GX_PatternExec::_debugPrint = (getenv("GX_PatternExecDebug") != NULL);
        GX_PatternExec::_captureAll = (getenv("GX_CaptureAll") != NULL);
        GX_PatternExec::_singleThread = (getenv("USING_SINGLETHREAD") != NULL);
        GX_PatternExec::_stopOnFail = (getenv("GX_StopOnFail") != NULL);
    }
    
    return _instance;
}

// Return a reference to an instance of GX_PatternExec for a burstId; create one if necessary
GX_PatternExec& GX_PatternExecMgr::
getPatternExec(unsigned int burstId)
{
    std::map<unsigned int, GX_PatternExec *>::iterator iter = _patternExecs.find(burstId);
    if (iter == _patternExecs.end()) {
        GX_PatternExec* patExec = new GX_PatternExec(burstId);
        _patternExecs[burstId] = patExec;
        return *patExec;
    }
    return *((*iter).second);
}


// ------------------------------------------------------------------------------------------------
//                                      Class GX_PatternExec
// ------------------------------------------------------------------------------------------------

// A PatternBurst is now embedded in a PatternSetup, so there is no sharing of a PatternExec instance
// across multiple PatternSetups.  Thus there is no need for a per-section cache of PatternExec data.
// The PatternExec instance (burstId) is unique per section.

GX_PatternExec::
GX_PatternExec(unsigned int burstId) :
    _burstId(burstId), _lastSetupIdx(-1), _scanConfigId(-1), _maxDataRatio(-1),
    _hasDspCaptureRefs(false), _hasDspSendRefs(false), _hasRegSendRefs(false), _hasMSPG(false),
    _evaluateTransactionCount(-1), _allocateTransactionCount(-1), _digSlices(), _burstExecSupport(burstId), _scanPatLVForScanConfigId(NULL)
{
//   if (_singleThread) 
//       std::cout << "Running burst in single thread" << std::endl;
}

GX_PatternExec::
~GX_PatternExec()
{
    for (std::map<int, LTXC::Core::DmaScatterBuffer *>::iterator it1 = _dmaScatter.begin(); it1 != _dmaScatter.end(); ++it1)
        if (it1 -> second != NULL)
            delete it1 -> second;
    _dmaScatter.clear();

    for (std::vector<GX_PatternExec::BurstSetup *>::iterator iter = _burstSetups.begin(); iter != _burstSetups.end(); ++iter) {
        delete *iter;
    }
    if (_scanConfigId >= 0) {
       GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(_scanConfigId);
       delete scanSetup;
    }
}

GX_PatternExec::BurstSetup* GX_PatternExec::
findBurstSetup(int idx) const
{
    return (idx >= 0 && idx < _burstSetups.size()) ? _burstSetups[idx] : NULL;
}

GX_PatternExec::BurstSetup* GX_PatternExec::
getBurstSetup(int idx)
{
    //Region_Timer rt("GX_PatternExec::getBurstSetup()", __FILE__, __LINE__, 0);
    BurstSetup *retBS = NULL;
    if (idx >= 0) {
        if (idx >= _burstSetups.size())
            _burstSetups.resize(idx + 1);
        if (_burstSetups[idx] == NULL)
            _burstSetups[idx] = new GX_PatternExec::BurstSetup();
        retBS = _burstSetups[idx];
    }
    return retBS;
}

// Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object
GX_PatternLV* GX_PatternExec::
getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport)
{
    //Region_Timer rt("GX_PatternExec::getPatternLV()", __FILE__, __LINE__, 0);
    GX_PatternLV* gxPatLV = NULL;
    if (!patSupport.Valid()) {
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        std::stringstream msg;
        msg << "Internal error: Invalid parameter patSupport "
            << "for pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\"";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    else {
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("GX");
        UTLPatternType gxPatType(GX_PAT, digitalTypeId, digSlice.GetDataRatio());

        UTLInstrPatVarSupport transLV = patSupport.GetTranslatedPatternVar(digSlice, gxPatType);
        if (transLV.Valid()) {
            gxPatLV = GX_PatternLVManager::Instance()->GetPatternLV(transLV);
        }
    }
    return gxPatLV;
}


// Returns true if this burst has DSP control references of a given type: DSP Send, DSP Capture, Register Send
bool GX_PatternExec::
hasDspControlRefs(UTL_ReferenceType type) const
{
    int numRows = _burstExecSupport.GetNumRows();
    for (int row = 0; row < numRows; row++) {
        UTLPatternSupport pat = _burstExecSupport.GetPattern(row);
        if (pat.Valid()) {
            UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();
            for (dsIter.Begin(getHwTypeAttr()); !dsIter.End(); ++dsIter) {
                UTLSrcPatVarSupport srcPatVar = pat.GetSourcePatternVar(*dsIter);
                if (!srcPatVar.Valid())
                    return false;
                int numRefIndexs = srcPatVar.GetNumPinReferences(type);
                for (int refIndex = 0; refIndex < numRefIndexs; ++refIndex) {
                    const UTL::PinML refPins = srcPatVar.GetPinReferencePins(type, refIndex);
                    utl_IPinML iPins = UTL_GetInternalPinML(refPins);
                    iPins.SetFilter(getHwTypeAttr());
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


GX_PatternExec::SliceSetup *GX_PatternExec::getGXSliceSetup(int sliceIdx)
{
    char errMsg[1000];
    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;
    GX_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        std::stringstream msg;
        msg << "Internal error: Invalid pattern row " << patRow + 1  << " "
            << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return NULL;
    }
    GX_PatternExec::SliceSetup* sliceSetup = burstSetup->findSliceSetup(sliceIdx);
    if (sliceSetup == NULL) {
        std::stringstream msg;
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        msg << "Internal error: Unable to find slice setup at index " << sliceIdx << " "
            << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return NULL;
    }
    return sliceSetup;
}


void GX_PatternExec::getStartStopAddr(const UTLDigitalSlice& digSlice, GX_PatternLV *patLV, int dataRatio, int row, unsigned int &startAddr, unsigned int &stopAddr)
{
    unsigned int patLoadAddr = patLV->GetParallelPhysicalAddress();
    startAddr = patLoadAddr / userVecsPerSeqInstr;
    stopAddr = startAddr;
    if (_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_ENTRY_LABEL) {
        startAddr += (_burstExecSupport.GetEntryLabel(row).GetStartVector(digSlice) * dataRatio);
    }    
    if (_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_EXIT_LABEL) {
        stopAddr += (_burstExecSupport.GetExitLabel(row).GetEndVector(digSlice) * dataRatio);
        stopAddr += (dataRatio - 1);
    } else {
        stopAddr += (patLV->GetPatternSize() - 1);   
    }
}

// Extract jump table targets for a burst; also while in the loop check for MSPG pattern data too.
// If single row execution is specified, the table will be built for the currently selected row.  
// Otherwise the jump table built will be for the entire burst.
// First collect all JMP/JSR microinstructions, add them to the list then sort the list
// based on jmpToAddress, then go over the list and build up JmpJsr Cache table
bool GX_PatternExec::
buildJmpJsrTableAndMspgDat(GX_PatternExec::BurstSetup& burstSetup, int fromPatRow, int toPatRow)
{
    bool status = true;
    GX_PatternLV* mspg_pat = NULL;
    char errMsg[1000];
    int lastNonReferencePatRow = toPatRow;

    // Iterate through the pattern list and find out the last non-reference pattern
    for (int row = toPatRow; row >= fromPatRow; --row) {
        UTL_PB_ROW_STATUS_FLAGS flag = _burstExecSupport.GetFlags(row);
        if (flag & UTL_PB_ROW_HAS_REF_PATTERN)  // if the pattern is reference then continue
            continue;
        else {
            lastNonReferencePatRow = row;
            break;
        }
    }
                                                            
    // Iterate through the digital slices for each pattern.  Because the data rate will be
    // different for each slice, the number of tester vectors for each slice will be different,
    // as may be the pattern load address and any label offsets for each slice.
    int dsIdx = 0;
    //Region_Timer rt("GX_PatternExec::buildJmpJsrTableAndMspgDat()", __FILE__, __LINE__, 0);
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); status && (dsIter != _digSlices.end()); ++dsIter, ++dsIdx) {
        int dataRatio = (*dsIter).GetDataRatio();
        GX_PatternExec::SliceSetup* sliceSetup = burstSetup.getSliceSetup(dsIdx);
        if (sliceSetup == NULL) {
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            std::stringstream msg;
            msg << "Internal error: Unable to find slice setup at index " << dsIdx << " with data ratio " << dataRatio << " "
                << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
            continue;
        }

        int toPatLoadAddr, fromPatLoadAddr;
        int toSrcOffset(-1), fromSrcOffset(-1);

        // Vector of sorted label and its related reference information for this slice
        std::vector < MyJmpJsrStruct > LabelVec;

        for (int row = fromPatRow; status && (row <= toPatRow); row++) {
            UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
            if (patSupport.Valid()) {
                UTLSrcPatVarSupport fromSrcPatVar = patSupport.GetSourcePatternVar(*dsIter);
                if (fromSrcPatVar.Valid()) {
                    UTLPatternSupport fromSrcPat = fromSrcPatVar.GetParent();
                    GX_PatternLV *fromPatLV = getPatternLV(*dsIter, fromSrcPat);                    
                    if (fromPatLV && !fromPatLV->IsMspgPattern()) {
                        // Retrieve Start and Stop address of current execution pattern burst
                        unsigned int startAddr(0), stopAddr(0);
                        getStartStopAddr(*dsIter, fromPatLV, dataRatio, row, startAddr, stopAddr);
                        // Check if there is any branch microinstruction at the last 2 vectors of the burst segment

                        UTLPatternMicroInstrData invalidMicroData;
                        unsigned int invalidVec = -1;
                        if (stopAddr - startAddr < minVecsAfterBranch) continue;    
                        if (fromPatLV->InvalidLastVector(stopAddr, minVecsAfterBranch, invalidMicroData, invalidVec)) { 
                            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1)); 
                            std::stringstream msg;
                            msg << "For digital type \"" << gxHWType << "\", pattern branch instructions on the last two vectors of any of the patterns within a pattern burst is not supported. "
                                << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", detected usage of branch micro-instruction " 
                                << "\"" << invalidMicroData.GetInstStr() << "\" on vector " << invalidVec << " " 
                                << "in pattern \"" << fromSrcPatVar.GetName().c_str() << "\" at row " << row << ".  "
                                << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            status = false;
                            continue;
                        } 
                        // Check for MicroInstruction JSR, JMP
                        fromPatLoadAddr = fromPatLV->GetParallelPhysicalAddress();

                        int numRefs = fromSrcPatVar.GetNumMicroInstrRefs();
                        for (int refIdx = 0; status && (refIdx < numRefs); refIdx++) {
                            const char* refName(NULL);              
                            UTL_MicroRefType refType;

                            // Query Jump/Jsr to information
                            UTLSrcPatVarSupport toSrcPatVar = fromSrcPatVar.GetMicroInstrRef(refIdx, refName, fromSrcOffset, toSrcOffset, refType);
                            bool valid = toSrcPatVar.Valid();
                            if (valid && (refType == UTL_MICRO_REF_JMP || refType == UTL_MICRO_REF_JSR || 
                                          refType == UTL_MICRO_REF_ENDLOOP_CPU)) {
                                UTLPatternSupport toSrcPat = toSrcPatVar.GetParent();
                                // calculate jmpFromAddr in user term
                                unsigned int jmpToAddr = -1;
                                unsigned int jmpFromAddr = (fromPatLoadAddr / userVecsPerSeqInstr) + (fromSrcOffset * dataRatio);

                                if (((jmpFromAddr < startAddr) || (jmpFromAddr > stopAddr)) && refType == UTL_MICRO_REF_JMP)
                                    continue; // not our burst

                                if (status && (refType == UTL_MICRO_REF_JMP || refType == UTL_MICRO_REF_JSR)) {
                                    unsigned int opCode = (refType==UTL_MICRO_REF_JMP) ? CondJump : CondJSR;
                                    // get patternLV for "jump to" pattern
                                    GX_PatternLV* toPatLV = getPatternLV(*dsIter, toSrcPat);
                                    if (toPatLV == NULL) {
                                        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                        std::stringstream msg;
                                        msg << "Internal error: Unable to retrieve GX_PatternLV object for pattern \""
                                            << toSrcPatVar.GetName().c_str() << "\", "
                                            << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".  "
                                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed.";
                                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                        status = false;
                                    }
                                    else if (toSrcOffset != -2) {  // indicates a return value needing to be skipped                              
                                        toPatLoadAddr = toPatLV->GetParallelPhysicalAddress();
                                        // calculate jmpToAddr in user term
                                        jmpToAddr =  (toPatLoadAddr / userVecsPerSeqInstr) +  (toSrcOffset * dataRatio);
                                        std::string label(refName); 
                                        unsigned int subrLen = 0; 
                                        if (status && (refType == UTL_MICRO_REF_JMP))
                                        {
                                            if (!(toPatLV->IsMspgPattern())) {
                                                // Validate that we are not jumping from one pattern to another.
                                                if (fromPatLV != toPatLV) {
                                                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                                    std::stringstream msg;
                                                    msg << "For digital type \"" << gxHWType << "\", Branching JMP and CJMP micro-instruction from one pattern to another is not allowed.  "
                                                        << "The JMP or CJMP micro instruction on vector " << fromSrcOffset
                                                        << " jumps to a label \"" << label.c_str() << "\" in a different pattern \"" << toSrcPatVar.GetName().c_str() << "\".  "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName())
                                                        << "\" will not be executed."; 
                                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                    status = false;
                                                }
                                                // Validate that we are not jumping outside of the pattern 
                                                if ( (jmpToAddr < startAddr) || (jmpToAddr > stopAddr) ) {
                                                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                                    std::stringstream msg;
                                                    msg << "For digital type \"" << gxHWType << "\", Branching JMP and CJMP micro-instruction outside a pattern burst is not allowed.  "
                                                        << "The JMP or CJMP micro instruction on vector " << fromSrcOffset
                                                        << " jumps to a label \"" << label.c_str() << "\" outside the vectors executed by this pattern burst.  "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName())
                                                        << "\" will not be executed."; 
                                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                    status = false;
                                                }
                                            }
                                        }
                                        // Call GX_PatternLV to determine if this is the MSPG pattern
                                        if (toPatLV->IsMspgPattern()) {
                                            _hasMSPG = true;
                                            if (mspg_pat == NULL || toPatLV == mspg_pat) {
                                                sliceSetup->_MSPGStartAddr = (toPatLoadAddr / userVecsPerSeqInstr);
                                                sliceSetup->_MSPGPatternLength = toSrcPatVar.GetPatternSize();
                                                // if MSPG pattern, then only convert JSR to JSRM and add to the list
                                                // else dont do anything
                                                if (opCode == CondJSR)
                                                    opCode = CondJSRM;
                                                else
                                                    opCode = 0;
                                                mspg_pat = toPatLV;
                                                if (sliceSetup->_MSPGPatternLength > maxMSPCacheLength) {
                                                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                                    std::stringstream msg;
                                                    msg << "For digital type \"" << gxHWType << "\", maximum micro-sequencer pattern size allowed is " 
                                                        << maxMSPCacheLength  << " per pattern burst.  "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", contains micro-sequencer pattern "
                                                        << toSrcPatVar.GetName().c_str() << "\" of size " <<  sliceSetup->_MSPGPatternLength << ".  "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                    status = false;                                                                                                         
                                                }
                                            } else {
                                                const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                                std::stringstream msg;
                                                msg << "For digital type \"" << gxHWType << "\", only single micro-sequencer pattern is allowed per pattern burst. " 
                                                    << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", has more than one micro-sequencer patterns detected: \""
                                                    << mspg_pat->GetName().c_str() << "\", and \"" << toPatLV->GetName().c_str() << "\".  "
                                                    << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                status = false;
                                            }
                                        } 
                                        if (status == true) {  
                                            if ((opCode == CondJump) || ((opCode == CondJSRM || opCode == CondJSR) && (fromPatLV->SubmitJsrRef(label, fromSrcOffset, toPatLV, toSrcOffset, subrLen) == true)))  {                  
                                                // For JSRM, instead of get jmpToAddr, just report the offset relative to MSPG pattern
                                                if (opCode == CondJSRM) jmpToAddr = toSrcOffset * dataRatio;
                                                if (opCode == CondJump) {
                                                    if (jmpFromAddr == jmpToAddr) continue; // with next for (int refIdx = 0; ...)
                                                }
                                                JmpJsrRecord rec(fromPatLoadAddr, fromSrcOffset * dataRatio, jmpToAddr, subrLen, opCode);
                                                // cout << "opCode = " << opCode << " jmpFromAddr = " << jmpFromAddr << "jmpToAddr = " << jmpToAddr << " stopAddr = " << stopAddr << " minUserCycleCountAtEnd = " << minUserCycleCountAtEnd << endl;
                                                // validate 192 cycles restrictions
                                                bool endedInStop = false;
                                                if ((opCode == CondJump) && (row < lastNonReferencePatRow) && !(toPatLV->ValidateCycleCounts(*dsIter, jmpToAddr, stopAddr, minUserCycleCountAtEnd, endedInStop)) && endedInStop == false) {
                                                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                                    std::stringstream msg;
                                                    msg << "For digital type \"" << gxHWType << "\", no jump to label allowed within the last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern burst rows, except the last row. "
                                                        << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", detected jumping within last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern \"" << toSrcPatVar.GetName().c_str() << "\" at row " << row << ". "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                    status = false;                                                
                                                } else if ((opCode == CondJSR) && (row < lastNonReferencePatRow) && !(fromPatLV->ValidateCycleCounts(*dsIter, jmpFromAddr+1, stopAddr, minUserCycleCountAtEnd, endedInStop)) && endedInStop == false) {
                                                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                                    std::stringstream msg;
                                                    msg << "For digital type \"" << gxHWType << "\", no subroutine calls are allowed within the last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern burst rows, except the last row. "
                                                        << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", detected subroutine call within last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern \"" << fromSrcPatVar.GetName().c_str() << "\" at row " << row << ". "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                    status = false; 
                                                } else {                                               if (status == true)                                              
                                                    LabelVec.push_back(MyJmpJsrStruct(jmpToAddr, rec));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (status == true) {     
            // sort labelVec
            std::sort(LabelVec.begin(), LabelVec.end(), less_than_key());
            // Now add to cache
            bool jmpJsrStatus = true;
            for (int i = 0; i < LabelVec.size(); i++) {
                JmpJsrRecord &st = LabelVec[i]._jmpJsrRec;
                jmpJsrStatus &= sliceSetup->_jmpJsrTable.add(st.fromPatLoadAddr, st.fromSrcOffset, st.toPatAddr, st.subrLen, st.opCode);                                    
            }

            if (jmpJsrStatus == false) {
                status = false;
                const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                std::stringstream msg;
                msg << "For digital type \"" << gxHWType << "\", each pattern burst is limited to " << MAX_JMP_TABLE_SIZE << " jump target cache entries."
                    << " Each unique JMP target usage takes a single jump target cache entry. Each unique JSR target usage can take up to 2 jump target cache entries." 
                    << " Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\""
                    << " has a total of " << LabelVec.size() << " unique JMP/JSR usages requiring " << sliceSetup->_jmpJsrTable._jmpToTable.size() << " jump target cache entries." 
                    << " Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            } 
            if (status == true) { 
                // Build MODI Stream
                sliceSetup->_jmpJsrTable.buildModiStream();
            }
        }
        // Clear LabelVec
        LabelVec.clear();
    }
    return status;
}

// Extract parallel and scan segment order tables for a burst.  If single row execution is specified,
// the tables will be built for the currently selected row.  Otherwise the tables will be for the entire burst.
bool GX_PatternExec::
buildSegmentOrderTables(GX_PatternExec::BurstSetup& burstSetup, int fromPatRow, int toPatRow)
{
    const unsigned int rptCnt = 1;      // execute segment only once
    char errMsg[1000];
    int lastNonReferencePatRow = toPatRow;

    //Region_Timer rt("GX_PatternExec::buildSegmentOrderTables()", __FILE__, __LINE__, 0);
    // Iterate through the pattern list and find out the last non-reference pattern
    for (int row = toPatRow; row >= fromPatRow; --row) {
        UTL_PB_ROW_STATUS_FLAGS flag = _burstExecSupport.GetFlags(row);
        if ((flag & UTL_PB_ROW_HAS_REF_PATTERN) || (flag & UTL_PB_ROW_BYPASSED) )  // if the pattern is reference or Bypass then continue
            continue;
        else {
            lastNonReferencePatRow = row;
            break;
        }
    }

    // Iterate through the patterns and build the Parallel Segment Order and Scan Segment Order tables per slice
    for (int row = fromPatRow; row <= toPatRow; row++) {
        bool histCapt = (row == fromPatRow); // hist capture = true on first segment, false on others
        bool lastSeg = (row == lastNonReferencePatRow);
        UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
        if (patSupport.Valid()) {
            // Iterate through the digital slices for each pattern.  Because the data rate will be
            // different for each slice, the number of tester vectors for each slice will be different,
            // as may the pattern load address and any label offsets for each slice.
            int dsIdx = 0;

            const bool ignoreFail = false;      // init ignore fail = false
            const bool dataCapt = false;        // init data capture = false

            GX_MTDPatternAllocator* patAlloc = GX_MTDPatternAllocator::Instance();
            for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter, ++dsIdx) {
                int dataRatio = (*dsIter).GetDataRatio();
                GX_PatternLV* patLV = getPatternLV(*dsIter, patSupport);
                if (!patLV)
                    continue;

                GX_PatternExec::SliceSetup* sliceSetup = burstSetup.getSliceSetup(dsIdx);
                if (sliceSetup == NULL) {
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    std::stringstream msg;
                    msg << "Internal error: Unable to find slice setup at index " << dsIdx << ", with data ratio " << dataRatio << " "
                        << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                    
                }
                // get resources (channels) to those in this slice that are of my instrument type
                PinML pins = _burstExecSupport.GetPins(*dsIter);
                sliceSetup->_iPinML = UTL_GetInternalPinML(pins);
                sliceSetup->_iPinML.SetFilter(getHwTypeAttr());
                const Core::Resource myRsrcs(sliceSetup->_iPinML.GetFilteredTesterBusResource());
                // Store the resource for later used
                sliceSetup->setResources(myRsrcs);   
                
                // Check if more then one sites are shared in a segment then enable capture only 16 fails per pin feature
                // As long it is enable, it stay enable unless user run single site
                sliceSetup->prepareDatalogSetup();                

                unsigned int patLoadAddr = 0xffffffff;
                unsigned int wrdLength = 0xffffffff;  // unused
                if (!(patAlloc->GetPatternInfo(patLV->GetParallelPID(), patLoadAddr, wrdLength))) {
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    std::stringstream msg;
                    msg << "Internal error: Unable to get load address/size for pattern \""
                        << (const char*)(patSupport.GetName()) << "\", with data ratio " << dataRatio
                        << " for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }
                unsigned int startAddr(0), stopAddr(0);
                getStartStopAddr(*dsIter, patLV, dataRatio, row, startAddr, stopAddr);
                // dont care about reference patterns
                if (_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_REF_PATTERN)
                    continue;
                if (lastSeg && (row == fromPatRow))  { // just single pattern / burst 
                    if (((stopAddr - startAddr) + 1) < minUserVecsPerSinglePatBurst) {
                        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                        std::stringstream msg;
                        msg << "For digital type \"" << gxHWType 
                            << "\", minimum required number of vectors for single executed pattern burst is "
                            << minUserVecsPerSinglePatBurst << ". "
                            << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                            << "\", row " << row << " using pattern \"" <<  (const char *)(patSupport.GetName()) << "\" has only "
                            << ((stopAddr - startAddr) + 1) << " vector(s).  "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                } else { // if there are more patterns in the burst
                    // Validate that all table entries has atleast 8 vectors and 256 cycles except incase of HALT
                    const int minUserCycles = minUserCycleCount;
                    if (((stopAddr - startAddr) + 1) < minUserVecs) {
                        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                        std::stringstream msg;
                        msg << "For digital type \"" << gxHWType 
                            << "\", minimum required number of vectors for a pattern row in a multiple excecuted patterns burst is "
                            << minUserVecs  << ". "
                            << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                            << "\", row " << row << " using pattern \"" << (const char *)(patSupport.GetName()) << "\" has only "
                            << ((stopAddr - startAddr) + 1) << " vector(s).  "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed. "; 
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                    bool endedInStop = false;
                    if (patLV->ValidateCycleCounts(*dsIter, startAddr, stopAddr, minUserCycles, endedInStop) == false && endedInStop == false) {
                        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                        std::stringstream msg;
                        msg << "For digital type \"" << gxHWType 
                            << "\", minimum required number of cycles for pattern row in a multiple executed patterns burst is "
                            << minUserCycles  << ". "
                            << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                            << "\", row " << row << " using pattern \"" << (const char *)(patSupport.GetName()) << "\" has less than minimum required cycles. "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed. "; 
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                }

                // record Parallel Segment            
                if (!(sliceSetup->_parallelSegmentTable.addSegment(startAddr, stopAddr, 
                                  rptCnt, histCapt, dataCapt, ignoreFail, lastSeg))) {
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    std::stringstream msg;
                    msg << "For digital type \"" << gxHWType << "\", maximum number of patterns allowed within a burst is limited to " 
                        << maxPVSOTLength << ". "
                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", contains more than allowed number of patterns. "
                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }

                // if scan is used, record a Scan Segment entry
                int scanPId = patLV->GetScanPId();
                if (scanPId >= 0) {
                    // Get scan pattern physical load address and length in terms of 32-bit words in the SODIMM
                    // memory space.  The SODIMM load address may not be a multiple of 8, since SegmentOrderTables may be mixed
                    // between patterns in the SODIMM space, but the word length always will be modulo-8 for a pattern.

                    unsigned int scanLoadAddr = 0xffffffff;
                    unsigned int scanWrdLength = 0xffffffff;            // unused

                    if  (!(patAlloc->GetPatternInfo(scanPId, scanLoadAddr, scanWrdLength))) {
                        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                        sprintf (errMsg, "Internal error: Unable to get scan load address/size for pattern \"%s\"  of digital type \"%s\". Pattern burst \"%s\" will not be executed.", (const char *)(patSupport.GetName()), gxHWType, (const char *)(_burstExecSupport.GetFullName()));
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                    if (_scanConfigId < 0) {
                        _scanConfigId = patLV->GetScanConfigId();
                        _scanPatLVForScanConfigId = patLV;
                    }
                    GX_ScanSetup *scan_setup = GX_ScanSetup::getScanSetup(_scanConfigId);
                    scan_setup->Resolve();
                    int numChains = (scan_setup != NULL) ? scan_setup->getMaxNumScanBusCount() : 0;

                    UTLSrcPatVarSupport srcPatVar = patSupport.GetSourcePatternVar(*dsIter);
                    // We can use the generic scan chain length because the physical length will always match it.
                    unsigned int chainLength = srcPatVar.Valid() ? srcPatVar.GetPatternSize(UTL_ScanBlk) : 0;
                    unsigned int chainLengthMemWords = 0;
                    unsigned int chainRemainer = 0;
                    unsigned int maxChainLength = 0;
                    int loopCount = 1;
                    int numDspg = 8; // defaults to max usage of DSPG (overwritten by ScanSetup)
                    int numDspc = 8; // defualts to max usage of DSPC (overwritten by ScanSetup)
                    if ( scan_setup ) {
                        numDspg = scan_setup->getDspgCount();
                        numDspc = scan_setup->getDspcCount();
                    }

                    const unsigned int maxSegmentOrderScanLength = 16777215;
                    if (chainLength > maxSegmentOrderScanLength) {
                        // split the scan entry into mulitple entries in the scan segment order table, the chainLength is
                        // to big to fit in one entry.  Calculate where to split the entry, this has to be done on a chunk
                        // boundry which contains the full scan chain.

                        int elmentsPerChunk = (numChains <= 8) ? 256 : (numChains >8 && numChains <= 16) ? 128 : (numChains > 16 && numChains <=32) ? 64 : 32;
                        int pinsPerChunk = 1024 / elmentsPerChunk;
                        int numChunks = boost::integer::lcm(pinsPerChunk, numChains) / numChains;
                        int scanElementsPerGroup = numChunks* elmentsPerChunk;
                        int numGroups = maxSegmentOrderScanLength /scanElementsPerGroup;
                        maxChainLength = scanElementsPerGroup * numGroups;
                        chainRemainer = chainLength - maxChainLength;
                        chainLength = maxChainLength;
                        chainLengthMemWords = GX_MTDPatternAllocator::calculateScanMemSize(numDspg, numDspc, maxChainLength);
                        
                    }

                    bool done = false;
                    while (done == false) {
                    if (!(sliceSetup->_dspScanSegmentTable.addSegment(SCAN_SEGMENT, scanLoadAddr / userVecsPerSeqInstr, 
                                                                          numChains, chainLength, loopCount, (lastSeg && chainRemainer ==0)))) {  // Scan LoopCount = 1
                        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                        std::stringstream msg;
                        msg << "For digital type \"" << gxHWType << "\", maximum number of scan patterns allowed within a burst is limited to " 
                            << maxDSPSOTLength << ". "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", contains more than allowed number of scan patterns. "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                        if (chainRemainer == 0)
                            done = true;
   
                        if (chainRemainer > 0) {
                            scanLoadAddr += chainLengthMemWords;
                            if (chainRemainer <= maxSegmentOrderScanLength) {
                                chainLength = chainRemainer;
                                chainRemainer =0;
                            }
                            else {
                                chainRemainer -= maxChainLength;
                                chainLength = maxChainLength;
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

// Load the burst setup parallel and scan, rsp, dsp segment order tables to pattern memory.
bool GX_PatternExec::
loadSegmentOrderTables(GX_PatternExec::BurstSetup& burstSetup)
{
    // Iterate through the slices and load the Parallel Segment Order and Dsp Scan Segment Order tables
    // into pattern DRAM.
    // Also build map<sliceId, <vector<segmentIds>> for DPSMgr
    std::vector<unsigned int> segmentIDVect;
    bool status = true;
    bool loadFromTop = (_burstExecSupport.GetNumDigitalSlices() > 1) ? true : false;
    int numSlices = burstSetup._sliceSetups.size();
    for (unsigned int dsIdx = 0; dsIdx < numSlices; dsIdx++) {
        GX_PatternExec::SliceSetup* sliceSetup = burstSetup.findSliceSetup(dsIdx);
        if (sliceSetup == NULL) {
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            char errMsg[1000];
            sprintf(errMsg, "Internal error: Unable to find slice setup at index %d for pattern burst \"%s\" of digital type \"%s\".", dsIdx, (const char *)(_burstExecSupport.GetFullName()), gxHWType);
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        status &= sliceSetup->_parallelSegmentTable.loadToDRAM(sliceSetup->_iPinML, sliceSetup->_segResources, loadFromTop);
        status &= sliceSetup->_dspScanSegmentTable.loadToDRAM(sliceSetup->_iPinML, sliceSetup->_segResources, loadFromTop);

        GetSegmentIds(sliceSetup->_iPinML, -1, segmentIDVect);   
        burstSetup.sliceSegmentIDVectMap[dsIdx] = segmentIDVect;
    }
    return status;
}

// Build up _digSlices list for this pattern exec
bool GX_PatternExec::
Evaluate()
{
    Region_Timer rt("GX_PatternExec::Evaluate()", __FILE__, __LINE__, 0);

//    if (_debugPrint)
//        printf("GX_PatternExec::Evaluate(): Pattern Burst \"%s\"\n", (const char *)(_burstExecSupport.GetFullName());

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _evaluateTransactionCount)
        return true;
    _scanConfigId = -1;
    _maxDataRatio = -1;
    _hasDspCaptureRefs = false;
    _hasDspSendRefs = false;
    _hasRegSendRefs = false;
    _hasMSPG = false;
    _scanPatLVForScanConfigId = NULL;
    _digSlices.clear();
    // get the maximum data ratio across all slices; will be the same for single row execution
    _maxDataRatio = 1;
    UTLDigitalSliceIter dsIter = _burstExecSupport.GetDigitalSliceIter();
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    for (dsIter.Begin(getHwTypeAttr()); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice digSlice = (*dsIter);
        const UTL::PinML slicePins = _burstExecSupport.GetPins(digSlice);
        utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
        iPins.SetFilter(getHwTypeAttr());
        const LTXC::Core::Resource& sliceFilteredRsrc = iPins.GetFilteredTesterBusResource();
        if (sliceFilteredRsrc.any()) {
            _digSlices.push_back(digSlice); // Build list of valid digital slices to process
            int dataRatio = (digSlice).GetDataRatio();
            if (dataRatio > _maxDataRatio)
                _maxDataRatio = dataRatio;
        }
    }
    _evaluateTransactionCount = transCount;

    return true;
}

// Validate burst constraints
// Validate burst:
// 1. Scan and DSPG cant be existed in the same burst
// Also validate MSPG and build MSPG info:
//  1. No MSPG pattern existed in Pattern Burst, or marked as execution as Start or End pattern
//  2. MSPG pattern can only run indirect
//  3. Length of MSPG pattern has to be < 1K
//  4. only one indirect MSPG pattern can be used per pattern burst
bool GX_PatternExec::
Allocate()
{
    Region_Timer rt("GX_PatternExec::Allocate()", __FILE__, __LINE__, 0);
    bool retStatus = true;
    char errMsg[1000];
//    if (_debugPrint)
//        printf("GX_PatternExec::Allocate(): Pattern Burst \"%s\"\n", (const char *)(_burstExecSupport.GetFullName());

    // Get out, if ther are no digital slices to allocate (possible if there are no GX1 pins involved)
    if (_digSlices.size() == 0) {
        return true;
    }

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _allocateTransactionCount) {
        return true;
    }

    // obtain scan config id for this burst
    _scanConfigId = -1;
    int numRows = _burstExecSupport.GetNumRows();
    for (int row = 0; row < numRows; row++) {
        UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
        if (patSupport.Valid()) {
            for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter) {
                GX_PatternLV* patLV = getPatternLV(*dsIter, patSupport);
                if (patLV) {
                    // Validate Mspg Pattern
                    if (patLV->IsMspgPattern())
                    {
                        // MSPG pattern is used as reference pattern and can not directly define in pattern burst
                        unsigned int invalidCase = UTL_PB_ROW_START_LAUNCH | UTL_PB_ROW_END_LAUNCH | UTL_PB_ROW_HAS_ENTRY_LABEL | UTL_PB_ROW_HAS_EXIT_LABEL;
                        UTL_PB_ROW_STATUS_FLAGS flag = _burstExecSupport.GetFlags(row);
                        if (flag & invalidCase)
                        {  
                             const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                             std::stringstream msg;
                             msg << "For digital type \"" << gxHWType << "\", the micro-sequencer type of pattern can only be used as reference pattern within a pattern burst and can not be used directly for execution. " 
                                 << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" at row "
                                 << row << " contains micro-sequencer pattern \"" << (const char *)(patSupport.GetName()) << "\" for direct execution. "
                                 << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                             UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);

                             retStatus = false;
                             continue;
                        }
                    }
                    // Validate Scan
                    UTLSrcPatVarSupport srcPatVar = patSupport.GetSourcePatternVar(*dsIter);
                    if (srcPatVar.Valid() && srcPatVar.GetPatternSize(UTL_ScanBlk) > 0) {
                        if (_scanConfigId < 0) {
                            _scanConfigId = patLV->GetScanConfigId();
                            _scanPatLVForScanConfigId = patLV;
                        }
                        else {
                            int scanConfigId = patLV->GetScanConfigId();
                            if (_scanConfigId != scanConfigId) {
                                const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                                std::stringstream msg;
                                msg << "For digital type \"" << gxHWType << "\", all scan patterns must have the same scan pin usage.  " 
                                    << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                                    << "\", detected different scan pin usage between scan pattern \"" << (const char *)(patSupport.GetName())
                                    << "\", and previous scan pattern \"" << _scanPatLVForScanConfigId->GetName().c_str() << "\". "
                                    << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                return false;                                    
                            }
                        }
                    }
                }
            }
        }
    }

    _hasDspSendRefs = hasDspControlRefs(UTL_PAT_REF_DSPSend);
    _hasRegSendRefs = hasDspControlRefs(UTL_PAT_REF_RegSend);
    _hasDspCaptureRefs = hasDspControlRefs(UTL_PAT_REF_Capture);

    {
        InstanceContext ctx { InstanceContext::Mode::PerSession };
        if ((_hasDspSendRefs || _hasRegSendRefs || _hasDspCaptureRefs) && (!UTLRuntimeSupport::TestAndCheckoutLicense("DSP")))
        {
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            sprintf(errMsg, "Pattern execution of burst \"%s\" contains usage of DSP send, REG send, or DSP capture, but this tester does not have a DSP license.\nCannot continue.", (const char *) _burstExecSupport.GetFullName());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
            return false;
        }

        if ((_scanConfigId >= 0) && (!UTLRuntimeSupport::TestAndCheckoutLicense("SCAN"))) 
        {
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            sprintf(errMsg, "Pattern execution of burst \"%s\" contains usage of the SCAN feature, but this tester does not have a SCAN license.\nCannot continue.", (const char *) _burstExecSupport.GetFullName());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
            return false;
        }
    }

    if (_hasDspSendRefs && (_scanConfigId >= 0)) {
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        std::stringstream msg;
        msg << "For digital type \"" << gxHWType << "\", usage of SCAN and DSP Send can not be combined within a pattern burst. " 
            << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" detected usage of both SCAN and DSP Send. "
            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    _allocateTransactionCount = transCount;

    return retStatus;
}

// Create a BurstSetup for this burst (row-selection) if one doesn't exist.  Check the
// PatternSetup PatternBurst transaction count and rebuild and reload segment order tables
// and jump tables to DRAM and record their location.  Validate overall burst usage doesn't
// exceed the maximum size for any table.
bool GX_PatternExec::
ExecPrep()
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_ExecPrep);
    Region_Timer rt("GX_PatternExec::ExecPrep()", __FILE__, __LINE__, 0);
    bool status = true;

    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;
 
    GX_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        char errMsg[256];
        sprintf(errMsg, "Internal error: Invalid pattern row %d for Pattern Burst \"%s\" of digital type \"%s\".", patRow + 1, (const char *)(_burstExecSupport.GetFullName()), gxHWType); //SPR 161389
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == burstSetup->_execPrepTransactionCount)
        return true;

    // delete any previous slice setup data, then build new slice setup data
    burstSetup->deleteSliceSetups();
    int fromPatRow = (patRow < 0) ? 0 : patRow;
    int toPatRow = (patRow < 0) ? _burstExecSupport.GetNumRows() - 1 : patRow;
    // build JSR/JMP and MSPG info
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    status = buildJmpJsrTableAndMspgDat(*burstSetup, fromPatRow, toPatRow);
    if (status == true) 
    {
        // build sot
        status = buildSegmentOrderTables(*burstSetup, fromPatRow, toPatRow);
        // load segment order tables to pattern memory
        if (status == true) {            
            status = loadSegmentOrderTables(*burstSetup);
            if (status == true) {
                burstSetup->_execPrepTransactionCount = transCount;
            }
        }
    }
    return status;
}


////////////////////////////////////////////////////////////////////////////////
class LoadSetupBee: public LTXC::Cosmos::FutureData
{
public:
    GX_PatternExec::SliceSetup* _sliceSetup;
    Core::DmaScatterBuffer *_dmaBuffer;
    int _segmentId;
    int _scanConfigId;        
    Core::Resource _rsrc;
    // Eventhough they are ItemPtrList, they only contains one item since it is only one segment resource at a time
    HwStatusItems _patRunEnList, _lvlBusyList;
    bool _status;
    bool useDmaScatter; 
    LTXC::Cosmos::MicroSecDelay _remDly; // Remaining delay to rollup to parent.  
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)
    LTXC::Cosmos::MicroSecDelay &remainingDly() { return _remDly; }  
public:
    LoadSetupBee(GX_PatternExec::SliceSetup* sliceSetup, int segmentId, int scanConfigId, Core::Resource rsrc, Core::DmaScatterBuffer *dmaBuffer) :
        _sliceSetup(sliceSetup), _segmentId(segmentId), _scanConfigId(scanConfigId), _parContext(Core::HWContext::getCurrentThreadHWContext()), _rsrc(rsrc), _sites(_parContext.getSites()), _dmaBuffer(dmaBuffer), _status(true)
    {
        useDmaScatter = false;
        if (sliceSetup->_jmpJsrTable._jmpFromTable.size()) {
            useDmaScatter = true;
        }
    }
    virtual void UserCode()
    {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool runningInParent(&hwc == &_parContext);
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            hwc.usDelay().clear();              // Clear any remnants from threads delay.
            if (_sites != hwc.getSites())
                Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
        } else {
            remainingDly() = hwc.usDelay();
        }
        Core::Register& reg(hwc.getRegister());
        Core::HWContext::ResourcePusher push(hwc, _rsrc);
        if (useDmaScatter) {
            Core::HWContext::RegisterPusher regPusher1(hwc, *_dmaBuffer);
            _status = _sliceSetup->loadSetup(hwc, _segmentId, _scanConfigId);
            if (_status && _dmaBuffer->size()) {

                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        reg.setResource(hwc.getResource());
                        reg.dmaScatter(*_dmaBuffer);
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt &err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }
            }
        } else 
            _status = _sliceSetup->loadSetup(hwc, _segmentId, _scanConfigId);
        // now setup DSP by itself
        GX_DSPSendMgr::getInstance()->initHardwareSegment(_segmentId, _scanConfigId);
        Core::HWContext::RegisterPusher regPusher2(hwc, reg);
        // check if modi stream was ok
        if (_sliceSetup->_jmpJsrTable._jmpFromTable.size())
            pMemAcc.completeLoadStreamToPatMemory(reg);
        // cache pointers are now setup, so issue the "prime directive"
        seqAccess.primeCaches(hwc, _patRunEnList, _lvlBusyList);
        // Capture remaining delay for rollup into parent.
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            remainingDly() = hwc.usDelay();
        } else {
            remainingDly() |= hwc.usDelay();
        }
        hwc.usDelay().clear(); // Clear thread delay so only referenced once.
    }
    void CheckForErrors();
protected:
    virtual ~LoadSetupBee()     // Can be deleted only  by dispose method.
    {}
private:
    GX_PatSeqHwAccess seqAccess;
    GX_PatMemHwAccess pMemAcc;
};

void LoadSetupBee::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "LoadSetupBee::CheckForErrors() : Encountered an unknown exception in GXLoadSetup");
    }
}

// Prepare registers to execute a burst, including address pointers to segment tables and
// jump tables.  The burst is actually started later by sending a trigger from the global
// digital driver.
bool GX_PatternExec::
Execute()
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    Region_Timer rt("GX_PatternExec::Execute()", __FILE__, __LINE__, 0);
    char errMsg[1000];
    bool status = true;

    // Run Evaluate(), Allocate(), and ExecPrep() in case an incremental edit of the pattern burst requires
    // updating the BurstSetup. This will do nothing (and return true) if the burst setup is already up to date.
    if (Evaluate() == false || Allocate() == false || ExecPrep() == false)
        return false;

    // Get out, if ther are no digital slices to execute (possible if there are no GX1 pins involved)
    if (_digSlices.size() == 0) {
        return true;
    }

    bool noException = false;
    try {  
        int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
        if (patRow < -1) patRow = -1;
        GX_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
        if (burstSetup == NULL) {
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            sprintf(errMsg, "Internal error: Invalid pattern row %d for Pattern Burst \"%s\"of digital type \"%s\".", patRow + 1, (const char *)(_burstExecSupport.GetFullName()), gxHWType);
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        Core::HWContext& parHwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(parHwc.getRegister());
        GX_PatSeqHwAccess seqAccess;
        // This will select the correct EventFolder for HWMS or not. Can change on a per Burst basis
        PhxEventFolderMgr *event_mgr = PhxEventFolderMgr::Instance();
        if (event_mgr != NULL)
            event_mgr -> SetFolderFailType(_burstExecSupport.HasHardwareMultisite() ? PhxEventFolderMgr::PerSiteFail : PhxEventFolderMgr::GlobalFail);

        bool needReloadScan = false;
        GX_ScanSetup *scanSetup = NULL;
        {
            // call this to cleanup Mux if scan is used and else setup Dsp
            bool isDspUsed = GX_DSPSendMgr::getInstance()->initHardwareBegin(_burstId, _scanConfigId );
            //if (isDspUsed) cout << "isDspUsed = True" << endl;
            //else cout << "isDspUsed = false" << endl;
            if (isDspUsed) 
                GX_PatternExecMgr::getInstance()->updateNeedScanReloaded(isDspUsed);     
            // else if scan used, resolve all scan config setup waiting for loadSetup to set 
            else if (_scanConfigId >= 0) {
                //Region_Timer rt("GX_PatternExec::Execute() - getScanConfigId", __FILE__, __LINE__, 0);
                scanSetup = GX_ScanSetup::getScanSetup(_scanConfigId);
                if (scanSetup != NULL) {
                    status &= scanSetup->Execute();
                }
            } 
        }
                     
        if (status == false) return status;
        {
            //Region_Timer rt("GX_PatternExec::Execute() - LoadSetupBee", __FILE__, __LINE__, 0);
            int dsIdx = 0;
            // Iterate through the digital slices for this burst and set registers if they've changed since last programmed.
            for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter, ++dsIdx ) 
            {
                // Setup hardware segments within a slice.  All of my slice resources are set the same.
                GX_PatternExec::SliceSetup* sliceSetup = burstSetup->getSliceSetup(dsIdx);
                if (status && (sliceSetup != NULL)) {
                    // Extract setup that depends on runtime modifiers; results are stored to SliceSetup data.
                    status = sliceSetup->extractRuntimeSetup(_burstExecSupport, *dsIter);
                    if (status)
                    {
                        HwStatusItems patRunEnList, lvlBusyList;

                        LTXC::Cosmos::MicroSecDelay timeOut(500000);                    
                        LTXC::Cosmos::ManagedObjectVector<LoadSetupBee> hive;
                        
                        LoadSetupBee* bee;

                        for (Core::SegmentRsrcIter segItr(sliceSetup->_segResources); !segItr.atEnd() && status; ++segItr)
                        {
                            int segmentId = segItr->currRegisterBus()->getUid();
                            Core::DmaScatterBuffer *dmaBuffer = _dmaScatter[segmentId];
                            if (dmaBuffer == NULL) {
                                dmaBuffer = new Core::DmaScatterBuffer(reg);
                                _dmaScatter[segmentId] = dmaBuffer;
                            }
                            dmaBuffer->clear();
                            hive.push_back(new LoadSetupBee(sliceSetup, segmentId, _scanConfigId, *segItr, dmaBuffer));
                        }
                        if (_singleThread) 
                        {   // serial
                            //cout << "run one by one" << endl;
                            //Region_Timer rt("GX_PatternExec::Execute() - UserCode", __FILE__, __LINE__, 0);
                            for (LTXC::Cosmos::ManagedObjectVector<LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                            {
                                bee = *it;
                                bee->UserCode();
                            }
                        }
                        else {
                            //cout << "run in parallel" << endl;
                            //Region_Timer rt("GX_PatternExec::Execute() - UserCode", __FILE__, __LINE__, 0);

                            Cosmos::FutureData::ThreadPool::Reserve(hive.size());
                            for (LTXC::Cosmos::ManagedObjectVector<LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                            {
                                bee = *it;
                                bee->triggerExecution();
                            }
                            for (LTXC::Cosmos::ManagedObjectVector<LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                            {
                                bee = *it;
                                bee->waitForDone(timeOut);
                                bee->CheckForErrors();
                            }
                        }
                        // join results
                        for (LTXC::Cosmos::ManagedObjectVector<LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                        {
                            bee = *it;
                           
                            patRunEnList.insert(patRunEnList.end(), bee->_patRunEnList.begin(), bee->_patRunEnList.end());
                            lvlBusyList.insert(lvlBusyList.end(), bee->_lvlBusyList.begin(), bee->_lvlBusyList.end());
                            parHwc.usDelay() |= bee->remainingDly(); // Rollup remaining delays.
                            bee->remainingDly().clear(); // Then clear so only handled once.
                        }
                        // Wait for prime and pipeline reset to be done
                        const Core::Resource mySliceRsrcs(sliceSetup->_iPinML.GetFilteredTesterBusResource());
                        Core::HWContext::ResourcePusher push(parHwc, mySliceRsrcs);
                        seqAccess.waitForPrimeDone(parHwc, patRunEnList, lvlBusyList);
                    }
                    if (status == false) return status;
                }
                else {
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    sprintf(errMsg, "Internal error: Unable to find slice setup with digital domain \"%s\", and data ratio %d for pattern burst \"%s\" of digital type \"%s\".",
                        (const char *) ((*dsIter).GetDomainName()), (*dsIter).GetDataRatio(), (const char *)(_burstExecSupport.GetFullName()), gxHWType);
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                }
            }
        }
        //Region_Timer rt("GX_PatternExec::Execute() - initHardwareEnd", __FILE__, __LINE__, 0);
        GX_DSPSendMgr::getInstance()->initHardwareEnd(_scanConfigId);

        if (scanSetup && needReloadScan)
            GX_PatternExecMgr::getInstance()->updateNeedScanReloaded(false); 
           
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}


unsigned int GX_PatternExec::GetJmpJsrTableSizeForSlice(const UTLDigitalSlice &ds) const
{
    unsigned int jmpJsrTableSize = 0;
    int patRow = _burstExecSupport.GetPatternRow(); // patRow = -1 if no pattern row selected
    GX_PatternExec::BurstSetup *burstSetup = findBurstSetup(patRow + 1);
    if(burstSetup) {
        std::vector<UTLDigitalSlice>::const_iterator dsIter;
        dsIter = std::find (_digSlices.begin(), _digSlices.end(), ds);
        if (dsIter != _digSlices.end ())
        {
            int dsIdx = std::distance<std::vector<UTLDigitalSlice>::const_iterator>(_digSlices.begin(), dsIter);
            GX_PatternExec::SliceSetup* sliceSetup = burstSetup->findSliceSetup(dsIdx);
            if(sliceSetup)
                jmpJsrTableSize = sliceSetup->_jmpJsrTable._jmpToTable.size();
        }
    }
    return jmpJsrTableSize;    
}

bool GX_PatternExec::GetJmpJsrCacheIndex(const UTLDigitalSlice &ds, unsigned int toUserVecAddr, unsigned int subrLen, bool *isShort, unsigned int *index, unsigned int *offset, const std::string &label)
{
    bool status = true;
    char errMsg[1000];
    // Iterate through the digital slices for this burst and find the matching digSlice
    // then query the needed information equivalent to toUserVecAddr
    int dsIdx = 0;
    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    GX_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    std::vector<UTLDigitalSlice>::const_iterator dsIter;
    dsIter = std::find (_digSlices.begin(), _digSlices.end(), ds);
    if (dsIter != _digSlices.end ())
    {
        int dsIdx = std::distance<std::vector<UTLDigitalSlice>::const_iterator>(_digSlices.begin(), dsIter);
        GX_PatternExec::SliceSetup* sliceSetup = burstSetup->findSliceSetup(dsIdx);
        if (!sliceSetup) {
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            sprintf(errMsg,
                "Internal error: Unable to find slice Setup for digital domain \"%s\", data ratio %d for pattern burst \"%s\" of digital type \"%s\".", \
                (const char *) ((*dsIter).GetDomainName()), (*dsIter).GetDataRatio(), (const char *)(_burstExecSupport.GetFullName()), gxHWType);
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        }
        else if (sliceSetup->_jmpJsrTable.getCacheIndex(toUserVecAddr, subrLen, isShort, index, offset) == false) {
            if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                std::string gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                std::stringstream errMsg;
                errMsg << "The destinations to JSRI must be known by the pattern system as valid subroutine start addresses. "
                       << "Pattern label \"" << label.c_str() << "\" in pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                       << "\" is not a valid " << gxHWType.c_str() << " subroutine start address.";
                UTL_ReportExtValidationError(errMsg.str().c_str());
            }
            status = false;
        }
    } else {
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        sprintf(errMsg,
            "Internal error: Unable to find matching UTLDigitalSlice object for requested user vectorAddr %d with digital domain \"%s\", data ratio %d for pattern burst \"%s\"of digital type \"%s\".", \
            toUserVecAddr, (const char *) (ds.GetDomainName()), ds.GetDataRatio(), (const char *)(_burstExecSupport.GetFullName()), gxHWType);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }
    return status;
}

                                               
void GX_PatternExec::SetJSRI()
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    Region_Timer rt("GX_PatternExec::SetJSRI()", __FILE__, __LINE__, 0);
    if(_burstExecSupport.HasJSRIUsage() == false)
        return;
    bool hasHardwareMultisite(_burstExecSupport.HasHardwareMultisite());
    bool isSingleValueJSRI(_burstExecSupport.IsSingleValueJSRI());
    if (!hasHardwareMultisite && !isSingleValueJSRI) {
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::stringstream errMsg;
            errMsg << "Attempt to execute Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\""
                   << " in non-PerSite mode after calling DIGITAL.SetJSRIAddress(label) with a label that has different values for active sites.";
            UTL_ReportExtValidationError(errMsg.str().c_str());
        }
        return;
    }

    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;

    GX_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        char errMsg[256];
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        sprintf(errMsg, "Internal error: Invalid pattern row %d for Pattern Burst \"%s\" of digital type \"%s\".", patRow + 1, (const char *)(_burstExecSupport.GetFullName()), gxHWType);  //SPR 161389
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    int dsIdx = 0;
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter, ++dsIdx) {
        int dataRatio = (*dsIter).GetDataRatio();
        GX_PatternExec::SliceSetup* sliceSetup = burstSetup->getSliceSetup(dsIdx);
        if (sliceSetup == NULL) {
            std::stringstream msg;
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            msg << "Internal error: Unable to find slice setup at index " << dsIdx << " with data ratio " << dataRatio << " "
                << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            continue;
        }
        if (sliceSetup->_segResources.empty()) continue; // only process slices that apply to GX pins
        GX_PatSeqHwAccess seqAccess;
        Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, sliceSetup->_segResources);
        bool doneSiteLoop = false;
        LTXC::Core::SiteHelper siteHelper;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && !doneSiteLoop; ++siteItr) 
        {
            IntS jsriLabelId = ((isSingleValueJSRI == true) ? _burstExecSupport.GetJSRILabelId() : _burstExecSupport.GetJSRILabelId(UTL::SITE(*siteItr)));
            if(jsriLabelId == -1) {
                if(UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                   const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                   std::stringstream errMsg;
                   errMsg << "Attempt to execute pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\""  
                          << " of digital type \"" << gxHWType << "\"."
                          << " which has JSRI or CJSRI micro-instructions without first calling DIGITAL.SetJSRIAddress(Label)";
                   UTL_ReportExtValidationError(errMsg.str().c_str());
               }
               if (hasHardwareMultisite == false || isSingleValueJSRI == true)
                   doneSiteLoop = true;
               continue;
            }
            GX_PLId gxPlid(*dsIter, jsriLabelId);
            std::string label = (const char *)gxPlid.GetLabelName(); 
            GX_PatternLV* gxPatLV = gxPlid.GetPatternLV();
            if (gxPatLV != NULL) {
                int patLoadAddr = gxPatLV->GetParallelPhysicalAddress();
                int labelOffset = gxPlid.GetVectorOffset();
                int jsriAddr = (patLoadAddr/8) + labelOffset * dataRatio;
                unsigned int index = 0;
                unsigned int offset = 0;
                bool isShort = true;
                unsigned int subrLen = 0;
                
                if (gxPatLV->GetSubrLength(label, labelOffset, subrLen)) 
                {
                    if (GetJmpJsrCacheIndex(*dsIter, jsriAddr, subrLen, &isShort, &index, &offset, label)) 
                    {
                        if (hasHardwareMultisite == true) {
                            if (isSingleValueJSRI) {
                                seqAccess.setJSRI(hwc, index, offset, isShort);
                                doneSiteLoop = true;
                            }
                            else {
                                Cosmos::BitMask actSite;
                                actSite += *siteItr;
                                siteHelper.changeSites(actSite);
                                seqAccess.setJSRI(hwc, index, offset, isShort);
                            }
                        }  else {
                            // if it is not HWMS, then only do first site JSRILabel (same value for all sites)
                            // and then get out of the sites loop
                            siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
                            seqAccess.setJSRI(hwc, index, offset, isShort);
                            doneSiteLoop = true;
                        }
                    }
                    else {
                        if (hasHardwareMultisite == false)
                            doneSiteLoop = true;
                        continue;
                    }
                } else {
                    std::stringstream errMsg;
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    errMsg << "Internal error in SetJSRI(): Unable to get subroutine length for label \""
                           << label.c_str() << "\" in pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\"  of digital type \"" << gxHWType << "\".";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    break;
                }
            } else {
                std::stringstream errMsg;
                const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                errMsg << "Internal error in SetJSRI(): Unable to get GX_PatternLV object for label \""
                       << label.c_str() << "\" in pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << gxHWType << "\".";
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                break;
            }
        }
    }
}

// Dump member data and subordinate class member data
void GX_PatternExec::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of GX_PatternExec for burst  \"%s\" (_burstId = %u, 0x%08x):\n", Indent(indent), (const char *)(_burstExecSupport.GetFullName()), _burstId, _burstId);
    fprintf(fp, "%s_lastSetupIdx = %d\n", Indent(indent+1), _lastSetupIdx);
    fprintf(fp, "%s_scanConfigId = %d\n", Indent(indent+1), _scanConfigId);
    fprintf(fp, "%s_maxDataRatio = %d\n", Indent(indent+1), _maxDataRatio);

    fprintf(fp, "%s_hasDspCaptureRef = %s\n", Indent(indent+1), _hasDspCaptureRefs ? "true" : "false");
    fprintf(fp, "%s_hasDspSendRef = %s\n", Indent(indent+1), _hasDspSendRefs ? "true" : "false");
    fprintf(fp, "%s_hasRegSendRef = %s\n", Indent(indent+1), _hasRegSendRefs ? "true" : "false");
    fprintf(fp, "%s_hasMSPG = %s\n", Indent(indent+1), _hasMSPG ? "true" : "false");
    fprintf(fp, "%s_evaluateTransactionCount = %d\n", Indent(indent+1), _evaluateTransactionCount);
    fprintf(fp, "%s_allocateTransactionCount = %d\n", Indent(indent+1), _allocateTransactionCount);
    int ds_size = _digSlices.size();
    fprintf(fp, "%sDump of _digSlices: _digSlices.size()  = %d \n", Indent(indent+1), ds_size);
    int i = 0;
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter) {
        UTLDigitalSlice ds = *dsIter;
        fprintf(fp, "%s_digSlices[%d]: _domainId = %d, _dataRatio = %d", Indent(indent+2), i++, ds.GetDomainId(), ds.GetDataRatio());
    }
    fprintf(fp, "%sEnd Dump of _digSlices\n", Indent(indent+1));
    // dump burst setups / slice setups
    int size = _burstSetups.size();
    for (int i = 0; i < size; ++i) {
        if (_burstSetups[i] != NULL) {
            _burstSetups[i]->debugDump(fp, indent+2);
        }
    }
    // dump ScanSetup
    fprintf(fp, "%s_scanConfigId = %d\n", Indent(indent+1), _scanConfigId);
    if (_scanConfigId >= 0) {
        GX_ScanSetup *scan_setup = GX_ScanSetup::getScanSetup(_scanConfigId);
        scan_setup->debugDump(fp, indent+2);
    }
    if (_scanPatLVForScanConfigId) {
        fprintf(fp, "%s__scanPatLVForScanConfigId: \n", Indent(indent+1));
        _scanPatLVForScanConfigId->DebugDump(fp, indent+2);
    }
}

// ------------------------------------------------------------------------------------------------
//                                      Class GX_PatternExec::BurstSetup (Done)
// ------------------------------------------------------------------------------------------------

// TODO: If we delete the slices, the allocated pattern memory will be deallocated.  Should we retain
// the slice setups so we retain the allocated memory segments and simply reuse them unless they grow in size?

// Delete all contained SliceSetups
void GX_PatternExec::BurstSetup::
deleteSliceSetups()
{
    for (std::vector<GX_PatternExec::SliceSetup *>::iterator iter = _sliceSetups.begin(); iter != _sliceSetups.end(); ++iter) {
        delete *iter;
    }
    _sliceSetups.clear();
}

// Get pointer to an existing SliceSetup given an index.  Returns NULL if entry is not found.
GX_PatternExec::SliceSetup* GX_PatternExec::BurstSetup::
findSliceSetup(int idx) const
{
    return (idx >= 0 && idx < _sliceSetups.size()) ? _sliceSetups[idx] : NULL;
}

// Get pointer to a slice burstSetup given an index.  Creates an instance of SliceSetup if not found.
GX_PatternExec::SliceSetup* GX_PatternExec::BurstSetup::
getSliceSetup(int idx)
{
    //Region_Timer rt("GX_PatternExec::Execute() - getSliceSetup", __FILE__, __LINE__, 0);
    GX_PatternExec::SliceSetup *slice = findSliceSetup(idx);
    if (slice) return slice;
    if (idx >= 0) {
        if (idx >= _sliceSetups.size())
            _sliceSetups.resize(idx + 1);
        if (_sliceSetups[idx] == NULL)
            slice = new GX_PatternExec::SliceSetup();
        _sliceSetups[idx] = slice;
        return slice;
    }
    return NULL;
}

void GX_PatternExec::BurstSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump BurstSetup: \n", Indent(indent));
    fprintf(fp, "%s_allocateTransactionCount = %d\n", Indent(indent+1), _allocateTransactionCount);
    fprintf(fp, "%s_execPrepTransactionCount = %d\n", Indent(indent+1), _execPrepTransactionCount);
    int size = _sliceSetups.size();
    for (int i = 0; i < size; ++i) {
        _sliceSetups[i]->debugDump(fp, indent+2);
    }
    fprintf(fp, "%sEnd Dump BurstSetup: \n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class GX_PatternExec::SliceSetup
// ------------------------------------------------------------------------------------------------



// Extract runtime modifier setup for a given slice
bool GX_PatternExec::SliceSetup::
extractRuntimeSetup(const UTLBurstExecSupport& burstExecSupport, const UTLDigitalSlice& slice)
{
    //Region_Timer rt("GX_PatternExec::SliceSetup::extractRuntimeSetup()", __FILE__, __LINE__, 0);
    static Sites savedSites = ActiveSites; 
    bool status = true;
    char errMsg[1000];

    // set default setup values
    _useStopOnFail = GX_PatternExec::_stopOnFail;
    _stopOnFail = GX_PatternExec::_stopOnFail;
    _collectSize = 0;
    _useIgnoreCount = false;
    _ignoreCount = 0;
    _useStopOnCount = false;
    _stopOnCount = 0;
    _KAPStartAddr = 0;
    _KAPNumSeqInstrs = 0;
    _checkOverflow = false;
    _enableDlog16 = false;

    GX_PatternExec &pExec = GX_PatternExecMgr::getInstance()->getPatternExec(UTLBurstExecSupport::GetActiveBurstId());
    // extract values from test method API parameters
    UTL_PB_RTVFlags rtvFlags = burstExecSupport.GetRTVFlags();
    int task;
    switch (task = UTLBurstExecSupport::GetActiveTask()) {
        
        case UTL_BURST_START:               // StartPattern()
        case UTL_BURST_TEST:                // TestPattern()
        { 
            // Setup for data logging if needed
            _collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
            // deliberate fall through
        }
        
        case UTL_BURST_EXEC:            // ExecutePattern()
        case UTL_BURST_CAP_FAIL:        // CaptureFailCycles()
        case UTL_BURST_CAP_ALL:         // CaptureAllCycles()
        {

            // Handle the optional IgnoreCount parameter.  UTLBurstExecSupport::GetIgnoreCount() returns
            // either the IgnoreCount specified in a named PatternSetup burst definition, or the IgnoreCount
            // given in an API call, which overrides the value in the burst definition.
            _useIgnoreCount |= (((rtvFlags & UTL_PB_IGNCNT_CHANGE) != 0) || (savedSites != ActiveSites));
            if (_useIgnoreCount) {
                _ignoreCount = burstExecSupport.GetIgnoreCount(slice);
                if (_ignoreCount < 0) {
                    _ignoreCount = 0;
                }
                _ignoreCount *= slice.GetDataRatio();
            }
    
            // Handle the optional StopOnCount parameter, which comes from the PatternSetup burst definition.
            // StopOnCount only applies when these user APIs are used with a named burst (including those bursts
            // containing only a single pattern).  StopOnCount does not apply when these APIs are used with a
            // single named pattern.
            _useStopOnCount |= (((rtvFlags & UTL_PB_STPCNT_CHANGE) != 0) || (savedSites != ActiveSites));
            if (_useStopOnCount) {
                _stopOnCount = burstExecSupport.GetStopOnCount(slice);
                if (_stopOnCount < 0) {
                    _stopOnCount = 0;
                }
                _stopOnCount *= slice.GetDataRatio();
            }
            // Determine whether to enable max 16 fails per pin capture
            unsigned int maxFails = maxFailCaptures;
            // if it is !HWMS and shared sites per segment and more than one active sites, enableDlog16 and set maxFails to 16
            if (!(burstExecSupport.HasHardwareMultisite())) {
                if ( isSharedSegment() ) {
                    if (burstExecSupport.GetBurstActiveSites().GetNumSites() > 1) {
                        _enableDlog16 = true;
                        maxFails = maxRestrictedFailCaptures;
                    }
                } 
            }

            if (_collectSize > maxFails) {
                _collectSize = maxFails;
                _checkOverflow = true;
            }
            savedSites = ActiveSites;
        }
        break;

        default:
            break;
    }

    // If burst uses a keep-alive pattern, get the KAP start address and number of vectors.
    // This can't be done in ExecPrep() because the user can change the keep-alive pattern at
    // any time via SetKeepAlivePattern().
    if (burstExecSupport.HasKeepAliveReference()) {
        UTLPatternSupport kaPatSupport = burstExecSupport.GetKeepAlivePattern();
        if (kaPatSupport.Valid()) {
            GX_PatternLV *patLV = GX_PatternExec::getPatternLV(slice, kaPatSupport);
            if (patLV != NULL) {
                // get KAP start address and number of sequencer instructions
                _KAPNumSeqInstrs = patLV->GetPatternSize();
                if (_KAPNumSeqInstrs < minUserVecs)
                { 
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    std::stringstream msg;
                    msg << "For digital type \"" << gxHWType << "\", minimum number of keep alive pattern size is " 
                        <<  minUserVecs << ". "
                        << "Active keep alive pattern \"" << patLV->GetName().c_str() << "\" used for pattern burst \"" 
                        << (const char *)(burstExecSupport.GetFullName()) << "\" contains only "
                        << _KAPNumSeqInstrs  << " vector(s)."
                        << "Pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" will not be executed."; 
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                }

                unsigned int kapNumWrds;        // unused
                //utl_IPinML iPins = UTL_GetInternalPinML(_pinML);
                status = GX_MTDPatternAllocator::Instance()->GetPatternInfo(patLV->GetParPId(), _KAPStartAddr, kapNumWrds);
                if (status == false)
                {
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    sprintf (errMsg, "\nInternal error: Unable to get load address/size for pattern \"%s\" in the pattern burst \"%s\" of digital type \"%s\".", (const char *)(kaPatSupport.GetName()), (const char *)(burstExecSupport.GetFullName()), gxHWType);
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
        else {
            std::stringstream msg;
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            msg << "For digital type \"" << gxHWType << "\", usage of STOP_KA micro-instruction within a pattern burst requires user to define an active keep alive pattern." 
                << (const char *)(burstExecSupport.GetFullName()) << "\" contains STOP_KA micro-instruction and no active keep alive pattern has been defined."
                << "Pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" will not be executed."; 
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        }
    }
    return status;
}


// Load a slice setup to the currently established resources for a single hardware segment (board).
// This function is thread-safe and can be multi-threaded with one thread per hardware segment.
bool GX_PatternExec::SliceSetup::
loadSetup(Core::HWContext& hwc, int segmentId, int scanConfigId)
{
    bool noException = false;
    unsigned int fccCtrlFlag = 0;
    if (_useStopOnFail) fccCtrlFlag = StopOnFailFlag;
    if (_useStopOnCount) fccCtrlFlag |= StopOnCountFlag;
    if (_useIgnoreCount) fccCtrlFlag |= IgnoreCountFlag;

    try {

        GX_PatSeqHwAccess seqAccess;
        GX_HistRamHwAccess histAccess;
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
            Core::Resource fRsrc(rtr.getFirstResourceItem());
            Core::HWContext::ResourcePusher push(hwc, fRsrc);
            reg.setResource(fRsrc);
            seqAccess.clearCacheLoadEnables(reg);
#if 0
            if (scanConfigId >= 0) {
                GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(scanConfigId);
                scanSetup->Execute(hwc, segmentId);
            }
#endif                
            if (fccCtrlFlag)
                seqAccess.setFccControl(reg, fccCtrlFlag, _stopOnFail, _stopOnCount, _ignoreCount);

            // reset history ram to normal mode: No Wrap, log only fails data, arm immediatly and trigger off
            histAccess.resetHistRamCapture(reg, _captureAll, _enableDlog16);

            // enable/disable keepalive pattern based on _KAPNumSeqInstrs
            if (_KAPNumSeqInstrs)
                seqAccess.setKeepAliveCacheLoadAddr(reg, _KAPStartAddr/userVecsPerSeqInstr, _KAPNumSeqInstrs);
            seqAccess.setKeepAliveEnable(reg, _KAPNumSeqInstrs > 0);

            // set segment order cache 
            _parallelSegmentTable.setCacheLoadPtrs(reg);
            _dspScanSegmentTable.setCacheLoadPtrs(reg);
            
            // set mspg cache
            if (_MSPGPatternLength)
                seqAccess.setMultisiteCacheLoadAddr(reg, _MSPGStartAddr, _MSPGPatternLength);

            // Set jump cache
            _jmpJsrTable.setCacheLoadPtrs(reg);
            _jmpJsrTable.setVectorJmpIndexes(reg);

            noException = true;
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (noException);
}


void GX_PatternExec::SliceSetup::
prepareDatalogSetup()
{
    // Determine whether to enable max 15 fails per pin capture
    _iPinML.SetFilter(getHwTypeAttr());
    std::map<SegmentNo, SiteNo> SegmentToSite;
    std::set<SegmentNo> SegmentSet;
    _sharedSegment = false;
 
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End() && !_sharedSegment; ++siteItr) {
        for (utl_IPinMLIter piter = _iPinML.Begin(*siteItr); !piter.End() && !_sharedSegment; piter++) { // walk user pins
            Core::Resource siteRsrcs = (*piter).GetTesterBusResourceItem();
            SegmentNo segmentId = siteRsrcs.getRegisterBus().getUid();
            if (SegmentSet.find(segmentId) == SegmentSet.end()) {
                SegmentSet.insert(segmentId);
                SegmentToSite[segmentId] = *siteItr;
            } else {
                if (SegmentToSite[segmentId] != *siteItr)
                    _sharedSegment = true;
            }
        }
    }
}

void GX_PatternExec::SliceSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump SliceSetup: \n", Indent(indent));  
    _parallelSegmentTable.debugDump(fp, indent+1);
    _dspScanSegmentTable.debugDump(fp, indent+1);
    _jmpJsrTable.debugDump(fp, indent+1);
    fprintf(fp, "%s_resources = ", Indent(indent+1));
    fprintf(fp, "%ssegResources = ", Indent(indent+1));
    std::cout << _segResources << std::endl;
    fprintf(fp, "%s_stopOnFail = %s, _useStopOnFail: %s\n", Indent(indent+1),
        (_stopOnFail ? "true" : "false"), (_useStopOnFail ? "true" : "false"));
    fprintf(fp, "%s_collectSize = %d\n", Indent(indent+1), _collectSize );
    fprintf(fp, "%s_ignoreCount = %d, _useIgnoreCount: %s\n", Indent(indent+1), _ignoreCount, _useIgnoreCount ? "true" : "false");
    fprintf(fp, "%s_stopOnCount = %d, _useStopOnCount: %s\n", Indent(indent+1), _stopOnCount, _useStopOnCount ? "true" : "false");
    fprintf(fp, "%s_KAPStartAddr = 0x%x (%u)\n", Indent(indent+1), _KAPStartAddr, _KAPStartAddr);
    fprintf(fp, "%s_KAPNumSeqInstrs = %u\n", Indent(indent+1), _KAPNumSeqInstrs);
    fprintf(fp, "%s_MSPGtartAddr = 0x%x (%u)\n", Indent(indent+1), _MSPGStartAddr, _MSPGStartAddr);
    fprintf(fp, "%s_MSPGPatternLength = %u\n", Indent(indent+1), _MSPGPatternLength);
    fprintf(fp, "%s_enableDlog16 = %s\n", Indent(indent+1), _enableDlog16 ? "true" : "false");
    fprintf(fp, "%s_checkOverflow = %s\n", Indent(indent+1), _checkOverflow ? "true" : "false");
    fprintf(fp, "%s_sharedSegment = %s\n", Indent(indent+1), _sharedSegment ? "true" : "false");


}



// ------------------------------------------------------------------------------------------------
//                                      Class GX_ScanSetup
// ------------------------------------------------------------------------------------------------

static vector<GX_ScanSetup *> &scanSetups()
{
    static vector<GX_ScanSetup *> *_scanSetups = new vector<GX_ScanSetup *>;
    return *_scanSetups;
}

GX_ScanSetup::GX_ScanSetup(const UTL::PinML& scanPins) :
    _dirty(true),
    _scanPins(scanPins),
    _channelConfig(),
    _uniquePgidMap(),
    _maxNumScanBusCount(0)
{
    // Intentionally left blank
}

GX_ScanSetup::
~GX_ScanSetup()
{
    clearChannelConfig(); 
//    for (std::map<unsigned int, std::vector<unsigned int >>::iterator it =_uniquePgidMap.begin(); it != _uniquePgidMap.end(); ++it) {
//      (it->second).clear();
//    }
//    _uniquePgidMap.clear(); 
}

void GX_ScanSetup::
clearChannelConfig()
{
    int size = _channelConfig.size();
    for (int i = 0; i < size; i++) {
        delete _channelConfig[i];
    }
    _channelConfig.clear();
}


void GX_ScanSetup::
setActiveScanSetup(GX_ScanSetup* activeScanSetup)
{
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if (sectionNum >= _activeScanSetup.size()) {
        _activeScanSetup.resize(sectionNum + 1, 0);
    }
    _activeScanSetup[sectionNum] = activeScanSetup;
}


// Adds a new GX_ScanSetup to the list of those managed and returns its setupId.
// Called by the GX_BurstLoader to register a scan setup.
int GX_ScanSetup::
submitScanSetup(const UTL::PinML& scanPins)
{
    int size = scanSetups().size();
    for (int i = 0; i < size; i++) {
        if (scanSetups()[i] && (scanSetups()[i]->_scanPins == scanPins)) {
            return i;
        }
    }
    scanSetups().push_back(new GX_ScanSetup(scanPins));
    return size;
}

void GX_ScanSetup::clearScanSetups()
{
    _activeScanSetup.clear();

    std::vector<GX_ScanSetup *>::iterator  scanIter;
    for (scanIter = scanSetups().begin(); scanIter != scanSetups().end(); scanIter++)
        delete (*scanIter);

    scanSetups().clear();
}


// retrieves the GX_ScanSetup instance for a scan setupId
GX_ScanSetup* GX_ScanSetup::
getScanSetup(unsigned int setupId)
{
    return ((setupId < scanSetups().size()) ? scanSetups()[setupId] : NULL);
}

const std::map<unsigned int, std::vector<unsigned int > > &GX_ScanSetup::
getSegChanOffsetMap() const
{
    return _uniquePgidMap;
}

// Assigns a scan bus and scan packet ID for each scan channel.
bool GX_ScanSetup::
Resolve()
{
    if (_dirty) {
        //Region_Timer rt("GX_ScanSetup::Resolve()", __FILE__, __LINE__, 0);
        SitesContext sitesContext(LOADED_SITES_TYPE);

        const int maxScanBuses = 64;
        const int maxScanIds = 4096;

        std::set<unsigned int> scan_unique_pgids;
        clearChannelConfig();
        _uniquePgidMap.clear();
        _maxNumScanBusCount = 0;

        // Assign a unique scanId to each user scan pin (same scanId for each site), and assign a per board
        // scan bus for each scan tester channel.  Up to 4096 scanIds are supported and up to 64 scan buses
        // per board are supported.
        // TODO: If more than one pin channel for a single user pin falls on the same board, should we
        // assign them to the same scan bus since they will each have the same scan data?  The following
        // uses a separate scan bus for each scan channel on a given board.
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        utl_IPinML iPins = UTL_GetInternalPinML(_scanPins);
        iPins.SetFilter(getHwTypeAttr());
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
            for (utl_IPinMLIter pinItr = iPins.Begin(*siteItr); !pinItr.End(); pinItr++ /* , scanId++ */) {

                unsigned int segId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();

                // add entry to pgid-to-scanId map
                int pgid = (*pinItr).GetPgid();
                scan_unique_pgids.insert(pgid);

                unsigned int scanBus = 0;
                std::vector<unsigned int >::iterator pgidIter = std::find(_uniquePgidMap[segId].begin(), _uniquePgidMap[segId].end(), pgid);
                if (pgidIter == _uniquePgidMap[segId].end()) {
                    scanBus = _uniquePgidMap[segId].size();
                    _uniquePgidMap[segId].push_back(pgid);
                    // std::cout << "New Pgid - segId: " << segId << ", pgid: " << pgid << ", scanBus = " << scanBus << std::endl;
                }
                else {
                    scanBus = std::distance(_uniquePgidMap[segId].begin(), pgidIter);
                    unsigned int scanBus2 = pgidIter - _uniquePgidMap[segId].begin() ;
                    // std::cout << "Existing Pgid - segId: " << segId << ", pgid: " << pgid << ", scanBus = " << scanBus << ", scanBus2 = " << scanBus2 << std::endl;
                }
                // unsigned int scanBus = std::distance(_uniquePgidMap[segId].begin(), pgidIter);
                if (scanBus >= maxScanBuses) {
                    EV_String errorStr;
                    const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                    // Niraj: Internal error, Do not know why this error would happen as GX1 supports all 64 (per segment) and 192 (per instrument) as scan capable pins
                    errorStr.sprintf("Internal error: GX_ScanSetup::Resolve() - Attempt to use more than %d scan channels on a single GX1 board for pattern burst \"%s\"of digital type \"%s\".", maxScanBuses, (const char *)(burstExecSupport.GetFullName()), gxHWType);
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }

                const Core::Resource rsrc((*pinItr).GetTesterBusResourceItem());

                _channelConfig.push_back(new GX_ScanChannelSetup(rsrc, pgid, segId, scanBus));
            }
        }

        if (scan_unique_pgids.size() > maxScanIds) {
            std::stringstream msg;
            const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
            msg << "For digital type \"" << gxHWType << "\", maximum number of unique scan pins within a burst is limited to "
                << maxScanIds  
                << "Pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" contains "
                << scan_unique_pgids.size() << " scan pins to execute."
                << "Pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" will not be executed."; 
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        unsigned int numSeg = _uniquePgidMap.size();
        std::map<unsigned int, std::vector<unsigned int > >::iterator iter;
        for ( iter = _uniquePgidMap.begin(); iter != _uniquePgidMap.end(); ++iter ) {
            unsigned segId = iter->first;
            unsigned int segIdSize = iter->second.size();
            if ( segIdSize > _maxNumScanBusCount )
                _maxNumScanBusCount = segIdSize;
        }
        _dirty = false;
    }
    return true;
}

// Return DSPG channel mapping for setting DAT_SEL
void GX_ScanSetup::
getDspgChanAssignment(unsigned int scanBus, unsigned int* dspg, unsigned int* dspc, unsigned int* dspgCount, unsigned int* dspcMode) const
{
    unsigned int numScanBus = _maxNumScanBusCount;
    *dspgCount = getNumDspgModules(numScanBus);
    *dspcMode = getDspcMode(numScanBus);

    if ( numScanBus <= ((unsigned int)(GX1_MAX_NUM_CHAN_1_PER_DSPG)) ) {
        *dspg = GX1_DSPG_CHAN_ASSIGNMENT_1_CH_PER_DSPG[scanBus][0];
        *dspc = GX1_DSPG_CHAN_ASSIGNMENT_1_CH_PER_DSPG[scanBus][1];
    } else if ( (numScanBus <= GX1_MAX_NUM_CHAN_2_PER_DSPG) ) {
        *dspg = GX1_DSPG_CHAN_ASSIGNMENT_2_CH_PER_DSPG[scanBus][0];
        *dspc = GX1_DSPG_CHAN_ASSIGNMENT_2_CH_PER_DSPG[scanBus][1];
    } else if ( (numScanBus <= GX1_MAX_NUM_CHAN_4_PER_DSPG) ) {
        *dspg = GX1_DSPG_CHAN_ASSIGNMENT_4_CH_PER_DSPG[scanBus][0];
        *dspc = GX1_DSPG_CHAN_ASSIGNMENT_4_CH_PER_DSPG[scanBus][1];
    } else if ( (numScanBus <= GX1_MAX_NUM_CHAN_8_PER_DSPG) ) {
        *dspg = GX1_DSPG_CHAN_ASSIGNMENT_8_CH_PER_DSPG[scanBus][0];
        *dspc = GX1_DSPG_CHAN_ASSIGNMENT_8_CH_PER_DSPG[scanBus][1];
    } else {
        *dspg = 0;
        *dspc = 0;
    }
}

// Return DSPC mode for specified segment
unsigned int GX_ScanSetup::
getDspcModeAssignment() const
{
    return getDspcMode(_maxNumScanBusCount);
}

unsigned int GX_ScanSetup::
getMaxNumScanBusCount() const
{
    return _maxNumScanBusCount;
}

unsigned int GX_ScanSetup::
getDspgCount() const
{
    return getNumDspgModules(_maxNumScanBusCount);
}

unsigned int GX_ScanSetup::
getDspcCount() const
{
    return (0x1 << getDspcModeAssignment());
}


// Clears the existing hardware scan config, assigns (resolves) the scan config for the scan
// setup, and loads the new scan config into hardware.

bool GX_ScanSetup::
Execute(Core::HWContext& hwc, int segmentId)
{
    //Region_Timer rt("GX_ScanSetup::Execute(hwc, segmentId)", __FILE__, __LINE__, 0);
    std::map<unsigned int, SegmentDSPConfig > segDspConfigMap; // indexed by board id

    bool status = true;

    utl_IPinML iPins = UTL_GetInternalPinML(_scanPins);
    iPins.SetFilter(getHwTypeAttr());
    const Core::Resource &myRsrcs(iPins.GetFilteredTesterBusResource());

    // Clear out any previous scan configuration setup for the involved boards only
    // so Concurrent Test will work okay.
    GX_PatMemHwAccess patAccess;
    for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
        if (segItr->currRegisterBus()->getUid() == segmentId) {
            Core::HWContext::ResourcePusher push(hwc, *segItr);
            //cout << "clearScanConfig for segmentId " << segmentId << endl;
            patAccess.clearScanConfig(hwc, false);
            break;
        }
    }

#if SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG
    std::cout << "DAT_SEL_CFG configuration" << std::endl;
#endif

    // load resolved setup to hardware
    int size = _channelConfig.size();
    for (int i = 0; i < size; i++) {
        GX_ScanChannelSetup* chanSetup = _channelConfig[i];
        if (chanSetup != NULL) {
            unsigned int segId = chanSetup->_segId;
            if (segId == segmentId) {
                unsigned int scanId = chanSetup->_scanId;
                unsigned int scanBus = chanSetup->_scanBus;
                const Core::Resource &rsrc = chanSetup->_rsrc;

                unsigned int dspg = 0;
                unsigned int dspc = 0;
                unsigned int dspgCount = 0;
                unsigned int dspcMode = 0;
                getDspgChanAssignment(scanBus, &dspg, &dspc, &dspgCount, &dspcMode);
    #if 0
                std::cout << "DSPG config segId " << segId << " scanBus " << scanBus << " scanId " << scanId
                                    " dspg " << dspg << " dspc " << dspc << " dspgCount " << dspgCount << " dspcMode " << dspcMode << std::endl;
    #endif
                SegmentDSPConfig oneEntry(dspgCount, dspcMode);
                segDspConfigMap.insert(std::make_pair(segId, oneEntry));

    #if SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG
                std::cout << "\tsegId " << segId << " scanId " << scanId << " dspc " << dspc << " dspgCount " << dspgCount << std::endl;
    #endif
                // configure DAT_SEL_CFG
                //cout << "setScanConfig for segId " << segId << endl;
                Core::HWContext::ResourcePusher push(hwc, rsrc); 
                patAccess.setScanConfig(hwc, scanId, dspg, dspc);
            }
        }
    }

    for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
        Core::Resource rsrc(segItr.getFirstResourceItem());
        unsigned int segId = rsrc.getRegisterBus().getUid();
        if (segId == segmentId) {
            Core::HWContext::ResourcePusher push(hwc, rsrc);
            std::map<unsigned int,  SegmentDSPConfig >::iterator iter = segDspConfigMap.find(segId);

            if ( iter != segDspConfigMap.end() ) {
                unsigned int numSegScanChannelConfigs = _maxNumScanBusCount;
                //cout << "setSegmentScanConfig for segId " << segId << endl;
                patAccess.setSegmentScanConfig(hwc, GX1_MAX_CHAN_PER_DSPG, numSegScanChannelConfigs, getDspcModeAssignment());
            }
            break;
        }
    }
    setActiveScanSetup(this);           // records value for active concurrent section

#if SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG
    debugDump((FILE *)stdout, 2);
#endif

    return status;
}


bool GX_ScanSetup::
Execute()
{
    //Region_Timer rt("GX_ScanSetup::Execute()", __FILE__, __LINE__, 0);
    std::map<unsigned int, SegmentDSPConfig > segDspConfigMap; // indexed by board id

    bool status = true;
    bool needReloadScan =  GX_PatternExecMgr::getInstance()->needScanReloaded(); 
//    if ((getActiveScanSetup() != this) || needReloadScan) {
        status = Resolve();             // if necessary, resolve scan resource allocation
        if (status == true) {
            // iPins is already filtered with GX board, so need to call this to remain the filter list

            utl_IPinML iPins = UTL_GetInternalPinML(_scanPins);
            iPins.SetFilter(getHwTypeAttr());
            const Core::Resource &myRsrcs(iPins.GetFilteredTesterBusResource());

            // Clear out any previous scan configuration setup for the involved boards only
            // so Concurrent Test will work okay.
            GX_PatMemHwAccess patAccess;
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register &reg(hwc.getRegister());
            for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
                Core::Resource rsrcSeg(segItr.getFirstResourceItem().getRegisterBus().getRsrcId()); // all resources of current segment
                reg.setResource(rsrcSeg);
                patAccess.clearScanConfig(reg, true);
            }

#if SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG
            std::cout << "DAT_SEL_CFG configuration" << std::endl;
#endif

            // load resolved setup to hardware
            int size = _channelConfig.size();
            for (int i = 0; i < size; i++) {
                GX_ScanChannelSetup* chanSetup = _channelConfig[i];
                if (chanSetup != NULL) {
                    const Core::Resource &rsrc = chanSetup->_rsrc;
                    unsigned int scanId = chanSetup->_scanId;
                    unsigned int scanBus = chanSetup->_scanBus;
                    unsigned int segId = chanSetup->_segId;

                    unsigned int dspg = 0;
                    unsigned int dspc = 0;
                    unsigned int dspgCount = 0;
                    unsigned int dspcMode = 0;
                    getDspgChanAssignment(scanBus, &dspg, &dspc, &dspgCount, &dspcMode);
#if 0
                    std::cout << "DSPG config segId " << segId << " scanBus " << scanBus << " scanId " << scanId
                                        " dspg " << dspg << " dspc " << dspc << " dspgCount " << dspgCount << " dspcMode " << dspcMode << std::endl;
#endif
                    SegmentDSPConfig oneEntry(dspgCount, dspcMode);
                    segDspConfigMap.insert(std::make_pair(segId, oneEntry));

#if SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG
                    std::cout << "\tsegId " << segId << " scanId " << scanId << " dspc " << dspc << " dspgCount " << dspgCount << std::endl;
#endif
                    // configure DAT_SEL_CFG
                    reg.setResource(rsrc);
                    patAccess.setScanConfig(reg, scanId, dspg, dspc);
                }
            }

            for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
                Core::Resource rsrc(segItr.getFirstResourceItem());
                reg.setResource(rsrc);
                unsigned int segId = rsrc.getRegisterBus().getUid();
                std::map<unsigned int,  SegmentDSPConfig >::iterator iter = segDspConfigMap.find(segId);

                if ( iter != segDspConfigMap.end() ) {
                    unsigned int numSegScanChannelConfigs = _maxNumScanBusCount;
                    patAccess.setSegmentScanConfig(reg, GX1_MAX_CHAN_PER_DSPG, numSegScanChannelConfigs, getDspcModeAssignment());
                }
            }
            if (needReloadScan)
                GX_PatternExecMgr::getInstance()->updateNeedScanReloaded(false); 
            setActiveScanSetup(this);           // records value for active concurrent section
        }
//    }
#if SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG
    debugDump((FILE *)stdout, 2);
#endif

    return status;
}

// dump member data
void GX_ScanSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of GX_ScanSetup:\n", Indent(indent));
    fprintf(fp, "%s_dirty = %s\n", Indent(indent+1), _dirty ? "true" : "false");

    int size = _channelConfig.size();
    fprintf(fp, "%s_channelConfig.size() : %d\n", Indent(indent+1), size);
    for (int i = 0; i < size; ++i) {
        if (_channelConfig[i] != NULL) {
            fprintf(fp, "%s[%3d]: _rsrc = ", Indent(indent+2), i);
            std::cout << _channelConfig[i]->_rsrc;
            // Generate the dspg, dspc number
            unsigned int scanBus = _channelConfig[i]->_scanBus;
            unsigned int dspg = 0;
            unsigned int dspc = 0;
            unsigned int dspgCount = 0;
            unsigned int dspcMode = 0;
            getDspgChanAssignment(scanBus, &dspg, &dspc, &dspgCount, &dspcMode);
            fprintf(fp, ", _scanId = %3u, _segId = %3u, _scanBus = %2u, dspg = %u, dspc = %u, dspgCount = %u, dspcMode = %u\n", _channelConfig[i]->_scanId, _channelConfig[i]->_segId, _channelConfig[i]->_scanBus, dspg, dspc, dspgCount, dspcMode);
        }
    }

    fprintf(fp, "%s_uniquePgidMap.size() : %zd\n", Indent(indent+1), _uniquePgidMap.size()); // 32_to_64_porting
    std::map<unsigned int, std::vector<unsigned int > >::const_iterator sIter = _uniquePgidMap.begin();
    for ( int i = 0; sIter != _uniquePgidMap.end(); ++sIter, i++ ) {
        unsigned int segId = sIter->first;
        const std::vector<unsigned int > &pgidSet = sIter->second;
        unsigned int size = pgidSet.size();
        if ( size > 0 ) {
            fprintf(fp, "%sSegId %3u: unigue pgids: ", Indent(indent+2), segId);

            std::vector<unsigned int >::const_iterator pos;
            for ( pos = pgidSet.begin(); pos != pgidSet.end(); ++pos )
                fprintf(fp, "%u, ", *pos);
            fprintf(fp, "\n");
        }
    }

    fprintf(fp, "%s_maxNumScanBusCount (Max Scan Bus Count across all scan segments): %u\n", Indent(indent+1), _maxNumScanBusCount);
    fprintf(fp, "%sgetDspcModeAssignment() = %d\n", Indent(indent+1), getDspcModeAssignment());
    fprintf(fp, "%sgetMaxNumScanBusCount() = %d\n", Indent(indent+1), getMaxNumScanBusCount());
    fprintf(fp, "%sgetDspgCount()          = %d\n", Indent(indent+1), getDspgCount());
    fprintf(fp, "%sgetDspcCount()          = %d\n", Indent(indent+1), getDspcCount());

    fprintf(fp, "%sEnd Dump of GX_ScanSetup\n", Indent(indent));
}


// ------------------------------------------------------------------------------------------------
//                                      Class GX_HistRamCaptureData
// -------------------------------------------------------------------------------------------
class HistRamCaptBee: public LTXC::Cosmos::FutureData
{
public:
    Core::Resource _rsrc;
    int _segmentId;
    bool _hasMSPG;
    bool _hasScan;
    unsigned int _startAddr;
    unsigned int _maxFails;
    std::vector<unsigned int> _addrBuffer;
    std::vector<unsigned int> _cycleBuffer;
    std::vector<unsigned int> _failDatBuffer;
    std::vector<unsigned int> _mspgEnBuffer;
    std::map<unsigned int, std::vector<unsigned int>> _mspgAddrBuffer;
    std::map<unsigned int, std::vector<unsigned int>> _dspgCountBuffer;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)
public:
    HistRamCaptBee(int segmentId, Core::Resource rsrc, bool hasMSPG, bool hasScan, unsigned int startAddr, unsigned int maxFails) :
            _segmentId(segmentId), _parContext(Core::HWContext::getCurrentThreadHWContext()), _rsrc(rsrc), _sites(_parContext.getSites()), 
            _hasMSPG(hasMSPG), _hasScan(hasScan), _startAddr(startAddr), _maxFails(maxFails)
    {

    }
    virtual void UserCode()
    {
        GX_HistRamHwAccess hrAccess;
        //cout<<"_segmentId = "<< _segmentId<< "rsrc = " << _rsrc << endl;
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool runningInParent(&hwc == &_parContext);
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            hwc.usDelay().clear();              // Clear any remnants from threads delay.
            if (_sites != hwc.getSites())
                Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
        }
        Core::HWContext::ResourcePusher push(hwc, _rsrc);
        unsigned int numCycleFails = hrAccess.getHistRamWriteAddressPtr(hwc);
        if (numCycleFails > 0) {
            // Depending on whether we have shared site segment, all numCyckeFails will be stored, or just user requested
            // size will be used to store in local structure data for later used
            if (numCycleFails > _maxFails)
                numCycleFails = _maxFails;
            hrAccess.getHistRamFailInfo(hwc, _startAddr, numCycleFails, _addrBuffer, _cycleBuffer, _failDatBuffer);     
            if (_hasMSPG) {
                hrAccess.getHistRamTCIMSP(hwc, _startAddr, _mspgEnBuffer, numCycleFails);
                int baseRscr = _rsrc.getRegisterBus().getBaseRsrc();
                for (int mspg = 0; mspg < 8; ++mspg) {
                    Core::SitelessHwResource sitelessHwResource = Core::ResourceManager::Reference().getResourceId(baseRscr + mspg * 8);
                    Core::HWContext::ResourcePusher pushIt(hwc, sitelessHwResource); 
                    hrAccess.getHistRamMSPGAddr(hwc, 0, _mspgAddrBuffer[mspg], numCycleFails);
                }
            }
            if (_hasScan) {
                int baseRscr = _rsrc.getRegisterBus().getBaseRsrc();
                for (int dspg = 0; dspg < 8; ++dspg) {
                    Core::SitelessHwResource sitelessHwResource = Core::ResourceManager::Reference().getResourceId(baseRscr + dspg * 8);
                    Core::HWContext::ResourcePusher pushIt(hwc, sitelessHwResource); 
                    hrAccess.getHistRamDSPGCount(hwc, 0, _dspgCountBuffer[dspg], numCycleFails);
                }
            }
        }
    }
    void CheckForErrors();
protected:
    virtual ~HistRamCaptBee() {}    // Can be deleted only  by dispose method.
};

void HistRamCaptBee::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
           UTL_ReportError(UTL_ERR_INTERNAL, "HistRamCaptBee::CheckForErrors() : Encountered an unknown exception in GXHistRamCapture");
    }
}


void GX_HistRamCaptureData::
retrieveHistRamCaptureData(const PinML& slicePins, unsigned int startAddr, unsigned int maxCycles)
{
    // convert slice pins to TesterBus resources of type MP (myRsrcs)
    utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
    iPins.SetFilter(getHwTypeAttr());
    _myResources = iPins.GetFilteredTesterBusResource();

    if (GX_PatternExec::_debugPrint) std::cout << "GX_HistRamCaptureData::retrieveCaptureData(), _myResources: " 
                                               << _myResources <<  std::endl;

    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

    // Cleanup before filling them with fresh data
    _failingResourcesByCycle.clear();
    _failingVectorsByCycle.clear();

    LTXC::Cosmos::MicroSecDelay timeOut(500000);
    LTXC::Cosmos::ManagedObjectMap<int, HistRamCaptBee> hive;
    HistRamCaptBee* bee;

    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr)
    {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            int segmentId = segItr->currRegisterBus()->getUid();
            hive.insert(segmentId, new HistRamCaptBee(segmentId, *segItr, _hasMSPG, _hasScan, startAddr, maxCycles));
        }
    }

    Cosmos::FutureData::ThreadPool::Reserve(hive.size());
    for (LTXC::Cosmos::ManagedObjectMap<int, HistRamCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->triggerExecution();

    }
    for (LTXC::Cosmos::ManagedObjectMap<int, HistRamCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->waitForDone(timeOut);
    }
    for (LTXC::Cosmos::ManagedObjectMap<int, HistRamCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->CheckForErrors();
    }
    // For each segment (board) in _myResources, read back capture data beginning at the capture "startAddr"
    // for up to "maxCycles" or the number actually captured, whichever is smaller.  Store the failing
    // pin data in maps which accumulate fail data by cycle across segments.
    static const unsigned int failWrdsPerCycle = 2;
    static const int bitsPerWord = 8 * sizeof(unsigned int);
    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr) {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            int segmentId = segItr->currRegisterBus()->getUid();
            int baseRscr = segItr->currRegisterBus()->getBaseRsrc();

            //cout << "segmentId = " << segmentId << endl;
            bee = hive.find(segmentId);
            int numCycleFails = bee->_cycleBuffer.size();
            if ( numCycleFails > 0)
            {
                const int maxChannelsPerSegment = 64;
                const Cosmos::BitMask &segMask(segItr.getCurrIterMask());
                std::set<int> failMspgDspgForCycle;

                // transfer data from the segment readback buffer to maps that combine cycle results across segments
                unsigned int* failDatPtr = bee->_failDatBuffer.data();
                unsigned int* addrPtr = bee->_addrBuffer.data();
                unsigned int* cyclePtr = bee->_cycleBuffer.data();
                unsigned int* mspgEnPtr = bee->_mspgEnBuffer.data();                             
          
                for (unsigned int cycleIdx = 0; cycleIdx < numCycleFails; cycleIdx++) {
                    failMspgDspgForCycle.clear();
                    unsigned int vectorAddr = *addrPtr++ & histRamVecAddrMask;                                        
                    unsigned int cycleNum = *cyclePtr++;
                    int chan = 0;                                                              
                    int prntIdx = 0;
                    for (int i = 0; i < failWrdsPerCycle; i++, failDatPtr++) {
                        int bit = 0;
                        while (chan < maxChannelsPerSegment)  {
                            if (*failDatPtr & (1 << bit)) {
                                Core::ResourceItem &chanRsrc(rsrcMgr.getResourceItem(segMask.first() + chan));
                                _failingResourcesByCycle[cycleNum] |= chanRsrc;
                                failMspgDspgForCycle.insert(chan/8);
                            }
                            if (++bit >= bitsPerWord) {
                                chan++;
                                break;
                            }
                            chan++;
                        }
                    }
                    // default the 0 for pvpg; will overide when in MSPG mode and fill the rest with -1
                    _failingVectorsByCycle[std::make_pair(cycleNum, 0)] = vectorAddr;
                    // std::cout << " **** cycleNum = " << cycleNum << " failAddr = " <<  vectorAddr << std::endl;
                    // default to false;
                    _isFailingMspgByCycle[cycleNum] = false;
                    if (_hasMSPG) {
                        for (int mspg = 1; mspg < numMSPGPerSegment; mspg++) 
                            _failingVectorsByCycle[std::make_pair(cycleNum, mspg)] = -1;
                        if (*mspgEnPtr & HIST_TCI_MSP_MSP_EN) {
                            for (std::set<int>::iterator it=failMspgDspgForCycle.begin(); it!=failMspgDspgForCycle.end(); ++it) {
                                unsigned int *mspgAddrPtr = bee->_mspgAddrBuffer[*it].data();
                                _failingVectorsByCycle[std::make_pair(cycleNum, *it)] = mspgAddrPtr[cycleIdx];
                                // std::cout << " cycleNum = " << cycleNum << " mspgdspg = " << *it << " failAddr = " << mspgAddrPtr[cycleIdx]  << std::endl;
                            }
                            _isFailingMspgByCycle[cycleNum] = true;
                        }
                        mspgEnPtr++;
                    }
                    if (_hasScan) {
                        if (_hasMSPG) {
                            for (int dspg = 0; dspg < numDSPGPerSegment; dspg++)
                                _failingScanCountByCycle[std::make_pair(cycleNum, dspg)] = -1;
                            for (std::set<int>::iterator it=failMspgDspgForCycle.begin(); it!=failMspgDspgForCycle.end(); ++it) {
                                unsigned int *dspgCountPtr = bee->_dspgCountBuffer[*it].data();
                                _failingScanCountByCycle[std::make_pair(cycleNum, *it)] = dspgCountPtr[cycleIdx];
                                // std::cout << "cycleNum = " << cycleNum << " mspgdspg = " << *it << " dspgcount = " << dspgCountPtr[cycleIdx] << std::endl;
                            }
                        }
                        else {
                            int scanOffset = -1;
                            for (std::set<int>::iterator it=failMspgDspgForCycle.begin(); it!=failMspgDspgForCycle.end(); ++it) {
                                unsigned int *dspgCountPtr = bee->_dspgCountBuffer[*it].data();
                                scanOffset = dspgCountPtr[cycleIdx];
                                if (scanOffset > 0)
                                    break;
                            }
                            for (int dspg = 0; dspg < numDSPGPerSegment; dspg++)
                                _failingScanCountByCycle[std::make_pair(cycleNum, dspg)] = scanOffset;
                        }
                    }
                }
            }
        }
    }
}


// Return the number of fail cycles occur in this site
unsigned int GX_HistRamCaptureData::
getNumHistRamCapturedCycles(UTL::SITE site, vector<unsigned int> &cycleVec) const
{
    // get my resources for the given site
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    const Core::ResourceGroup &siteGroup(rsrcMgr.getSiteGroup(site));
    Core::Resource siteRsrcs(siteGroup);
    siteRsrcs &= _myResources;

    // Clear the content before sto start filling with fresh data
    cycleVec.clear();

    // walk captured cycles and determine which contain one or more of my site resources
    unsigned int numCycles = 0;
    if (GX_PatternExec::_debugPrint) std::cout << "GX_HistRamCaptureData::getNumCapturedCycles()::" << std::endl;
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


bool GX_HistRamCaptureData::
getNextHistRamFailCycleData(unsigned int cycleNum, int mspgdspg, bool &isMspgSource, unsigned int &scanCount, unsigned int& vectorAddr, Core::Resource& failingRsrcs)
{
    FailingResources::const_iterator _failingResourcesIter = _failingResourcesByCycle.find(cycleNum);
    FailingVectors::const_iterator   _failingVectorsIter   = _failingVectorsByCycle.find(std::make_pair(cycleNum, mspgdspg));
    FailingVectors::const_iterator   _failingScanCountIter = _failingScanCountByCycle.find(std::make_pair(cycleNum, mspgdspg));
    FailingMspg::const_iterator      _isFailingMspgIter    = _isFailingMspgByCycle.find(cycleNum);
    if (_failingResourcesIter != _failingResourcesByCycle.end()
     && _failingVectorsIter != _failingVectorsByCycle.end()
     && _isFailingMspgIter != _isFailingMspgByCycle.end() ) {
        vectorAddr = _failingVectorsIter->second;
        failingRsrcs = _failingResourcesIter->second;
        isMspgSource = _isFailingMspgIter->second;
        if (_failingScanCountIter != _failingScanCountByCycle.end() ) 
            scanCount = _failingScanCountIter->second;
        return true;
    }
    return false;
   
}

void GX_HistRamCaptureData::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of GX_HistRamCaptureData:\n", Indent(indent));

    fprintf(fp, "%s_myResources = ", Indent(indent+1));
    std::cout << _myResources << std::endl;

    fprintf(fp, "%sFailing Resources By Cycle:\n", Indent(indent+1));
    FailingResources::const_iterator rsrcIter = _failingResourcesByCycle.begin();
    for ( ; rsrcIter != _failingResourcesByCycle.end(); ++rsrcIter) {
        fprintf(fp, "%sCycle %d: Resources = ", Indent(indent+2), rsrcIter->first);
        std::cout << rsrcIter->second << std::endl;
    }

    fprintf(fp, "%sFailing Vector Addresss By Cycle:\n", Indent(indent+1));
    FailingVectors::const_iterator itr = _failingVectorsByCycle.begin();
    if (_hasMSPG) {
        for (; itr != _failingVectorsByCycle.end(); ++itr) {
            std::pair<unsigned int, int> key = itr->first;
            if (itr->second != -1)
                fprintf(fp, "%sCycle %d: MSPG# %d: Vector Addr = 0x%x (%u)\n", Indent(indent+2),
                        key.first, key.second, itr->second, itr->second);
        }
    } else {
        for( ; itr != _failingVectorsByCycle.end(); ++itr) {
            std::pair<unsigned int, int> key = itr->first;
            if (key.second) continue;
            fprintf(fp, "%sCycle %d: Vector Addr = 0x%x (%u)\n", Indent(indent+2),
                        key.first, itr->second, itr->second);
        }
    }

    if (_hasScan) {
        FailingVectors::const_iterator cntItr =  _failingScanCountByCycle.begin();
        for (; cntItr != _failingScanCountByCycle.end(); ++cntItr) {
            std::pair<unsigned int, int> cntKey = cntItr->first;
            if (cntItr->second != -1)
                fprintf(fp, "%sCycle %d: DSPG# %d: DSPGCount = 0x%x (%u)\n", Indent(indent+2), //SPR 161389
                        cntKey.first, cntKey.second, cntItr->second, cntItr->second);
        }
    }

    fprintf(fp, "%sEnd Dump of GX_HistRamCaptureData\n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class GX_FailCaptureData
// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
class FailCaptBee: public LTXC::Cosmos::FutureData
{
public:
    Core::Resource _rsrc;
    int _segmentId;
    unsigned int _startAddr;
    unsigned int _maxFails;
    std::vector<unsigned int> _failCaptBuffer;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)
public:
    FailCaptBee(int segmentId, Core::Resource rsrc, unsigned int startAddr, unsigned int maxFails) :
            _segmentId(segmentId), _parContext(Core::HWContext::getCurrentThreadHWContext()), _rsrc(rsrc), _sites(_parContext.getSites()), _startAddr(startAddr), _maxFails(maxFails)
    {
        _failCaptBuffer.clear();
    }
    virtual void UserCode()
    {
        GX_PatCaptHwAccess captAccess;
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool runningInParent(&hwc == &_parContext);
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            hwc.usDelay().clear();              // Clear any remnants from threads delay.
            if (_sites != hwc.getSites())
                Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
        }
        Core::HWContext::ResourcePusher push(hwc, _rsrc);

        //cout<<"_segmentId = "<< _segmentId<< "rsrc = " << _rsrc << endl;
        double numPages = ceil(((double)_maxFails * 2.0)/63.0);
        unsigned int maxSize = (unsigned int)numPages * 128;
        unsigned int bufSize = captAccess.getCurrentCaptAddress(hwc);
        if (bufSize > maxSize) {
            bufSize = maxSize;
        }
        // get from CSC_PTR, not sure if it is all 
        if (bufSize> 0) {
            // Query all raw capture data
            captAccess.getFailCaptureData(hwc, _startAddr, _failCaptBuffer, bufSize);
        }
    }
    void CheckForErrors();
protected:
    virtual ~FailCaptBee() {}    // Can be deleted only  by dispose method.
};

void FailCaptBee::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
           UTL_ReportError(UTL_ERR_INTERNAL, "FailCaptBee::CheckForErrors(): Encountered an unknown exception in GXHistRamCapture");
    }
}


void GX_FailCaptureData::
retrieveFailCaptureData(const PinML& slicePins, unsigned int startAddr, unsigned int maxCycles)
{

    // convert slice pins to TesterBus resources of type MP (myRsrcs)
    utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
    iPins.SetFilter(getHwTypeAttr());
    _myResources = iPins.GetFilteredTesterBusResource();

    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

    // Clear the content before sto start filling with fresh data
    _failingResourcesByCycle.clear();

    // For each segment (board) in _myResources, read back capture data beginning at the capture "startAddr"
    // for up to "maxCycles" or the number actually captured, whichever is smaller.  Store the failing
    // pin data in maps which accumulate fail data by cycle across segments.
    LTXC::Cosmos::MicroSecDelay timeOut(500000);
    LTXC::Cosmos::ManagedObjectMap<int, FailCaptBee> hive;
    FailCaptBee* bee;

    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr)
    {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            Core::Resource rsrcSeg(segItr.getFirstResourceItem().getRegisterBus().getRsrcId()); // all resources of current segment
            int segmentId = segItr.getFirstResourceItem().getRegisterBus().getUid();
            hive.insert(segmentId, new FailCaptBee(segmentId, rsrcSeg, startAddr, maxCycles));
        }
    }
    Cosmos::FutureData::ThreadPool::Reserve(hive.size());
    for (LTXC::Cosmos::ManagedObjectMap<int, FailCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->triggerExecution();
    }
    for (LTXC::Cosmos::ManagedObjectMap<int, FailCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->waitForDone(timeOut);
    }
    for (LTXC::Cosmos::ManagedObjectMap<int, FailCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->CheckForErrors();
    }

    // For each segment (board) in _myResources, read back capture data beginning at the capture "startAddr"
    // for up to "maxCycles" or the number actually captured, whichever is smaller.  Store the failing
    // pin data in maps which accumulate fail data by cycle across segments.

    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr) {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            int segmentId = segItr->currRegisterBus()->getUid();
            //cout<<"_segmentId = "<< segmentId << endl;
            bee = hive.find(segmentId);
            int bufSize = bee->_failCaptBuffer.size();
            if ( bufSize > 0)
            {
                unsigned int *bufPtr = bee->_failCaptBuffer.data();
                const int numDWordsPerPacket = 2;
                const int numPacketsPerPage = 64;
                const int numDWordsPerPage = numPacketsPerPage * numDWordsPerPacket;
                const int boardChannels = 64;
                const int lastBitsInWord = 31;
                unsigned int hdrPacket0_31;
                unsigned int hdrPacket32_63;
                const int lastPacketBit = 31;
                unsigned int cycleNum = -1;
                bool done = false;
                
                const Cosmos::BitMask &segMask(segItr.getCurrIterMask());
                unsigned int ptrLoc = 0;
                // calculate the number of 64-packets Pages
                unsigned int numPages = bufSize / numDWordsPerPage;
                for (int Page = 0; Page < numPages && !done; Page++) {
                    hdrPacket0_31 = bee->_failCaptBuffer[ptrLoc + 126];
                    hdrPacket32_63 = bee->_failCaptBuffer[ptrLoc + 127];
                    unsigned int hdrPacket = hdrPacket0_31;
                    if ((hdrPacket32_63 >> lastPacketBit) & 1)
                        done = true;
                    int n = 0;
                    bool doneProcess = false;
                    bool testCountPacket = false;
                    // Process all packets except the last header packets
                    for (int packet = 0; packet < numPacketsPerPage - 1 && !doneProcess; packet++) {
                        if ((hdrPacket >> n ) & 1) // test count packet
                        {                        
                            if (testCountPacket==true) // 2 continuos testcount packet, end here
                                doneProcess = true;
                            else {
                                cycleNum = *bufPtr++; // first 32 bits
                                bufPtr++;                    // skip second 32 bits
                                testCountPacket = true;
                            }
                        } else { // fail packet
                            testCountPacket = false;
                            int chan = 0;                                                              
                            const int bitsPerWord = 8 * sizeof(unsigned int);
                            int prntIdx = 0;
                            for (int i = 0; i < numDWordsPerPacket; i++, bufPtr++) {
                                int bit = 0;
                                while (chan < boardChannels) {
                                    if (*bufPtr & (1 << bit)) {
                                        Core::ResourceItem &chanRsrc(rsrcMgr.getResourceItem(segMask.first() + chan));
                                        _failingResourcesByCycle[cycleNum] |= chanRsrc;
                                    }
                                    if (++bit >= bitsPerWord) {
                                        chan++;
                                        break;
                                    }
                                    chan++;
                                }
                            }
                            cycleNum++;  // update next cycleNum if next packet is also a fail packet                        
                        }
                        n++;
                        if (packet == lastBitsInWord) {
                            hdrPacket = hdrPacket32_63;
                            n = 0;
                        }
                    }
                    // skip over the 2 32-bits of HDR packets
                    bufPtr++;
                    bufPtr++;
                    // update pointer Location
                    ptrLoc += numDWordsPerPage;
                }
            }
        }
    }
}


// Return the number of fail cycles occur in this site
unsigned int GX_FailCaptureData::
getNumFailCaptureCycles(UTL::SITE site, vector<unsigned int> &cycleVec) const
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



bool GX_FailCaptureData::
getNextFailCaptureCycleData(unsigned int cycleNum, Core::Resource& failingRsrcs)
{
    FailingResources::const_iterator  _failingResourcesIter = _failingResourcesByCycle.find(cycleNum);
    if (_failingResourcesIter != _failingResourcesByCycle.end()) {
        failingRsrcs = _failingResourcesIter->second;
        return true;
    }
    return false;
}


void GX_FailCaptureData::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of GX_FailCaptureData:\n", Indent(indent));

    fprintf(fp, "%s_myResources = ", Indent(indent+1));
    std::cout << _myResources << std::endl;

    fprintf(fp, "%sFailing Resources By Cycle:\n", Indent(indent+1));
    FailingResources::const_iterator rsrcIter = _failingResourcesByCycle.begin();
    for ( ; rsrcIter != _failingResourcesByCycle.end(); ++rsrcIter) {
        fprintf(fp, "%sCycle %d: Resources = ", Indent(indent+2), rsrcIter->first);
        std::cout << rsrcIter->second << std::endl;
    }
    fprintf(fp, "%sEnd Dump of GX_FailCaptureData\n", Indent(indent));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

GX_SiteBool::GX_SiteBool() :
    m_hwms(false), m_bool(false), m_bitmask()
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

GX_SiteBool::~GX_SiteBool()
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

GX_SiteBool::GX_SiteBool(const GX_SiteBool&ot) :
    m_hwms(ot.m_hwms), m_bool(ot.m_bool), m_bitmask(ot.m_bitmask)
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

GX_SiteBool& GX_SiteBool::operator=(const GX_SiteBool& ot)
{
    m_hwms = ot.m_hwms;
    m_bool = ot.m_bool;
    m_bitmask = ot.m_bitmask;
    return (*this);
}

// ---------------------------------------------------------------------------

GX_SiteBool& GX_SiteBool::operator= (const bool& b)
{
    m_bool = b;
    if (m_hwms) {
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        if (b) {
            m_bitmask += hwc.getSites();
        }
        else {
            m_bitmask -= hwc.getSites();
        }
    }
    return (*this);
}

// ---------------------------------------------------------------------------

void GX_SiteBool::SetHWMS(bool hwms)
{
    m_hwms = hwms;
}

// ---------------------------------------------------------------------------

bool GX_SiteBool::GetHWMS() const
{
    return m_hwms;
}


// ---------------------------------------------------------------------------

bool GX_SiteBool::IsEqual(const bool& b, int siteIndex) const
{
    if (siteIndex && m_hwms) 
        return (m_bitmask[siteIndex] == b) ;
    else
        return (m_bool == b);
}

// ---------------------------------------------------------------------------

bool GX_SiteBool::AnyEqual(const bool& b) const
{
    if (m_hwms) {
        const LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        const LTXC::Cosmos::BitMask &hwc_sites = hwc.getSites();
        if (b) {
            return (m_bitmask.hasIntersect(hwc_sites));
        }
        return (m_bitmask.fullyContains(hwc_sites) ? false : true);
    }
    return (m_bool == b);
}

// ---------------------------------------------------------------------------

bool GX_SiteBool::AllEqual(const bool& b) const
{
    if (m_hwms) {
        const LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        const LTXC::Cosmos::BitMask &hwc_sites = hwc.getSites();
        if (b) {
            return (m_bitmask.fullyContains(hwc_sites));
        }
        return (m_bitmask.empty() || m_bitmask.isExclusive(hwc_sites));
    }
    return (m_bool == b);
}

// ---------------------------------------------------------------------------

std::ostream &operator<<(std::ostream& ostr, const GX_SiteBool& sb)
{
    ostr << "GX_SiteBool (this=" << &sb << ") { m_hwms: " << sb.m_hwms << ", m_bool: " << sb.m_bool << ", m_bitmask: " << sb.m_bitmask << " }";
    return ostr;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
