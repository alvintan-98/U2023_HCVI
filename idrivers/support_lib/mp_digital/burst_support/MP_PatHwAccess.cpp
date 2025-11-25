/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  * 
\*************************************************************************/

#include "MP_PatHwAccess.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_ResourceAllocator.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
    const unsigned int  operandMsk = 0xfffff;
    const unsigned int  opcodeMsk = 0xff;
    const unsigned int  dcMsk = 0xc00000;
    const unsigned int  fcMsk = 0x300000;
    const unsigned int  opcodeShft = 24;
    int const usPatRunnableTimeout(2000000); // 2s
    int const usVldBusyTimeout(2000000); // 2s
    int const usDcmpBusyTimeout(2000000); // 2s

    std::vector<unsigned int> *simCaptData = NULL;      // only used for EUT simulation testing
    int simWordPerCycle(5);

    bool debugPrint = false;
    bool firstTime = true;
}

// ---------------------------------------------------------------------------------------------
//                                  Pattern Sequencer Access Functions
// ---------------------------------------------------------------------------------------------

MP_PatSeqHwAccess::
MP_PatSeqHwAccess()
{
    if (firstTime) {
        firstTime = false;
        debugPrint = (getenv("MP_DumpHwAccess") != NULL);
    }
}

// Clear pattern sequencer cache load enables
void MP_PatSeqHwAccess::
clearCacheLoadEnables(Core::Register &reg) const
{
    reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
}

// Initiate pre-load of hardware caches before starting a burst
void MP_PatSeqHwAccess::
primeCaches(Core::Register &reg) const
{
    if (debugPrint)
        printf("primeCaches(): VGEN_CSR before setting INIT_SEQ: 0x%x\n", reg.read(VGEN_CSR));
    reg.write(VGEN_CSR, VGEN_CSR_INIT_SEQ | VGEN_CSR_MODE_WE);
    if (debugPrint) {
        for (int i = 0; i < 20; i++) {
            printf("primeCaches(): VGEN_CSR: 0x%x and FCC_CSR: 0x%x, after setting INIT_SEQ\n", reg.read(VGEN_CSR), reg.read(FCC_CSR));
        }
    }
}

// Wait for cache pre-load to complete.  For best performance, initiate prime on all sequencers
// before waiting for each sequencer to complete.
void MP_PatSeqHwAccess::
waitForPrimeDone(Core::Register &reg) const
{
    // wait up at 1 second for the prime to complete
    Core::HwStatus::ItemPtr patRunnable(reg.getStatusItem("PAT_RUN_EN"));
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    if (!isSim)
        tag->append(Core::HwStatus::Event(patRunnable, Core::HwStatus::IsSet), usPatRunnableTimeout);
    reg.waitForTag(tag);
    if (!isSim && patRunnable->isClear()) {
        reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
        std::ostringstream detail;
        detail << "Prime did not complete after waiting " << (usPatRunnableTimeout/1e6) << " second";
        COSMOS_THROW(Cosmos::RuntimeError, "MP_PatSeqHwAccess::waitForPrimeDone()", detail.str());
    }

    // if currently in keep-alive; write KAP=1 to enable a Resume trigger to start the next burst
    if (reg.getStatusItem("KEEP_ALIVE")->isSet())
        reg.write(VGEN_CSR, VGEN_CSR_KAP | VGEN_CSR_MODE_WE);

    if (debugPrint)
        printf("waitForPrimeDone(): VGEN_CSR: 0x%x, FCC_CSR: 0x%x after setting RUN_EN==1\n", reg.read(VGEN_CSR), reg.read(FCC_CSR));
}

// Stop sequencer and return it to the IDLE state
void MP_PatSeqHwAccess::
stopSequencer(Core::Register &reg) const
{
    if (debugPrint)
        printf("stopSequencer(): VGEN_CSR: 0x%x, FCC_CSR: 0x%x immediately before CPU_HALT\n", reg.read(VGEN_CSR), reg.read(FCC_CSR));

    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);     // initiate sequencer stop

    // wait up to 1 second for it to actually stop
    Core::HwStatus::ItemPtr patRunnable(reg.getStatusItem("PAT_RUN_EN"));
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    if (!isSim)
        tag->append(Core::HwStatus::Event(patRunnable, Core::HwStatus::IsClear), usPatRunnableTimeout);
    reg.waitForTag(tag);
    if (!isSim && patRunnable->isSet()) {
        reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
        std::ostringstream detail;
        detail << "Hardware did not stop after waiting " << (usPatRunnableTimeout/1e6) << " second";
        COSMOS_THROW(Cosmos::RuntimeError, "MP_PatSeqHwAccess::stopSequencer()", detail.str());
    }
}

// Returns true if sequencer is still running and not in KAP
bool MP_PatSeqHwAccess::
isSeqRunning(Core::Register &reg) const
{
    // VGEN_CSR errors are caught in MP_WaitForBurstDone() in /vobs/idrivers/digital/type_mp_digital/mp_digital_burst.cpp
    return !Core::TesterBus::TesterItf::isSimMode() && reg.getStatusItem("PAT_RUN_EN")->isSet();
}

// Returns true if sequencer encountered a STOP_FAIL microinstruction
bool MP_PatSeqHwAccess::
hadStopFailInstruction(LTXC::Core::Register &reg) const
{
    return ((reg.read(FCC_CSR) & FCC_CSR_ST_HALT_FL) != 0);
}

// Returns true if sequencer had one or more single pass matches that failed to match
bool MP_PatSeqHwAccess::
hadSinglePassMatchFail(LTXC::Core::Register &reg) const
{
    bool matchFail = false;
    unsigned int numMatches = reg.read(MATCH_FND_P) & MATCH_FND_P_ADR;
    if (numMatches > 0) {
        // reset addr to zero and read numMatch locations
        reg.write(MATCH_FND_P, MATCH_FND_P_ADR_WE | 0);
        for (int i = 0; i < numMatches && !matchFail; i++) {
            matchFail |= ((reg.read(MATCH_FND_DAT) & MATCH_FND_DAT_STAT) == 0);
        }
        // restore the pointer as other utilites (such as debug tools) may need to obtain the number of SPMATCH instructions.
        reg.write(MATCH_FND_P, MATCH_FND_P_ADR_WE | numMatches);
    }
    return matchFail;
}

// Returns true if sequencer is running KAP
bool MP_PatSeqHwAccess::
isSeqInKeepAlive(Core::Register &reg) const
{
    if (debugPrint)
        printf("isSeqInKeepAlive(): VGEN_CSR: 0x%x, FCC_CSR: 0x%x\n", reg.read(VGEN_CSR), reg.read(FCC_CSR));
    return reg.getStatusItem("KEEP_ALIVE")->isSet();
}


// Returns true if any active sequencer is still running.  if not check if it is in KeepAlive 
bool MP_PatSeqHwAccess::isSeqRunningOrInKeepAlive(LTXC::Core::Register &reg, bool *keepAlive)
{
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    bool running = false;
    *keepAlive = false;
    if (!isSim)
    {
        running = reg.getStatusItem("PAT_RUN_EN")->isSet();
        if (!running) // check if in keepalive
            *keepAlive = reg.getStatusItem("KEEP_ALIVE")->isSet();
    }
    return running;
}

// Set the SPMATCH mode
void MP_PatSeqHwAccess::
setSPMatchMode(Core::Register &reg, bool is_cmp_drv) const
{
    if (is_cmp_drv)
        reg.write(MATCH_FND_CSR, (MATCH_FND_CSR_TX_COR_BYPASS_WE));
    else
        reg.write(MATCH_FND_CSR, (MATCH_FND_CSR_TX_COR_BYPASS_WE | MATCH_FND_CSR_TX_COR_BYPASS));
}

// Set start address and length for parallel segment table.
void MP_PatSeqHwAccess::
setParallelSegTableLoadAddr(Core::Register &reg, unsigned int addr, unsigned int length) const
{
    unsigned int enable = (length > 0) ? SEG_ORDER_LEN_EN : 0;
    unsigned int lengthData = (length & SEG_ORDER_LEN_LGTH) | SEG_ORDER_LEN_LGTH_WE | enable | SEG_ORDER_LEN_EN_WE;

    if (length > 0)
        reg.write(SEG_ORDER_PTR, addr & SEG_ORDER_PTR_ADR);
    reg.write(SEG_ORDER_LEN, lengthData);
}

// Set start address, length and number of scan channels for scan segment table.
void MP_PatSeqHwAccess::
setScanSegTableLoadAddr(Core::Register &reg, unsigned int addr, unsigned int lgth, unsigned int nch) const
{
    unsigned int en = (lgth > 0) ? 1 : 0;
    unsigned int data = 
        SCAN_SEG_ORDER_LEN_LGTH_WE | (SCAN_SEG_ORDER_LEN_LGTH & (lgth << SCAN_SEG_ORDER_LEN_LGTH_OFFSET)) |  
        SCAN_SEG_ORDER_LEN_EN_WE   | (SCAN_SEG_ORDER_LEN_EN   & (en   << SCAN_SEG_ORDER_LEN_EN_OFFSET))   | 
        SCAN_SEG_ORDER_LEN_NCH_WE  | (SCAN_SEG_ORDER_LEN_NCH  & (nch  << SCAN_SEG_ORDER_LEN_NCH_OFFSET));

    reg.write(SCAN_SEG_ORDER_PTR, addr & SCAN_SEG_ORDER_PTR_ADR);
    reg.write(SCAN_SEG_ORDER_LEN, data);
}

// Set start address for a jump cache.
// The loadEnable determines whether this jump cache will be pre-loaded by the "prime" operation.
// Unused jump caches should be programmed with loadEnable false for best hardware performance
// during the prime operation.
void MP_PatSeqHwAccess::
setJumpTableCacheLoadAddr(Core::Register &reg, unsigned int addr, unsigned int index, bool loadEnable) const
{
    reg.write(SEQ_GOTO_PTR_P, index & SEQ_GOTO_PTR_P_CNUM);
    reg.write(SEQ_GOTO_PTR, (addr & SEQ_GOTO_PTR_ADR) | (loadEnable ? SEQ_GOTO_PTR_EN : 0));
}

// Set start address for the keep-alive cache.  (This is really jump cache #16).
void MP_PatSeqHwAccess::
setKeepAliveCacheLoadAddr(Core::Register &reg, unsigned int addr, unsigned int length) const
{
    // set keep-alive start address, keep-alive length, and enable/disable cache usage
    if (reg.getStatusItem("KEEP_ALIVE")->isClear()) {
    const unsigned int KA_CACHE = 16;
    reg.write(SEQ_GOTO_PTR_P, KA_CACHE);
        reg.write(SEQ_GOTO_PTR, (addr & SEQ_GOTO_PTR_ADR) | ((length > 0) ? SEQ_GOTO_PTR_EN : 0));
        reg.write(JTC_KAP_SEG_LEN, length & JTC_KAP_SEG_LEN_VAL);
    }
}

// Enable/disable the transition to keep-alive after a burst.  The keep-alive cache pointer must also be
// loaded and enabled for keep-alive to operate.  The keep-alive enable can be changed while a burst is
// currently in keep-alive mode, but the keep-alive cache pointer, length, and enable must not be changed.
void MP_PatSeqHwAccess::
setKeepAliveEnable(LTXC::Core::Register &reg, bool enable) const
{
    reg.write(VGEN_CSR, (enable ? VGEN_CSR_EN_KAP : 0) | VGEN_CSR_EN_KAP_WE);
}

// Set sequencer flag.  After the set operation, a resume trigger must be issued by the system global driver
// to cause the set to take effect synchronously across all sequencers.
void MP_PatSeqHwAccess::
setSeqFlag(Core::Register &reg, unsigned int flagNum, bool state) const
{
    reg.write( (state == true) ? SEQ_STAT_FLG_SET : SEQ_STAT_FLG_CLR, 1 << flagNum);
}

// Get sequencer flag state.
bool MP_PatSeqHwAccess::
getSeqFlag(Core::Register &reg, unsigned int flagNum) const
{
    return ((reg.read(SEQ_STAT_FLG) & (1 << flagNum)) != 0);
}

// Enable/disable sequencer trigger.
void MP_PatSeqHwAccess::
setTriggerEnable(Core::Register &reg, unsigned int triggerNum, bool state) const
{
    if (state == true)
        reg.write(TRIG_FLG_EN, reg.read(TRIG_FLG_EN) | (1 << triggerNum));
    else
        reg.write(TRIG_FLG_EN, reg.read(TRIG_FLG_EN) & (~(1 << triggerNum)));
}

// Set ignore failures in first "count" instruction cycles of a burst.  Zero means ignore nothing.
void MP_PatSeqHwAccess::
setIgnoreFailCount(Core::Register &reg, unsigned int count) const
{
    if (count > 0)
       reg.write(FCC_IFC, count);
    reg.write(FCC_CSR, ((count > 0) ? FCC_CSR_IF_ON_CNT : 0) | FCC_CSR_IF_WE);
}

// Set burst to stop after "count" instruction cycles.  Zero disables this feature.
void MP_PatSeqHwAccess::
setStopOnCount(LTXC::Core::Register &reg, unsigned int count) const
{
    if (count > 0)
        reg.write(FCC_SOC, count);
    unsigned int csrVal = reg.read(FCC_CSR) & (~FCC_CSR_ST_ON_CNT);
    csrVal |= ((count > 0) ? FCC_CSR_ST_ON_CNT : 0) | FCC_CSR_ST_WE;
    reg.write(FCC_CSR, csrVal);
}


// Returns total number of user cycles executed.  A pattern TC_OFF / TC_ON pair will not
// effect this count.  The hardware counts cycles in terms of instructions (8 vector groups), but
// this function returns cycles in user cycle terms.
unsigned int MP_PatSeqHwAccess::
getTotalCycleCount(LTXC::Core::Register &reg) const
{
    return reg.read(FCC_TSTCB) * 8;     // adjust hardware instruction cycles to be user cycles
}

// Returns number of "inhibited" user cycles executed.  A pattern TC_OFF / TC_ON pair can suppress
// counting for a group of vectors.  Cycle counting is also suppressed during a Match Repeat vector.
// The hardware counts cycles in terms of instructions (8 vector groups), but this function returns
// cycles in user cycle terms.
unsigned int MP_PatSeqHwAccess::
getInhibitedCycleCount(Core::Register &reg) const
{
    return (reg.read(FCC_TSTCA) - reg.read(FCC_TSTCB)) * 8;     // adjust hardware instruction cycles to be user cycles
}

// Returns fail count for a pin.  Hardware only allows a single resource to be read at a time.
unsigned int MP_PatSeqHwAccess::
getPinFailCount(Core::Register &reg) const
{
    return reg.read(PFC_FAIL_CNT);
}


// Returns per-pin fail bits, one bit per pin.
unsigned int MP_PatSeqHwAccess::
getPinFailFlags(LTXC::Core::Register &reg) const
{
    return reg.read(PFC_FAIL);
}

// ---------------------------------------------------------------------------------------------
//                                  Pattern Memory Access Functions
// ---------------------------------------------------------------------------------------------

// Clear all scan configuration
void MP_PatMemHwAccess::
clearScanConfig(Core::Register &reg) const
{
    reg.write(VLD_CSR, VLD_CSR_SCAN_CFG_BUS_RST | VLD_CSR_SCAN_CFG_BUS_RST_WE);
}

// Set scanIn or scanOut bus per resource (channel).  Disables mapping if scanId < 0.
// All pins (resources) referenced by the Register will be written.
void MP_PatMemHwAccess::
setScanConfig(Core::Register &reg, int scanId, unsigned int scanBus, bool scanOut) const
{
    if (scanId < 0)
        reg.write(SCAN_CFG, 0 | SCAN_CFG_EN_WE);         // disable mapping
    else {
        unsigned int data = (scanId & SCAN_CFG_SCAN_ID) | ((scanBus << SCAN_CFG_SCAN_BUS_OFFSET) & SCAN_CFG_SCAN_BUS);
        data |= (scanOut ? SCAN_CFG_DIR : 0) | SCAN_CFG_EN;
        data |= SCAN_CFG_EN_WE | SCAN_CFG_DIR_WE | SCAN_CFG_SCAN_BUS_WE | SCAN_CFG_SCAN_ID_WE;
        reg.write(SCAN_CFG, data);
    }
}

// Flush the pipline and return the vector load stream state machine back to the idle
// state when done loading compressed data.
void MP_PatMemHwAccess::
flushVLDRegister(LTXC::Core::Register &reg) const
{
    // writing a 1 causes the pipeline to be flushed and
    // returns the vector load state machine back to the idle state.
    reg.write(VLD_CSR, VLD_CSR_FLUSH_PIPE_WE | VLD_CSR_FLUSH_PIPE);
}

// Reset the VLD_CSR
void MP_PatMemHwAccess::
resetVLDRegister(LTXC::Core::Register &reg) const
{
    reg.write(VLD_CSR, VLD_CSR_RST_WE | VLD_CSR_RST);
}

// Reset the DCMP_CSR
void MP_PatMemHwAccess::
resetDCMPRegister(LTXC::Core::Register &reg) const
{
    reg.write(DCMP_CSR, (DCMP_CSR_RST_WE | DCMP_CSR_RST));
}

void MP_PatMemHwAccess::setDmaDCMPRegister(LTXC::Core::Register &reg) const
{
    // set DCMP_CSR using big endian writes
    unsigned int status = reg.read(DCMP_CSR);
    unsigned int DCMP_CSR_LITE = 0x2000000; //vobs/idrivers/XDB/Phoenix/derived/registers/PHX_MP1.h
    unsigned int DCMP_CSR_LITE_WE = 0x4000000; //vobs/idrivers/XDB/Phoenix/derived/registers/PHX_MP1.h
    status |= (DCMP_CSR_LITE_WE | DCMP_CSR_LITE);
    reg.write(DCMP_CSR, status);
    reg.write(DCMP_CSR, (DCMP_CSR_RST_WE | DCMP_CSR_RST));
}

void MP_PatMemHwAccess::setVecAddr(Core::HWContext &hwc, unsigned int vecAddr) const
{
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(rtr.getFirstResourceItem());
    reg.write(VEC_ADDR, vecAddr & VEC_ADDR_ADR);
  }
}

void MP_PatMemHwAccess::
completeLoadStreamToPatMemory(Core::HWContext &hwc) const
{
  bool isSim(Core::TesterBus::TesterItf::isSimMode());
  // flush and wait for completion of vld
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(rtr.getFirstResourceItem());
    flushVLDRegister(reg);
    Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
    if (!isSim)
      tag->append(Core::HwStatus::Event(reg.getStatusItem("VLD_BUSY"), Core::HwStatus::IsClear), usVldBusyTimeout);
    hwc.usDelay() |= tag.get();
  }
  hwc.usDelay().wait(); // wait for clear of busy bit (vld not busy) on all segments

  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(rtr.getFirstResourceItem());
    // check for vld busy timeout
    if (!isSim && reg.getStatusItem("VLD_BUSY")->isSet()) {
      unsigned int status(reg.read(VLD_CSR));
      resetVLDRegister(reg);
      std::ostringstream detail;
      detail << "Register write to flush VLD pipe failed to clear the busy bit. status=0x" << std::hex << status << std::dec;
      COSMOS_THROW(Cosmos::RuntimeError, "MP_PatMemHwAccess::completeLoadStreamToPatMemory() VLD_BUSY failed", detail.str());
    }

    // check for badly formed packet or CRC error on transmission
    if (!isSim && reg.getStatusItem("VLD_STATUS")->isSet()) {
      unsigned int status = reg.read(VLD_CSR);
      unsigned int exptCnt = reg.read(VLD_CNT_EXP);
      unsigned int actCnt = reg.read(VLD_CNT_ACT);
      unsigned int compCrc = reg.read(VLD_FINAL_CRC32);
      resetVLDRegister(reg);
      std::ostringstream detail;
      detail << "badly formed packet or CRC error during transmission -- end status :" << std::showbase << std::hex << status
             << " Expected count " << exptCnt << " Actual count " << actCnt << " Computed CRC " << compCrc << std::dec;
      COSMOS_THROW(Cosmos::RuntimeError, "MP_PatMemHwAccess::completeLoadStreamToPatMemory() VLD_STATUS failed", detail.str());
    }
  }
}

// Load stream data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma is true. 
// The expected number of words to transfer and the expected CRC are encoded in the buffer packet.
// There are multiple legal stream packet formats, depending on the type of data to be transferred.
// See the hardware spec for legal packet format encoding.
void MP_PatMemHwAccess::
loadStreamToPatMemory(Core::Register &reg, const unsigned int &buffer, unsigned int numWrds, unsigned int vecAddr, bool useDma) const
{
    //reg.write(VLD_CSR, ( VLD_CSR_CRC32_CHK_WE | VLD_CSR_CRC32_CHK ) );  // disable CRC checking
    //reg.write(VEC_ADDR, vecAddr & VEC_ADDR_ADR);

    if (useDma) {
        Cosmos::ConstArrayOfInt data((int*) &buffer, numWrds, false);
        reg.dmaWrite(VLD_STREAM, data);
    }
    else {
        for (int i = 0; i < numWrds; i++) {
            reg.write(VLD_STREAM, (&buffer)[i]);
        }
    }
}
    
// Load pattern DRAM data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma
// is true.  The bufSize is the size of the buffer data as number of 32-bit words.
void MP_PatMemHwAccess::
loadBufferToPatMemory(Core::Register &reg, const unsigned int &buffer, unsigned int bufSize,
                      unsigned int vecAddr, bool useDma) const
{
    if (useDma) {
        Cosmos::ConstArrayOfInt data((int*) &buffer, bufSize, false);

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.write(TXR_DIR_ADR, vecAddr & TXR_DIR_ADR_ADDR);
                reg.dmaWrite(TXR_DIR_DAT, data);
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
    else {
        reg.write(TXR_DIR_ADR, vecAddr & TXR_DIR_ADR_ADDR);
        const unsigned int *dataPtr = &buffer;
        for (int i = 0; i < bufSize; i++, dataPtr++) {
            reg.write(TXR_DIR_DAT, *dataPtr);
        }
    }
}

// Get DRAM Opcode Address given a vector address
unsigned int MP_PatMemHwAccess::
getDramOperAddr(unsigned int vecAddr) const
{
    const unsigned int vecsPerVecSet = 32;
    const unsigned int chanWrdsPerVecSet = (MP::RsrcAllocManager::GetOperationMode() == MP::Mode1066Mbit) ? 40 : 72;
    const unsigned int iosWrdsPerVecSet = 8;
    const unsigned int operWrdsPerVecSet = 4;
    const unsigned int numVecPerInstr = 8;
    const unsigned int totalWrdsPerVecSet = chanWrdsPerVecSet + iosWrdsPerVecSet + operWrdsPerVecSet;

    unsigned int dramVecSet = (vecAddr / vecsPerVecSet);
    unsigned int dramVecSetWrdAddr = dramVecSet * totalWrdsPerVecSet;
    unsigned int dramOperWrdOffset = (vecAddr % vecsPerVecSet) / numVecPerInstr;
    unsigned int dramOperAddr = (dramVecSetWrdAddr + chanWrdsPerVecSet + iosWrdsPerVecSet + dramOperWrdOffset);

    return dramOperAddr;
}

// Set operand field at a given SODIMM address.
void MP_PatMemHwAccess::
setOperand(Core::Register &reg, unsigned int rawMemAddr, unsigned int operand) const
{
    // perform read-modify-write
    reg.write(TXR_DIR_ADR, rawMemAddr & TXR_DIR_ADR_ADDR);                      // set read address (auto-incs)
    unsigned int data = reg.read(TXR_DIR_DAT) & (~operandMsk);
    reg.write(TXR_DIR_ADR, rawMemAddr & TXR_DIR_ADR_ADDR);                      // set write address
    reg.write(TXR_DIR_DAT, data | (operand & operandMsk));
}

// Set opcode/operand fields at a given vector address.
//
// ** IMPORTANT **: Modifies the passed opcode and operand parameters to return the original
//                  values for those items before the requested change was performed.  This
//                  is done because modifications to the loaded pattern memory must often
//                  be undone after running a burst to avoid corrupting the pattern when
//                  it is reused in another burst.  Since this function requires a
//                  read-modify-write of pattern memory, the original values can be returned
//                  with no additional register reads.
void MP_PatMemHwAccess::
setOpcodeOperand(Core::Register &reg, unsigned int vecAddr, unsigned int &opcode, unsigned int &operand) const
{
    // perform read-modify-write
    unsigned int dramOperAddr = getDramOperAddr(vecAddr) & TXR_DIR_ADR_ADDR;
    reg.write(TXR_DIR_ADR, dramOperAddr);                                       // set read address (auto-incs)
    unsigned int data = reg.read(TXR_DIR_DAT);
    reg.write(TXR_DIR_ADR, dramOperAddr);                                       // set write address
    opcode = (opcode & opcodeMsk) << opcodeShft;
    operand = operand & operandMsk;
    reg.write(TXR_DIR_DAT, (data & (dcMsk | fcMsk)) | opcode | operand);
}

// Get opcode/operand fields at a given vector address.
// Provided if necessary (probably not).
void MP_PatMemHwAccess::
getOpcodeOperand(Core::Register &reg, unsigned int vecAddr, unsigned int &opcode, unsigned int &operand) const
{
    reg.write(TXR_DIR_ADR, getDramOperAddr(vecAddr) & TXR_DIR_ADR_ADDR);        // set read address
    unsigned int data = reg.read(TXR_DIR_DAT);                                  // read vector data
    opcode = (data >> opcodeShft) & opcodeMsk;
    operand = data & operandMsk;
}

// Set the pointer for loading the GWID data bit table per channel
bool MP_PatMemHwAccess::
setGWIDTablePtr(LTXC::Core::Register &reg, int channelNum) const
{
    reg.write(GWID_P, (GWID_P_ID & (channelNum << GWID_P_ID_OFFSET)));
    return true;
}

// Load 32 bits of pattern data into the 4kx1bit table.
bool MP_PatMemHwAccess::
loadGWIDTable(LTXC::Core::Register &reg, unsigned int data) const
{
    reg.write(GWID_DAT, (GWID_DAT_DAT & data));
    return true;
}

// Mode settings depend on the following:pends on if there are multiple data 
// data_ratio = 2 then mode = 0  (already DDR)
// data_ratio = 1 then mode = 1  (SDR mode each vector bit is repeated 2 times)
void MP_PatMemHwAccess::
setSigIDRegister(LTXC::Core::Register &reg, int mode, unsigned int sigId) const
{
    if (sigId != 0xFFFFFFFF) {
	unsigned int sig_word = (mode << XPAT_SIGID_MODE_OFFSET) | XPAT_SIGID_MODE_WE;
	sig_word |= (sigId & XPAT_SIGID_ID) | XPAT_SIGID_EN | XPAT_SIGID_ID_WE | XPAT_SIGID_EN_WE;
	reg.write(XPAT_SIGID, sig_word);  // loads the XPAT_SIGID
	
	unsigned int sig_word2 = ((sigId & MPAT_SIGID_ID) | MPAT_SIGID_EN | MPAT_SIGID_ID_WE | MPAT_SIGID_EN_WE);
	reg.write(MPAT_SIGID, sig_word2);  // loads the MPAT_SIGID
    }
    else {
	// disable the signal
	unsigned int sig_word = XPAT_SIGID_EN_WE;
	reg.write(XPAT_SIGID, sig_word);  // loads the XPAT_SIGID

	unsigned int sig_word2 = MPAT_SIGID_EN_WE;
	reg.write(MPAT_SIGID, sig_word2);  // loads the MPAT_SIGID

    }
}

void MP_PatMemHwAccess::
setModeRegister(LTXC::Core::Register &reg, unsigned int mode) const
{
    // mode = 0 means parallel vector mode
    // mode = 1 means scan mode
    reg.write(DCMP_CSR, (DCMP_CSR_MODE_WE | mode));  // loads the DCMP_CSR register
}

// Flush the pipline and return the decompression state machine back to the idle
// state when done loading compressed data.
void MP_PatMemHwAccess::
flushDCMPRegister(LTXC::Core::Register &reg) const
{
    // writing a 1 causes the pipeline to be flushed and returns the decompression state 
    // machine back to the idle state.
    
    reg.write(DCMP_CSR, (DCMP_CSR_FLUSH_PIPE_WE | DCMP_CSR_FLUSH_PIPE));  
    //unsigned int clear = 0x0;
    //reg.write(DCMP_DAT, clear);
}

// The expected number of words to transfer and the expected CRC are encoded in the buffer packet.
// This is called at the completion of compressed vector memory loading.
void MP_PatMemHwAccess::
completeLoadCompressedStreamToPatMemory(LTXC::Core::HWContext &hwc, bool useDma) const
{
  bool isSim(Core::TesterBus::TesterItf::isSimMode());
  Core::Register &reg(hwc.getRegister());
  {
    // flush and wait for completion of dcmp
    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
      reg.setResource(rtr.getFirstResourceItem());
      flushDCMPRegister(reg);
      Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
      if (!isSim)
        tag->append(Core::HwStatus::Event(reg.getStatusItem("DCMP_BUSY"), Core::HwStatus::IsClear), usDcmpBusyTimeout);
      hwc.usDelay() |= tag.get();
    }
    hwc.usDelay().wait(); // wait for clear of busy bit (vld not busy) on all segments

    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
      reg.setResource(rtr.getFirstResourceItem());
      // check for dcmp busy timeout
      if (!isSim && reg.getStatusItem("DCMP_BUSY")->isSet()) {
        unsigned int status(reg.read(DCMP_CSR));
        resetDCMPRegister(reg);
        resetVLDRegister(reg);

        std::ostringstream detail;
        detail << "badly formed compressed packet or CRC error during transmission -- end status :" 
               << std::showbase << std::hex << status << std::dec << "(errors: "
               << (status & DCMP_CSR_INST_ERR ? " Invalid instr" : "")
               << (status & DCMP_CSR_FRM_ERR ? " Framing" : "")
               << (status & DCMP_CSR_CRC32_ERR ? " CRC32" : "")
               << (status & DCMP_CSR_CRC8_ERR ? " CRC8" : "")
               << (status & DCMP_CSR_VMIF_FIFO_FULL ? " VMIF FIFO Full" : "")
               << ")";
        COSMOS_THROW(Cosmos::RuntimeError, "MP_PatMemHwAccess::completeLoadCompressedStreamToPatMemory() failed", detail.str());
      }

      // flush and wait for completion of vld
      flushVLDRegister(reg);
      Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
      if (!isSim)
        tag->append(Core::HwStatus::Event(reg.getStatusItem("VLD_BUSY"), Core::HwStatus::IsClear), usVldBusyTimeout);
      hwc.usDelay() |= tag.get();
    }
    hwc.usDelay().wait(); // wait for clear of busy bit (vld not busy) on all segments

    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
      reg.setResource(rtr.getFirstResourceItem());
      // check for vld busy timeout
      if (!isSim && reg.getStatusItem("VLD_BUSY")->isSet()) {
        unsigned int status(reg.read(VLD_CSR));
        resetVLDRegister(reg);
        std::ostringstream detail;
        unsigned int exptCnt = reg.read(VLD_CNT_EXP);
        unsigned int actCnt = reg.read(VLD_CNT_ACT);
        unsigned int compCrc = reg.read(VLD_FINAL_CRC32);
        detail << "Timeout during transmission -- end status :" << std::showbase << std::hex << status
               << " Expected count " << exptCnt << " Actual count " << actCnt << " Computed CRC " << compCrc << std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, "MP_PatMemHwAccess::completeLoadCompressedStreamToPatMemory::VLD_BUSY failed", detail.str());
      }

      // check for badly formed packet or CRC error on transmission
      if (!isSim && reg.getStatusItem("DCMP_STATUS")->isSet()) {
        unsigned int status(reg.read(DCMP_CSR));
        std::ostringstream detail;
        detail << "badly formed compressed packet or CRC error during transmission -- end status :" 
               << std::showbase << std::hex << status << std::dec << "(errors: "
               << (status & DCMP_CSR_INST_ERR ? " Invalid instr" : "")
               << (status & DCMP_CSR_FRM_ERR ? " Framing" : "")
               << (status & DCMP_CSR_CRC32_ERR ? " CRC32" : "")
               << (status & DCMP_CSR_CRC8_ERR ? " CRC8" : "")
               << (status & DCMP_CSR_VMIF_FIFO_FULL ? " VMIF FIFO Full" : "")
               << ")";
        resetDCMPRegister(reg);
        resetVLDRegister(reg);
        COSMOS_THROW(Cosmos::RuntimeError, "MP_PatMemHwAccess::completeLoadCompressedStreamToPatMemory() DCMP_STATUS failed", detail.str());
      }
      if (!isSim && reg.getStatusItem("VLD_STATUS")->isSet()) {
        unsigned int status(reg.read(VLD_CSR));
        unsigned int exptCnt = reg.read(VLD_CNT_EXP);
        unsigned int actCnt = reg.read(VLD_CNT_ACT);
        unsigned int compCrc = reg.read(VLD_FINAL_CRC32);
        resetVLDRegister(reg);
        std::ostringstream detail;
        detail << "badly formed VLD packet or CRC error during transmission -- end status :" << std::showbase << std::hex << status
               << " Expected count " << exptCnt << " Actual count " << actCnt << " Computed CRC " << compCrc << std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, "MP_PatMemHwAccess::completeLoadCompressedStreamToPatMemory() failed VLD status", detail.str());
      }
    }
  }
}

// Load compressed data contained in buffer to the decompression data register.
void MP_PatMemHwAccess::
loadCompressedStreamToPatMemory(LTXC::Core::Register &reg, const unsigned int &buffer, unsigned int size,
               bool useDma) const
{
    int debug = 0;
    if (useDma) {
        Cosmos::ConstArrayOfInt data((int*)&buffer, size, false);
        reg.dmaWrite(DCMP_DAT, data);
    }
    else {
        //int suppress_crc = 0x6000000;
        //reg.write(DCMP_CSR, suppress_crc);
        const unsigned int *dataPtr = &buffer;
        if (debug) std::cout << " " << std::endl;

        // Write out 32 bit words
        for (int i = 0; i < size; i++, dataPtr++) {
            //reg.write(DCMP_DAT, *dataPtr);   // Big Endian writes
            unsigned int temp = *dataPtr;
            if (debug) std::cout << "Big Endian word = " << std::showbase << std::hex <<  *dataPtr << std::endl;

            // Shifting from big endian to little endian data
            unsigned int temp2 = (((temp & 0xFF) << 24) | ((temp & 0xFF00) << 8) | ((temp & 0xFF0000) >> 8) | ((temp >>24 ) & 0xFF)) ;
            reg.write(DCMP_DAT, temp2);
            if (debug) std::cout << "    HW write = " << std::showbase << std::hex << temp2 << std::endl;
        }
    }
}

// ---------------------------------------------------------------------------------------------
//                                  Data Capture Access Functions
// ---------------------------------------------------------------------------------------------

void MP_PatCaptHwAccess::
setSimCaptData(std::vector<unsigned int> *data, int wordPerCycle)
{
    simCaptData = data;
    simWordPerCycle = wordPerCycle;
}

// Insure capture cache has been flushed to capture ram.  Must be done after a burst to insure
// any partial cache data is transferred to capture ram.
void MP_PatCaptHwAccess::
flushCaptCache(Core::Register &reg) const
{
    bool isSim(Core::TesterBus::TesterItf::isSimMode());
    if (reg.read(CSC_CSR) & CSC_CSR_DIRTY)
        reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
}

// Reset the capture store engine (clear all related registers)
void MP_PatCaptHwAccess::
resetCaptStoreEngine(Core::Register &reg) const
{
    reg.write(CGEN_CSR, CGEN_CSR_SOFT_RST);
    reg.write(CSC_CSR, CSC_CSR_CSC_RST);
}

// Set starting address in fail capture memory and enable auto-flush of cache to capture ram when
// it's full.
void MP_PatCaptHwAccess::
setFailCaptStartAddress(Core::Register &reg, unsigned int addr) const
{
    if (addr > CSC_FAIL_PTR_ADR) {
        std::stringstream detail;
        detail << "Internal error in MP_PatMemHwAccess::setFailCaptStartAddress() invalid parameters. addr \"" << addr << "\" > " << CSC_FAIL_PTR_ADR;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }

    reg.write(CSC_FAIL_PTR, addr & CSC_FAIL_PTR_ADR);
}

// Enable / disable cycle counting during a Match Vector
void MP_PatCaptHwAccess::
setCaptMatchCycleEnable(Core::Register &reg, bool state) const
{
    reg.write(CGEN_CSR, (state ? 0 : CGEN_CSR_TCI_MD) | CGEN_CSR_TCI_MD_WE);
}

// Set number of user cycles to delay from burst start before capturing.  Uses the hardware TRIGGER
// cycle count, but not the hardware ARM feature.  ARM is always disabled and TRIGGER is always
// enabled if this feature is used.  A cycleCount of 0 disables the start-cycle feature.
// The hardware counts cycles in terms of instructions (8 vector groups), but this function expects
// the count to be in user cycle terms.
void MP_PatCaptHwAccess::
setCaptStartCycle(Core::Register &reg, unsigned int cycleCount) const
{
    if ((cycleCount > 0) && ((cycleCount - 1) % 8 != 0)) {
        std::stringstream detail;
        detail << "MP_PatSeqHwAccess::setCaptStartCycle() invalid parameters. cycle count of \"" << cycleCount << "\" is not a multiple of 8, plus 1.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }
    unsigned int filtData = ((cycleCount > 0 ? 4 : 2) << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET) |
                            (1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET) | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
    reg.write(CGEN_TRIG_CNT, cycleCount);
    reg.write(CGEN_INPUT_FILT_CSR, filtData);
}

// Set maximum number of user cycles to fail capture.  Throws exception if count > 2^11 - 1
// Note: The hardware may capture up to the next higher multiple of 8 cycles, but extra cycles are
// ignored during readback.
void MP_PatCaptHwAccess::
setFailCaptMaxSampleCount(Core::Register &reg, unsigned int count) const
{
    if (count > CGEN_FAIL_LEN_VAL) {
        std::stringstream detail;
        detail << "MP_PatMemHwAccess::setFailCaptMaxSampleCount() invalid parameters. count of \""<< count << "\" > " << CGEN_FAIL_LEN_VAL;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }

    reg.write(CGEN_FAIL_LEN, count & CGEN_FAIL_LEN_VAL);
}

// Set maximum number of user cycles to data capture.  Throws exception if count > 2^11 - 1
// Note: The hardware may capture up to the next higher multiple of 8 cycles, but extra cycles are
// ignored during readback.
void MP_PatCaptHwAccess::
setDataCaptMaxSampleCount(Core::Register &reg, unsigned int count) const
{
    if (count > CGEN_DATA_LEN_VAL) {
        std::stringstream detail;
        detail << "MP_PatMemHwAccess::setDataCaptMaxSampleCount() invalid parameters. count of \""<< count << "\" > " << CGEN_DATA_LEN_VAL;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }

    reg.write(CGEN_DATA_LEN, count & CGEN_DATA_LEN_VAL);
}

// Set operational qualifiers for FC field and DC field in pattern vectors
void MP_PatCaptHwAccess::
setCaptQualifyModes(Core::Register &reg, MpCaptFcQualifier fcMode, MpCaptDcQualifier dcMode) const
{
    unsigned int fcModeBits = (fcMode << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET) & CGEN_INPUT_FILT_CSR_FC_QUAL_MD;
    unsigned int dcModeBits = (dcMode << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET) & CGEN_INPUT_FILT_CSR_DC_QUAL_MD;
    reg.write(CGEN_INPUT_FILT_CSR, fcModeBits | dcModeBits | CGEN_INPUT_FILT_CSR_QUAL_WE);
}

// Set Arm mode
void MP_PatCaptHwAccess::setCaptArmMode( LTXC::Core::Register &reg, unsigned int mode ) const
{
    mode = mode & CGEN_INPUT_FILT_CSR_ARM_MD;
    unsigned int data = reg.read(CGEN_INPUT_FILT_CSR) & (~CGEN_INPUT_FILT_CSR_ARM_MD);
    data |= mode | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
    reg.write(CGEN_INPUT_FILT_CSR, data);
}

// Set Arm Addres
void MP_PatCaptHwAccess::setCaptArmAddress( LTXC::Core::Register &reg, unsigned int vMemAddr ) const
{
    unsigned int data = vMemAddr & CGEN_ARM_ADR_ADR;
    reg.write(CGEN_ARM_ADR, data);
}

// Set Trigger mode
void MP_PatCaptHwAccess::setCaptTrigMode( LTXC::Core::Register &reg, unsigned int mode ) const
{
    mode = (mode << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET) & CGEN_INPUT_FILT_CSR_TRIG_MD;
    unsigned int data = reg.read(CGEN_INPUT_FILT_CSR) & (~CGEN_INPUT_FILT_CSR_TRIG_MD);
    data |= mode | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE;
    reg.write(CGEN_INPUT_FILT_CSR, data);
}

// Gett Arm mode
int MP_PatCaptHwAccess::getCaptArmMode( LTXC::Core::Register &reg ) const
{
    return reg.read(CGEN_INPUT_FILT_CSR) & CGEN_INPUT_FILT_CSR_ARM_MD;
}

// Get Arm Addres
unsigned int MP_PatCaptHwAccess::getCaptArmAddress( LTXC::Core::Register &reg ) const
{
    return reg.read(CGEN_ARM_ADR) & CGEN_ARM_ADR_ADR;
}

// Get Trigger mode
int MP_PatCaptHwAccess::getCaptTrigMode( LTXC::Core::Register &reg ) const
{
    int mode = reg.read(CGEN_INPUT_FILT_CSR) & CGEN_INPUT_FILT_CSR_TRIG_MD;
    return (mode >> CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET);
}

// Get number of cycles to delay from burst start before capturing.
unsigned int MP_PatCaptHwAccess::getCaptStartCycle( LTXC::Core::Register &reg ) const
{
    return reg.read(CGEN_TRIG_CNT);
}

// Get maximum number of fail cycles to capture.
unsigned int MP_PatCaptHwAccess::getFailCaptMaxSampleCount( LTXC::Core::Register &reg ) const
{
    return reg.read(CGEN_FAIL_LEN) & CGEN_FAIL_LEN_VAL;
}

// Get starting address in fail capture memory.
unsigned int MP_PatCaptHwAccess::getFailCaptStartAddress( LTXC::Core::Register &reg ) const
{
    return reg.read(CSC_FAIL_PTR) & CSC_FAIL_PTR_ADR;
}

// Get number of fail capture (FC) user cycles captured.
int MP_PatCaptHwAccess::
getFailCaptSampleCount(Core::Register &reg) const
{
    return (simCaptData != NULL) ? (simCaptData->size() / simWordPerCycle) : (reg.read(CSC_FAIL) & CSC_FAIL_VAL);
}

int MP_PatCaptHwAccess::
getCaptWordsPerCycle(LTXC::Core::Register &reg) const
{
    unsigned int regVal(reg.read(DCM_MAP_P));
    unsigned int offset((regVal & DCM_MAP_P_VEC_DATA_MD) ? 1 : 3);
    return (simCaptData != NULL) ? simWordPerCycle : (((regVal & DCM_MAP_P_WORDN) >> DCM_MAP_P_WORDN_OFFSET) + offset);
}

// Retrieve numCycles (records) of fail capture data beginning from capture ram startAddr.
// Uses DMA if useDma is true.
//
// The caller is responsible for not requesting data beyond the valid captured data.
// Returns data in a user-supplied buffer which must be properly sized to hold all
// the returned data.  The bufSize (as number of 32-bit words) parameter allows this
// function to verify that a buffer overrun will not occur.  Each requested cycle
// returns from 3 to 7 words, as determined by the current setting of the WORDN field
// of the DCM_MAP_P register.  The default value for the WORDN field will return 5 words
// per cycle.
//     Word 0: Vector address for first data/fail
//     Word 1: Cycle number for first data/fail
//     Words 2,3,4: Pin data/fail for first data/fail
//     Word 5: Vector address for second data/fail
//     Word 6: Cycle number for second data/fail
//     Words 7,8,9: Pin data/fail for second data/fail
//     etc.
//
void MP_PatCaptHwAccess::
getFailCaptureData(Core::Register &reg, unsigned int startAddr, unsigned int numCycles,
               unsigned int &buffer, unsigned int bufSize, bool useDma) const
{
    unsigned int numWordsPerCycle = getCaptWordsPerCycle(reg);
    unsigned int dataSize = numCycles * numWordsPerCycle;

    if (startAddr > CLC_PTR_ADR || startAddr + numCycles > CLC_PTR_ADR) {
        std::stringstream detail;
        detail << "Internal error in MP_PatMemHwAccess::getFailCaptureData() invalid parameters. startAddr \"" 
               << startAddr << "\" > " << CLC_PTR_ADR 
               << " or startAddr \"" << startAddr << "\" + numCycles \"" << numCycles << "\" > " << CLC_PTR_ADR;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }
    if (dataSize > bufSize) {
        std::stringstream detail;
        detail << "Internal error in MP_PatMemHwAccess::getFailCaptureData() invalid parameters. bufSize \"" 
               << bufSize << "\" is less than the required size \"" << dataSize << "\" for numCycles \"" << numCycles 
               << "\" with the currently programmed readback words per cycle \"" << numWordsPerCycle << "\"";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }

    reg.write(CLC_CSR, CLC_CSR_CLC_RST);                        // reset capture retrieval engine

    if (simCaptData != NULL) {
        unsigned int *dataPtr = &buffer;
        int simSize = simCaptData->size();
        for (int i = 0; i < dataSize; i++, dataPtr++) {
            *dataPtr = (i < simSize) ? (*simCaptData)[i] : 0xbad1bad1;
        }
    }
    else {
        if (useDma) {
            Cosmos::ArrayOfInt data((int*) &buffer, dataSize, false);

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.write(CLC_PTR, startAddr & CLC_PTR_ADR);                // select fail capture and address
                    reg.dmaRead(CLC_DAT_0, data);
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
        else {
            reg.write(CLC_PTR, startAddr & CLC_PTR_ADR);                // select fail capture and address
            unsigned int *dataPtr = &buffer;
            for (int i = 0; i < dataSize; i++, dataPtr++) {
                *dataPtr = reg.read(CLC_DAT_0);
            }
        }
    }
}

// Retrieve numCycles (records) of data capture data beginning from capture ram startAddr.
// Uses DMA if useDma is true.
//
// The caller is responsible for not requesting data beyond the valid captured data.
// Returns data in a user-supplied buffer which must be properly sized to hold all
// the returned data.  The bufSize (as number of 32-bit words) parameter allows this
// function to verify that a buffer overrun will not occur.  Each requested cycle
// returns from 3 to 7 words, as determined by the current setting of the WORDN field
// of the DCM_MAP_P register.  The default value for the WORDN field will return 5 words
// per cycle.
//     Word 0: Vector address for first data/fail
//     Word 1: Cycle number for first data/fail
//     Words 2,3,4: Pin data/fail for first data/fail
//     Word 5: Vector address for second data/fail
//     Word 6: Cycle number for second data/fail
//     Words 7,8,9: Pin data/fail for second data/fail
//     etc.
//
void MP_PatCaptHwAccess::
getDataCaptureData(Core::Register &reg, unsigned int startAddr, unsigned int numCycles,
               unsigned int &buffer, unsigned int bufSize, bool useDma) const
{
    unsigned int numWordsPerCycle = getCaptWordsPerCycle(reg);
    unsigned int dataSize = numCycles * numWordsPerCycle;

    if (startAddr > CLC_PTR_ADR || startAddr + numCycles > CLC_PTR_ADR) {
        std::stringstream detail;
        detail << "Internal error in MP_PatMemHwAccess::getDataCaptureData() invalid parameters. startAddr \"" 
               << startAddr << "\" > " << CLC_PTR_ADR << " or startAddr \"" << startAddr << "\" + numCycles \"" 
               << numCycles << "\" > " << CLC_PTR_ADR;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }
    if (dataSize > bufSize) {
        std::stringstream detail;
        detail << "Internal error in MP_PatMemHwAccess::getDataCaptureData() invalid parameters. bufSize \"" 
               << bufSize << "\" is less than the required size \"" << dataSize << "\" for numCycles \"" << numCycles 
               << "\" with the currently programmed readback words per cycle \"" << numWordsPerCycle << "\"";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
    }

    reg.write(CLC_CSR, CLC_CSR_CLC_RST);                        // reset capture retrieval engine

    if (simCaptData != NULL) {
        unsigned int *dataPtr = &buffer;
        int simSize = simCaptData->size();
        for (int i = 0; i < dataSize; i++, dataPtr++) {
            *dataPtr = (i < simSize) ? (*simCaptData)[i] : 0xbad1bad1;
        }
    }
    else {
        if (useDma) {
            Cosmos::ArrayOfInt data((int*) &buffer, dataSize, false);

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.write(CLC_PTR, (startAddr & CLC_PTR_ADR) | CLC_PTR_DATA_MD);  // select data capt
                    reg.dmaRead(CLC_DAT_0, data);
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
        else {
            reg.write(CLC_PTR, (startAddr & CLC_PTR_ADR) | CLC_PTR_DATA_MD);  // select data capt
            unsigned int *dataPtr = &buffer;
            for (int i = 0; i < dataSize; i++, dataPtr++) {
                *dataPtr = reg.read(CLC_DAT_0);
            }
        }
    }
}











