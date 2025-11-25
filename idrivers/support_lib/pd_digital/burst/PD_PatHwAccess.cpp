/*************************************************************************\
* (c) Copyright 2020-2020, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosre, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "PD_PatHwAccess.h"
#include "PD_Opcode.h"
#include "PD_PatternLV.h"
//#include "PD_WFCompiler.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/hwaccess/HWContext.h"
#include "UTL_ModelSupport.h" // for UTLTestProgSupport
#include "valgrind/memcheck.h"



//using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::CPIN;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

using namespace Cosmos;

namespace {
    const unsigned int  MAX_JMP_TABLE_SIZE = 32;
    const unsigned int  maxPVSOTLength  = 1024;
    const unsigned int  maxTriggerNum = 7;
    const unsigned int  numChanPerSegment = 80;
    const unsigned int  maxKAPCacheLength   = 256;
    const unsigned int  maxFlagNum = 7;
    bool debugPrint = false;
    bool useDirectDma = false;
    bool firstTime = true;
    int const usTimeout(2*1e6); // 2s
    const unsigned int  opcodeShft = 20;
    const unsigned int  operandMsk = 0xfffff;
    const unsigned int  opcodeMsk = 0x1f;
    std::vector<unsigned int> *simCaptData = NULL;      // only used for EUT simulation testing

    const char *vgen_csr_error[] = {
        /*  0 */ "Attempt to access pattern data beyond available ram size.",
        /*  1 */ "Sequencer error, pattern data underflow. Pattern data not available in cache.",
        /*  2 */ "Frame error due to length being shorter than the VGEN_FRAME register contents: ",
        /*  3 */ "Error in the subroutine state machine, too many JSR instructions, exceeded limit of nested JMP/JSR instructions.",
        /*  4 */ "Error in the subroutine state machine, too many RET instructions, subroutine return stack underflow.",
        /*  5 */ "Error in the loop state machine, too many nested LOOPX instructions, exceeded limit of 8 nested loop in stack.",
        /*  6 */ "Error in the loop state machine, too many nested ENDLOOPX instructions, loop stack underflow.",
        /*  7 */ "Error in the pattern execution state machine, unexpected INIT_SEQ received and ignored.",
        /*  8 */ "Error in the match loop. The conditional branch was executed before the fail could return 11+1 user cycles plus 550ns after ClrFlag SEQF.",
        /*  9 */ "DSP sequencer error, pattern data underflow. Pattern data not available in cache.",
        /* 10 */ "Frame timeout error detected. Such error indicates one or more segment is independently executing conditional (match) loops. Usually such condition occurs when loop timeout are small."
    };

    const char *tg_csr_error[] = {
        /*  0 */ "While pattern is busy, a timing or period ram was written at a location that was being accessed for functional operation.",
        /*  1 */ "TGSTB programming error, out of order TG or TG in same cycle, minimum retrigger violation detected.",
        /*  2 */ "Invalid Error TGIOE",
        /*  3 */ "Invalid Error TGDRV",
        /*  4 */ "Active functional strobe detected on pin programmed in either TMU measurement or pin based trigger mode."
    };

}

// ---------------------------------------------------------------------------------------------
//                                Pattern Sequencer Access Functions
// ---------------------------------------------------------------------------------------------

PD_PatSeqHwAccess::PD_PatSeqHwAccess()
{
    if (firstTime) {
        firstTime = false;
        debugPrint = (getenv("PD_DumpHwAccess") != NULL);
        useDirectDma = (getenv("PD_UseDirectDma") != NULL);
    }
}


// Clear pattern sequencer cache load enables
void PD_PatSeqHwAccess::clearCacheLoadEnables(Core::Register &reg) const
{
    // write to hw
    reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
}

// Initiate pre-load of hardware caches before starting a burst
void PD_PatSeqHwAccess::primeCaches(Core::HWContext &hwc, HwStatusItems& patRunEnList, HwStatusItems& lvlBusyList) const  // VGEN_CSR
{
    //Region_Timer rt("PD_PatSeqHwAccess::primeCaches()", __FILE__, __LINE__, 0);
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    static const unsigned int waitTimeout = usTimeout; // 2seconds
    hwc.usDelay().clear();              // Clear any remnants from threads delay.
    int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
    // write to hw
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
        reg.setResource(rtr.getFirstResourceItem());
        if (reg.getStatusItem("KEEP_ALIVE")->isSet()) {
            reg.write(VGEN_CSR, VGEN_CSR_INIT_SEQ | VGEN_CSR_KAP | VGEN_CSR_MODE_WE);
        } else {
            // prime the segment
            reg.setResource(rtr.getFirstResourceItem());
            reg.write(VGEN_CSR, VGEN_CSR_INIT_SEQ | VGEN_CSR_MODE_WE);
        }
        // wait as tag request and save status items for later used
        // no need to setResource as it the last setResource in both if condition will work
        Core::HwStatus::ItemPtr patRunen(reg.getStatusItem("PAT_RUN_EN").get());
        Core::HwStatus::TagPtr tag(reg.getTag(0).get());
         if (!isSim) {
            tag->append(Core::HwStatus::Event(patRunen, Core::HwStatus::IsSet), waitTimeout);
            patRunEnList.push_back(patRunen);
        }
        hwc.usDelay() |= tag.get();
    }
}//primeCaches

void PD_PatSeqHwAccess::checkStatus(Core::HWContext &hwc, const std::string &callFrom, const std::string &burstName)
{
    //Region_Timer rt("PD_PatSeqHwAccess::checkStatus()", __FILE__, __LINE__, 0);
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    const unsigned int errorMask = STATUS_TGERR | STATUS_PSERR;
    if (isSim) return;
    bool firstFail = false;
    std::ostringstream detail;
    Core::Register &reg(hwc.getRegister());
    HwStatusItems patRunEnList;
    bool systemError = false;

    // Check Error Status
    const LTXC::Core::Resource &hwcResource(hwc.getResource());
    for (Core::SegmentRsrcIter rtr(hwcResource); !rtr.atEnd() && !firstFail; ++rtr) {
        reg.setResource(rtr.getFirstResourceItem());
        Core::HwStatus::ItemPtr burstErr(reg.getStatusItem("BURST_ERR"));
        if (burstErr->isSet()) {
            unsigned int status = reg.read(STATUS);
            // bail out after the segment had errors
            if (status & errorMask)
               firstFail = true;
            std::stringstream resourceInfo;
            resourceInfo << "resource: /*" << rtr.getRegisterBus().getName() << "*/";
            // The first three errors, detailed info will provided later
            if (status & STATUS_TGERR) {
                // Only under extended validation check / give TGERR details, since in order to identify whether currently
                // active site have failure or not, one has to read per-pin TG_CSR register. With per-site search, its
                // possible to have non-active site resource report TG_CSR error, whereas there is no error for active site pins.
                // For debug purpose user can force enable PerPin status by selecting ExtendedValidation under TestTool services.
                if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                    std::ostringstream detailInt;
                    // Just collect error info for valid Sites
                    detailInt << "Timing generator error detected for " << resourceInfo.str() << " while executing pattern burst '" << burstName.c_str() << "':\n";
                    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
                    const Cosmos::BitMask &segMask(rtr.getCurrIterMask());
                    const int segmentChannels = LTXC::PHX_PD3x::MAX_RESOURCES_PER_SEGMENT;
                    int numErrors = 0;
                    for (int chan = 0; chan < segmentChannels; ++chan) {
                        Core::ResourceItem &chanRsrc(rsrcMgr.getResourceItem(segMask.first() + chan));
                        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                            SITE site = s1.GetValue();
                            if ((SITE)(chanRsrc.getSiteId()) == site) {
                                Core::Resource rsrc(rsrcMgr.getResourceId(chanRsrc.getRsrcNum()));
                                if (hwcResource.hasIntersect(rsrc)) {
                                    reg.setResource(rsrc);
                                    unsigned int tgStatus = reg.read(TG_CSR);
                                    if (tgStatus & (TG_CSR_SAW_ERR | TG_CSR_SERR | TG_CSR_TSUERR)) {
                                        detailInt << "  PinName = " << chanRsrc.getName() << "\n";
                                        if (tgStatus & TG_CSR_SAW_ERR) { detailInt << "    " << tg_csr_error[0] << "\n"; }
                                        if (tgStatus & TG_CSR_SERR)    { detailInt << "    " << tg_csr_error[1] << "\n"; }
                                        if (tgStatus & TG_CSR_TSUERR)  { detailInt << "    " << tg_csr_error[4] << "\n"; }
                                        numErrors++;
                                    }
                                }
                            }
                        }
                    }
                    if (numErrors > 0) {
                        UTL_ReportExtValidationError(detailInt.str().c_str());
                    }
                }
            }
            if (status & STATUS_PSERR) {
                detail << "Pattern system error detected for " << resourceInfo.str() << " while executing pattern burst '" << burstName.c_str() << "':\n";
                unsigned int vgenStatus = reg.read(VGEN_CSR);
                if (vgenStatus & VGEN_CSR_ADR_ERR)   { detail << "    " << vgen_csr_error[0] << "\n"; }
                if (vgenStatus & VGEN_CSR_CACHE_ERR) { detail << "    " << vgen_csr_error[1] << "\n"; }
                if (vgenStatus & VGEN_CSR_FRM_ERR) {
                    unsigned int vgen_frame_length = (reg.read(VGEN_FRAME) & VGEN_FRAME_LGTH) >> VGEN_FRAME_LGTH_OFFSET;
                    detail << "    " << vgen_csr_error[2] << vgen_frame_length << "\n";
                }
                if (vgenStatus & VGEN_CSR_JSR_ERR)   { detail << "    " << vgen_csr_error[3] << "\n"; }
                if (vgenStatus & VGEN_CSR_RET_ERR)   { detail << "    " << vgen_csr_error[4] << "\n"; }
                if (vgenStatus & VGEN_CSR_LPH_ERR)   { detail << "    " << vgen_csr_error[5] << "\n"; }
                if (vgenStatus & VGEN_CSR_LPT_ERR)   { detail << "    " << vgen_csr_error[6] << "\n"; }
                if (vgenStatus & VGEN_CSR_SEQ_ERR)   { detail << "    " << vgen_csr_error[7] << "\n";
                    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT); // initiate sequencer stop
                    // wait at least 1 second (maybe almost 2) for it to actually stop
                    Core::HwStatus::ItemPtr patRunnable(reg.getStatusItem("PAT_RUN_EN"));
                    Core::HwStatus::TagPtr tag(reg.getTag(0));
                    if (!isSim) {
                        tag->append(Core::HwStatus::Event(patRunnable, Core::HwStatus::IsClear), usTimeout);
                        patRunEnList.push_back(patRunnable);
                    }
                    hwc.usDelay() |= tag.get();
                }
                if (vgenStatus & VGEN_CSR_MTCH_ERR)  { detail << "    " << vgen_csr_error[8] << "\n"; }
                if (vgenStatus & VGEN_CSR_FRMTO_ERR) { detail << "    " << vgen_csr_error[10] << "\n"; }
            }
        }
    }
    // Check and wait for all aborted segment to stop before continuing
    if (!patRunEnList.empty()) {
        waitForSequencerStop(hwc, patRunEnList);
    }

    if (!(detail.str().empty())) {
        if (systemError == true) {
            COSMOS_THROW(Cosmos::RuntimeError, callFrom, detail.str());
        } else {
            COSMOS_USER_THROW(Cosmos::RuntimeError, callFrom, detail.str());
        }
    }
}

// Wait for cache pre-load to complete.  For best performance, initiate prime on all sequencers
// before waiting for each sequencer to complete.
void PD_PatSeqHwAccess::waitForPrimeDone(Core::HWContext &hwc, HwStatusItems &patRunEnList, HwStatusItems &lvlBusyList)
{
    //Region_Timer rt("PD_PatSeqHwAccess::waitForPrimeDone()", __FILE__, __LINE__, 0);
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    hwc.usDelay().wait(); // wait for prime done for all segments
    if (isSim) return;
      
    // check status if any segments not clear
    for (HwStatusItems::const_iterator str(patRunEnList.begin()), sEnd(patRunEnList.end()); str != sEnd; ++str) {
        if ((*str)->isClear()) {
            std::ostringstream detail;
            detail << "Prime did not complete after waiting " << (usTimeout/1e6) << " second";
            COSMOS_THROW(Cosmos::RuntimeError, "PD_PatSeqHwAccess::waitForPrimeDone()", detail.str());
        }
    }
    // or pipeline reset is not done in any of the segments
}//waitForPrimeDone

// Stop sequencer and return it to the IDLE state
void PD_PatSeqHwAccess::stopSequencer(Core::HWContext &hwc, HwStatusItems &patRunEnList) const// VGEN_CSR
{
    // write to hw
    Core::Register &reg(hwc.getRegister());
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
        reg.setResource(rtr.getFirstResourceItem());
        reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT); // initiate sequencer stop

        // wait at least 1 second (maybe almost 2) for it to actually stop
        Core::HwStatus::ItemPtr patRunnable(reg.getStatusItem("PAT_RUN_EN"));
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        if (!isSim) {
            tag->append(Core::HwStatus::Event(patRunnable, Core::HwStatus::IsClear), usTimeout);
            patRunEnList.push_back(patRunnable);
        }
        hwc.usDelay() |= tag.get();
    }
}//stopSequencer


// Wait for all seqments to stop
void PD_PatSeqHwAccess::waitForSequencerStop(Core::HWContext &hwc, HwStatusItems &patRunens) const
{
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    hwc.usDelay().wait(); // wait for all sequencer stop for all segments

    // check status poller to see if it is still set
    for (HwStatusItems::const_iterator str(patRunens.begin()), sEnd(patRunens.end()); str != sEnd; ++str)  {
        if (!isSim && (*str)->isSet()) {
            std::ostringstream detail;
            detail << "Hardware did not stop after waiting " << (usTimeout/1e6) << " second";
            COSMOS_THROW(Cosmos::RuntimeError, "PD_PatSeqHwAccess::waitForSequencerStop", detail.str());
        }
    }
}//waitForSequencerStop

// Returns true if any active sequencer is still running and not in KAP
bool PD_PatSeqHwAccess::isSeqRunning(Core::HWContext &hwc) const  // VGEN_CSR
{
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    bool running = false;
    if (!isSim)  {
        // Get will only has one segment resource in the context; Caller will be responsible for filling this info
        Core::Register &reg(hwc.getRegister());
        const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
        if (ritem.getMask().empty()) return false;
        reg.setResource(ritem);
        running = reg.getStatusItem("PAT_RUN_EN")->isSet(); 
    }
    return running;
}//isSeqRunning


// Returns true if all active sequencers are running KAP
bool PD_PatSeqHwAccess::isSeqInKeepAlive(Core::HWContext &hwc) const// VGEN_CSR
{
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    bool keepAlive = false;
    if (!isSim)
    {
        // Get will only has one segment resource in the context; Caller will be responsible for filling this info
        Core::Register &reg(hwc.getRegister());
        const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
        if (ritem.getMask().empty()) return false;
        reg.setResource(ritem);
        keepAlive = reg.getStatusItem("KEEP_ALIVE")->isSet(); 
    }
    return keepAlive;
}//isSeqInKeepAlive

// Returns true if any active sequencer is still running.  if not check if it is in KeepAlive 
bool PD_PatSeqHwAccess::isSeqRunningOrInKeepAlive(LTXC::Core::HWContext &hwc, bool *keepAlive)
{
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    bool running = false;
    *keepAlive = false;
    if (!isSim)
    {
        // Get will only has one segment resource in the context; Caller will be responsible for filling this info
        Core::Register &reg(hwc.getRegister());
        const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
        if (ritem.getMask().empty()) return false;
        reg.setResource(ritem);
        running = reg.getStatusItem("PAT_RUN_EN")->isSet(); 
        if (!running) // check if in keepalive
            *keepAlive = reg.getStatusItem("KEEP_ALIVE")->isSet(); 
    }
    return running;

}

 // Returns true if sequencer encountered a STOP_FAIL microinstruction
bool PD_PatSeqHwAccess::
hadStopFailInstruction(LTXC::Core::HWContext &hwc) const
{
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return false;
    reg.setResource(ritem);
    return ((reg.read(FCC_CSR) & FCC_CSR_ST_HALT_FL) != 0); 
}


void PD_PatSeqHwAccess::setParallelSegTableLoadAddr(Core::Register &reg, unsigned int addr, unsigned int length) const
{   // PVSOT_PTR, PVSOT_LEN
#if PARAM_CHECK
    if (addr > PVSOT_PTR_ADR || length > maxPVSOTLength)
    {
        std::stringstream detail;
        detail << "addr > " <<  PVSOT_PTR_ADR << " or length > " << maxPVSOTLength;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatSeqHwAccess::setParallelSegTableLoadAddr() invalid parameters", detail.str());
    }
#endif

    unsigned int enable = (length > 0) ? PVSOT_LEN_EN : 0;
    unsigned int lengthData = (length & PVSOT_LEN_LGTH) | PVSOT_LEN_LGTH_WE | enable | PVSOT_LEN_EN_WE;
    unsigned int addrVal =  addr & PVSOT_PTR_ADR;
    // write to hw
    if (length > 0)
        reg.write(PVSOT_PTR, addrVal);
    reg.write(PVSOT_LEN, lengthData);    
}//setParallelSegTableLoadAddr


void PD_PatSeqHwAccess::setKeepAliveCacheLoadAddr(Core::Register &reg, unsigned int addr, unsigned int length) const
{   // KAPVEC_PTR, KAPVEC_LEN
#if PARAM_CHECK 
    if (addr > KAPVEC_PTR_ADR || length > maxKAPCacheLength) {
        std::stringstream detail;
        detail << "addr > " <<  KAPVEC_PTR_ADR << " or length > " << maxKAPCacheLength;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatSeqHwAccess::setKeepAliveCacheLoadAddr() invalid parameters", detail.str());
    }
#endif
    unsigned int enable = (length > 0) ? KAPVEC_LEN_EN : 0;
    unsigned int lengthData = (length & KAPVEC_LEN_LGTH) | KAPVEC_LEN_LGTH_WE | enable | KAPVEC_LEN_EN_WE;
    unsigned int addrVal =  addr & KAPVEC_PTR_ADR;

    // write to hw
    if (length > 0)
        reg.write(KAPVEC_PTR, addrVal);
    reg.write(KAPVEC_LEN, lengthData);
}//setKeepAliveCacheLoadAddr


void PD_PatSeqHwAccess::
setKeepAliveEnable(Core::Register &reg, bool enable) const
{
    // write to hw
    reg.write(VGEN_CSR, (enable ? VGEN_CSR_EN_KAP : 0) | VGEN_CSR_EN_KAP_WE);
}


void PD_PatSeqHwAccess::setJumpTableCacheLoadAddr(Core::Register &reg, const unsigned int &addrBuffer) const
{ // SEQ_GOTO_PTR, SEQ_GOTO_PTR_P

    Cosmos::ConstArrayOfInt data((int*) &addrBuffer, MAX_JMP_TABLE_SIZE, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            // write to hw
            reg.write(SEQ_GOTO_PTR_P, 0);
            reg.dmaWrite(SEQ_GOTO_PTR, data);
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
}//setJumpTableCacheLoadAddr


void PD_PatSeqHwAccess::setJSRI(Core::HWContext &hwc, unsigned int idx, unsigned int offset, bool isShort) const
{
    std::stringstream detail;
    bool err = false;
    if (idx > 0x3f) {
        detail << "Index is out of range";
        err = true;
    }
    if ((isShort && (offset > 0x7F)) || (!isShort && (offset > 0x7))) {
        if (isShort && (offset > 0x7F)) 
            detail << "Invalid combination of parameters: jump subroutine is short and offset is greater than 127";
        else if (!isShort && (offset > 0x7))
            detail << "Invalid combination of parameters: jump subroutine is not short and offset is greater than 7";
        err = true;
    }
    if (err)
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatSeqHwAccess::setJSRI() invalid parameters", detail.str())   ;

    unsigned int jsriVal = isShort ? SEQ_JSRI_SHORT : 0;
    jsriVal |= ((offset << SEQ_JSRI_OFFS_OFFSET) & SEQ_JSRI_OFFS);
    jsriVal |= ((idx << SEQ_JSRI_INDX_OFFSET) & SEQ_JSRI_INDX);

    // write to hw
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
        reg.setResource(rtr.getFirstResourceItem());
        reg.write(SEQ_JSRI, jsriVal);
    }
}


// Get sequencer flag state.  Throws exception if flagNum > 7.
bool PD_PatSeqHwAccess::getSeqFlag(Core::HWContext &hwc, unsigned int flagNum) const
{// SEQ_STAT_FLG
#if PARAM_CHECK 
    if (flagNum > maxFlagNum) {
        std::stringstream detail;
        detail << "flagNum > " << maxFlagNum;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatSeqHwAccess::getSeqFlag() invalid parameters", detail.str());
    }
#endif
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return false;
    reg.setResource(ritem);
    return ((reg.read(SEQ_STAT_FLG) & (1 << flagNum)) != 0);
}//getSeqFlag


void PD_PatSeqHwAccess::setFccControl(Core::Register &reg, unsigned int flag, bool sof_state, unsigned int soc_count, unsigned int if_count) const
{
    // Since TRIG_ON_COUNT doesn't used by sw, i am going to disable it too
    // Since we are going to overide, no need to read-write-modify
    // write to hw
    unsigned int csrVal = 0;
    if (flag) {
        if (flag & 0x1) {
            csrVal |= ((sof_state == true) ? FCC_CSR_ST_FL : 0) | FCC_CSR_ST_WE;
        }
        if (flag & 0x2) {
            if (soc_count > 0)
                reg.write(FCC_SOC, soc_count);
            csrVal |= ((soc_count > 0) ? FCC_CSR_ST_ON_CNT : 0) | FCC_CSR_ST_WE;
        }
        if (flag & 0x4) {
            if (if_count > 0)
                reg.write(FCC_IFC, if_count);
            csrVal |= ((if_count > 0) ? FCC_CSR_IF_ON_CNT : 0) | FCC_CSR_IF_WE;
        }
    }
    reg.write(FCC_CSR, csrVal);
}

// Returns total number of user cycles executed. A pattern TC_OFF / TC_ON pair will affect this count.
unsigned int PD_PatSeqHwAccess::getTotalCycleCount(LTXC::Core::HWContext &hwc) const  // FCC_TSTCB
{
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    return reg.read(FCC_TSTCB); 
}


// Returns current sequencer instruction pointer
unsigned int PD_PatSeqHwAccess::getCurrentInstructionPointer(LTXC::Core::HWContext &hwc) const  // PVP_IPTR
{
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    return reg.read(PVP_IPTR);
}

// Returns pin fail count for resources in the given Register.  If multiple resources (pins) are
// specified in the Register resources, a broadcast read will be performed, where the read of
// multiple resources are OR-ed together.  Only pins on a single sequencer can be OR-ed together
// in this manner.
unsigned int PD_PatSeqHwAccess::getPinFailCount(Core::HWContext &hwc) const
{ // PFC_FAIL
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    return reg.read(PFC_FAIL_CNTA); 
}//getPinFailCount

// Returns per-pin fail bits, one bit per pin.
unsigned int PD_PatSeqHwAccess::getPinFailFlags(Core::HWContext &hwc) const
{
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;
    reg.setResource(ritem);
    return reg.read(PFC_FAIL); 
}

// ---------------------------------------------------------------------------------------------
//                                    Pattern Memory Access Functions
// ---------------------------------------------------------------------------------------------

PD_PatMemHwAccess::PD_PatMemHwAccess()
{
    if (firstTime) {
        firstTime = false;
        debugPrint = (getenv("PD_DumpHwAccess") != NULL);
        useDirectDma = (getenv("PD_UseDirectDma") != NULL);
    }
}

void PD_PatMemHwAccess::completeLoadStreamToPatMemory(Core::Register &reg) const
{
    bool isSim = Core::TesterBus::TesterItf::isSimMode();
    time_t startTime = time(NULL);
    int const usVldBusyTimeout(2000000); // 2s

    if (isSim) return;
    flushVLDRegister(reg);

    Core::HwStatus::ItemPtr vldStatus(reg.getStatusItem("VLD_BUSY")); 
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    tag->append(Core::HwStatus::Event(vldStatus, Core::HwStatus::IsClear), usVldBusyTimeout);
    reg.waitForTag(tag);

    // check to see if there was a timeout.
    if (reg.getStatusItem("VLD_BUSY")->isSet()) {
          unsigned int exptCnt = reg.read(VLD_CNT_EXP);
          unsigned int actCnt = reg.read(VLD_CNT_ACT);
          unsigned int compCrc = reg.read(VLD_FINAL_CRC32);
          flushVLDRegister(reg);
          std::stringstream detail;
          detail << "Timeout during transmission detected on " << reg.getRegisterBusName() /* << " -- end status :" << std::showbase << std::hex << status */
              << " Expected count " << exptCnt << " Actual count " << actCnt << " Computed CRC " << std::showbase << std::hex << compCrc;
          COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::completeLoadStreamToPatMemory() failed", detail.str());
    }

    // check for badly formed packet or CRC error on transmission
    if (reg.getStatusItem("VLD_CRC")->isSet() || reg.getStatusItem("VLD_CNT")->isSet() || reg.getStatusItem("VLD_CACHE")->isSet()) {
        unsigned int exptCnt = reg.read(VLD_CNT_EXP);
        unsigned int actCnt = reg.read(VLD_CNT_ACT);
        unsigned int compCrc = reg.read(VLD_FINAL_CRC32);
        std::stringstream detail;
        detail << "Badly formed VLD packet or CRC error during transmission detected on " << reg.getRegisterBusName()
                << " Expected count " << exptCnt << " Actual count " << actCnt << " Computed CRC " << std::showbase << std::hex << compCrc;
        COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::completeLoadStreamToPatMemory() failed", detail.str());
    }
}

// Load stream data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma is true.
// Throws exception if the buffer packet format is bad or the transfer encounters a CRC error.
// The expected number of words to transfer and the expected CRC are encoded in the buffer packet.
// There are multiple legal stream packet formats, depending on the type of data to be transferred.
// See the hardware spec for legal packet format encoding.
void PD_PatMemHwAccess::loadStreamToPatMemory(Core::Register &reg, const unsigned int &buffer, unsigned int numWrds, bool useDma) const
{
    int debug = 0;
    int debug2 = 0;
    if ( useDma ) {
#if DEBUG_ENABLE
        if ( debug ) {
            std::cout << " " << std::endl;

            const unsigned int *dataPtr = &buffer;
            for ( int i = 0; i < numWrds; i++, dataPtr++ ) {
                //reg.write(DCMP_DAT, *dataPtr);   // Big Endian writes
                unsigned int temp = *dataPtr;
                if ( debug2 )
                    std::cout << "HW write Big Endian word = 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') <<  temp << std::endl;
            }
        }
#endif

        // big endian writes
        Cosmos::ConstArrayOfInt data((int*) &buffer, numWrds, false);
        reg.dmaWrite(VLD_STREAM, data);
    }
#if DISABLE_DMA
    else {
        for (int i = 0; i < numWrds; i++) {
            reg.write(VLD_STREAM, (&buffer)[i]);
        }
    }
#endif
}

void PD_PatMemHwAccess::setSigIDRegister(Core::Register &reg, int data_ratio, unsigned int sigId) const
{
    // data_ratio = 2 then mode = 0  (already DDR)
    // data_ratio = 1 then mode = 1  (SDR mode each vector bit is repeated 2 times)
#if PARAM_CHECK 
    if (sigId > SIG_ID_ID) {
        std::stringstream detail;
        detail << "siglId > " << SIG_ID_ID;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatMemHwAccess::setSigIDRegister() invalid parameters", detail.str());
    }
    if (data_ratio < 1 || data_ratio > 2)  {
        std::stringstream detail;
        detail << "data ratio not 1 or 2";
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatMemHwAccess::setSigIDRegister() invalid parameters", detail.str());
    }
#endif
    unsigned int sig_word = sigId & SIG_ID_ID;
    sig_word = SIG_ID_EN_WE | SIG_ID_EN | SIG_ID_ID_WE | sig_word;
    reg.write(SIG_ID, sig_word);  // loads the PIXEL_SIG_ID
    reg.write(VLD_SIGNAL_ID, ((VLD_SIGNAL_ID_EN_WE | VLD_SIGNAL_ID_EN) | (VLD_SIGNAL_ID_NUM_WE | (sigId & VLD_SIGNAL_ID_NUM))));  // loads the PIXEL_SIGID
}


void PD_PatMemHwAccess::disableSigIDRegister(Core::Register &reg) const
{
    reg.write(SIG_ID, SIG_ID_EN_WE);
    reg.write(VLD_SIGNAL_ID, VLD_SIGNAL_ID_EN_WE | VLD_SIGNAL_ID_EN_RESET);
}


// Flush the pipline and return the decompression state machine back to the idle
// state when done loading compressed data.
void PD_PatMemHwAccess::flushDCMPRegister(LTXC::Core::Register &reg) const
{
    // writing a 1 causes the pipeline to be flushed and returns the decompression state
    // machine back to the idle state.
    reg.write(DCMP_CSR, (DCMP_CSR_FLUSH_PIPE_WE | DCMP_CSR_FLUSH_PIPE));
}

// Reset the VLD_CSR
void PD_PatMemHwAccess::resetVLDRegister(LTXC::Core::Register &reg) const
{
    // reset

    unsigned int reset = 0x03;
    reg.write(VLD_CSR, reset);
}

// Reset the DCMP_CSR
void PD_PatMemHwAccess::resetDCMPRegister(LTXC::Core::Register &reg) const
{
    reg.write(DCMP_CSR, (DCMP_CSR_RST_WE | DCMP_CSR_RST));
}

// Throws exception if the buffer packet format is bad or the transfer encounters a CRC error.
// The expected number of words to transfer and the expected CRC are encoded in the buffer packet.
// This is called at the completion of compressed vector memory loading.
// Only need to check the decompression transaction complete for the last pin on the segment.
void PD_PatMemHwAccess::waitLoadCompressedStreamToPatMemory(LTXC::Core::Register &reg) const
{
    int debug = 0;
    int debug2 = 0;

    bool isSim = Core::TesterBus::TesterItf::isSimMode();
    time_t startTime = time(NULL);
    int const usVldBusyTimeout(2000000); // 2s
    if (isSim) return;

    unsigned int status = reg.read(DCMP_CSR);
    while ( status & DCMP_CSR_BUSY ) {
       if ( time(NULL) - startTime > 2 ) {
           // timeout
           std::stringstream detail;
           detail << "Badly formed compressed packet or CRC error during transmission detected on " << reg.getRegisterBusName() << " -- end status :" << std::showbase << std::hex << status
                  << "(Errors: "
                  << (status & DCMP_CSR_INST_ERR ? " INST_ERR" : "")
                  << (status & DCMP_CSR_FRM_ERR ? " FRM_ERR" : "")
                  << (status & DCMP_CSR_CRC32_ERR ? " CRC32_ERR" : "")
                  << (status & DCMP_CSR_CRC8_ERR ? " CRC8_ERR" : "")
                  << (status & DCMP_CSR_VMIF_FIFO_FULL ? " VMIF_FIFO_FULL" : "")
                  << ")";
           std::cout << detail.str() << std::endl;
           resetDCMPRegister(reg);
           resetVLDRegister(reg);
           COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::waitLoadCompressedStreamToPatMemory() failed", detail.str());
       }
       status = reg.read(DCMP_CSR);
    }
 
    if (status & (DCMP_CSR_INST_ERR | DCMP_CSR_FRM_ERR |  DCMP_CSR_CRC32_ERR | DCMP_CSR_CRC8_ERR)) {
        std::stringstream detail;
        detail << "Badly formed compressed packet or CRC error during transmission detected on " << reg.getRegisterBusName() << " -- end status :" << std::showbase << std::hex << status
               << "(Errors: "
               << (status & DCMP_CSR_INST_ERR ? " INST_ERR" : "")
               << (status & DCMP_CSR_FRM_ERR ? " FRM_ERR" : "")
               << (status & DCMP_CSR_CRC32_ERR ? " CRC32_ERR" : "")
               << (status & DCMP_CSR_CRC8_ERR ? " CRC8_ERR" : "")
               << (status & DCMP_CSR_VMIF_FIFO_FULL ? " VMIF_FIFO_FULL" : "")
               << ")";
        std::cout << detail.str() << std::endl;
        resetDCMPRegister(reg);
        resetVLDRegister(reg);
        COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::waitLoadCompressedStreamToPatMemory() failed", detail.str());
    }
 
    flushVLDRegister(reg);
    Core::HwStatus::ItemPtr vldStatus(reg.getStatusItem("VLD_BUSY"));
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    tag->append(Core::HwStatus::Event(vldStatus, Core::HwStatus::IsClear), usVldBusyTimeout);
    reg.waitForTag(tag);

    // check to see if there was a timeout.
    if (reg.getStatusItem("VLD_BUSY")->isSet()) {
        // timeout
        unsigned int exptCnt = reg.read(VLD_CNT_EXP);
        unsigned int actCnt = reg.read(VLD_CNT_ACT);
        unsigned int compCrc = reg.read(VLD_FINAL_CRC32);
        flushVLDRegister(reg);
        std::stringstream detail;
        detail << "Timeout during transmission detected on " << reg.getRegisterBusName() << " -- end status :" << std::showbase << std::hex << status
               << " Expected count " << exptCnt << " Actual count " << actCnt << " Computed CRC " << compCrc;
        COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::waitLoadCompressedStreamToPatMemory() failed", detail.str());
    }

    // check for badly formed packet or CRC error on transmission
    if (reg.getStatusItem("VLD_CRC")->isSet() || reg.getStatusItem("VLD_CNT")->isSet() || reg.getStatusItem("VLD_CACHE")->isSet()) {
        unsigned int exptCnt = reg.read(VLD_CNT_EXP);
        unsigned int actCnt = reg.read(VLD_CNT_ACT);
        unsigned int compCrc = reg.read(VLD_FINAL_CRC32);
        std::stringstream detail;
        detail << "Badly formed VLD packet or CRC error during transmission detected on " << reg.getRegisterBusName() << " -- end status :" << std::showbase << std::hex << status
                << " Expected count " << exptCnt << " Actual count " << actCnt << " Computed CRC " << compCrc;
        COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::waitLoadCompressedStreamToPatMemory() failed", detail.str());
    }
    // check for bad state machine state
    if (reg.getStatusItem("VLD_SM")->isSet()) {
        std::stringstream detail;
        detail << "Invalid value of the vector-load state machine detected on " << reg.getRegisterBusName() << " -- end status :" << std::showbase << std::hex << status
               << ", Expected state " << 0 << ", Actual state " << ((status & VLD_CSR_VLD_SM) >> VLD_CSR_VLD_SM_OFFSET);
        COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::waitLoadCompressedStreamToPatMemory() failed", detail.str());
    }
}


// Load compressed data contained in buffer to the decompression data register.
void PD_PatMemHwAccess::loadCompressedStreamToPatMemory(const Core::Resource & segRsrc, 
                                                        unsigned int startAddr,
                                                        const std::vector<std::vector<unsigned int> > & vBuf, 
                                                        const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
                                                        const std::vector<bool>& signalsToLoad,
                                                        int signalCount, 
                                                        int currentBlock, 
                                                        bool dmaUsed, 
                                                        const std::vector<int> & pgidToSigIdLookup) const
{
    int debug = 0;
    int debug2 = 0;

    if ( dmaUsed ) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        Core::DmaAccessBuffer dmabuff(reg);

        Core::Register &myReg(useDirectDma ? reg : dmabuff);

        int pinsLoaded = 0;
        Core::Resource allSegRsrc(segRsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // all resources of current segment
        myReg.setResource(segRsrc);
        myReg.write(VLD_PTR, startAddr & VLD_PTR_ADR);

        for (int sigIdx = 0; sigIdx < signalCount; sigIdx++ ) {
            int pgidIndex = sigIdx;
            bool toLoad = false;
            int chanOffset = 0;
            toLoad = signalsToLoad[pgidIndex]; // the idx in this array is parallel pin index

            if(toLoad) {
                pinsLoaded++;
                // total (number of bytes returned)/4 gives us 32 bit words + 1 32 bit word of header.
                // if numBytes is not divisable by 4 then we need an additional 32 bit word to account
                // for.
                // data is arranged in 32-bit big endian format sending to VLD_STREAM
                unsigned int packetSize = ((blockCompressedSize[pgidIndex][currentBlock] % 4) == 0) ? ((blockCompressedSize[pgidIndex][currentBlock]/4) + 1) : ((blockCompressedSize[pgidIndex][currentBlock]/4) + 2);
                const unsigned int *buf = &vBuf[pgidIndex][0];
#if DEBUG_ENABLE
                if ( debug ) {
                    std::cout << " " << std::endl;

                    const unsigned int *dataPtr = buf;
                    for ( int i = 0; i < packetSize; i++, dataPtr++ ) {
                        //myReg.write(DCMP_DAT, *dataPtr);   // Big Endian writes
                        unsigned int temp = *dataPtr;
                        if ( debug2 )
                            std::cout << "HW write Big Endian word [" << sigIdx << "][" << i << "] = 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') <<  temp << std::endl;
                    }
                }
#endif
                // big endian writes
                Cosmos::ConstArrayOfInt data((int*)buf, packetSize, false);
                myReg.postDmaWrite(DCMP_DAT, data);
            }
        }
        myReg.write(DCMP_CSR, (DCMP_CSR_FLUSH_PIPE_WE | DCMP_CSR_FLUSH_PIPE));
        if (useDirectDma == false) {
            dmabuff.doDma();
            dmabuff.clear();
        }
        if (debugPrint) std::cout << "Loading startAddr: " << startAddr << ", Uid: " << segRsrc.getFirstResourceItem().getRegisterBus().getUid() << ", pinsLoaded: " << pinsLoaded << std::endl;
    }
}

// Load pattern DRAM data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma
// is true.  The bufSize is the size of the buffer data as number of 32-bit words.
void PD_PatMemHwAccess::loadBufferToPatMemory(Core::HWContext& hwc, const unsigned int &buffer,
                        unsigned int bufSize, unsigned int vecAddr, bool useDma) const
{
    if (vecAddr > DDRDAT_P_ADR) {
        std::stringstream detail;
        detail << "vecAddr > " << DDRDAT_P_ADR;

 
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatMemHwAccess::loadBufferToPatMemory() invalid parameters", detail.str());
    }
    // write to hw
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        if (useDma) {
            Cosmos::ConstArrayOfInt data((int*) &buffer, bufSize, false);
            
            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(DDRDAT_P, (vecAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
                    reg.dmaWrite(DDRDAT, data);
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

#if ENABLE_DMA
        else {
            const unsigned int *dataPtr = &buffer;
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(DDRDAT_P, (vecAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
            for (int i = 0; i < bufSize; i++, dataPtr++) {
                reg.write(DDRDAT, *dataPtr);  // DDRDAT auto increment
            }
        }
#endif
    }
}//loadBufferToPatMemory


// Get DRAM Opcode Address given a vector address
unsigned int PD_PatMemHwAccess::getDramOperAddr(unsigned int vecAddr) const
{
    unsigned int numVecChunk = PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE; 
    unsigned int numWordChunk = PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE;
    unsigned int dramAddr = (vecAddr / numVecChunk) * numWordChunk;
    return dramAddr;
}

// Set opcode/operand fields at a given vector address.
// Throws exception if the vecAddr, opcode, or operand are too big.
void PD_PatMemHwAccess::setOpcodeOperand(Core::Register &reg, unsigned int startAddr, unsigned int vecAddr, unsigned int opcode, unsigned int operand) const
{
    unsigned dramAddr = getDramOperAddr(startAddr+vecAddr) & DDRDAT_P_ADR;
#if PARAM_CHECK
    if ( dramAddr > DDRDAT_P_ADR || opcode > opcodeMsk || operand > operandMsk ) {
        std::stringstream detail;
        detail << "vecAddr > " << DDRDAT_P_ADR << " or opcode > " << opcodeMsk << " or operand > " << operandMsk;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatMemHwAccess::setOpcodeOperand() invalid parameters", detail.str());
    }
#endif
    reg.write(DDRDAT_P, (dramAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);// set read address

    // read 8 vector data as a chunk
    std::vector<unsigned int > buffer;
    for ( unsigned int i = 0; i < PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE; i++ )
    {
        unsigned int data = reg.read(DDRDAT);
        buffer.push_back(data);
    }

    // write 8 vector data chunk
    unsigned int instIdx = (unsigned int)(((vecAddr % PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE) * 2) + PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_DATA_SIZE_PER_CH_SLICE);
    //unsigned int opc_0_31 = buffer[instIdx] & 0xFFFFFFFF;
    unsigned int opc_32_63 = buffer[instIdx + 1] & 0xFFFFFFFF;

    unsigned int opcodeRB = (opc_32_63 >> opcodeShft) & opcodeMsk;
    unsigned int operandRB = opc_32_63 & operandMsk;

    if ( (opcodeRB == opcode) && (operandRB == operand) )
        return;
    else {
        unsigned int bufIdx = instIdx + 1;
        buffer[bufIdx] = ((opcode & opcodeMsk) << opcodeShft) | (operand & operandMsk) | (buffer[bufIdx] & (~0x1FFFFFF));
    }

    reg.write(DDRDAT_P, (dramAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);// set read address
    for ( unsigned int i = 0; i < PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE; i++ ) {
        reg.write(DDRDAT, buffer[i]);
    }
} //setOpcodeOperand

// Get opcode/operand fields at a given vector address.  Throws exception if the vecAddr is too big.
// Provided if necessary (probably not).
void PD_PatMemHwAccess::getOpcodeOperand(Core::Register &reg, unsigned int vecAddr, unsigned int * opcode, unsigned int * operand) const
{
    unsigned int dramAddr = getDramOperAddr(vecAddr) & DDRDAT_P_ADR;
#if PARAM_CHECK
    if ( dramAddr > DDRDAT_P_ADR ) {
        std::stringstream detail;
        detail << "vecAddr > " << DDRDAT_P_ADR;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatMemHwAccess::getOpcodeOperand() invalid parameters", detail.str());
    }
#endif

#if 0
    std::cout << "PD getOpcodeOperand  DDRDAT_P = 0x"
            << std::noshowbase << std::hex << std::setw(8) << std::setfill('0')
            << (dramAddr & DDRDAT_P_ADR) << std::endl;
#endif

    // read 8 vector data as a chunk
    std::vector<unsigned int > buffer;
    unsigned int chunkWordSize = PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE;
    // read 8 vector data chunk

    unsigned int *vmemData = (unsigned int *)malloc(chunkWordSize * sizeof(unsigned int));
    if ( vmemData == NULL ) {
        COSMOS_USER_THROW(Cosmos::RuntimeError, "PD_PatMemHwAccess::getOpcodeOperand() malloc failed", "");
        return;
    }
    VALGRIND_MAKE_MEM_DEFINED(vmemData, chunkWordSize*sizeof(unsigned int)); 

    ArrayOfInt dmaBuffer((int *)vmemData, chunkWordSize, false);

    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.write(DDRDAT_P, (dramAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);// set read address
            reg.dmaRead(DDRDAT, dmaBuffer);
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

    for ( unsigned int i = 0; i < chunkWordSize; i++ ) {
        buffer.push_back(vmemData[i]);
    }

    unsigned int vecsPerChunk = PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;
#if 0
    for ( unsigned int i = 0; i < vecsPerChunk; i++ ) {
        for ( unsigned int j = 0; j < 8; j++  )
            std::cout << " 0x"
                      << std::noshowbase << std::hex << std::setw(8) << std::setfill('0')
                      << (buffer[i*8+j] & 0xFFFFFFFF);
        std::cout << std::endl;
    }
#endif

    free(vmemData);

    unsigned int opcChunkOffset = PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_DATA_SIZE_PER_CH_SLICE;
    unsigned int instIdx = (unsigned int)(((vecAddr % vecsPerChunk) * 2) + opcChunkOffset);
    unsigned int opc_32_63 = buffer[instIdx + 1] & 0xFFFFFFFF;

    *opcode = (opc_32_63 >> opcodeShft) & opcodeMsk;
    *operand = opc_32_63 & operandMsk;

}//getOpcodeOperand

// Flush the pipline and return the vector load stream state machine back to the idle
// state when done loading compressed data.
void PD_PatMemHwAccess::flushVLDRegister(LTXC::Core::Register &reg) const
{
    // writing a 1 causes the pipeline to be flushed and returns the vector load state
    // machine back to the idle state.

    reg.write(VLD_CSR, VLD_CSR_FLUSH_PIPELN);
    reg.write(VLC_CSR, VLC_CSR_FLUSH); 
}


void PD_PatMemHwAccess::
setModeRegister(Core::Register &reg, unsigned int mode) const
{
    // mode = 0 means parallel vector mode
    // mode = 1 means scan mode
#if PARAM_CHECK
    if (mode > 1) {
        std::stringstream detail;
        detail << "mode > " << 1;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "GP_PatMemHwAccess::setModeRegister() invalid parameters", detail.str());
    }
#endif
    reg.write(DCMP_CSR, (DCMP_CSR_MODE_WE | mode));  // loads the DCMP_CSR register
}

void PD_PatMemHwAccess::setDmaDCMPRegister(LTXC::Core::Register &reg) const
{
    // set DCMP_CSR using big endian writes
    unsigned int status = reg.read(DCMP_CSR);
    status |= (DCMP_CSR_LITE_WE | DCMP_CSR_LITE);
    reg.write(DCMP_CSR, status);
    reg.write(DCMP_CSR, (DCMP_CSR_RST_WE | DCMP_CSR_RST));
}

void PD_PatMemHwAccess::setVecAddr(Core::Register &reg, unsigned int vecAddr) const
{
    reg.write(VLD_PTR, vecAddr & VLD_PTR_ADR);
}



// ---------------------------------------------------------------------------------------------
//                                 Data Capture Access Functions
// ---------------------------------------------------------------------------------------------

// Reset the capture store engine (clear all related registers)
void PD_PatCaptHwAccess::resetCaptStoreEngine(Core::HWContext &hwc) const
{
    // Write to hw
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CGEN_CSR, CGEN_CSR_SOFT_RST);
        reg.write(CLC_CSR, CLC_CSR_CLC_RST);
    }
}//setCaptStoreEngine


// Set current capture address in capture memory
void PD_PatCaptHwAccess::setCurrentCaptAddress(Core::HWContext &hwc, unsigned int addr) const
{   // CSC_PTR
#if PARAM_CHECK
    if (addr > CSC_PTR_ADR)
    {
        std::stringstream detail;
        detail << "addr 0x" <<std::hex << addr << " > 0x" << CSC_PTR_ADR << std::dec;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatCaptHwAccess::setCaptStartAddress() invalid parameters", detail.str());
    }
#endif
    // Write to hw
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CSC_PTR, addr & CSC_PTR_ADR);
    }
}//setCaptStartAddress


// Get current capture address CSC_PTR
unsigned int PD_PatCaptHwAccess::getCurrentCaptAddress(Core::HWContext &hwc) const
{
    // Only return the result of the first segment in the list
    Core::Register &reg(hwc.getRegister());
    Core::SegmentRsrcIter rtr(hwc.getResource());
    if (!rtr.atEnd()) {
        reg.setResource(rtr.getFirstResourceItem());
        unsigned int addr =0;
        addr = (reg.read(CSC_PTR) & CSC_PTR_ADR);
        return addr;
    }
    return 0;
}

// Setup memory for waveform capture
void PD_PatCaptHwAccess::setupWFCaptureControl(LTXC::Core::HWContext &hwc ) const
{ 
    unsigned int csr_val = ( PD_CAPT_WAVEFORM | CGEN_CSR_SRC_MODE_WE );
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
                                             // CGEN_CSR, CLC_CSR
        reg.write( CGEN_CSR, csr_val );
        reg.write( CLC_CSR, CLC_CSR_MODE_WE );  // MODE = 0 - raw parllel data 64 bit word hydrant

    }
} // setupWFCaptureControl

// Set number of cycles to delay from burst start before capturing.  Uses the hardware TRIGGER
// cycle count, but not the hardware ARM feature.  ARM is always disabled and TRIGGER is always
// enabled if this feature is used.
void PD_PatCaptHwAccess::setCaptStartCycle(Core::HWContext &hwc, unsigned int cycleCount, PDCaptureMode mode) const
{   // CGEN_TRIG_CNT, CGEN_INPUT_FILT_CSR (TRIG_MD), CGEN_CSR (MODE)
    unsigned int filtData = ((cycleCount > 0 ? 4 : 1) << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET) | (1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET) | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
    unsigned int csr_val =  (mode | CGEN_CSR_SRC_MODE_WE);
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CGEN_CSR, csr_val);
        reg.write(CGEN_TRIG_CNT, cycleCount);
        reg.write(CGEN_INPUT_FILT_CSR, filtData);
    }
}//setCaptStartCycle

// Set ARM vector address, and is only used in ARM-on-Vector mode
void PD_PatCaptHwAccess::setArmStartAddress(Core::HWContext &hwc, unsigned int startAddress) const
{
    // CGEN_ARM_ADR, CGEN_INPUT_FILT_CSR (ARM_MD = 2 ARM on vector )
    unsigned int filtData = ( 2 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET) | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write( CGEN_ARM_ADR, startAddress );
        reg.write( CGEN_INPUT_FILT_CSR, filtData );
    }
}// setArmStartAddress

// Set proper trigger and arm mode in accordance with the trigger "start cycle"
// and arm "start address" parameters
void PD_PatCaptHwAccess::setTriggerAndArmMode(Core::HWContext &hwc, int startCycle,
                                              int startAddress ) const
{   // CGEN_INPUT_FILT_CSR (TRIG_MD, ARM_MD) CGEN_TRIG_CNT CGEN_ARM_ADR
    unsigned int filtData = CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
// CGEN_INPUT_FILT_CSR register - TRIG_MD    
    // 3: TRIGGER Delayed  (trigger after ARM - see CGEN_TRIG_CNT)
    // 2: ARM on Vector Address (see CGEN_ARM_ADR)
    if( startAddress >= 0 && startCycle >= 0 )
    {
        filtData |= ( 3 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET ) |  ( 2 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET );
    }
    // 4: TRIGGER Delayed, starting on TSTCB
    // 1: ARM Always
    else if( startAddress < 0 && startCycle >= 0 )
    {
        filtData |= ( 4 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET );
//               |  ( 1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET );
    }
    // 2: TRIGGER Immediate (trigger on ARM)
    // 2: ARM on Vector Address (see CGEN_ARM_ADR)
    else if( startAddress >= 0 && startCycle < 0 )
    {
        filtData |= ( 2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET ) |  ( 2 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET );
    }
    // 1: TRIGGER Always (ARM not required)
    // 1: ARM Always
    else
    {
        filtData |= ( 1 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET ) |  ( 1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET );
    }
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());

        if( startCycle >= 0 )
            reg.write( CGEN_TRIG_CNT, startCycle );
        if( startAddress >= 0 )
            reg.write( CGEN_ARM_ADR, startAddress );
        reg.write( CGEN_INPUT_FILT_CSR, filtData );
    }
}//setTriggerAndArmMode


// Set maximum number of cycles to capture.  Throw exception if count is invalid
void PD_PatCaptHwAccess::setCaptMaxSampleCount(Core::HWContext &hwc, unsigned int count) const
{   // CGEN_LEN, CGEN_INPUT_FILT_CSR (STR_MD)
#if PARAM_CHECK
    if (count > CGEN_LEN_VAL)
    {
        std::stringstream detail;
        detail << "count > " << CGEN_LEN_VAL;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatCaptHwAccess::setCaptMaxSampleCount() invalid parameters", detail.str());
    }
#endif
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CGEN_LEN, count & CGEN_LEN_VAL);
    }
}//setCaptMaxSampleCount

// Set trigger mode. Useful when we need restore previously saved values
void PD_PatCaptHwAccess::setCaptTriggerMode(LTXC::Core::HWContext &hwc, unsigned int mode) const
{// CGEN_INPUT_FILT_CSR (TRIG_MD)
    // WE bits require read-modify-write
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());
    mode = (mode << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET ) & CGEN_INPUT_FILT_CSR_TRIG_MD;
    unsigned int data = reg.read(CGEN_INPUT_FILT_CSR) & (~CGEN_INPUT_FILT_CSR_TRIG_MD);
    data |= mode | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CGEN_INPUT_FILT_CSR, data);
    }
}//setCaptTriggerMode

// Set Arm mode. Useful when we need restore previously saved values
void PD_PatCaptHwAccess::setCaptArmMode(LTXC::Core::HWContext &hwc, unsigned int mode) const
{// CGEN_INPUT_FILT_CSR (ARM_MD)
    // WE bits require read-modify-write
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());
    mode = (mode << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET ) & CGEN_INPUT_FILT_CSR_ARM_MD;
    unsigned int data = reg.read(CGEN_INPUT_FILT_CSR) & (~CGEN_INPUT_FILT_CSR_ARM_MD);
    data |= mode | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CGEN_INPUT_FILT_CSR, data);
    }
}//setCaptArmMode


void PD_PatCaptHwAccess::setDCQualifyMode(Core::HWContext &hwc, unsigned int mode) const
{
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CGEN_INPUT_FILT_CSR, mode);
    }
}//setDCQualifyMode


// Get Arm start address
int PD_PatCaptHwAccess::getArmStartAddress(Core::HWContext &hwc) const
{// CGEN_ARM_ADR
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    int startAddr = 0;
    startAddr = reg.read(CGEN_ARM_ADR);
    return startAddr;
}//getArmStartAddress

// Get number of cycles to delay from burst start before capturing
int PD_PatCaptHwAccess::getCaptStartCycle(Core::HWContext &hwc) const
{// CGEN_TRIG_CNT
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    int startCycle = 0;
    startCycle = (reg.read(CGEN_TRIG_CNT) & CGEN_TRIG_CNT_VAL);
    return startCycle;
}//getCaptStartCycle

// Get maximum number of cycles to capture
int PD_PatCaptHwAccess::getCaptMaxSampleCount(Core::HWContext &hwc) const
{// CGEN_LEN
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    int sampleCount = 0;
    sampleCount = (reg.read(CGEN_LEN) & CGEN_LEN_VAL);
    return sampleCount;
}//getCaptMaxSampleCount

// Get Data Capture Qual mode
int PD_PatCaptHwAccess::getDCQualMode(Core::HWContext &hwc) const
{// CGEN_INPUT_FILT_CSR - DC_QUAL_MD
    // PD3x has only one mode
    int qualMode = 0;
    return qualMode;
}//getDCQualMode

// Get Trig mode
int PD_PatCaptHwAccess::getCaptTrigMode(Core::HWContext &hwc) const
{// CGEN_INPUT_FILT_CSR - TRIG_MD
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    int trigMode = 0;
    trigMode = (reg.read(CGEN_INPUT_FILT_CSR) & CGEN_INPUT_FILT_CSR_TRIG_MD ) >> CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET;
    return trigMode;
}//getCaptTrigMode

// Get ARM mode
int PD_PatCaptHwAccess::getCaptArmMode(Core::HWContext &hwc) const
{// CGEN_INPUT_FILT_CSR - ARM_MD
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    int armMode = 0;
    armMode = (reg.read(CGEN_INPUT_FILT_CSR) & CGEN_INPUT_FILT_CSR_ARM_MD ) >> CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET;
    return armMode;
}//getCaptArmMode

// Set starting address in capture load cache (CLC)
void PD_PatCaptHwAccess::setCLCStartAddress(Core::HWContext &hwc, unsigned int addr) const
{   // CLC_DAT_P
#if PARAM_CHECK
    if (addr > CLC_DAT_P_ADR)
    {
        std::stringstream detail;
        detail << "addr > " << CLC_DAT_P_ADR;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatCaptHwAccess::setCLCStartAddress() invalid parameters", detail.str());
    }
#endif
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write( CLC_DAT_P, addr & CLC_DAT_P_ADR);
    }
}//setCLCStartAddress

// Get the capture load pointer. This will tell how many 32 bit words are
// currently captured in CLC
unsigned int PD_PatCaptHwAccess::getCaptureDataPtr(Core::HWContext &hwc) const
{  // CSC_PTR
    unsigned int addr = 0;
    if( simCaptData )
        return simCaptData->size();
    else {
        // Get will only has one segment resource in the context; Caller will be responsible for filling this info
        Core::Register &reg(hwc.getRegister());
        const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
        if (ritem.getMask().empty()) return 0;  
        reg.setResource(ritem);

        addr = (reg.read(CSC_PTR) & CSC_PTR_ADR);
        if (Core::TesterBus::TesterItf::isSimMode()) {
          addr = getCaptMaxSampleCount(hwc);
          if (addr > CSC_PTR_ADR)
            addr = CSC_PTR_ADR;
        }
    }
    return addr;
}//getCaptureDataPtr

// Special function to allow registering a set of returned capture data in a simulation EUT context only
void PD_PatCaptHwAccess::setSimCaptData(std::vector<unsigned int> *data)
{
    simCaptData = data;
}// setSimCaptData

// Retrieve numCycles (records) of capture data beginning from capture ram startAddr.
// Uses DMA if useDma is true.
//
// The caller is responsible for not requesting data beyond the valid captured data.
// Returns data in a user-supplied buffer which must be properly sized to hold all
// the returned data.  The bufSize (as number of 32-bit words) parameter allows this
// function to verify that a buffer overrun will not occur.  Each requested cycle
// returns from 3 to 7 words, as determined by the current setting of the WORDN field
// of the DCM_MAP_P register.  The default value for the WORDN field will return 5 words
// per cycle.  See hardware spec for decoding of returned data.
void PD_PatCaptHwAccess::getCaptureData(Core::HWContext &hwc, unsigned int startAddr,
                                        unsigned int dataSize, std::vector<unsigned int> &buffer, bool useDma) const
{ // CLC_CSR (MODE), CLC_DAT_P, CLC_DAT
#if PARAM_CHECK
    if (startAddr > CLC_DAT_P_ADR || startAddr + dataSize > CLC_DAT_P_ADR)
    {
        std::stringstream detail;
        detail << "startAddr > " << CLC_DAT_P_ADR << " or startAddr + dataSize > " << CLC_DAT_P_ADR;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatCaptHwAccess::getCaptureData() invalid parameters", detail.str());
    }
#endif
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());

    unsigned int nCurPosition = getCaptureDataPtr(hwc);

    buffer.resize( dataSize );
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return;  
    reg.setResource(ritem);

    if (simCaptData != NULL)
    {
        int simSize = simCaptData->size();
        if ( simSize < dataSize )
        {
            dataSize = simSize;
            buffer.resize( dataSize );
        }
        buffer.insert( buffer.begin(), simCaptData->begin(), simCaptData->begin() + dataSize );
    }
    else
    {
      typedef std::vector<unsigned int> StateList; // HACK
      StateList::value_type states[] = {0x0, 0x55555555, 0xAAAAAAAA}; // HACK
      int idx(0); // HACK
        reg.setResource(hwc.getResource().getFirstResourceItem());
        if (useDma)
        {
            Cosmos::ArrayOfInt data( (int *)buffer.data(), dataSize, false);

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.write(CLC_CSR, CLC_CSR_CLC_RST);// reset capture retrieval engine
                    setCLCStartAddress( hwc, startAddr );
                    reg.dmaRead(CLC_DAT, data);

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

            if (isSim) {
              for (StateList::iterator itr(buffer.begin()), iEnd(buffer.end()); itr !=iEnd; ++itr, ++idx)
                *itr = states[idx % 3]; //HACK
            }
        }
#if DISABLE_DMA
        else
        {
          reg.write(CLC_CSR, CLC_CSR_CLC_RST);// reset capture retrieval engine
          reg.write(CLC_CSR, CLC_CSR_AUTO_FETCH | CLC_CSR_AUTO_FLUSH | CLC_CSR_AUTO_WE);   // enable auto-fetch and auto flush of cache data
          setCLCStartAddress( hwc, startAddr );

          for (StateList::iterator itr(buffer.begin()), iEnd(buffer.end()); itr !=iEnd; ++itr, ++idx) {
            *itr = reg.read(CLC_DAT);
            if (isSim)
              *itr = states[idx % 3]; //HACK
          }

            reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW | CLC_CSR_AUTO_WE);
        }
#endif
    }
    // Restore current position of CLC_DAT_P
    setCLCStartAddress( hwc, nCurPosition );
}//getCaptureData

void PD_PatCaptHwAccess::getFailCaptureData(Core::HWContext &hwc,
                                        unsigned int startAddr,
                                        std::vector<unsigned int>& buffer, unsigned int bufSize) const
{ // CLC_CSR (MODE), CLC_DAT_P, CLC_DAT
    unsigned int nCurPosition = getCaptureDataPtr(hwc);
#if PARAM_CHECK
    if (startAddr > CLC_DAT_P_ADR || startAddr + bufSize > CLC_DAT_P_ADR)
    {
        std::stringstream detail;
        detail << "startAddr > " << CLC_DAT_P_ADR << " or startAddr + bufSize > " << CLC_DAT_P_ADR;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_PatCaptHwAccess::getCaptureData() invalid parameters", detail.str());
    }

#endif
    // Get will only has one segment resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return;  

    buffer.resize(bufSize);
    Cosmos::ArrayOfInt data( (int *)buffer.data(), bufSize, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(ritem);
            reg.write(CLC_CSR, CLC_CSR_CLC_RST);// reset capture retrieval engine
            setCLCStartAddress( hwc, startAddr );
            reg.write(CLC_CSR, CLC_CSR_MODE_WE | 0xC0);  // 0xc0 - mode 3 fail packets
            reg.dmaRead(CLC_DAT, data);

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

    // Restore current position of CLC_DAT_P
    setCLCStartAddress( hwc, nCurPosition );
}//getFailCaptureData


void PD_HistRamHwAccess::resetHistRamCapture(Core::Register &reg, bool captureAll, bool enableLog16) const
{
    // Set all enable bit for HIST_CSR reg
    unsigned int uData = 0;
    if (captureAll)
        uData =  HIST_CSR_MAX_FAIL_WE | HIST_CSR_TRIG_WE | HIST_CSR_ARM_WE | HIST_CSR_WRAP_WE | HIST_CSR_WRAP | HIST_CSR_ALL_WE | HIST_CSR_ALL;
    else 
        uData =  HIST_CSR_MAX_FAIL_WE | HIST_CSR_TRIG_WE | HIST_CSR_ARM_WE | HIST_CSR_WRAP_WE |                 HIST_CSR_ALL_WE;
    if (enableLog16) 
        uData |= HIST_CSR_MAX_FAIL;

    // write to hw
    reg.write( HIST_CSR, uData );
}


// Get the write address pointer in history ram: This will tell how many fails are
// currently captured in history ram
unsigned int PD_HistRamHwAccess::getHistRamWriteAddressPtr(Core::HWContext &hwc) const
{  // HIST_WADR
    // only return result from 1st segment in the list
    int retVal = 0;
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return 0;  
    reg.setResource(ritem);
    unsigned int hist_wadr_value = reg.read(HIST_WADR);
    if (hist_wadr_value & HIST_WADR_WRTN)
        retVal = (hist_wadr_value & HIST_WADR_ADR) + 1;
    return retVal;
}

// Get History Ram fail data information
void PD_HistRamHwAccess::getHistRamFailInfo(LTXC::Core::HWContext &hwc, unsigned int startAddr, int numEntries,
                                            std::vector<unsigned int> &vecAddr, std::vector<unsigned int> &vecCycle,
                                            std::vector<unsigned int> &vecBuffer) const
{
    const int failWordsPerCycle = 4; 
    // only return result from 1st segment in the list
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    if (ritem.getMask().empty()) return;  
    reg.setResource(ritem);
    getHistRamParVecAddr(reg, startAddr, vecAddr, numEntries);
    getHistRamTestCycleCounter(reg, startAddr, vecCycle, numEntries);
    getHistRamFailDat(reg, startAddr, vecBuffer, numEntries * failWordsPerCycle);
}

// Get HistoryRam final fail data hydrant pointer
void PD_HistRamHwAccess::getHistRamFailDat(Core::Register &reg, unsigned int startAddrPtr, 
                                          std::vector<unsigned int> &buffer, unsigned int bufSize) const
{   // HIST_FAILDAT_P
#if PARAM_CHECK
    if ( (startAddrPtr > HIST_FAILDAT_P_ADR) || (startAddrPtr + bufSize > HIST_FAILDAT_P_ADR))
    {
        std::stringstream detail;
        detail << "startAddrPtr > " << HIST_FAILDAT_P_ADR  << " or startAddrPtr + bufSize > " << HIST_FAILDAT_P_ADR;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_HistRamHwAccess::getHistRamFailDat() invalid parameters", detail.str());
    }
#endif

    buffer.resize(bufSize);
    Cosmos::ArrayOfInt data( (int *)buffer.data(), bufSize, false);

    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.write(HIST_FAILDAT_P, startAddrPtr & HIST_FAILDAT_P_ADR);
            reg.dmaRead(HIST_FAILDAT, data);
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


// Get HistoryRam parallel pattern vector generator address
void PD_HistRamHwAccess::getHistRamParVecAddr(Core::Register &reg, unsigned int addrPtr,
                std::vector<unsigned int> &buffer, unsigned int bufSize) const
{   // HIST_PVPGADDR
#if PARAM_CHECK
    if ( addrPtr > HIST_PVPGADR_P_ADR)
    {
        std::stringstream detail;
        detail << "addrPtr > " << HIST_PVPGADR_P_ADR;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_HistRamHwAccess::getHistRamParVecGen() invalid parameters", detail.str());
    }
#endif

    buffer.resize(bufSize);
    Cosmos::ArrayOfInt data( (int *)buffer.data(), bufSize, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.write(HIST_PVPGADR_P, addrPtr & HIST_PVPGADR_P_ADR);
            reg.dmaRead(HIST_PVPGADR, data);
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

// Query current history ram tester cycle counter at hydrant pointer: 0 to 1023
void PD_HistRamHwAccess::getHistRamTestCycleCounter(Core::Register &reg, unsigned int addrPtr,
                std::vector<unsigned int> &buffer, unsigned int bufSize) const
{   // HIST_TSTC
#if PARAM_CHECK
    if ( addrPtr > HIST_TSTC_P_ADR)
    {
        std::stringstream detail;
        detail << "addrPtr > " << HIST_TSTC_P_ADR;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "PD_HistRamHwAccess::getHistRamDCState() invalid parameters", detail.str());
    }
#endif

    buffer.resize(bufSize);
    Cosmos::ArrayOfInt data( (int*)buffer.data(), bufSize, false);
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.write(HIST_TSTC_P, addrPtr & HIST_TSTC_P_ADR);
            reg.dmaRead(HIST_TSTC, data);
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


// ---------------------------------------------------------------------------
// Class: PD_TesterBusTracer definition
// ---------------------------------------------------------------------------

// Constructor to enable the tracer based on PD_TRACER_DEBUG environment variable, otherwise no-action
PD_TesterBusTracer::
PD_TesterBusTracer(const PdTracerEnum flag) :
    tracerEnabled(false)
{
    unsigned int tracer_bits = PD_TesterBusTracer::GetTracerBits();
    if ((tracer_bits & flag) && (Core::TesterBus::TesterItf::isLoggingOn() == false)) {
        tracerEnabled = true;
        Core::TesterBus::TesterItf::enableLog();
    }
}

// ---------------------------------------------------------------------------

// Constructor to enable the unconditionally
PD_TesterBusTracer::
PD_TesterBusTracer(const bool enableTrace) :
    tracerEnabled(false)
{
    if ((enableTrace == true) && (Core::TesterBus::TesterItf::isLoggingOn() == false)) {
        tracerEnabled = true;
        Core::TesterBus::TesterItf::enableLog();
    }
}

// ---------------------------------------------------------------------------

// Disable the tracer (if enabled by its constructor), otherwise no-action
PD_TesterBusTracer::
~PD_TesterBusTracer()
{
    if (tracerEnabled) {
        Core::TesterBus::TesterItf::disableLog();
    }
}

// ---------------------------------------------------------------------------

// Static API to convert the environment variable to tracer bit-fields
unsigned int PD_TesterBusTracer::
GetTracerBits()
{
    static bool TracerInit = false;
    static unsigned int pd_tracer_debug_code = 0;
    if (TracerInit == false) {
        TracerInit = true;
        const char *PD_TRACER_DEBUG_STRING = getenv("PD_TRACER_DEBUG");
        if (PD_TRACER_DEBUG_STRING != NULL) {
            std::istringstream iss(PD_TRACER_DEBUG_STRING);
            iss >> std::hex >> pd_tracer_debug_code;
            std::cout << "PD_TRACER_DEBUG (input string) : " << PD_TRACER_DEBUG_STRING << " - pd_tracer_debug_code : " << pd_tracer_debug_code << " (0x" << std::hex << pd_tracer_debug_code << std::dec << ")" << std::endl;
        } // if (PD_TRACER_DEBUG_STRING != NULL)
    }
    return (pd_tracer_debug_code);
}
