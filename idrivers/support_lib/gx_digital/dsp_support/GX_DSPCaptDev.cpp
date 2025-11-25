#include <string.h>
#include <vector>
#include <map>

#include <iostream>
#include "GX_DSPCaptDev.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

#include <XDB/Phoenix/derived/registers/PHX_GX1.h>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_GX1;
using namespace SEG1;
using namespace STG;
using namespace Cosmos;

using namespace std;
using namespace GX_DSP;

namespace GX_DSPCAPT
{

////////////////////////////////////////////////////////////////////////////////
// Hardware Access
////////////////////////////////////////////////////////////////////////////////
struct BusTracer
{

    bool mIsOwner;
    BusTracer()
    {
        mIsOwner = 0;
        if (options.isSet(USE_TRACER))
        {
            if (!Core::TesterBus::TesterItf::isLoggingOn())
            {
                Core::TesterBus::TesterItf::enableLog();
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
void Device::enableCapture(uint32_t numWords)
{
    USES_BUS_TRACER;

    reset();

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    reg.setRegisterBus(*mRegisterBus);

    reg.write(CSC_CSR, CSC_CSR_AUTO_FLUSH | CSC_CSR_AUTO_WE);

    reg.write(CGEN_INPUT_FILT_CSR, 0
                    // 0 FC Disabled,
                    // 2 DC Range set by sequencer
                    | CGEN_INPUT_FILT_CSR_QUAL_WE
                    | (2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET)

                    // 1 TRIGGER Always  (ARM not required)
                    | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE
                    | (1 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET)
                    );

	reg.write(CGEN_LEN, numWords * 2);
}

////////////////////////////////////////////////////////////////////////////////
Device::Device(SegmentNo segmentNo)
{
    mSegmentNo = segmentNo;
    mRegisterBus = findRegisterBus(mSegmentNo);
}

////////////////////////////////////////////////////////////////////////////////
Device::~Device()
{
}

////////////////////////////////////////////////////////////////////////////////
void Device::reset()
{
    USES_BUS_TRACER;

     Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    reg.setRegisterBus(*mRegisterBus);

    reg.write(CGEN_CSR, CGEN_CSR_SOFT_RST | CGEN_CSR_SRC_MODE_WE);

    // reset capture address
    reg.write(CSC_PTR, 0);
}

////////////////////////////////////////////////////////////////////////////////
void Device::start(uint32_t numCycles)
{
    enableCapture(numCycles);
}

////////////////////////////////////////////////////////////////////////////////
#if 1 //QQQ INCLUDE_UNUSED_CODE
bool Device::wait(uint32_t timeout)
{
    USES_BUS_TRACER;

    Core::HWContext& hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Register &reg = hwc.getRegister();
    reg.setRegisterBus(*mRegisterBus);

    Core::HwStatus::ItemPtr captDone = reg.getStatusItem("CAPTURE_DONE");
    Core::HwStatus::TagPtr tag(reg.getTag(0));

    tag->append(Core::HwStatus::Event(captDone, Core::HwStatus::IsSet), (int) timeout);

    hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();

    return isSimMode()||captDone->isSet();
}
#endif

////////////////////////////////////////////////////////////////////////////////
void Device::flush()
{
    USES_BUS_TRACER;
    Core::HWContext& hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Register &reg = hwc.getRegister();
    reg.setRegisterBus(*mRegisterBus);

    uint32_t numCapturedCycles =  ((reg.read(CSC_PTR) & CSC_PTR_ADR) + 1) / 2;
    uint32_t maxCycles = reg.read(CGEN_LEN) / 2;

    if (numCapturedCycles < maxCycles && (numCapturedCycles & 0x1FF) != 0)
    {
        reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
        Core::HwStatus::TagPtr tag(reg.getTag(2000));

        hwc.usDelay() |= tag.get();
        hwc.usDelay().wait();
    }
}

////////////////////////////////////////////////////////////////////////////////
void Device::read(ParamsType0* params)
{
    USES_BUS_TRACER;
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    flush();

    ArrayOfInt dmaBuffer((int*) params->mBuffer, params->mNumWords, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setRegisterBus(*mRegisterBus);
            reg.write(CLC_DAT_P, params->mMemOffset);
            reg.write(CLC_CSR, CLC_CSR_MODE_WE | (0 << CLC_CSR_MODE_OFFSET));
            reg.dmaRead(CLC_DAT, dmaBuffer);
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

#ifdef INCLUDE_UNUSED_CODE //QQQ INCLUDE_UNUSED_CODE
////////////////////////////////////////////////////////////////////////////////
void Device::read(ParamsType1* params)
{
    USES_BUS_TRACER;

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t buff[128];

    uint32_t clcMapSize = params->clcMap.size();

    memset(buff, 0, sizeof(buff));

    for (map<uint32_t, uint32_t>::const_iterator it = params->clcMap.begin(); it != params->clcMap.end(); it++)
    {
        buff[it->first] = CLC_MAP_EN | it->second;
    }

    ConstArrayOfInt dmaBufferA((const int*) buff, clcMapSize, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setRegisterBus(*mRegisterBus);
            reg.write(CLC_MAP_P, 0 |
                      CLC_MAP_P_WORDN_WE
                      | (params->mWordSize-1) << CLC_MAP_P_WORDN_OFFSET
                      | CLC_MAP_P_BITN_WE
                      | 0);
            
            reg.dmaWrite(CLC_MAP_P, dmaBufferA);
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


    ArrayOfInt dmaBufferB((int*) params->mBuffer, params->mNumWords, false);
    TryLimit = 3;
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setRegisterBus(*mRegisterBus);
            reg.write(CLC_DAT_P, params->mMemOffset);
            reg.write(CLC_CSR, CLC_CSR_MODE_WE | (1 << CLC_CSR_MODE_OFFSET));
            reg.dmaRead(CLC_DAT, dmaBufferB);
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
#endif
////////////////////////////////////////////////////////////////////////////////
void Device::read(ParamsType2* params)
{
    USES_BUS_TRACER;

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    reg.setRegisterBus(*mRegisterBus);

    flush();

    reg.write(CLC_CSR, CLC_CSR_MODE_WE | (2 << CLC_CSR_MODE_OFFSET));

    //             [14]  WE  MSB_WE:
    //             [13]  RW  MSB: the orientation of the serial data.
    //                            0  the first data captured is the LSB bit 0
    //                            1  the first data captured is the MSB bit SZ
    //             [12]  WE  SZ_WE:
    //           [11:7]  RW  SZ: the number of serial bits to include in the parallel word
    //                            SZ+1 is the number of bits in the word
    //              [6]  WE  CHN_WE:
    //            [5:0]  RW  CHN: indicates the physical pin channel to be selected for read back

    switch (params->mLayout)
    {
        case MSBFIRST:
            reg.write(CLC_PSERIAL, CLC_PSERIAL_MSB_WE
                    | CLC_PSERIAL_MSB
                    |
                    CLC_PSERIAL_SZ_WE
                    | ((params->mNumBits-1) << CLC_PSERIAL_SZ_OFFSET)
                    |
                    CLC_PSERIAL_CHN_WE
                    | (params->mPinNo << CLC_PSERIAL_CHN_OFFSET));
            break;

        case LSBFIRST:
            reg.write(CLC_PSERIAL, CLC_PSERIAL_MSB_WE
                    | 0
                    |
                    CLC_PSERIAL_SZ_WE
                    | ((params->mNumBits-1) << CLC_PSERIAL_SZ_OFFSET)
                    |
                    CLC_PSERIAL_CHN_WE
                    | (params->mPinNo << CLC_PSERIAL_CHN_OFFSET));

            break;

        default:
            break;
    }


    ArrayOfInt dmaBuffer((int*) params->mBuffer, params->mNumWords, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setRegisterBus(*mRegisterBus);
            reg.write(CLC_DAT_P, params->mMemOffset);
            reg.write(CLC_CSR, CLC_CSR_MODE_WE | (2 << CLC_CSR_MODE_OFFSET));
            
            
            reg.dmaRead(CLC_DAT, dmaBuffer);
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
uint32_t Device::getNumCycles()
{
    USES_BUS_TRACER;

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    reg.setRegisterBus(*mRegisterBus);


    return ((reg.read(CSC_PTR) & CSC_PTR_ADR) + 1) / 2;
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
Devices* Devices::mInstance = NULL;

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
        delete it->second;
    }
    mInstance = 0;
}

////////////////////////////////////////////////////////////////////////////////
void Devices::add(SegmentNo segmentNo)
{
    iterator it = find(segmentNo);

    if (it == end())
    {
        Device* device =  new Device(segmentNo);

        map<SegmentNo, Device*>::insert(std::make_pair(segmentNo, device));
    }
}

}
