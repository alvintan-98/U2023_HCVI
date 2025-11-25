#include  <algorithm>
#include  "GX_DSPSend.h"
#include <iostream>

////////////////////////////////////////////////////////////////////////////////
#include <testerbus/resource/SitelessHwResource.h>

#include <XDB/Phoenix/derived/registers/PHX_GX1.h>
#include <support_lib/gx_digital/burst_support/GX_BurstLoader.h>

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace Cosmos;
using namespace XDB;
using namespace PHX_GX1;
using namespace SEG1;
using namespace STG;
using namespace std;

namespace GX_DSPSEND {
// NAMESPACE ///////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
struct BusTracer
{

    bool mIsOwner;
    BusTracer()
    {
        mIsOwner = false;
        if (options.isSet(USE_TRACER))
        {
            if (!Core::TesterBus::TesterItf::isLoggingOn())
            {
                Core::TesterBus::TesterItf::enableLog();
                mIsOwner = true;
            }
        }
    }
    ~BusTracer()
    {
        if (mIsOwner)
        {
            Core::TesterBus::TesterItf::disableLog();
        }

    }
};

#define USES_BUS_TRACER  BusTracer busTracer

////////////////////////////////////////////////////////////////////////////////
SegmentOrderTableEntry::SegmentOrderTableEntry() :
        mNumPins(0),
        mNumModules(0),
        mModeNo(0),
        mPatternLength(0),
        mMemOffset(0)
{
}

////////////////////////////////////////////////////////////////////////////////
SegmentOrderTable::SegmentOrderTable() :
        mSegmentNo(0),
        mMemId(0),
        mMemOffset(0),
        mMemSize(0)
{
}

////////////////////////////////////////////////////////////////////////////////
SegmentOrderTable::~SegmentOrderTable()
{
    if (mMemId)
    {
        Devices::getInstance()->at(mSegmentNo)->freePatMem(mMemId);
    }
}

////////////////////////////////////////////////////////////////////////////////
MuxMapEntry::MuxMapEntry() :
        mGroupInfo(0),
        mModuleNo(-1),
        mChannelNo(-1)
{
}

////////////////////////////////////////////////////////////////////////////////
MuxConfig::MuxConfig() :
        mSegmentNo(0),
        mNumModules(8),
        mModeNo(8)
{
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
const uint32_t SOT_MAXSIZE = 128;    //Max Size of Segment Order Table

////////////////////////////////////////////////////////////////////////////////
uint32_t Device::getNumModules(uint32_t numPins)
{

    static const uint32_t TABLE[65] = {
            0, 1, 2, 3, 4, 5, 6, 7, 8, 5,
            5, 6, 6, 7, 7, 8, 8, 5, 5, 5,
            5, 6, 6, 6, 6, 7, 7, 7, 7, 8,
            8, 8, 8, 5, 5, 5, 5, 5, 5, 5,
            5, 6, 6, 6, 6, 6, 6, 6, 6, 7,
            7, 7, 7, 7, 7, 7, 7, 8, 8, 8,
            8, 8, 8, 8, 8
    };

    return TABLE[numPins];
}

////////////////////////////////////////////////////////////////////////////////
uint32_t Device::getModeNo(uint32_t numPins)
{
    static const uint32_t TABLE[65] = {
            0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
            1, 1, 1, 1, 1, 1, 1, 2, 2, 2,
            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
            2, 2, 2, 3, 3, 3, 3, 3, 3, 3,
            3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
            3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
            3, 3, 3, 3, 3
    };
    return TABLE[numPins];
}

////////////////////////////////////////////////////////////////////////////////
void Device::armDspg(SegmentOrderTable& segmentOrderTable)
{
    USES_BUS_TRACER;

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    reg.setRegisterBus(*mRegisterBus);

//      DSPSOT_PTR:29 bit
//      ADR: Runtime Start address of the segment order table in SDRAM, vector address, load on 8 vector boundary. The 3 lsb are ignored by the memory access module and set to 0.
//      Digital Send Pattern Segment Order Table Pointer contains the address (vector based) where the table is to be loaded from by the Prime function.

    if (segmentOrderTable.mMemSize)
    {
        reg.write(DSPSOT_PTR, segmentOrderTable.mMemOffset / 8);

        reg.write(DSPSOT_LEN, 0
                |
                DSPSOT_LEN_EN_WE
                | DSPSOT_LEN_EN
                |
                DSPSOT_LEN_LGTH_WE
                | segmentOrderTable.mMemSize / 4);
    }
    else
    {
        reg.write(DSPSOT_LEN, 0
                |
                DSPSOT_LEN_EN_WE
                | 0
                );
    }
}

////////////////////////////////////////////////////////////////////////////////
void Device::disarmDspg()
{
    USES_BUS_TRACER;

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    reg.setRegisterBus(*mRegisterBus);

    reg.write(DSPSOT_LEN, DSPSOT_LEN_EN_WE);
}

////////////////////////////////////////////////////////////////////////////////
void Device::loadDspgSegmentOrderTable(SegmentOrderTable& segmentOrderTable)
{
    uint32_t numEntries = segmentOrderTable.size();

    if (numEntries)
    {
        uint32_t memOffset = segmentOrderTable.mMemOffset;
        uint32_t buff[SOT_MAXSIZE][4];

        for (uint32_t entryNo = 0; entryNo < numEntries; entryNo++)
        {

            const int DSPG_TYPE = 2;
            buff[entryNo][0] = segmentOrderTable[entryNo].mMemOffset / 8;    //convert it to vector no
            buff[entryNo][1] = (DSPG_TYPE << 24) | (segmentOrderTable[entryNo].mNumModules << 3) | segmentOrderTable[entryNo].mModeNo;
            buff[entryNo][2] = 0xFFFFFFFF;    // loop count forever
            buff[entryNo][3] = segmentOrderTable[entryNo].mPatternLength;
        }

        buff[numEntries - 1][3] |= 0xE << 24;
        loadPatMem(memOffset, buff, numEntries * 4);
    }
}

////////////////////////////////////////////////////////////////////////////////
void Device::armRspg(uint32_t patternOffset, uint32_t patternLengh)
{
    USES_BUS_TRACER;

    ResourceManager& rmgr = ResourceManager::Reference();
    Register &reg = HWContext::getCurrentThreadHWContext().getRegister();

    int baseRscr = mRegisterBus->getBaseRsrc();

    SitelessHwResource sitelessHwResource;

    for (uint32_t i = 0; i < 8; i++)
    {
        sitelessHwResource |= rmgr.getResourceId(baseRscr + i * 8);
    }

    reg.setResource(sitelessHwResource);

    reg.write(RSP_SOC, 0
            | RSP_SOC_EN_WE
            | RSP_SOC_EN
            | RSP_SOC_DAT_WE
            | (patternLengh - 1) << 16
            | patternOffset);

}

////////////////////////////////////////////////////////////////////////////////
#ifdef INCLUDE_UNUSED_CODE  //QQQ INCLUDE_UNUSED_CODE

void Device::disarmRspg()
{
    USES_BUS_TRACER;

    ResourceManager& rmgr = ResourceManager::Reference();
    Register &reg = HWContext::getCurrentThreadHWContext().getRegister();

    int baseRscr = mRegisterBus->getBaseRsrc();

    SitelessHwResource sitelessHwResource;

    for (uint32_t i = 0; i < 8; i++)
    {
        sitelessHwResource |= rmgr.getResourceId(baseRscr + i * 8);
    }

    reg.setResource(sitelessHwResource);

    reg.write(RSP_SOC, RSP_SOC_EN_WE | RSP_SOC_DAT_WE);
}
#endif
////////////////////////////////////////////////////////////////////////////////
Device::Device(SegmentNo segmentNo) :
        mSegmentNo(segmentNo)
{
    mRegisterBus = findRegisterBus(segmentNo);
    flags.clear();
}

////////////////////////////////////////////////////////////////////////////////
Device::~Device()
{
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
uint32_t Device::allocPatMem(uint32_t memSize, uint32_t modulo)
{
    std::vector<unsigned int> segmentIds;
    segmentIds.push_back((unsigned int) mSegmentNo);

    GX_MTDPatternAllocator* mem = GX_MTDPatternAllocator::Instance();

    memSize = CEIL2N(memSize, modulo); // make sure the size is increased to the modulo so no wholes are created in pattern memory allocator
    int pid = mem->AllocPid();    // make it nonzero based;
    bool res = mem->AllocPattern(segmentIds, (unsigned int) memSize, pid, modulo, false);

    pid += 0x80000000;
    if (!res)
    {
        mem->FreePid(pid);
        pid = 0;
    }
    return (uint32_t) pid;
}

const char* Device::getPatMemErrorString()
{
    return GX_MTDPatternAllocator::Instance()->GetErrorString();
}
////////////////////////////////////////////////////////////////////////////////
uint32_t Device::getPatMemOffset(uint32_t memId)
{
    GX_MTDPatternAllocator* mem = GX_MTDPatternAllocator::Instance();
    unsigned int memOffset = 0;
    unsigned int memSize;

    if (memId)
    {
        memId -= 0x80000000;
        bool res = mem->GetPatternInfo((int) memId, memOffset, memSize);
        if (!res)
        {
            memOffset = 0;
        }
    }
    return memOffset;
}

////////////////////////////////////////////////////////////////////////////////
void Device::freePatMem(uint32_t memId)
{
    GX_MTDPatternAllocator* mem = GX_MTDPatternAllocator::Instance();
    if (memId)
    {
        memId -= 0x80000000;
        mem->DeallocPattern((int) memId);
        mem->FreePid((int) memId);
    }
}
////////////////////////////////////////////////////////////////////////////////
void Device::loadPatMem(uint32_t memOffset, void* bufferPtr, uint32_t bufferSize)
{
    USES_BUS_TRACER;

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    ConstArrayOfInt dmaBuffer((int*) bufferPtr, bufferSize, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setRegisterBus(*mRegisterBus);
            reg.write(VMEM_DAT_P, memOffset & VMEM_DAT_P_ADR);
            reg.dmaWrite(VMEM_DAT, dmaBuffer);
            reg.write(VLC_CSR, VLC_CSR_FLUSH);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (Cosmos::DmaInterrupt &err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }

}

////////////////////////////////////////////////////////////////////////////////
void Device::loadRspPattern(PinNo pinNo, uint32_t loadOffset, vector<uint32_t>& pattern, uint32_t patternOffset, uint32_t patternLength)
{
    USES_BUS_TRACER;

    ResourceManager& rmgr = ResourceManager::Reference();
    HWContext& hwc = HWContext::getCurrentThreadHWContext();
    Register &reg = hwc.getRegister();
    RegisterBus* registerBus = findRegisterBus(mSegmentNo);
    int baseRscr = registerBus->getBaseRsrc();
    SitelessHwResource hwRsrc;

    uint32_t moduleNo = pinNo / 8;
    pinNo = pinNo % 8;

    hwRsrc |= rmgr.getResourceId(baseRscr + moduleNo * 8);

    reg.setResource(hwRsrc);

    patternLength = min(patternLength, (uint32_t) pattern.size());

    for (uint32_t i = patternOffset; i < patternOffset + patternLength; i++)
    {
        reg.write(RSP_MEM_P, (loadOffset + pinNo + i * 8) & RSP_MEM_P_ADR);
        reg.write(RSP_MEM, pattern[i]);
    }
}

////////////////////////////////////////////////////////////////////////////////
void Device::loadDspgMux(MuxConfig& muxConfig)
{
    USES_BUS_TRACER;

    std::map <uint32_t, uint32_t> dspg2mspg;
    MuxConfig& muxCache = mDspgMuxCache;
    muxCache.clear();    //QQQ MSPG Debug only

    HWContext& hwc = HWContext::getCurrentThreadHWContext();
    Register &reg = hwc.getRegister();

    for (MuxConfig::iterator it = muxConfig.begin(); it != muxConfig.end(); it++)
    {
        PinNo pinNo = it->first;
        uint32_t channelNo = it->second.mChannelNo;
        uint32_t moduleNo = it->second.mModuleNo;

        MuxMapEntry& muxMapEntry = muxCache[pinNo];

        if (muxMapEntry.mModuleNo != moduleNo || muxMapEntry.mChannelNo != channelNo)
        {
            muxMapEntry.mModuleNo = moduleNo;
            muxMapEntry.mChannelNo = channelNo;

            ResourceManager& rmgr = ResourceManager::Reference();
            int baseRscr = mRegisterBus->getBaseRsrc();

            SitelessHwResource sitelessHwResource;
            sitelessHwResource |= rmgr.getResourceId(baseRscr + pinNo);

            reg.setResource(sitelessHwResource);

            reg.write(DAT_SEL_CFG, 0
                    |
                    DAT_SEL_CFG_DSPG_WE
                    | (moduleNo << DAT_SEL_CFG_DSPG_OFFSET)
                    | (channelNo << DAT_SEL_CFG_DSPC_OFFSET));
        }

        dspg2mspg[moduleNo] = pinNo/8;
    }

    for (std::map<uint32_t, uint32_t>::iterator it = dspg2mspg.begin(); it != dspg2mspg.end(); ++it)
        {
            ResourceManager& rmgr = ResourceManager::Reference();
            int baseRscr = mRegisterBus->getBaseRsrc();

            SitelessHwResource sitelessHwResource;
            sitelessHwResource |= rmgr.getResourceId(baseRscr + it->first*8);
            reg.setResource(sitelessHwResource);

            // cinfo<< "MSPG = "  << it->second <<", DSPG = "  << it->first << endl;
            reg.write(DSP_CHN_CFG, DSP_CHN_CFG_MSPG_WE | it->second);

        }
}

////////////////////////////////////////////////////////////////////////////////
void Device::loadRspgMux(MuxConfig& muxConfig)
{
    USES_BUS_TRACER;

    std::map <uint32_t, uint32_t> rspg2mspg;

    MuxConfig& muxCache = mRspgMuxCache;

    HWContext& hwc = HWContext::getCurrentThreadHWContext();

    Register &reg = hwc.getRegister();

    reg.setRegisterBus(*mRegisterBus);
    reg.write(RSP_CEN_CFG, 0
                           |
                           RSP_CEN_CFG_RSPM_WE
                           | (muxConfig.mNumModules << RSP_CEN_CFG_RSPM_OFFSET)
                           | (muxConfig.mModeNo << RSP_CEN_CFG_RSPC_OFFSET));


    for (MuxConfig::iterator it = muxConfig.begin(); it != muxConfig.end(); it++)
    {
        PinNo pinNo = it->first;
        uint32_t channelNo = it->second.mChannelNo;
        uint32_t moduleNo = it->second.mModuleNo;



        MuxMapEntry& muxMapEntry = muxCache[pinNo];

        if (muxMapEntry.mModuleNo != moduleNo || muxMapEntry.mChannelNo != channelNo)
        {
            muxMapEntry.mModuleNo = moduleNo;
            muxMapEntry.mChannelNo = channelNo;

            ResourceManager& rmgr = ResourceManager::Reference();
            int baseRscr = mRegisterBus->getBaseRsrc();

            SitelessHwResource sitelessHwResource;
            sitelessHwResource |= rmgr.getResourceId(baseRscr + pinNo);

            reg.setResource(sitelessHwResource);

            reg.write(DAT_SEL_CFG, 0
                                   |
                                   DAT_SEL_CFG_RSPC_WE
                                   | (moduleNo << DAT_SEL_CFG_RSPG_OFFSET)
                                   | (channelNo << DAT_SEL_CFG_RSPC_OFFSET));

            rspg2mspg[moduleNo] = pinNo/8;
        }
    }

    for (std::map<uint32_t, uint32_t>::iterator it = rspg2mspg.begin(); it != rspg2mspg.end(); ++it)
    {
        ResourceManager& rmgr = ResourceManager::Reference();
        int baseRscr = mRegisterBus->getBaseRsrc();

        SitelessHwResource sitelessHwResource;
        sitelessHwResource |= rmgr.getResourceId(baseRscr + it->first*8);
        reg.setResource(sitelessHwResource);

        //cinfo<< "MSPG = "  << it->second <<", RSPG = "  << it->first << endl;
        reg.write(RSP_CHN_CFG, RSP_CHN_CFG_MSPG_WE | it->second);

    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
Devices * Devices::mInstance = 0;

////////////////////////////////////////////////////////////////////////////////
Devices::Devices()
{
}

////////////////////////////////////////////////////////////////////////////////
Devices * Devices::getInstance()
{
    if (!mInstance)
    {
        mInstance = new Devices();
    }
    return mInstance;
}

////////////////////////////////////////////////////////////////////////////////
Devices::~Devices()
{
    for (iterator it = begin(); it != end(); it++)
    {
        Device* device = it->second;
        if (device) delete device;
    }
    mInstance = 0;
}

////////////////////////////////////////////////////////////////////////////////
void Devices::add(SegmentNo segmentNo)
{
    iterator it = find(segmentNo);

    if (it == end())
    {
        map<SegmentNo, Device*>::insert(std::make_pair(segmentNo, new Device(segmentNo)));
    }
}

////////////////////////////////////////////////////////////////////////////////
}// Namespace //////////////////////////////////////////////////////////////////

