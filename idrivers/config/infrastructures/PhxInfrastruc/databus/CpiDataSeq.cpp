/*************************************************************************\
* (c) Copyright 2002-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CpiDataSeq.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"
#include "registers/CPIN_ONLY.h"
#include "phoenixItf_ioctl.h"
#include <linux/ioctl.h>
#include <errno.h>
#include <iomanip>
#include <fstream>

using namespace LTXC;
using Phoenix::CpiRegBus;
using Phoenix::CpiDataSequencer;
using Phoenix::CpiSeqProcessor;
using Phoenix::EventFlagItem;
using Phoenix::CpiDataSeqManager;

#define ENABLE_DEBUG 0

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace SEQ {

    //--------------------------------------------------------
    // DataSequencer Microcode Instructions
    //--------------------------------------------------------

    //--------------------------------------------------------
    // Nop [63:56] = Cmd = 0x00 
    //--------------------------------------------------------
    const Cosmos::ulong64 NopCmd                 = 0x00LL;
    const Cosmos::ulong64 NopCmdMask             = 0xFFLL;
    const Cosmos::ulong64 NopCmdShft             = 56LL;

    //--------------------------------------------------------
    // Read32 [63:56] = Cmd = 0x01      
    //        [55:32] = Reg Address: /Rscr/Func (includes xx)
    //--------------------------------------------------------
    const Cosmos::ulong64 Read32Cmd              = 0x01LL;
    const Cosmos::ulong64 Read32CmdMask          = 0xFFLL;
    const Cosmos::ulong64 Read32CmdShft          = 56LL;

    const Cosmos::ulong64 Read32RegAddrMask      = 0xFFFFFFLL;
    const Cosmos::ulong64 Read32RegAddrShft      = 32LL;
    const unsigned int    Read32RegAddrMax = 
                          Read32RegAddrMask;

    //--------------------------------------------------------
    // Write32 [63:56] = Cmd = 0x03
    //         [55:32] = Reg Address: /Rscr/Func (includes xx)
    //         [31:00] = Data
    //--------------------------------------------------------
    const Cosmos::ulong64 Write32Cmd             = 0x03LL;
    const Cosmos::ulong64 Write32CmdMask         = 0xFFLL;
    const Cosmos::ulong64 Write32CmdShft         = 56LL;

    const Cosmos::ulong64 Write32RegAddrMask     = 0xFFFFFFLL;
    const Cosmos::ulong64 Write32RegAddrShft     = 32LL;
    const unsigned int    Write32RegAddrMax = 
                          Write32RegAddrMask;

    const Cosmos::ulong64 Write32DataMask        = 0xFFFFFFFFLL;
    const Cosmos::ulong64 Write32DataShft        = 0LL;

    //--------------------------------------------------------
    // RdStatus1 [63:56] = Cmd = 0x05
    //           [55:32] = Reg Address: /Rscr/Func (includes xx)
    //           [31:00] = Status "Xor" Mask
    //--------------------------------------------------------
    const Cosmos::ulong64 RdStatus1Cmd           = 0x05LL;
    const Cosmos::ulong64 RdStatus1CmdMask       = 0xFFLL;
    const Cosmos::ulong64 RdStatus1CmdShft       = 56LL;

    const Cosmos::ulong64 RdStatus1RegAddrMask   = 0xFFFFFFLL;
    const Cosmos::ulong64 RdStatus1RegAddrShft   = 32LL;
    const unsigned int    RdStatus1RegAddrMax = 
                          RdStatus1RegAddrMask;

    const Cosmos::ulong64 RdStatus1XorMaskMask   = 0xFFFFFFFFLL;
    const Cosmos::ulong64 RdStatus1XorMaskShft   = 0LL;

    //--------------------------------------------------------
    // RdStatus2 [63:56] = Cmd = 0x85
    //           [31:00] = Status "And" Mask
    //--------------------------------------------------------
    const Cosmos::ulong64 RdStatus2Cmd           = 0x85LL;
    const Cosmos::ulong64 RdStatus2CmdMask       = 0xFFLL;
    const Cosmos::ulong64 RdStatus2CmdShft       = 56LL;

    const Cosmos::ulong64 RdStatus2AndMaskMask   = 0xFFFFFFFFLL;
    const Cosmos::ulong64 RdStatus2AndMaskShft   = 0LL;

    //--------------------------------------------------------
    // InitTimer [63:56] = Cmd = 0x06
    //           [31:30] = LD
    //           [19:00] = Delay
    //--------------------------------------------------------
    const Cosmos::ulong64 InitTimerCmd           = 0x06LL;
    const Cosmos::ulong64 InitTimerCmdMask       = 0xFFLL;
    const Cosmos::ulong64 InitTimerCmdShft       = 56LL;

    const Cosmos::ulong64 InitTimerLdLpCntr      = 0x0LL;
    const Cosmos::ulong64 InitTimerLdTimer1      = 0x1LL;
    const Cosmos::ulong64 InitTimerLdTimer2      = 0x2LL;
    const Cosmos::ulong64 InitTimerLdTimeOut     = 0x3LL;
    const Cosmos::ulong64 InitTimerLdMask        = 0x3LL;
    const Cosmos::ulong64 InitTimerLdShft        = 30LL;

    const Cosmos::ulong64 InitTimerDelayMask     = 0xFFFFFLL;
    const Cosmos::ulong64 InitTimerDelayShft     = 0LL;

    const unsigned int    InitTimerDelayMax =
                          InitTimerDelayMask;

    const unsigned int    InitTimerDelayMaxUs = 
                         (InitTimerDelayMask >> 1); // 524287 us

    //--------------------------------------------------------
    // pauseFor [63:56] = Cmd = 0x07    
    //          [31:30] = LE
    //          [27:24] = Cond
    //--------------------------------------------------------
    const Cosmos::ulong64 PauseForCmd            = 0x07LL;
    const Cosmos::ulong64 PauseForCmdMask        = 0xFFLL;
    const Cosmos::ulong64 PauseForCmdShft        = 56LL;

    const Cosmos::ulong64 PauseForLeNoLog        = 0x1LL;
    const Cosmos::ulong64 PauseForLeBrFalse      = 0x0LL;
    const Cosmos::ulong64 PauseForLeMask         = 0x3LL;
    const Cosmos::ulong64 PauseForLeShft         = 30LL;

    const Cosmos::ulong64 PauseForCondEvFlg0     = 0x0LL;
    const Cosmos::ulong64 PauseForCondEvFlg1     = 0x1LL;
    const Cosmos::ulong64 PauseForCondEvFlg2     = 0x2LL;
    const Cosmos::ulong64 PauseForCondEvFlg3     = 0x3LL;
    const Cosmos::ulong64 PauseForCondTm1Done    = 0x4LL;
    const Cosmos::ulong64 PauseForCondTm2Done    = 0x5LL;
    const Cosmos::ulong64 PauseForCondMask       = 0xFLL;
    const Cosmos::ulong64 PauseForCondShft       = 24LL;

    //--------------------------------------------------------
    // CJump [63:56] = Cmd = 0x08
    //       [52:32] = Inst Branch Address
    //       [31:30] = LE
    //       [27:24] = Cond
    //--------------------------------------------------------
    const Cosmos::ulong64 CJumpCmd               = 0x08LL;
    const Cosmos::ulong64 CJumpCmdMask           = 0xFFLL;
    const Cosmos::ulong64 CJumpCmdShft           = 56LL;

    const Cosmos::ulong64 CJumpLeNoLog           = 0x0LL;
    const Cosmos::ulong64 CJumpLeBrFalse         = 0x1LL;
    const Cosmos::ulong64 CJumpLeBrTrue          = 0x2LL;
    const Cosmos::ulong64 CJumpLeAlways          = 0x3LL;
    const Cosmos::ulong64 CJumpLeMask            = 0x3LL;
    const Cosmos::ulong64 CJumpLeShft            = 30LL;

    const Cosmos::ulong64 CJumpCondEvFlg0        = 0x0LL;
    const Cosmos::ulong64 CJumpCondEvFlg1        = 0x1LL;
    const Cosmos::ulong64 CJumpCondEvFlg2        = 0x2LL;
    const Cosmos::ulong64 CJumpCondEvFlg3        = 0x3LL;
    const Cosmos::ulong64 CJumpCondTm1Done       = 0x4LL;
    const Cosmos::ulong64 CJumpCondTm2Done       = 0x5LL;
    const Cosmos::ulong64 CJumpCondStatRslt0     = 0x6LL;
    const Cosmos::ulong64 CJumpCondStatRslt1     = 0x7LL;
    const Cosmos::ulong64 CJumpCondLpCntr0       = 0x8LL;
    const Cosmos::ulong64 CJumpCondLpCntrNon0    = 0x9LL;
    const Cosmos::ulong64 CJumpCondMask          = 0xFLL;
    const Cosmos::ulong64 CJumpCondShft          = 24LL;

    const Cosmos::ulong64 CJumpInBrAddrMask      = 0x1FFFFFLL;
    const Cosmos::ulong64 CJumpInBrAddrShft      = 32LL;
    
    const unsigned int    CJumpInBrAddrMax = 
                          CJumpInBrAddrMask; // 2097151

    //--------------------------------------------------------
    // Halt  [63:56] = Cmd = 0xFF
    //--------------------------------------------------------
    const Cosmos::ulong64 HaltCmd                = 0xFFLL;
    const Cosmos::ulong64 HaltCmdMask            = 0xFFLL;
    const Cosmos::ulong64 HaltCmdShft            = 56LL;

} // end namespace SEQ

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace MFIFO {
    
    //--------------------------------------------------------
    // Measurement FIFO Log
    //--------------------------------------------------------

    //--------------------------------------------------------
    // Shared Values
    //--------------------------------------------------------
    const Cosmos::ulong64 TypeMask               = 0xFFLL;
    const Cosmos::ulong64 TypeShft               = 56LL;

    //--------------------------------------------------------
    // Start    [63:56] = Type = 0x00
    //          [32:52] = Current Instruction Offset
    //          [19:00] = RTC Count
    //--------------------------------------------------------
    const Cosmos::ulong64 StartType              = 0x00LL;

    const Cosmos::ulong64 StartCioMask           = 0x1FFFFFLL;
    const Cosmos::ulong64 StartCioShft           = 32LL;

    const Cosmos::ulong64 StartRtcMask           = 0xFFFFFLL;
    const Cosmos::ulong64 StartRtcShft           = 00LL;

    //--------------------------------------------------------
    // Read32   [63:56] = Type = 0x01
    //          [55:32] = Reg Address: /Rscr/Func (includes xx)
    //          [31:00] = Data
    //--------------------------------------------------------
    const Cosmos::ulong64 Read32Type             = 0x01LL;

    const Cosmos::ulong64 Read32RegAddrMask      = 0xFFFFFFLL;
    const Cosmos::ulong64 Read32RegAddrShft      = 32LL;

    const Cosmos::ulong64 Read32DataMask         = 0xFFFFFFFFLL;
    const Cosmos::ulong64 Read32DataShft         = 00LL;

    //--------------------------------------------------------
    // Additional read type for the 3 different read types
    //--------------------------------------------------------
    const Cosmos::ulong64 RegRdType              = 0x01LL;
    const Cosmos::ulong64 IndRdType              = 0x02LL;
    const Cosmos::ulong64 DmaRdType              = 0x03LL;

    const Cosmos::ulong64 ReadTypeMask           = 0xFFLL;
    const Cosmos::ulong64 ReadTypeShft           = 00LL;

    //--------------------------------------------------------
    // PauseFor [63:56] = Type = 0x07
    //          [32:52] = Current Instruction Offset
    //          [31:30] = LE
    //          [27:24] = Cond
    //          [19:00] = RTC Count
    //--------------------------------------------------------
    const Cosmos::ulong64 PauseForType           = 0x07LL;

    const Cosmos::ulong64 PauseForCioMask        = 0x1FFFFFLL;
    const Cosmos::ulong64 PauseForCioShft        = 32LL;

    const Cosmos::ulong64 PauseForLeNoLog        = 0x1LL;
    const Cosmos::ulong64 PauseForLeBrFalse      = 0x0LL;
    const Cosmos::ulong64 PauseForLeMask         = 0x3LL;
    const Cosmos::ulong64 PauseForLeShft         = 30LL;

    const Cosmos::ulong64 PauseForCondEvFlg0     = 0x0LL;
    const Cosmos::ulong64 PauseForCondEvFlg1     = 0x1LL;
    const Cosmos::ulong64 PauseForCondEvFlg2     = 0x2LL;
    const Cosmos::ulong64 PauseForCondEvFlg3     = 0x3LL;
    const Cosmos::ulong64 PauseForCondTm1Done    = 0x4LL;
    const Cosmos::ulong64 PauseForCondTm2Done    = 0x5LL;
    const Cosmos::ulong64 PauseForCondMask       = 0xFLL;
    const Cosmos::ulong64 PauseForCondShft       = 24LL;

    const Cosmos::ulong64 PauseForRtcMask        = 0xFFFFFLL;
    const Cosmos::ulong64 PauseForRtcShft        = 00LL;

    //--------------------------------------------------------
    // CJump    [63:56] = Type = 0x08
    //          [52:32] = Next Instruction Offset
    //          [31:30] = LE
    //          [29:28] = BC
    //          [27:24] = Cond
    //          [19:00] = RTC Count
    //--------------------------------------------------------
    const Cosmos::ulong64 CJumpType              = 0x08LL;

    const Cosmos::ulong64 CJumpNio               = 0x00LL;
    const Cosmos::ulong64 CJumpNioMask           = 0x1FFFFFLL;
    const Cosmos::ulong64 CJumpNioShft           = 32LL;

    const Cosmos::ulong64 CJumpLeNoLog           = 0x0LL;
    const Cosmos::ulong64 CJumpLeBrFalse         = 0x1LL;
    const Cosmos::ulong64 CJumpLeBrTrue          = 0x2LL;
    const Cosmos::ulong64 CJumpLeAlways          = 0x3LL;
    const Cosmos::ulong64 CJumpLeMask            = 0x3LL;
    const Cosmos::ulong64 CJumpLeShft            = 30LL;

    const Cosmos::ulong64 CJumpBcFalse           = 0x0LL;
    const Cosmos::ulong64 CJumpBcTrue            = 0x1LL;
    const Cosmos::ulong64 CJumpBcMask            = 0x3LL;
    const Cosmos::ulong64 CJumpBcShft            = 28LL;

    const Cosmos::ulong64 CJumpCondEvFlg0        = 0x0LL;
    const Cosmos::ulong64 CJumpCondEvFlg1        = 0x1LL;
    const Cosmos::ulong64 CJumpCondEvFlg2        = 0x2LL;
    const Cosmos::ulong64 CJumpCondEvFlg3        = 0x3LL;
    const Cosmos::ulong64 CJumpCondTm1Done       = 0x4LL;
    const Cosmos::ulong64 CJumpCondTm2Done       = 0x5LL;
    const Cosmos::ulong64 CJumpCondStatRslt0     = 0x6LL;
    const Cosmos::ulong64 CJumpCondStatRslt1     = 0x7LL;
    const Cosmos::ulong64 CJumpCondLpCntr0       = 0x8LL;
    const Cosmos::ulong64 CJumpCondLpCntrNon0    = 0x9LL;
    const Cosmos::ulong64 CJumpCondMask          = 0xFLL;
    const Cosmos::ulong64 CJumpCondShft          = 24LL;

    const Cosmos::ulong64 CJumpRtcMask           = 0xFFFFFLL;
    const Cosmos::ulong64 CJumpRtcShft           = 00LL;

    //--------------------------------------------------------
    // Halt     [63:56] = Type = 0xFx
    //          [59:56] = Halt Condition
    //          [32:52] = Current Instruction Offset
    //          [19:00] = RTC Count
    //--------------------------------------------------------
    const Cosmos::ulong64 HaltType               = 0xF0LL;

    const Cosmos::ulong64 HaltCondNormal         = 0x0LL;
    const Cosmos::ulong64 HaltCondCpuHalt        = 0x1LL;
    const Cosmos::ulong64 HaltCondTimeout        = 0x2LL;
    const Cosmos::ulong64 HaltCondIllegal        = 0x3LL;
    const Cosmos::ulong64 HaltCondRdInvalid      = 0x4LL;
    const Cosmos::ulong64 HaltCondMask           = 0xFLL;
    const Cosmos::ulong64 HaltCondShft           = 56LL;

    const Cosmos::ulong64 HaltCioMask            = 0x1FFFFFLL;
    const Cosmos::ulong64 HaltCioShft            = 32LL;

    const Cosmos::ulong64 HaltRtcMask            = 0xFFFFFLL;
    const Cosmos::ulong64 HaltRtcShft            = 00LL;

    const unsigned int MAX_MFIFO_RESULTS = 128; // MFifo = 256x32 and we store 64-bit results

} // end namespace MFIFO

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace SDRAM {

    //--------------------------------------------------------
    // SDRAM
    //--------------------------------------------------------
    const unsigned int MAX_INSTR = 0x200000; // max num of 64-bit instructions

    unsigned getBinSize(unsigned int memSize)
    {
        if(memSize < 3) 
            return memSize; // memSize == binSize
        unsigned int v(memSize-1), r = 0;
        while (v >>= 1) r++;
        return 0x2 << r;
    }

    unsigned int getAlignedStartAddr(unsigned int addr, unsigned int binSize)
    {
        return (((addr-1)/binSize)+1)*binSize;
    }

} // end namespace SDRAM

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace {

    //-----------------------------------------------------------------------------
    void displayField(unsigned int val, const char* name, unsigned int mask, unsigned int offset)
    {
        unsigned int field = (val & mask) >> offset;
        std::cout << "  - " << name << " = 0x" << std::hex << field << std::dec << std::endl;
    }

#if ENABLE_DEBUG
    void debugField(unsigned int val, const char* name, unsigned int mask, unsigned int offset)
    {
        unsigned int field = (val & mask) >> offset;
        std::cout << name << " = 0x" << std::hex << field << std::dec << std::endl;
    }
#else
    void debugField(unsigned int, const char*, unsigned int, unsigned int)
    {}
#endif


    //-----------------------------------------------------------------------------
    bool checkField(unsigned int val, const char* name, unsigned int mask, unsigned int offset, unsigned int expect, std::ostream &errDetail) 
    {
        debugField(val, name, mask, offset);
        unsigned int field = (val & mask) >> offset; 
        bool match(field==expect);
        if(!match) {
            errDetail << name 
                      << " expected 0x" << std::hex << expect << std::dec
                      << " found 0x" << std::hex << field  << std::dec
                      << ". ";
        }
        return match;
    }

    //-----------------------------------------------------------------------------
    bool checkMFifoExpect(Cosmos::ulong64 dsqMfifoVal, Cosmos::ulong64 expect, Cosmos::ulong64 &dsqMfifoType, std::ostream &errDetail) 
    {
        using namespace MFIFO;
        Cosmos::ulong64 expectedType(0);
        expectedType = (expect      >> TypeShft) & TypeMask;
        dsqMfifoType = (dsqMfifoVal >> TypeShft) & TypeMask;

        bool match(dsqMfifoType == expectedType);
#if ENABLE_DEBUG
        std::cout << "checkMFifoExpect: expected = 0x" << std::hex << expectedType
                  << " dsqMfifoType = 0x" << dsqMfifoType << std::dec << std::endl;
#endif
        if(!match) {
            errDetail << "expectedType = 0x" << std::hex << expectedType
                      << " dsqMfifoType = 0x" << dsqMfifoType << std::dec << std::endl;
        }
        return match;
    }

    //-----------------------------------------------------------------------------
#if ENABLE_DEBUG
    void debugMFifoField(Cosmos::ulong64 val, const char* name, Cosmos::ulong64 mask, Cosmos::ulong64 shift)
    {
        unsigned int field = (val >> shift) & mask;
        std::cout << name << " = 0x" << std::hex << field << std::dec << std::endl;
    }
#endif

    //-----------------------------------------------------------------------------
    Cosmos::ulong64 getMFifoField(Cosmos::ulong64 val, Cosmos::ulong64 mask, Cosmos::ulong64 shift)
    {
        return (val >> shift) & mask;
    }

    //-----------------------------------------------------------------------------
    void processMfifoStart(Cosmos::ulong64 dsqMfifo)
    {
#if ENABLE_DEBUG
        using namespace MFIFO;
        std::cout << "processMfifoStart dsqMfifo "
                  << "= 0x" << std::setfill ('0') << std::setw(16) << std::hex << dsqMfifo
                  << std::dec << std::endl;
        debugMFifoField(dsqMfifo, "StartCio     ", StartCioMask,      StartCioShft);
        debugMFifoField(dsqMfifo, "StartRtc     ", StartRtcMask,      StartRtcShft);
#endif
    }

    //-----------------------------------------------------------------------------
    void processMfifoRead32RegRd(Cosmos::ulong64 dsqMfifo, Cosmos::ArrayOfInt &rdArr, unsigned int rdIndex)
    {
        using namespace MFIFO;
#if ENABLE_DEBUG
        std::cout << "processMfifoRead32RegRd dsqMfifo "
                  << "= 0x" << std::setfill ('0') << std::setw(16) << std::hex << dsqMfifo
                  << std::dec << " rdIndex " << rdIndex << std::endl;

        debugMFifoField(dsqMfifo, "Read32RegAddr", Read32RegAddrMask, Read32RegAddrShft);
        debugMFifoField(dsqMfifo, "Read32Data   ", Read32DataMask,    Read32DataShft);
#endif
        rdArr[rdIndex] = static_cast<unsigned int>((dsqMfifo & Read32DataMask) >> Read32DataShft);
    }

    //-----------------------------------------------------------------------------
    void processMfifoRead32IndRd(Cosmos::ulong64 dsqMfifo, std::vector<int*>& indRdVec, unsigned int rdIndex)
    {
        using namespace MFIFO;
#if ENABLE_DEBUG
        std::cout << "processMfifoRead32IndRd dsqMfifo "
                  << "= 0x" << std::setfill ('0') << std::setw(16) << std::hex << dsqMfifo
                  << std::dec << " rdIndex " << rdIndex << std::endl;

        debugMFifoField(dsqMfifo, "Read32RegAddr", Read32RegAddrMask, Read32RegAddrShft);
        debugMFifoField(dsqMfifo, "Read32Data   ", Read32DataMask,    Read32DataShft);
#endif
        unsigned int data = static_cast<unsigned int>((dsqMfifo & Read32DataMask) >> Read32DataShft);
        *(indRdVec[rdIndex]) = data;
    }

    //-----------------------------------------------------------------------------
    void processMfifoRead32DmaRd(Cosmos::ulong64 dsqMfifo, std::vector<int*>& dmaRdVec, unsigned int rdIndex)
    {
        using namespace MFIFO;
#if ENABLE_DEBUG
        std::cout << "processMfifoRead32DmaRd dsqMfifo "
                  << "= 0x" << std::setfill ('0') << std::setw(16) << std::hex << dsqMfifo
                  << std::dec << " rdIndex " << rdIndex << std::endl;

        debugMFifoField(dsqMfifo, "Read32RegAddr", Read32RegAddrMask, Read32RegAddrShft);
        debugMFifoField(dsqMfifo, "Read32Data   ", Read32DataMask,    Read32DataShft);

        std::cout << "(dmaRdVec[rdIndex]) " << (dmaRdVec[rdIndex]) << std::endl;
#endif
        unsigned int data = static_cast<unsigned int>((dsqMfifo & Read32DataMask) >> Read32DataShft);
        *(dmaRdVec[rdIndex]) = data;
    }

    //-----------------------------------------------------------------------------
    void processMfifoPauseFor(Cosmos::ulong64 dsqMfifo)
    {
#if ENABLE_DEBUG
        using namespace MFIFO;
        std::cout << "processMfifoPauseFor dsqMfifo "
                  << "= 0x" << std::setfill ('0') << std::setw(16) << std::hex << dsqMfifo
                  << std::dec << std::endl;
        debugMFifoField(dsqMfifo, "PauseForCio  ", PauseForCioMask,   PauseForCioShft);
        debugMFifoField(dsqMfifo, "PauseForCond ", PauseForCondMask,  PauseForCondShft);
        debugMFifoField(dsqMfifo, "PauseForRtc  ", PauseForRtcMask,   PauseForRtcShft);
#endif
    }

    //-----------------------------------------------------------------------------
    void processMfifoCJump(Cosmos::ulong64 dsqMfifo)
    {
#if ENABLE_DEBUG
        using namespace MFIFO;
        std::cout << "processMfifoCJump dsqMfifo "
                  << "= 0x" << std::setfill ('0') << std::setw(16) << std::hex << dsqMfifo
                  << std::dec << std::endl;
        debugMFifoField(dsqMfifo, "CJumpNio     ", CJumpNioMask,      CJumpNioShft);
        debugMFifoField(dsqMfifo, "CJumpLe      ", CJumpLeMask,       CJumpLeShft);
        debugMFifoField(dsqMfifo, "CJumpBc      ", CJumpBcMask,       CJumpBcShft);
        debugMFifoField(dsqMfifo, "CJumpCond    ", CJumpCondMask,     CJumpCondShft);
        debugMFifoField(dsqMfifo, "CJumpRtc     ", CJumpRtcMask,      CJumpRtcShft);
#endif
    }

    //-----------------------------------------------------------------------------
    Cosmos::ulong64 processMfifoHalt(Cosmos::ulong64 dsqMfifo)
    {
        using namespace MFIFO;
#if ENABLE_DEBUG
        std::cout << "processMfifoHalt dsqMfifo "
                  << "= 0x" << std::setfill ('0') << std::setw(16) << std::hex << dsqMfifo
                  << std::dec << std::endl;
        debugMFifoField(dsqMfifo, "HaltCond     ", HaltCondMask,      HaltCondShft);
        debugMFifoField(dsqMfifo, "HaltCio      ", HaltCioMask,       HaltCioShft);
        debugMFifoField(dsqMfifo, "HaltRtc      ", HaltRtcMask,       HaltRtcShft);
#endif
        return getMFifoField(dsqMfifo, HaltCondMask, HaltCondShft);
    }

    //--------------------------------------
    //--------------------------------------
    // Development and test variables
    char *mfifoForceDma(getenv("MFIFO_FORCE_DMA"));
    bool g_MfifoForceDma()
    {
        return mfifoForceDma != NULL;
    }

}; // end namespace

//------------------------------------------------------------------------------
//  Data Sequencer control logic
//
//  http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/CPIn/Phx_CPIn_FS.doc Rev 1.113
//
//  3.7.1 Control interface
//
//  The Data Sequencer control logic is managed with a simple control interface 
//  through the Segment Control (Page0) registers as detailed in Section 6.3.1, where:
//
//  Typical data sequence usage is composed of the following steps:
//
//  1. Calculate the sequence size and required alignment by finding 
//     the power of two large enough to contain the complete sequence. 
//     For example, a 10 instruction sequence must be aligned to a 
//     16 instruction word (128-byte) boundary. 
//     The required number of least significant bits that must be zero 
//     in the DSQ_CTL.OFST value can be calculated by calculating 
//     Ceiling[ln(x)/ln(2)] where x is the number of instructions in the sequence.
//
//  2. Load sequence table into SDRAM memory (via Segment 1- Page0 memory hydrant) 
//     starting from the base address calculated above.
//
//  3. Write DSQ_BASE to point to the selected sequence table. 
//     Since instruction offsets are ORed with DSQ_BASE, the same program 
//     can be executed from different places by modifying DSQ_BASE.
//
//  4. Flush the MFIFO by writing a 1 to DSQ_CTL.FL_MF.
//
//  5. If needed, program the DMA engine to unload the MFIFO and enable it.
//
//  6. Write DSQ_CTL with the starting offset relative to DSQ_BASE, 
//     setting DSQ_CTL.EN to one to enable the DataSequencer.
//
//  7. Start other test activities, including possible Test-start event(s).
//
//  8. Wait for completion, with final results in CPU memory or local in the MFifo.
//
//  9. Read and analyze results, handling fault conditions as appropriate.
//
//  10.Extract user read data from the measurement FIFO logged results and return to user.
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
EventFlagItem::EventFlagItem(CpiRegBus &bus, const std::string& name): 
    Item(name), _cpiRegBus(bus)
{
#if ENABLE_DEBUG
    std::cout << "EventFlagItem::EventFlagItem this " << this << std::endl;
#endif
}

//------------------------------------------------------------------------------
EventFlagItem::~EventFlagItem()
{
#if ENABLE_DEBUG
    std::cout << "EventFlagItem::~EventFlagItem() this " << this << std::endl;
#endif
}

//------------------------------------------------------------------------------
bool EventFlagItem::isSet() const
{
#if ENABLE_DEBUG
    std::cout << "EventFlagItem::isSet() this " << this << std::endl;
#endif
    return false;
}

//------------------------------------------------------------------------------
bool EventFlagItem::operator==(const Item& itm) const
{
#if ENABLE_DEBUG
    std::cout << "EventFlagItem::operator==() this " << this << std::endl;
#endif
    const EventFlagItem *rhs(dynamic_cast<const EventFlagItem*>(&itm));
    return this == rhs; // EventFlagItems are registered items, so simply check pointers.
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiDataSequencer::EventFlagTag::EventFlagTag(unsigned int usDly) :
    Tag(usDly)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSequencer::EventFlagTag::EventFlagTag this " << this << std::endl;
#endif
}

//------------------------------------------------------------------------------
CpiDataSequencer::EventFlagTag::~EventFlagTag()
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSequencer::EventFlagTag::~EventFlagTag() this " << this << std::endl;
#endif
}

//------------------------------------------------------------------------------
bool CpiDataSequencer::EventFlagTag::canMerge(Cosmos::MicroSecDelay::DelayItem*)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "EventFlagTag::canMerge() illegal operation", "");
}

//------------------------------------------------------------------------------
int CpiDataSequencer::EventFlagTag::resolveDelay(bool okToSuspend)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "EventFlagTag::resolveDelay() illegal operation", "");
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiDataSequencer::CpiDataSequencer(Core::Register &reg,
                                   CpiRegBus &regBus,
                                   CpiDataSeqManager &cpiDataSeqManager) :
    DataSequencer(reg),
    _cpiRegBus(regBus), _cpiDataSeqManager(cpiDataSeqManager),
    _dataSequencerState(Core::DataSequencer::Uninitialized),
    _memSize(0), _startAddr(0), _expExecTimeUs(0)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSequencer::CpiDataSequencer this " << this << std::endl;
#endif
}

//------------------------------------------------------------------------------
CpiDataSequencer::~CpiDataSequencer()
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSequencer::~CpiDataSequencer() this " << this << std::endl;
#endif
}

//------------------------------------------------------------------------------
Core::DataSequencer::State CpiDataSequencer::getState() const
{ 
    return _dataSequencerState;
}

//------------------------------------------------------------------------------
void CpiDataSequencer::addState(Core::DataSequencer::State state)
{ 
    _dataSequencerState = static_cast<State>(_dataSequencerState | state);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::setState(Core::DataSequencer::State state)
{ 
    _dataSequencerState = state;
}

//------------------------------------------------------------------------------
namespace {

    const Cosmos::PooledString _psDatSeq("DataSeq");
    const Cosmos::BitMask EvGenAlloc("1-3");  // CpiDataSequencer::_allocMask Used for EvGen(1..3)   // DoneA as generator uses item 0
    const Cosmos::BitMask EvWaitAlloc("5-7"); // CpiDataSequencer::_allocMask Used for EvWait(5..7); // DoneA as actor uses item 4

    const Core::EventMessage::Intent *getIntent(const Core::EventMessage::IntentList &intentList, const Core::ResourceId& rsrcId) 
    {
        for(auto itr(intentList.begin()), etr(intentList.end()); itr != etr; ++itr) {
            const Core::EventMessage::Intent *intent(*itr);
            if(intent && intent->getResource().hasIntersect(rsrcId))
                return intent;
        }
        return 0;
    }

    std::string findAttribute(const Core::EventMessage::Intent::AttributeMap &at, Cosmos::PooledString name) 
    {
        Core::EventMessage::Intent::AttributeMap::const_iterator itr(at.find(name));
        if ((itr == at.end()) || (itr->second.size() != 1)) return "";
        return itr->second.begin()->cString();
    }
}

//------------------------------------------------------------------------------
bool CpiDataSequencer::hasEventGenAvailable() const
{
    return !_allocMask.fullyContains(EvGenAlloc);
}

//------------------------------------------------------------------------------
std::string CpiDataSequencer::allocateEventGen() {
    int id = (EvGenAlloc - _allocMask).first();
    if (id < 0) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::allocateEventGen: allocation error",
                     detail.str());
    }
    _allocMask += id; // Alloc first free id.

    switch(id) { // DoneA as generator uses item 0
    case 1: return "HwEvent=SyncB";
    case 2: return "HwEvent=SyncC";
    case 3: return "HwEvent=SyncD";
    default: return "BadEvGen";
    }
}

//------------------------------------------------------------------------------
bool CpiDataSequencer::hasEventWaitAvailable() const
{
    return !_allocMask.fullyContains(EvWaitAlloc);
}

//------------------------------------------------------------------------------
std::string CpiDataSequencer::allocateEventWait()
{
    int id = (EvWaitAlloc - _allocMask).first();
    if (id <0) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::allocateEventWait: allocation error",
                     detail.str());
    }
    _allocMask += id; // Alloc first free id.
    switch(id) { // DoneA as actor uses item 4
    case 5: return "HwEvent=SyncB";
    case 6: return "HwEvent=SyncC";
    case 7: return "HwEvent=SyncD";
    default: return "BadEventWait";
    }
}

//------------------------------------------------------------------------------
void CpiDataSequencer::addEventGen(Core::EventMessage &ev)
{
    Phoenix::ImaEvent *iev(dynamic_cast<Phoenix::ImaEvent*>(&ev));
    if (!iev) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventGen: Unrecognized event message",
                     detail.str());
    }
    if (!iev->isDependent()) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventGen: Event message is not dependent",
                     detail.str());
    }

    const Core::EventMessage &emDependsOn(iev->getDependsOn());
    const Phoenix::ImaEvent *ievDependsOn(dynamic_cast<const Phoenix::ImaEvent*>(&emDependsOn));
    if(!ievDependsOn) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventGen: Unrecognized depends-on event message",
                     detail.str());
    }
    if(ievDependsOn->getType() != ImaEvent::EOpEvent) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " Depends-on EventMessage = " << ievDependsOn->getName()
               << " type is \""  << ievDependsOn->typeName(ievDependsOn->getType()) << "\" (" << ievDependsOn->getType() << ")."
               << " Expected \"" << ievDependsOn->typeName(ImaEvent::EOpEvent) << "\" (" << ImaEvent::EOpEvent << ")."
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventGen: Non-supported event message type",
                     detail.str());
    }

    const Core::ResourceId *myRsrcId(&_cpiRegBus.getRsrcId());
    if (myRsrcId->getMask().empty()) // Must be CPId or CPIx based instrument, use instrument managed group.
        myRsrcId = &_cpiRegBus.getInstrInfo().getManagedResources();
    const Core::EventMessage::Intent *intent(getIntent(iev->getGenerationIntent(), *myRsrcId));
    if (!intent) {
        intent = new Core::EventMessage::Intent(_psDatSeq, *myRsrcId, allocateEventGen());
        iev->addIntent(intent, false); // false -> is generator
    }
    std::string genCode = findAttribute(intent->getAttributes(), Cosmos::PooledString("HwEvent"));
    if (genCode.size() != 5) { // Expect string of SyncB..D.
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << " genCode = " << genCode
               << " Expected SyncX. where X = B,C,D"
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventGen: Unexpected genCode",
                     detail.str());
    }
    int evId = genCode[4] - 'A'; // should return 1,2,or 3

    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+

    // This write must be made by _cpiRegBus
    Core::RegisterBus &myBus(_regBus());
    setRegisterBus(_cpiRegBus);
    write(EVGEN, EVGEN_EV_WE | ((1 << (evId + EVGEN_EV_OFFSET)) & EVGEN_EV));
    setRegisterBus(myBus);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::addEventWait(unsigned int usTimeout, Core::EventMessage &ev)
{
    Phoenix::ImaEvent *iev(dynamic_cast<Phoenix::ImaEvent*>(&ev));
    if (!iev) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventWait: Unrecognized event message",
                     detail.str());
    }
    if (!iev->isDependent()) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventWait: Event message is not dependent",
                     detail.str());
    }

    const Core::EventMessage &emDependsOn(iev->getDependsOn());
    const Phoenix::ImaEvent *ievDependsOn(dynamic_cast<const Phoenix::ImaEvent*>(&emDependsOn));
    if(!ievDependsOn) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventWait: Unrecognized depends-on event message",
                     detail.str());
    }
    if(ievDependsOn->getType() != ImaEvent::EOpEvent) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " Depends-on EventMessage = " << ievDependsOn->getName()
               << " type is \""  << ievDependsOn->typeName(ievDependsOn->getType()) << "\" (" << ievDependsOn->getType() << ")."
               << " Expected \"" << ievDependsOn->typeName(ImaEvent::EOpEvent) << "\" (" << ImaEvent::EOpEvent << ")."
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventWait: Non-supported event message type",
                     detail.str());
    }

    const Core::ResourceId *myRsrcId(&_cpiRegBus.getRsrcId());
    if (myRsrcId->getMask().empty()) // Must be CPId or CPIx based instrument, use instrument managed group.
        myRsrcId = &_cpiRegBus.getInstrInfo().getManagedResources();
    const Core::EventMessage::Intent *intent(getIntent(iev->getActionIntent(),*myRsrcId));
    if (!intent) {
        intent = new Core::EventMessage::Intent(_psDatSeq, *myRsrcId, allocateEventWait());
        iev->addIntent(intent, true); // true -> is actor
    }
    std::string waitCode = findAttribute(intent->getAttributes(), Cosmos::PooledString("HwEvent"));
    if (waitCode.size() != 5) { // Expect string of SyncB..D.
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " EventMessage = " << ev.getName()
               << " waitCode = " << waitCode
               << " Expected SyncX. where X = B,C,D"
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSequencer::addEventWait: Unexpected waitCode",
                     detail.str());
    }
    int waitId = waitCode[4] - 'A'; // should return 1,2,or 3

    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+

    int signedTimeout(usTimeout);
    unsigned int to(signedTimeout < 0 ? SEQ::InitTimerDelayMaxUs : usTimeout);
    Core::HwStatus::Event* doneEvent(_cpiDataSeqManager.getDoneEvent(waitId));
    if(doneEvent == NULL)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiDataSequencer::addEventWait: _capDataSeqManager.getDoneEvent returned NULL pointer",
                     ("id= "+waitId));

    Core::HwStatus::TagPtr tag;
    switch (waitId) { // _managedEventFlagTag0 is reserved for addSyncPoint
    case 1: 
        if(!_managedEventFlagTag1.valid())
            _managedEventFlagTag1 = new EventFlagTag(0);
        tag = _managedEventFlagTag1;
        break;
    case 2: 
        if(!_managedEventFlagTag2.valid())
            _managedEventFlagTag2 = new EventFlagTag(0);
        tag = _managedEventFlagTag2;
        break;
    case 3: 
        if(!_managedEventFlagTag3.valid())
            _managedEventFlagTag3 = new EventFlagTag(0);
        tag = _managedEventFlagTag3;
        break;
    default: 
        // !tag.valid() will catch this condition
        break;
    }

    if(!tag.valid())
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiDataSequencer::addEventWait TagPtr initialization failed", "");

    tag->append(*doneEvent, to);
    waitForTag(tag);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::addSyncPoint(bool isStart)
{
    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+

    Core::HwStatus::Event* doneEvent(_cpiDataSeqManager.getDoneEvent(0));
    if(doneEvent == NULL)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiDataSequencer::addSyncPoint: _capDataSeqManager.getEvent returned NULL pointer",
                     ("id= 0"));

    if(!_managedEventFlagTag0.valid())
        _managedEventFlagTag0 = new EventFlagTag(0);
    Core::HwStatus::TagPtr tag;
    tag = _managedEventFlagTag0;
    tag->append(*doneEvent, 0);

    if (!isStart) {  // This write must be made by _cpiRegBus
        Core::RegisterBus &myBus(_regBus());
        setRegisterBus(_cpiRegBus);
        write(EVGEN, EVGEN_DONE_WE | ((0 << EVGEN_DONE_OFFSET) & EVGEN_DONE));
        setRegisterBus(myBus);
    }
    waitForTag(tag);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::loadSequenceHw(Core::HWContext& hwc, Core::EventMessage& em)
{
    const Core::ResourceId *myRsrcId(&_cpiRegBus.getRsrcId());
    if (myRsrcId->getMask().empty()) // Must be CPId or CPIx based instrument, use instrument managed group.
        myRsrcId = &_cpiRegBus.getInstrInfo().getManagedResources();
    if (!getIntent(em.getActionIntent(),*myRsrcId)) { 
        em.addIntent(new Core::EventMessage::Intent(_psDatSeq, *myRsrcId, "HwEvent=DoneA"), true);  // DataSequence sync point hard-coded for DoneA.
        em.addIntent(new Core::EventMessage::Intent(_psDatSeq, *myRsrcId, "HwEvent=DoneA"), false); // Generate
    }

    _cpiDataSeqManager.loadSequence(hwc, *this);
}

//------------------------------------------------------------------------------
Core::HwStatus::TagPtr CpiDataSequencer::startSequenceHw(Core::HWContext& hwc, int usTimeout)
{
    int expExecTimeUs = _cpiDataSeqManager.startSequence(hwc, *this);
    expExecTimeUs = (expExecTimeUs > usTimeout) ? expExecTimeUs : usTimeout;

    // hw started, return busy active Tag object.
    Core::HwStatus::TagPtr tag = _cpiRegBus.getTag(0);
    tag->append(Core::HwStatus::Event(_cpiRegBus.getStatusItem(CpiSegX_Mirror::DSQ_BUSY), Core::HwStatus::IsSet), expExecTimeUs);
    return tag;
}

//------------------------------------------------------------------------------
Core::HwStatus::TagPtr CpiDataSequencer::getSequenceDone(Core::HWContext& hwc, int usTimeout)
{
    Core::HwStatus::TagPtr tag = _cpiRegBus.getTag(0);
    tag->append(Core::HwStatus::Event(_cpiRegBus.getStatusItem(CpiSegX_Mirror::DSQ_BUSY), Core::HwStatus::IsClear), usTimeout);
    return tag;
}

//------------------------------------------------------------------------------
void CpiDataSequencer::checkHwStatus(Core::HWContext& hwc, bool &busy, bool &timedOut) const
{
    _cpiDataSeqManager.checkHwStatus(hwc, busy, timedOut);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::processSequenceHw(Core::HWContext& hwc, Cosmos::ArrayOfInt &rdArr)
{
    _cpiDataSeqManager.processSequence(hwc, *this, rdArr);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::stopSequence(Core::HWContext& hwc)
{
    _cpiDataSeqManager.stopSequence(hwc);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::runFromFile(Core::HWContext& hwc, const std::string &f)
{
    _cpiDataSeqManager.runFromFile(hwc, f);
}

//------------------------------------------------------------------------------
void CpiDataSequencer::display(Core::HWContext &hwc) const
{
    DataSequencer::display(hwc); // call base class method first

    std::cout << "  CpiDataSequencer::display this " << this << std::endl;

    std::cout << "  _cpiRegBus.getInstrInfo().getPathName() = " << _cpiRegBus.getInstrInfo().getPathName() << std::endl;
    std::cout << "  _cpiRegBus.getInstrInfo().getSlotId() = " << _cpiRegBus.getInstrInfo().getSlotId() << std::endl;
    std::cout << "  _cpiRegBus.getSegId() = " << _cpiRegBus.getSegId() << std::endl;
    std::cout << "  getExpExecTimeUs() = " << getExpExecTimeUs() << std::endl;
    std::cout << "  hasEventGenAvailable()  = " << hasEventGenAvailable() << std::endl;
    std::cout << "  hasEventWaitAvailable() = " << hasEventWaitAvailable() << std::endl;
    std::cout << "  _allocMask              = " << _allocMask << std::endl;
    std::cout << "  getState()     = 0x" << std::hex << std::setfill ('0') << std::setw(8) << getState()     << std::dec << std::endl;
    std::cout << "  getStartAddr() = 0x" << std::hex << std::setfill ('0') << std::setw(8) << getStartAddr() << std::dec << std::endl;
    std::cout << "  getMemSize()   = 0x" << std::hex << std::setfill ('0') << std::setw(8) << getMemSize()   << std::dec << std::endl;
    std::cout << "  getNextAddr()  = 0x" << std::hex << std::setfill ('0') << std::setw(8) << getNextAddr()  << std::dec << std::endl;

    {
        using namespace CPIN_ONLY::SEG1::CPIN;
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_cpiRegBus.tracedSelf());

        unsigned int dsqBase = reg.read(DSQ_BASE);
        std::cout << "  DSQ_BASE       = 0x" << std::hex << std::setfill ('0') << std::setw(8) << dsqBase << std::dec << std::endl;
        displayField(dsqBase, "DSQ_BASE_BNK     ", DSQ_BASE_BNK,     DSQ_BASE_BNK_OFFSET);
        displayField(dsqBase, "DSQ_BASE_OFST    ", DSQ_BASE_OFST,    DSQ_BASE_OFST_OFFSET);

        unsigned int dsqCtl = reg.read(DSQ_CTL);
        std::cout << "  DSQ_CTL        = 0x" << std::hex << std::setfill ('0') << std::setw(8) << dsqCtl << std::dec << std::endl;
        displayField(dsqCtl, "DSQ_CTL_DMAEN     ", DSQ_CTL_DMAEN,    DSQ_CTL_DMAEN_OFFSET);
        displayField(dsqCtl, "DSQ_CTL_EN        ", DSQ_CTL_EN,       DSQ_CTL_EN_OFFSET);
        displayField(dsqCtl, "DSQ_CTL_OFST      ", DSQ_CTL_OFST,     DSQ_CTL_OFST_OFFSET);

        unsigned int dsqMctr = reg.read(DSQ_MCTR);
        std::cout << "  DSQ_MCTR       = 0x" << std::hex << std::setfill ('0') << std::setw(8) << dsqMctr << std::dec << std::endl;
        displayField(dsqMctr, "DSQ_MCTR_CNT     ", DSQ_MCTR_CNT,     DSQ_MCTR_CNT_OFFSET);

        unsigned int dsqMem_p = reg.read(DSQ_MEM_P);
        std::cout << "  DSQ_MEM_P      = 0x" << std::hex << std::setfill ('0') << std::setw(8) << dsqMem_p << std::dec << std::endl;
        displayField(dsqMem_p, "DSQ_MEM_P_BNK   ", DSQ_MEM_P_BNK,     DSQ_MEM_P_BNK_OFFSET);
        displayField(dsqMem_p, "DSQ_MEM_P_ADR   ", DSQ_MEM_P_ADR,     DSQ_MEM_P_ADR_OFFSET);

        unsigned int dsqStat = reg.read(DSQ_STAT);
        std::cout << "  DSQ_STAT       = 0x" << std::hex << std::setfill ('0') << std::setw(8) << dsqStat << std::dec << std::endl;
        displayField(dsqStat, "DSQ_STAT_BSY     ", DSQ_STAT_BSY,     DSQ_STAT_BSY_OFFSET); 
        displayField(dsqStat, "DSQ_STAT_CRST    ", DSQ_STAT_CRST,    DSQ_STAT_CRST_OFFSET);
        displayField(dsqStat, "DSQ_STAT_EF0     ", DSQ_STAT_EF0,     DSQ_STAT_EF0_OFFSET);
        displayField(dsqStat, "DSQ_STAT_EF1     ", DSQ_STAT_EF1,     DSQ_STAT_EF1_OFFSET);
        displayField(dsqStat, "DSQ_STAT_EF2     ", DSQ_STAT_EF2,     DSQ_STAT_EF2_OFFSET);
        displayField(dsqStat, "DSQ_STAT_EF3     ", DSQ_STAT_EF3,     DSQ_STAT_EF3_OFFSET);
        displayField(dsqStat, "DSQ_STAT_HCND    ", DSQ_STAT_HCND,    DSQ_STAT_HCND_OFFSET);
        displayField(dsqStat, "DSQ_STAT_LEF0    ", DSQ_STAT_LEF0,    DSQ_STAT_LEF0_OFFSET);
        displayField(dsqStat, "DSQ_STAT_LEF1    ", DSQ_STAT_LEF1,    DSQ_STAT_LEF1_OFFSET);
        displayField(dsqStat, "DSQ_STAT_LEF2    ", DSQ_STAT_LEF2,    DSQ_STAT_LEF2_OFFSET);
        displayField(dsqStat, "DSQ_STAT_LEF3    ", DSQ_STAT_LEF3,    DSQ_STAT_LEF3_OFFSET);
        displayField(dsqStat, "DSQ_STAT_MFC_OF  ", DSQ_STAT_MFC_OF,  DSQ_STAT_MFC_OF_OFFSET);
        displayField(dsqStat, "DSQ_STAT_MF_OF   ", DSQ_STAT_MF_OF,   DSQ_STAT_MF_OF_OFFSET);
        displayField(dsqStat, "DSQ_STAT_MF_UF   ", DSQ_STAT_MF_UF,   DSQ_STAT_MF_UF_OFFSET);
        displayField(dsqStat, "DSQ_STAT_P0WR_ER ", DSQ_STAT_P0WR_ER, DSQ_STAT_P0WR_ER_OFFSET);
        displayField(dsqStat, "DSQ_STAT_SQ_ERR  ", DSQ_STAT_SQ_ERR,  DSQ_STAT_SQ_ERR_OFFSET);
        displayField(dsqStat, "DSQ_STAT_T1ST    ", DSQ_STAT_T1ST,    DSQ_STAT_T1ST_OFFSET);
        displayField(dsqStat, "DSQ_STAT_T2ST    ", DSQ_STAT_T2ST,    DSQ_STAT_T2ST_OFFSET);
        displayField(dsqStat, "DSQ_STAT_TOST    ", DSQ_STAT_TOST,    DSQ_STAT_TOST_OFFSET);
    }

    int i;
    std::cout << "  CpiDataSequencer _ucodeVector.size() = "
              << _ucodeVector.size() << std::endl;
    i=0;
    for(std::vector<Cosmos::ulong64>::const_iterator itr(_ucodeVector.begin()),
            etr(_ucodeVector.end()); itr != etr; ++itr, ++i) {
        std::cout << "  ucode " << std::setfill ('0') << std::setw(4)  << i
                  << " 0x" << std::hex << std::setw(16) << *itr << std::dec << std::endl;
    }

    std::cout << "  CpiDataSequencer _regRdIndexVector.size() = " 
              << _regRdIndexVector.size() << std::endl;
    i=0;
    for(std::vector<unsigned int>::const_iterator itr(_regRdIndexVector.begin()),
            etr(_regRdIndexVector.end()); itr != etr; ++itr, ++i) {
        std::cout << "  regRd " << std::setfill ('0') << std::setw(4)  << i
                  << " 0x" << std::hex << std::setw(8)  << *itr  << std::dec << std::endl;
    }

    std::cout << "  CpiDataSequencer _indRdAddrVector.size() = "
              << _indRdAddrVector.size() << std::endl;
    i=0;
    for(std::vector<int*>::const_iterator itr(_indRdAddrVector.begin()),
            etr(_indRdAddrVector.end()); itr != etr; ++itr, ++i) {
        std::cout << "  indRd " << std::setfill ('0') << std::setw(4)  << i
                  << " " << std::hex << std::setw(8)  << *itr << std::dec << std::endl;
    }

    std::cout << "  CpiDataSequencer _dmaRdAddrVector.size() = "
              << _dmaRdAddrVector.size() << std::endl;
    i=0;
    for(std::vector<int*>::const_iterator itr(_dmaRdAddrVector.begin()),
            etr(_dmaRdAddrVector.end()); itr != etr; ++itr, ++i) {
        std::cout << "  dmaRd " << std::setfill ('0') << std::setw(4)  << i
                  << " " << std::hex << std::setw(8)  << *itr << std::dec << std::endl;
    }

    std::cout << "  CpiDataSequencer _mfifoVector.size() = " 
              << _mfifoVector.size() << std::endl;
    i=0;
    for(std::vector<Cosmos::ulong64>::const_iterator itr(_mfifoVector.begin()),
            etr(_mfifoVector.end()); itr != etr; ++itr, ++i) {
        std::cout << "  mfifo " << std::setfill ('0') << std::setw(4)  << i
                  << " 0x" << std::hex << std::setw(16) << *itr << std::dec << std::endl;
    }
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiSeqProcessor::CpiSeqProcessor(CpiRegBus& regBus0, CpiRegBus& regBus, const CpiDataSeqManager &seqMgr) :
  _cpiRegBus0(regBus0), _cpiRegBus(regBus), _seqMgr(seqMgr)
{
#if ENABLE_DEBUG
    std::cout << "CpiSeqProcessor::CpiSeqProcessor inst "
              << _cpiRegBus.getInstrInfo().getPathName() << " seg "
              << _cpiRegBus.getSegId() << std::endl;
#endif
}

//------------------------------------------------------------------------------
CpiSeqProcessor::~CpiSeqProcessor()
{
#if ENABLE_DEBUG
    std::cout << "CpiSeqProcessor::~CpiSeqProcessor inst "
              << _cpiRegBus.getInstrInfo().getPathName() << " seg "
              << _cpiRegBus.getSegId() << std::endl;
#endif
}

//------------------------------------------------------------------------------
void CpiSeqProcessor::processSequence(Core::HWContext &hwc,
                                      CpiDataSequencer& cpiDataSequencer,
                                      Cosmos::ArrayOfInt &rdArr)
{
#if ENABLE_DEBUG
    std::cout << "CpiSeqProcessor::processSequence inst " << _cpiRegBus.getInstrInfo().getPathName()
              << " seg " << _cpiRegBus.getSegId() << std::endl;
#endif
    int segId(_cpiRegBus.getSegId());
    std::stringstream errmsg;

    //------------------------------------------------------------------------------
    //  8. Wait for completion, with final results in CPU memory or local in the MFifo.
    //     - waiting is done by the caller
    //  9. Read and analyze results, handling fault conditions as appropriate.
    //------------------------------------------------------------------------------
    {
        // Use segment 0 register for this block
        using namespace CPIN_ONLY::SEG0::CPIN; // Should be the same for CPI*
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_cpiRegBus0);

        //--------------------------------------
        // Verify that SQR_ERR does not show any errors. Only avalaiable from Seg0
        unsigned int sqrErr = reg.read(SQR_ERR);
        if(!checkField(sqrErr, "SQR_ERR_PLL_LCK", SQR_ERR_PLL_LCK,  SQR_ERR_PLL_LCK_OFFSET, 0, errmsg))
            cpiDataSequencer.addState(Core::DataSequencer::ProcessError);

        switch(segId) {
        case 1 :
            if(!checkField(sqrErr, "SQR_ERR_S1_DLY", SQR_ERR_S1_DLY,   SQR_ERR_S1_DLY_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            if(!checkField(sqrErr, "SQR_ERR_S1_TIM", SQR_ERR_S1_TIM,   SQR_ERR_S1_TIM_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            break;
        case 2:
            if(!checkField(sqrErr, "SQR_ERR_S2_DLY", SQR_ERR_S2_DLY,   SQR_ERR_S2_DLY_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            if(!checkField(sqrErr, "SQR_ERR_S2_TIM", SQR_ERR_S2_TIM,   SQR_ERR_S2_TIM_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            break;
        case 3 :
            if(!checkField(sqrErr, "SQR_ERR_S3_DLY", SQR_ERR_S3_DLY,   SQR_ERR_S3_DLY_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            if(!checkField(sqrErr, "SQR_ERR_S3_TIM", SQR_ERR_S3_TIM,   SQR_ERR_S3_TIM_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            break;
        case 4:
            if(!checkField(sqrErr, "SQR_ERR_S4_DLY", SQR_ERR_S4_DLY,   SQR_ERR_S4_DLY_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            if(!checkField(sqrErr, "SQR_ERR_S4_TIM", SQR_ERR_S4_TIM,   SQR_ERR_S4_TIM_OFFSET, 0, errmsg))
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            break;
        default:
            break;
        }

        if(cpiDataSequencer.getState() & CpiDataSequencer::HasError) {
            std::stringstream detail;
            detail << _cpiRegBus.getInstrInfo().getPathName()
                   << " seg: " << _cpiRegBus.getSegId()
                   << " SQR_ERR = 0x" << std::setfill ('0') << std::setw(8) << std::hex << sqrErr
                   << std::dec << std::endl;
            COSMOS_THROW(Cosmos::RuntimeError,
                         "CpiSeqProcessor::processSequence: SQR_ERR indicates failures", detail.str());
        }
    }

    // Use our segment#n register for the remainder of this method
    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cpiRegBus.tracedSelf());

    //--------------------------------------
    // Verify that DSQ_STAT does not show any errors
    unsigned int dsqStat = reg.read(DSQ_STAT);
    if(!checkField(dsqStat, "DSQ_STAT_MF_UF",   DSQ_STAT_MF_UF,   DSQ_STAT_MF_UF_OFFSET,   0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_P0RD_ER", DSQ_STAT_P0RD_ER, DSQ_STAT_P0RD_ER_OFFSET, 0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_P0WR_ER", DSQ_STAT_P0WR_ER, DSQ_STAT_P0WR_ER_OFFSET, 0, errmsg))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_TOST",    DSQ_STAT_TOST,    DSQ_STAT_TOST_OFFSET,    0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_HCND",    DSQ_STAT_HCND,    DSQ_STAT_HCND_OFFSET,    0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_SQ_ERR",  DSQ_STAT_SQ_ERR,  DSQ_STAT_SQ_ERR_OFFSET,  0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_MF_OF",   DSQ_STAT_MF_OF,   DSQ_STAT_MF_OF_OFFSET,   0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_MFC_OF",  DSQ_STAT_MFC_OF,  DSQ_STAT_MFC_OF_OFFSET,  0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
    if(!checkField(dsqStat, "DSQ_STAT_BSY",     DSQ_STAT_BSY,     DSQ_STAT_BSY_OFFSET,     0, errmsg ))
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError); 
    
#if ENABLE_DEBUG
    debugField(dsqStat, "DSQ_STAT_T2ST   ", DSQ_STAT_T2ST,    DSQ_STAT_T2ST_OFFSET); // 0=not active, 1=Busy, 2=Done
    debugField(dsqStat, "DSQ_STAT_T1ST   ", DSQ_STAT_T1ST,    DSQ_STAT_T1ST_OFFSET); // 0=not active, 1=Busy, 2=Done
    debugField(dsqStat, "DSQ_STAT_CRST   ", DSQ_STAT_CRST,    DSQ_STAT_CRST_OFFSET); // we expect non-zero when using RDStatus
    debugField(dsqStat, "DSQ_STAT_LEF3   ", DSQ_STAT_LEF3,    DSQ_STAT_LEF3_OFFSET);
    debugField(dsqStat, "DSQ_STAT_LEF2   ", DSQ_STAT_LEF2,    DSQ_STAT_LEF2_OFFSET);
    debugField(dsqStat, "DSQ_STAT_LEF1   ", DSQ_STAT_LEF1,    DSQ_STAT_LEF1_OFFSET);
    debugField(dsqStat, "DSQ_STAT_LEF0   ", DSQ_STAT_LEF0,    DSQ_STAT_LEF0_OFFSET);
    debugField(dsqStat, "DSQ_STAT_EF3    ", DSQ_STAT_EF3,     DSQ_STAT_EF3_OFFSET);
    debugField(dsqStat, "DSQ_STAT_EF2    ", DSQ_STAT_EF2,     DSQ_STAT_EF2_OFFSET);
    debugField(dsqStat, "DSQ_STAT_EF1    ", DSQ_STAT_EF1,     DSQ_STAT_EF1_OFFSET);
    debugField(dsqStat, "DSQ_STAT_EF0    ", DSQ_STAT_EF0,     DSQ_STAT_EF0_OFFSET);
#endif

    if(cpiDataSequencer.getState() & CpiDataSequencer::HasError) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName() 
               << " seg: " << _cpiRegBus.getSegId() 
               << " : " << errmsg.str() << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiSeqProcessor::processSequence: Unexpected DSQ_STAT indicates failures", detail.str());
    }

    //------------------------------------------------------------------------------
    //  10.Extract user read data from the measurement FIFO logged results and return to user.
    //------------------------------------------------------------------------------

    unsigned int dsqMfifoPAdr(0);
    dsqMfifoPAdr |= (0 << DSQ_MFIFO_P_ADR_OFFSET) & DSQ_MFIFO_P_ADR; // FIXME add logic to handle non-zero ADR
    reg.write(DSQ_MFIFO_P, dsqMfifoPAdr);

    unsigned int dsqMfifoPWcnt = reg.read(DSQ_MCTR) * 2; // number of 32-bit entries currently valid in the MFifo

    std::vector<Cosmos::ulong64> &mfifoVector = cpiDataSequencer.getMFifoVector();
    unsigned int expectedMfifoPWcnt = 2*mfifoVector.size(); // twice the number of 64-bit entries

    if(expectedMfifoPWcnt != dsqMfifoPWcnt) {
        cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName()
               << " seg: " << _cpiRegBus.getSegId()
               << " Expected = " << expectedMfifoPWcnt
               << " Found = " << dsqMfifoPWcnt
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiSeqProcessor::processSequence: Unexpected DSQ_MFIFO_P_WCNT",
                     detail.str());
    }

    bool haltWasReached(false);
    Cosmos::ulong64 rdType(0);

    int regRdIndex(0);
    unsigned int indRdIndex(0);
    unsigned int dmaRdIndex(0);

    Cosmos::ArrayOfInt &mfifoArr(cpiDataSequencer.getMfifoArr());
    if((mfifoVector.size() <= MFIFO::MAX_MFIFO_RESULTS) && (!g_MfifoForceDma())) {
      mfifoArr.resize(expectedMfifoPWcnt*2);
      reg.dmaRead(DSQ_MFIFO, mfifoArr);
    }
    if (_seqMgr.getThrMgr() && !_seqMgr.getThrMgr()->waitForDone(10)) { // See if there is an MFIFO thread running, meaning we are in MFIFO DMA mode
      // If the thread has not exited in 10ms, something is grossly wrong
      cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
      std::stringstream detail;
      detail << _cpiRegBus.getInstrInfo().getPathName()
	     << " seg: " << _cpiRegBus.getSegId() 
	     << " waited 10ms"
	     << std::endl;
      COSMOS_THROW(Cosmos::RuntimeError,
		   "CpiSeqProcessor::processSequence: MFIFO DMA still busy",
		   detail.str());
    }
    for(unsigned int i(0); i < expectedMfifoPWcnt; i+=2) {
        union {
            Cosmos::ulong64 whole;
            unsigned int dword[2];
        } splitter;
        splitter.dword[0] = mfifoArr[i];
        splitter.dword[1] = mfifoArr[i+1];
        Cosmos::ulong64 dsqMfifo = splitter.whole;
        Cosmos::ulong64 expectVal = mfifoVector[i/2];

        if(haltWasReached) {
            cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            std::stringstream detail;
            detail << _cpiRegBus.getInstrInfo().getPathName()
                   << " seg: " << _cpiRegBus.getSegId() 
                   << std::endl;
            COSMOS_THROW(Cosmos::RuntimeError,
                         "CpiSeqProcessor::processSequence: additional mfifo results found after halt was reached",
                         detail.str());
        }

        // Check that the mfifo had the result type that we expected
        Cosmos::ulong64 mfifoType;
        bool match = checkMFifoExpect(dsqMfifo, expectVal, mfifoType, errmsg);
        if(!match) {
            cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            std::stringstream detail;
            detail << _cpiRegBus.getInstrInfo().getPathName() 
                   << " seg: " << _cpiRegBus.getSegId() 
                   << " " << errmsg.str() 
                   << std::endl;
            COSMOS_THROW(Cosmos::RuntimeError,
                         "CpiSeqProcessor::processSequence: unexpected MFIFO result type",
                         detail.str());
        }
            
        // Handle the mfifo results by type
        switch(mfifoType) {

        case MFIFO::StartType:
            processMfifoStart(dsqMfifo);
            break;
        
        case MFIFO::Read32Type:
            rdType = (expectVal >> MFIFO::ReadTypeShft) & MFIFO::ReadTypeMask;
            if(rdType == MFIFO::RegRdType) {
                if(regRdIndex >= rdArr.size()) {
                    cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
                    std::stringstream detail;
                    detail << _cpiRegBus.getInstrInfo().getPathName()
                           << " seg: " << _cpiRegBus.getSegId()
                           << std::endl;
                    COSMOS_THROW(Cosmos::RuntimeError,
                                 "CpiSeqProcessor::processSequence: MFIFO Read32 regRdIndex out of bounds",
                                 detail.str());
                }
                processMfifoRead32RegRd(dsqMfifo, rdArr, regRdIndex++);
            }
            else if(rdType == MFIFO::IndRdType) {
                if(indRdIndex >= cpiDataSequencer.getIndRdAddrVector().size()) {
                    cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
                    std::stringstream detail;
                    detail << _cpiRegBus.getInstrInfo().getPathName()
                           << " seg: " << _cpiRegBus.getSegId()
                           << std::endl;
                    COSMOS_THROW(Cosmos::RuntimeError,
                                 "CpiSeqProcessor::processSequence: MFIFO Read32 indRdIndex out of bounds",
                                 detail.str());
                }
                processMfifoRead32IndRd(dsqMfifo, cpiDataSequencer.getIndRdAddrVector(), indRdIndex++);
            }
            else if(rdType == MFIFO::DmaRdType) {
                if(dmaRdIndex >= cpiDataSequencer.getDmaRdAddrVector().size()) {
                    cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
                    std::stringstream detail;
                    detail << _cpiRegBus.getInstrInfo().getPathName()
                           << " seg: " << _cpiRegBus.getSegId()
                           << std::endl;
                    COSMOS_THROW(Cosmos::RuntimeError,
                                 "CpiSeqProcessor::processSequence: MFIFO Read32 dmaRdIndex out of bounds",
                                 detail.str());
                }
                processMfifoRead32DmaRd(dsqMfifo, cpiDataSequencer.getDmaRdAddrVector(), dmaRdIndex++);
            }
            else {
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
                std::stringstream detail;
                detail << _cpiRegBus.getInstrInfo().getPathName() 
                       << " seg: " << _cpiRegBus.getSegId()
                       << " found read type 0x" << std::hex << rdType << std::dec
                       << std::endl;
                COSMOS_THROW(Cosmos::RuntimeError,
                             "CpiSeqProcessor::processSequence: MFIFO Read32 unexpected read type",
                             detail.str());
            }
            break;

        case MFIFO::PauseForType:
            processMfifoPauseFor(dsqMfifo);
            break;

        case MFIFO::CJumpType:
            processMfifoCJump(dsqMfifo);
            break;

        case MFIFO::HaltType: {
            haltWasReached = true;
            Cosmos::ulong64 haltCond = processMfifoHalt(dsqMfifo);
            if(haltCond != MFIFO::HaltCondNormal) {
                cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
                std::stringstream detail;
                detail << _cpiRegBus.getInstrInfo().getPathName() 
                       << " seg: " << _cpiRegBus.getSegId()
                       << " ";
                switch(haltCond) {
                case MFIFO::HaltCondCpuHalt:   detail << "Cpu Halt";            break;
                case MFIFO::HaltCondTimeout:   detail << "Time out";            break;
                case MFIFO::HaltCondIllegal:   detail << "Illegal instruction"; break;
                case MFIFO::HaltCondRdInvalid: detail << "Invalid read";        break;
                default:                       detail << "Undefined condition"; break;
                }
                detail << std::endl;
                COSMOS_THROW(Cosmos::RuntimeError, "CpiSeqProcessor::processSequence: abnormal MFIFO Halt condition",
                             detail.str());
            }
            break;
        }
        default: {
            cpiDataSequencer.addState(Core::DataSequencer::ProcessError);
            COSMOS_THROW(Cosmos::RuntimeError,
                         "CpiSeqProcessor::processSequence: unexpected MFIFO result type", "");
        }
        } // end switch
    }
    cpiDataSequencer.addState(Core::DataSequencer::Processed);
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiDataSeqManager::CpiDataSeqManager(CpiRegBus &regBus0, CpiRegBus& regBus) : 
    _cpiRegBus0(regBus0), _cpiRegBus(regBus), 
    _uid(regBus.getUid()),_failState(FS_NO_FAILS),
    _dsqDoneEventA(0), _dsqDoneEventB(0),
    _dsqDoneEventC(0), _dsqDoneEventD(0),
    _thrMgr(0)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::CpiDataSeqManager this " << this << std::endl;
#endif

    //--------------------------------------------------------
    // These are used for DataSequencer coordination
    //--------------------------------------------------------
    _eventFlagMap["DoneA"] = new EventFlagItem(_cpiRegBus, "DoneA");
    _eventFlagMap["DoneB"] = new EventFlagItem(_cpiRegBus, "DoneB");
    _eventFlagMap["DoneC"] = new EventFlagItem(_cpiRegBus, "DoneC");
    _eventFlagMap["DoneD"] = new EventFlagItem(_cpiRegBus, "DoneD");

    //--------------------------------------------------------
    // This is used for managing the CpiDataSequencerList
    //--------------------------------------------------------
    _endOfMemDataSeq = dynamic_cast<CpiDataSequencer *>(createDataSequencer());
    _endOfMemDataSeq->setStartAddr(SDRAM::MAX_INSTR-1);
    _endOfMemDataSeq->setMemSize(0);
}

//------------------------------------------------------------------------------
CpiDataSeqManager::~CpiDataSeqManager()
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::~CpiDataSeqManager() this " << this << std::endl;
#endif

    for(CpiDataSequencerList::const_iterator itr(_cpiDataSequencerList.begin()), 
            etr(_cpiDataSequencerList.end()); itr != etr; ++itr) {
        if(itr->valid())
            itr->get()->setState(Core::DataSequencer::Uninitialized);
    }

    _cpiDataSequencerList.clear();

    if(_dsqDoneEventA != NULL)
        delete _dsqDoneEventA;
    _dsqDoneEventA = NULL;

    if(_dsqDoneEventB != NULL)
        delete _dsqDoneEventB;
    _dsqDoneEventB = NULL;

    if(_dsqDoneEventC != NULL)
        delete _dsqDoneEventC;
    _dsqDoneEventC = NULL;

    if(_dsqDoneEventD != NULL)
        delete _dsqDoneEventD;
    _dsqDoneEventD = NULL;
}

//------------------------------------------------------------------------------
Core::DataSequencer* CpiDataSeqManager::createDataSequencer()
{
    Core::HwAccess hwa; // temporary for DataSequencer constructor
    hwa.setRegisterBus(_cpiRegBus);
    return new CpiDataSequencer(hwa, _cpiRegBus, *this);
}

//------------------------------------------------------------------------------
CpiDataSeqManager::FailState CpiDataSeqManager::getState() const 
{ 
    return _failState;
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::addState(CpiDataSeqManager::FailState state)
{ 
    _failState = static_cast<CpiDataSeqManager::FailState>(_failState | state);
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::setState(CpiDataSeqManager::FailState state)
{ 
    _failState = state;
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::getEventFlagItemSet(std::set<Core::HwStatus::Item*> &eventFlags) const
{
    // Save the addresses of the HwStatus::Items eventFlag objects 
    // that DataSequencer is allowed to wait for.
    eventFlags.clear();
    for(EventFlagItemMap::const_iterator itr(_eventFlagMap.begin()), 
            etr(_eventFlagMap.end()); itr != etr; ++itr) {
        eventFlags.insert(itr->second);
    }
}

//------------------------------------------------------------------------------
EventFlagItem *CpiDataSeqManager::getEventFlagItem(std::string& name)
{
    EventFlagItemMap::iterator itr(_eventFlagMap.find(name));
    if (itr == _eventFlagMap.end()) 
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiDataSeqManager::getEventFlagItem Item not available", 
                     ("Item= "+name));

    return itr->second.get();
}

//------------------------------------------------------------------------------
Core::HwStatus::Event* CpiDataSeqManager::getDoneEvent(unsigned int id)
{
    if(id>3)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiDataSeqManager::getDoneEvent called with id > 3", 
                     ("id= "+id));

    std::string name("Done");
    name += id==0?"A":id==1?"B":id==2?"C":"D";

    Core::HwStatus::Event* event(0);
    switch (id) 
        {
        case 0: 
            if(_dsqDoneEventA == NULL)
                _dsqDoneEventA = new Core::HwStatus::Event(getEventFlagItem(name), Core::HwStatus::IsSet);
            event = _dsqDoneEventA;
            break;
        case 1: 
            if(_dsqDoneEventB == NULL)
                _dsqDoneEventB = new Core::HwStatus::Event(getEventFlagItem(name), Core::HwStatus::IsSet);
            event = _dsqDoneEventB;
            break;
        case 2: 
            if(_dsqDoneEventC == NULL)
                _dsqDoneEventC = new Core::HwStatus::Event(getEventFlagItem(name), Core::HwStatus::IsSet);
            event = _dsqDoneEventC;
            break;
        case 3: 
            if(_dsqDoneEventD == NULL)
                _dsqDoneEventD = new Core::HwStatus::Event(getEventFlagItem(name), Core::HwStatus::IsSet);
            event = _dsqDoneEventD;
            break;
        }

    return event;
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::clearErrors(Core::HWContext &hwc)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::clearErrors" << std::endl;
#endif
    {
        // Use segment 0 register for this block
        using namespace CPIN_ONLY::SEG0::CPIN; // Should be the same for CPI*
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_cpiRegBus0);  // FIXME, Mutli-segment threading will over-write one another without knowledge.

        //--------------------------------------
        // Clear SQR_ERR errors
        reg.write(SQR_ERR, (SQR_ERR_PLL_LCK | //  Pll lock error 
                            SQR_ERR_S1_DLY | SQR_ERR_S2_DLY | SQR_ERR_S3_DLY | SQR_ERR_S4_DLY |  // Dly errs (per seq)
                            SQR_ERR_S1_TIM | SQR_ERR_S2_TIM | SQR_ERR_S3_TIM | SQR_ERR_S4_TIM)); // Timer errs
    }

    {
        // Use our segment 1 or 2 register for this block
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_cpiRegBus.tracedSelf());

        using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+

        //--------------------------------------
        // Clear DSQ_STAT errors
        unsigned int dsqStatWr(0);
        dsqStatWr |= (1 << DSQ_STAT_MF_UF_OFFSET)   & DSQ_STAT_MF_UF;   // CPU read from the MFifo when it was empty
        dsqStatWr |= (1 << DSQ_STAT_P0RD_ER_OFFSET) & DSQ_STAT_P0RD_ER; // CPU read from MFifo while DMA_EN was 1
        dsqStatWr |= (1 << DSQ_STAT_P0WR_ER_OFFSET) & DSQ_STAT_P0WR_ER; // CPU wrote to MFifo while the data sequencer was executing
        dsqStatWr |= (1 << DSQ_STAT_LEF3_OFFSET)    & DSQ_STAT_LEF3;    // EventFlag3 occurred during execution
        dsqStatWr |= (1 << DSQ_STAT_LEF2_OFFSET)    & DSQ_STAT_LEF2;    // EventFlag2 occurred during execution
        dsqStatWr |= (1 << DSQ_STAT_LEF1_OFFSET)    & DSQ_STAT_LEF1;    // EventFlag1 occurred during execution
        dsqStatWr |= (1 << DSQ_STAT_LEF0_OFFSET)    & DSQ_STAT_LEF0;    // EventFlag0 occurred during execution
        dsqStatWr |= (1 << DSQ_STAT_SQ_ERR_OFFSET)  & DSQ_STAT_SQ_ERR;  // Sequencer terminated on error condition
        dsqStatWr |= (1 << DSQ_STAT_MF_OF_OFFSET)   & DSQ_STAT_MF_OF;   // MFifo overflowed during execution
        dsqStatWr |= (1 << DSQ_STAT_MFC_OF_OFFSET)  & DSQ_STAT_MFC_OF;  // DSQ_MCTR.CNT overflowed
        reg.write(DSQ_STAT, dsqStatWr);
    }
}

//------------------------------------------------------------------------------
// Clears memory (destroys persistance)
void CpiDataSeqManager::init(Core::HWContext& hwc)
{
    reset(hwc);

    _cpiDataSequencerList.clear();

    if(_dsqDoneEventA != NULL)
        delete _dsqDoneEventA;
    _dsqDoneEventA = NULL;

    if(_dsqDoneEventB != NULL)
        delete _dsqDoneEventB;
    _dsqDoneEventB = NULL;

    if(_dsqDoneEventC != NULL)
        delete _dsqDoneEventC;
    _dsqDoneEventC = NULL;

    if(_dsqDoneEventD != NULL)
        delete _dsqDoneEventD;
    _dsqDoneEventD = NULL;
}

//------------------------------------------------------------------------------
// Recovers hw without destroying persistance
void CpiDataSeqManager::reset(Core::HWContext& hwc)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::reset inst " 
              << _cpiRegBus.getInstrInfo().getPathName() 
              << " seg " << _cpiRegBus.getSegId() << std::endl;
#endif

    setState(FS_NO_FAILS);
    int segId(_cpiRegBus.getSegId());

    //----------------------------------------------------
    // Verify Sqram controller initialization is done
    //----------------------------------------------------
    if(segId == 1) { // only needs to be done once per instrument

        // Use segment 0 register for this block
        using namespace CPIN_ONLY::SEG0::CPIN; // Should be the same for CPI*
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_cpiRegBus0); // Ok, once per instrument, no multi-thread issues.

        //--------------------------------------
        bool sqramOk(false);
        const int MAX_ATTEMPTS(8);
        int count(0);
        do {
            unsigned int seg0StatuRd(reg.read(SEG0_STATU));
            if((reg.isSimMode()) || (seg0StatuRd & 0x80)) { // [7] : Sqram controller initialization done signal
                sqramOk = true;
                break;
            }

            ++count;
            // output is visable in xconsole
            std::cout << "CpiDataSeqManager::reset: attempt " << count 
                      << " to reset SDRAM IP interface " 
                      << _cpiRegBus.getInstrInfo().getPathName() << std::endl;

            reg.write(CKR_RST,  0x4); // [2]SDR_RST: 1 = reset to SDRAM IP interface
            Cosmos::MicroSecDelay::wait(3000);

        } while(count <= MAX_ATTEMPTS);

        if(count > 0) {
            if(sqramOk) {
                std::cout << "CpiDataSeqManager::reset: reset to SDRAM IP interface succeeded " 
                          << _cpiRegBus.getInstrInfo().getPathName() << std::endl;
            }
            else {
                addState(FS_SEG0_STATU_SQRAM_INIT_DONE);
                std::cout << "CpiDataSeqManager::reset: reset to SDRAM IP interface failed " 
                          << _cpiRegBus.getInstrInfo().getPathName() << std::endl;
            }
        }
    }

    //----------------------------------------------------
    // Initialize and shut off the data sequencer
    //----------------------------------------------------
    {
        // Use our segment 1 or 2 register for this block
        using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_cpiRegBus.tracedSelf());

        //--------------------------------------
        unsigned int dsqCtlWr(0);
        dsqCtlWr |= (1 << DSQ_CTL_FL_MF_OFFSET)    & DSQ_CTL_FL_MF;    // Write with a 1 in this location to flush MFifo data, reads 0
        dsqCtlWr |= (1 << DSQ_CTL_DMAEN_WE_OFFSET) & DSQ_CTL_DMAEN_WE;
        dsqCtlWr |= (0 << DSQ_CTL_DMAEN_OFFSET)    & DSQ_CTL_DMAEN;    // 0 = MFifo Read port is controlled by the Page 0 register interface
        dsqCtlWr |= (1 << DSQ_CTL_EN_WE_OFFSET)    & DSQ_CTL_EN_WE;
        dsqCtlWr |= (0 << DSQ_CTL_EN_OFFSET)       & DSQ_CTL_EN;       // 0 = Sequencer is disabled
        dsqCtlWr |= (1 << DSQ_CTL_OFST_WE_OFFSET)  & DSQ_CTL_OFST_WE;
        dsqCtlWr |= (0 << DSQ_CTL_OFST_OFFSET)     & DSQ_CTL_OFST;     // Instruction offset to start relative to the DataSeg_Base register
        reg.write    ( DSQ_CTL,    dsqCtlWr);

        //--------------------------------------
        unsigned int dsqBaseWr(0);
        dsqBaseWr |= (1     << DSQ_BASE_BNK_WE_OFFSET)  & DSQ_BASE_BNK_WE;
        dsqBaseWr |= (segId << DSQ_BASE_BNK_OFFSET)     & DSQ_BASE_BNK;     // Set this field to the segment number
        dsqBaseWr |= (1     << DSQ_BASE_OFST_WE_OFFSET) & DSQ_BASE_OFST_WE;
        dsqBaseWr |= (0     << DSQ_BASE_OFST_OFFSET)    & DSQ_BASE_OFST;    // the starting offset (in 64-bit instructions) for the first instruction
        reg.write    ( DSQ_BASE,  dsqBaseWr);

        //--------------------------------------
        unsigned int dsqMctrWr(0);
        dsqMctrWr |= (0 << DSQ_MCTR_CNT_OFFSET)  & DSQ_MCTR_CNT; // Count of 64-bit words sent to MFifo
        reg.write    ( DSQ_MCTR,    dsqMctrWr);
    }
    
    clearErrors(hwc);

    for(CpiDataSequencerList::const_iterator itr(_cpiDataSequencerList.begin()), 
            etr(_cpiDataSequencerList.end()); itr != etr; ++itr) {
        if(itr->valid())
            itr->get()->setState(Core::DataSequencer::Uninitialized);
    }
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::getFreeMem(CpiDataSequencer* cpiDataSequencer)
{
    if(cpiDataSequencer == NULL)
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::getFreeMem: called with NULL cpiDataSequencer", "");

    if(cpiDataSequencer->getState() & CpiDataSequencer::MemAllocated)
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::getFreeMem: cpiDataSequencer memory already allocated", "");

    if (cpiDataSequencer->getUcodeVector().size() == 0) {
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::getFreeMem: microcode instruction vector is empty", "");
    }

    cpiDataSequencer->setMemSize(0); // Set to actual if free memory found

    //------------------------------------------------------------------------------
    //  1. Calculate the sequence size and required alignment by finding 
    //     the power of two large enough to contain the complete sequence. 
    //     For example, a 10 instruction sequence must be aligned to a 
    //     16 instruction word (128-byte) boundary. 
    //     The required number of least significant bits that must be zero 
    //     in the DSQ_BASE.OFST value can be calculated by calculating 
    //     Ceiling[ln(x)/ln(2)] where x is the number of instructions in the sequence.
    //------------------------------------------------------------------------------
    unsigned int reqMemSize(cpiDataSequencer->getUcodeVector().size());
    unsigned int binSize(SDRAM::getBinSize(reqMemSize));

    if (reqMemSize > SDRAM::MAX_INSTR) {
        std::stringstream detail;
        detail << "requested memory size " << reqMemSize << " > max " << SDRAM::MAX_INSTR;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::getFreeMem not enough memory", detail.str());
    }

    // Remove any unused entries
    for(CpiDataSequencerList::iterator itr(_cpiDataSequencerList.begin()), etr(_cpiDataSequencerList.end()); itr!=etr;  ) {
        if (itr->get()->getRefCount() == 1) // User did not retain it
            itr = _cpiDataSequencerList.erase(itr);
        else
            ++itr; // increment only if not erased
    }

    // Push an End-Of-Memory element to the end of the list for the search.
    _cpiDataSequencerList.push_back(_endOfMemDataSeq);

    // Keep track of available memory that is too small to fit.
    // If we can't find a gap then consider compacting.
    unsigned int unusableFreeMem(0);

    // Find a location in SDRam and save in our list
    unsigned int availStartAddr(0);
    for(CpiDataSequencerList::iterator itr(_cpiDataSequencerList.begin()), etr(_cpiDataSequencerList.end()); itr!=etr; ++itr) {

        unsigned int thisStartAddr(itr->get()->getStartAddr());
        unsigned int alignedStartAddr(SDRAM::getAlignedStartAddr(availStartAddr, binSize));
        int availMemSize(thisStartAddr - alignedStartAddr);

        if((int)reqMemSize <= availMemSize) {
            // We found a free gap
            cpiDataSequencer->setStartAddr(alignedStartAddr);
            cpiDataSequencer->setMemSize(reqMemSize);
            cpiDataSequencer->addState(Core::DataSequencer::MemAllocated);
            _cpiDataSequencerList.insert(itr, cpiDataSequencer);
            break;
        }
        else {
            unusableFreeMem += availMemSize;
            availStartAddr = itr->get()->getNextAddr();
        }
    }
    if((cpiDataSequencer->getState() & CpiDataSequencer::MemAllocated) == false) {
        // We were unable to allocate memory. Compacting might help but has not been implemented.
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::getFreeMem: requested memory > available memory", "");
    }
    
    // Remove the End-Of-Memory element.
    _cpiDataSequencerList.pop_back();
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::loadSequence(Core::HWContext& hwc, 
                                     CpiDataSequencer& cpiDataSequencer)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::loadSequence inst " 
              << _cpiRegBus.getInstrInfo().getPathName() 
              << " seg " << _cpiRegBus.getSegId() << std::endl;
#endif
    if(getState() != FS_NO_FAILS) {
        std::stringstream detail;
        detail << "Fail state = 0x" << std::setfill ('0') << std::setw(8) << std::hex << _failState 
               << std::dec << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::loadSequence: called with bad hardware state", detail.str());
    }

    if(cpiDataSequencer.getState() & CpiDataSequencer::HasError)
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSequencer::loadSequence called with cpiDataSequencer with errors", "");

    int segId(_cpiRegBus.getSegId());

    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cpiRegBus.tracedSelf());

    // Translate recorded commands and store in cpiDataSequencer
    CpiRegBus::CpiSeqTranslator cpiSeqTranslator(_cpiRegBus, *this, cpiDataSequencer);

    getFreeMem(&cpiDataSequencer);

    //------------------------------------------------------------------------------
    //  2. Load sequence table into SDRAM memory (via Segment 1- Page0 memory hydrant) 
    //     starting from the base address calculated above.
    //------------------------------------------------------------------------------

    unsigned int startAddr(cpiDataSequencer.getStartAddr());
    unsigned int dsqMemP(0);
    dsqMemP |= (segId << DSQ_MEM_P_BNK_OFFSET) & DSQ_MEM_P_BNK;
    dsqMemP |= (2*startAddr << DSQ_MEM_P_ADR_OFFSET) & DSQ_MEM_P_ADR; // Dword pointer used to address the SDRAM
    reg.write(DSQ_MEM_P, dsqMemP);

    std::vector<Cosmos::ulong64> &ucodeVector = cpiDataSequencer.getUcodeVector();
    void *ucodePtr = &ucodeVector[0];
    Cosmos::ArrayOfInt iarr(static_cast<int *>(ucodePtr), ucodeVector.size()*2, false);
    reg.dmaWrite(DSQ_MEM, iarr);
    cpiDataSequencer.addState(Core::DataSequencer::MemLoaded);
}

//------------------------------------------------------------------------------
int CpiDataSeqManager::startSequence(Core::HWContext& hwc,
                                     CpiDataSequencer& cpiDataSequencer)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::StartSequence inst "
              << _cpiRegBus.getInstrInfo().getPathName()
              << " seg " << _cpiRegBus.getSegId() << std::endl;
#endif 
    if(getState() != FS_NO_FAILS) {
        std::stringstream detail;
        detail << "Fail state = 0x" << std::setfill ('0') << std::setw(8) << std::hex << _failState
               << std::dec << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::startSequence: called with bad hardware state", detail.str());
    }

    if(cpiDataSequencer.getState() & CpiDataSequencer::HasError)
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::startSequence called with cpiDataSequencer with errors", "");

    if(!(cpiDataSequencer.getState() & CpiDataSequencer::MemLoaded))
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::startSequence called with cpiDataSequencer not loaded", "");

    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cpiRegBus.tracedSelf());

    //------------------------------------------------------------------------------
    //  3. Write DSQ_BASE to point to the selected sequence table. 
    //     Since instruction offsets are ORed with DSQ_BASE, the same program 
    //     can be executed from different places by modifying DSQ_BASE.
    //------------------------------------------------------------------------------

    unsigned int startAddr(cpiDataSequencer.getStartAddr());

    unsigned int dsqBaseOfst(0);
    dsqBaseOfst |= (DSQ_BASE_OFST_WE);
    dsqBaseOfst |= (startAddr << DSQ_BASE_OFST_OFFSET) & DSQ_BASE_OFST;
    reg.write(DSQ_BASE, dsqBaseOfst);

    //------------------------------------------------------------------------------
    //  4. Flush the MFIFO by writing a 1 to DSQ_CTL.FL_MF.
    //------------------------------------------------------------------------------

    unsigned int dsqCtlFlMf(0);
    dsqCtlFlMf |= (1 << DSQ_CTL_FL_MF_OFFSET) & DSQ_CTL_FL_MF;
    reg.write(DSQ_CTL, dsqCtlFlMf);
    reg.write(DSQ_MCTR, 0); // Zero out the MFIFO counter. End value should be double number of expected measure results + 2 (for DSQ start and end)

    clearErrors(hwc);

    //------------------------------------------------------------------------------
    //  5. If needed, program the DMA engine to unload the MFIFO and enable it.
    //------------------------------------------------------------------------------
    unsigned int expectedMFifoSize = cpiDataSequencer.getMFifoVector().size(); // the number of 64-bit entries
    if((expectedMFifoSize > MFIFO::MAX_MFIFO_RESULTS) || (g_MfifoForceDma())) {
    // need to free up memory before allocating.  SPR157895
        if (_thrMgr) {
                delete _thrMgr;
                _thrMgr = 0;
        }

        reg.write(DSQ_CTL, DSQ_CTL_OFST_WE); // Start at 0
        Cosmos::ArrayOfInt &dmaReadBuf(cpiDataSequencer.getMfifoArr());
        dmaReadBuf.resize(expectedMFifoSize*2);
        _thrMgr = new DmaThreadMgr(_cpiRegBus, dmaReadBuf);
    }
    else {
    //------------------------------------------------------------------------------
    //  6. Write DSQ_CTL with the starting offset relative to DSQ_BASE, 
    //     setting DSQ_CTL.EN to one to enable the DataSequencer.
    //------------------------------------------------------------------------------

      unsigned int dsqCtlOfstEn(0);
      dsqCtlOfstEn |= DSQ_CTL_OFST_WE;
      dsqCtlOfstEn |= (0 << DSQ_CTL_OFST_OFFSET) & DSQ_CTL_OFST; // FIXME handle non-zero offsets
      dsqCtlOfstEn |= DSQ_CTL_DMAEN_WE; // Make sure DMA is off
      dsqCtlOfstEn |= DSQ_CTL_EN_WE;
      dsqCtlOfstEn |= (1 << DSQ_CTL_EN_OFFSET) & DSQ_CTL_EN; 
      reg.write(DSQ_CTL, dsqCtlOfstEn);
    }

    cpiDataSequencer.addState(Core::DataSequencer::Started);

    //------------------------------------------------------------------------------
    //  7. Start other test activities, including possible Test-start event(s).
    //     - This note is meant for the caller
    //------------------------------------------------------------------------------
    return cpiDataSequencer.getExpExecTimeUs();
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::checkHwStatus(Core::HWContext& hwc, bool &busy, bool &timedOut) const
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::checkHwStatus inst " 
              << _cpiRegBus.getInstrInfo().getPathName() 
              << " seg " << _cpiRegBus.getSegId() << std::endl;
#endif
    
    // Use our segment 1 or 2 register
    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cpiRegBus.tracedSelf());
    unsigned int dsqStat = reg.read(DSQ_STAT);
    busy     = dsqStat & DSQ_STAT_BSY;
    timedOut = dsqStat & DSQ_STAT_HCND;
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::processSequence(Core::HWContext& hwc,
                                        CpiDataSequencer& cpiDataSequencer,
                                        Cosmos::ArrayOfInt &rdArr)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::processSequence inst "
              << _cpiRegBus.getInstrInfo().getPathName()
              << " seg " << _cpiRegBus.getSegId() << std::endl;
#endif
    if(getState() != FS_NO_FAILS) {
        std::stringstream detail;
        detail << "Fail state = 0x" << std::setfill ('0') << std::setw(8) << std::hex << _failState
               << std::dec << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::processSequence: called with bad hardware state", detail.str());
    }

    if(cpiDataSequencer.getState() & CpiDataSequencer::HasError)
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::processSequence called with cpiDataSequencer with errors", "");

    if(!(cpiDataSequencer.getState() & CpiDataSequencer::Started))
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::processSequence called with cpiDataSequencer not started", "");

    CpiSeqProcessor cpiSeqProcessor(_cpiRegBus0, _cpiRegBus, *this);
    cpiSeqProcessor.processSequence(hwc, cpiDataSequencer, rdArr);
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::stopSequence(Core::HWContext& hwc)
{
#if ENABLE_DEBUG
    std::cout << "CpiDataSeqManager::stopSequence inst "
              << _cpiRegBus.getInstrInfo().getPathName()
              << " seg " << _cpiRegBus.getSegId() << std::endl;
#endif
    // FIXME need to add logic to properly terminate DMA
    
    //----------------------------------------------------
    // Shut off the data sequencer
    //----------------------------------------------------
    // Use our segment 1 or 2 register for this block
    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cpiRegBus.tracedSelf());
    unsigned int dsqCtlWr(0);
    dsqCtlWr |= (1 << DSQ_CTL_EN_WE_OFFSET) & DSQ_CTL_EN_WE;
    dsqCtlWr |= (0 << DSQ_CTL_EN_OFFSET)    & DSQ_CTL_EN; // 0 = Sequencer is disabled
    reg.write    ( DSQ_CTL, dsqCtlWr);

    // Check that it stopped.
    Cosmos::MicroSecDelay tout(8e-3);
    int trys(2);
    while(trys) {
        unsigned int dsqStat(reg.read(DSQ_STAT));
        if (!(dsqStat & DSQ_STAT_BSY)) break;
        if (tout.isDone()) trys--;
    }
    if (!trys) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName() 
               << " seg: " << _cpiRegBus.getSegId() 
               << " Failed to stop sequence."
               << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError, "CpiDataSeqManager::stopSequence:", detail.str());
    }

    unsigned int dmaStat(reg.read(DMA_CSR));
    if (dmaStat & DMA_CSR_BSY) { // If DMA is still running
      reg.write(DMA_CSR, DMA_CSR_EN_WE); // Abort DMA
      reg.write(DSQ_CTL, DSQ_CTL_FL_MF); // Must flush MFIFO before DMA is fully released
    }
    if (_thrMgr) {
      delete _thrMgr;
      _thrMgr = 0;
    }
}

//------------------------------------------------------------------------------
void CpiDataSeqManager::display(Core::HWContext &hwc) const
{
    std::cout << "CpiDataSeqManager::display this " << this << std::endl;

    int i(0);
    std::cout << "  _cpiDataSequencerList" << std::endl;
    for(CpiDataSequencerList::const_iterator itr(_cpiDataSequencerList.begin()), 
            etr(_cpiDataSequencerList.end()); itr != etr; ++itr, ++i) {
        std::cout << "  index " << std::setfill ('0') << std::setw(4) << i << std::endl;
        itr->get()->display(hwc);
    }
}

//------------------------------------------------------------------------------
// Debug method to load SDRAM from file and start sequence.
// File contents are derived from output of display().
//
void CpiDataSeqManager::runFromFile(Core::HWContext& hwc, const std::string &f) 
{
    std::ifstream file(f.c_str());
    if (!file.is_open()) {
        std::stringstream detail;
        detail << _cpiRegBus.getInstrInfo().getPathName() 
               << " seg: " << _cpiRegBus.getSegId() 
               << " Unable to open file " << f << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiDataSeqManager::RunFromFile: ", detail.str());
    }
    
    const std::string seqNameStr   ("_name:          ");
    const std::string pathNameStr  ("_cpiRegBus.getInstrInfo().getPathName() = ");
    const std::string slotIdStr    ("_cpiRegBus.getInstrInfo().getSlotId() = ");
    const std::string segIdStr     ("_cpiRegBus.getSegId() = ");
    const std::string startAddrStr ("getStartAddr() = ");
    const std::string ucodeStr     ("ucode "); // e.g. ucode 0000 0x06000000c0000000

    std::string seqName("unnamed");
    std::string pathName("unnamed");
    int slotId(-1);
    int segId(-1);
    int startAddr(-1);
    std::vector<Cosmos::ulong64> ucodes;

    std::string line;
    size_t pos;
    while(file.good()) {
        std::getline (file,line);
        pos = line.find(seqNameStr);
        if (pos != std::string::npos) {
            seqName = line.substr (pos+seqNameStr.length());
            continue;
        }
        pos = line.find(pathNameStr);
        if (pos != std::string::npos) {
            pathName = line.substr (pos+pathNameStr.length());
            continue;
        }
        pos = line.find(slotIdStr);
        if (pos != std::string::npos) {
            std::stringstream ss(line.substr (pos+slotIdStr.length()));
            ss >> slotId;

            if(slotId != _cpiRegBus.getInstrInfo().getSlotId()) {
                std::stringstream detail;
                detail << _cpiRegBus.getInstrInfo().getPathName()
                       << " seg: " << _cpiRegBus.getSegId() 
                       << " Invalid slot id " << slotId << std::endl;
                COSMOS_THROW(Cosmos::RuntimeError,
                             "CpiDataSeqManager::RunFromFile: ", detail.str());
            }
            continue;
        }
        pos = line.find(segIdStr);
        if (pos != std::string::npos) {
            std::stringstream ss(line.substr (pos+segIdStr.length()));
            ss >> segId;
            if(segId != _cpiRegBus.getSegId()) {
                std::stringstream detail;
                detail << _cpiRegBus.getInstrInfo().getPathName()
                       << " seg: " << _cpiRegBus.getSegId() 
                       << " Invalid seg id " << segId << std::endl;
                COSMOS_THROW(Cosmos::RuntimeError,
                             "CpiDataSeqManager::RunFromFile: ", detail.str());
            }
            continue;
        }
        pos = line.find(startAddrStr);
        if (pos != std::string::npos) {
            std::stringstream ss(line.substr (pos+startAddrStr.length()+2));
            if(ss.str().length() != 8) {
                std::stringstream detail;
                detail << _cpiRegBus.getInstrInfo().getPathName()
                       << " seg: " << _cpiRegBus.getSegId() 
                       << " Invalid startAddr " << ss.str() << std::endl;
                COSMOS_THROW(Cosmos::RuntimeError,
                             "CpiDataSeqManager::RunFromFile: ", detail.str());
            }
            ss >> std::hex >> startAddr;
            continue;
        }
        pos = line.find(ucodeStr);
        if (pos != std::string::npos) {
            std::stringstream ss(line.substr (pos+ucodeStr.length()+7));
            if(ss.str().length() != 16) {
                std::stringstream detail;
                detail << _cpiRegBus.getInstrInfo().getPathName()
                       << " seg: " << _cpiRegBus.getSegId() 
                       << " Invalid ucode 0x" << ss.str() << std::endl;
                COSMOS_THROW(Cosmos::RuntimeError,
                             "CpiDataSeqManager::RunFromFile: ", detail.str());
            }
            Cosmos::ulong64 ucode;
            ss >> std::hex >> ucode;
            ucodes.push_back(ucode);
            continue;
        }
    }
    file.close();
    
    std::cout << "SeqName   = " << seqName << std::endl;
    std::cout << "PathName  = " << pathName << std::endl;
    std::cout << "SlotId    = " << slotId << std::endl;
    std::cout << "SegId     = " << segId << std::endl;
    std::cout << "StartAddr = 0x" << std::hex << startAddr << std::dec << std::endl;

    unsigned int loadAddr(startAddr + (segId==1 ? 0x200000 : 0x400000));
    for(std::vector<Cosmos::ulong64>::iterator itr(ucodes.begin()), etr(ucodes.end()); itr != etr; ++itr) {
        
        std::cout << "0x" << std::hex << loadAddr << std::dec
                  << " = 0x" << std::hex << std::setw(16) << std::setfill('0')
                  << *itr 
                  << std::dec << std::setfill(' ') << std::endl;
        
        ++loadAddr;
    }

    //------------------------------------------------------------------------------
    //  2. Load sequence table into SDRAM memory (via Segment 1- Page0 memory hydrant) 
    //     starting from the base address calculated above.
    //------------------------------------------------------------------------------
    using namespace CPIN_ONLY::SEG1::CPIN; // Should be the same for CPI* SEG1+

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cpiRegBus.tracedSelf());
    
    unsigned int dsqMemP(0);
    dsqMemP |= (segId << DSQ_MEM_P_BNK_OFFSET) & DSQ_MEM_P_BNK;
    dsqMemP |= (2*startAddr << DSQ_MEM_P_ADR_OFFSET) & DSQ_MEM_P_ADR; // Dword pointer used to address the SDRAM
    reg.write(DSQ_MEM_P, dsqMemP);

    void *ucodePtr = &ucodes[0];
    Cosmos::ArrayOfInt iarr(static_cast<int *>(ucodePtr), ucodes.size()*2, false);
    reg.dmaWrite(DSQ_MEM, iarr);

    //------------------------------------------------------------------------------
    //  3. Write DSQ_BASE to point to the selected sequence table. 
    //     Since instruction offsets are ORed with DSQ_BASE, the same program 
    //     can be executed from different places by modifying DSQ_BASE.
    //------------------------------------------------------------------------------

    unsigned int dsqBaseWr(0);
    dsqBaseWr |= (1         << DSQ_BASE_BNK_WE_OFFSET)  & DSQ_BASE_BNK_WE;
    dsqBaseWr |= (segId     << DSQ_BASE_BNK_OFFSET)     & DSQ_BASE_BNK;  // Set this field to the segment number
    dsqBaseWr |= (1         << DSQ_BASE_OFST_WE_OFFSET) & DSQ_BASE_OFST_WE;
    dsqBaseWr |= (startAddr << DSQ_BASE_OFST_OFFSET)    & DSQ_BASE_OFST;
    reg.write(DSQ_BASE, dsqBaseWr);

    //------------------------------------------------------------------------------
    //  4. Flush the MFIFO by writing a 1 to DSQ_CTL.FL_MF.
    //------------------------------------------------------------------------------

    unsigned int dsqCtlFlMf(0);
    dsqCtlFlMf |= (1 << DSQ_CTL_FL_MF_OFFSET) & DSQ_CTL_FL_MF;
    reg.write(DSQ_CTL, dsqCtlFlMf);

    clearErrors(hwc);

    //------------------------------------------------------------------------------
    //  6. Write DSQ_CTL with the starting offset relative to DSQ_BASE, 
    //     setting DSQ_CTL.EN to one to enable the DataSequencer.
    //------------------------------------------------------------------------------
    unsigned int dsqCtlWr(0);
    dsqCtlWr |= (1        << DSQ_CTL_OFST_WE_OFFSET) & DSQ_CTL_OFST_WE;
    dsqCtlWr |= (0        << DSQ_CTL_OFST_OFFSET)    & DSQ_CTL_OFST;
    dsqCtlWr |= (1        << DSQ_CTL_EN_WE_OFFSET)   & DSQ_CTL_EN_WE;
    dsqCtlWr |= (1        << DSQ_CTL_EN_OFFSET)      & DSQ_CTL_EN; 
    reg.write(DSQ_CTL, dsqCtlWr);
}

CpiDataSeqManager::DmaThreadMgr::DmaThreadMgr(CpiRegBus &regBus, Cosmos::ArrayOfInt &dmaBuf) :
  Cosmos::BasicThread("MFIFO"),
  _cpiRegBus(regBus),
  _dmaReadBuf(dmaBuf)
{
    startup();
}

CpiDataSeqManager::DmaThreadMgr::~DmaThreadMgr()
{
    shutdown();
}

//------------------------------------------------------------------------------
// Method to start the DMA when using MFIFO DMA
//
// The DMA engine has a special relationship with the Data Sequencer 
// to provide an unlimited capture capability using a CPU based memory 
// buffer for capture storage.  
// There is a dedicated Measure Fifo (MFifo) to provide the data linkage. 
// Working together they provide the capability to:
// - Capture the First-N Data-Sequencer values to a CPU memory array[of size N]. 
// - Capture the Last-N  Data-Sequencer values to a CPU memory array[of size N].
//
// When DMA captures the last N values, the DMA engine is programmed into a 
// continuous loop mode and the DMA process must be manually terminated 
// by the controlling SW.
// This also must be done when the Data-Sequencer terminates prior to 
// collecting the N values set to be DMA'd. 
// In all cases, the CPU memory buffer size sets the size-N, while the 
// Data-Sequencer maintains the total number of measurements, 
// used to determine what data is valid in the CPU memory buffer.
//
// 3.5.1.1      DMA data-flow process model
// DMA process model is constructed of the following steps.  
// This process is managed by a specially developed SW driver to 
// work with the targeted system Operating System specific control environment.
//
//  1.  SW Driver constructs descriptor table in Kernel memory, mapping user memory to be PCIe accessible.
//  2.  SW Driver provides descriptor table address to DMA engine, as a single block of 64-bit data words.
//  3.  SW Driver starts DMA engine with length of descriptor table, where any detected error terminates the DMA.
//  4.  DMA engine does CPU memory read of descriptor table.
//  5.  DMA engine processes descriptors until end command is detected, an error is detected or the CPU manually stops the DMA.
//  6.  DMA engine waits for in process, DMA visible, transactions to complete and updates the status appropriately.
//  7.  SW Driver is awakened by a status change interrupt indicating the DMA is done with or without errors.
//
// The descriptor table drives the process, where each descriptor 
// defines a specific action, as shown in Figure 21.  
// By sequencing these together in a single action the DMA engine 
// is capable of off-loading a large variety of data movement from the CPU, 
// while executing the transfer using the full data bandwidth available with the given HW.
// Overall the controller maintains the DMA error and busy status.  
// The Busy status is cleared upon error detection which forcibly 
// terminates an active DMA process.  
// For normal DMA termination, the mirrored busy status is cleared 
// once all data has cleared the Segment and CPU data paths.  
// This status is linked to the mirrored segment status mechanism 
// for CPU access as needed by the SW.  The Error status is only clearable by SW.
// Appendix section 10.2 contains various DMA transfer examples
//
// 10.2.1.3     DMA Data-Sequence MFifo data
//
// The following tables show examples transferring MFifo data to Cpu memory. 
// Like the Register-List DMA, the transfer command is only initiated in the 
// data-collector path to anticipate the arrival of the MFifo data.  
// Since the Data-Sequencer is in control of data generation, 
// the DMA has no control over when the data is generated. 
// Therefore time-outs on the data-collection process are disabled.  
// As such when operating in MFifo mode it is expected that the DMA process 
// can be left waiting for data and will be manually shut-down after 
// the Data-Sequencer has completed a measurement, with no data-loss.  
// Also because the MFifo is a storage / transfer device for the Data-Sequencer, 
// there is no error if data is present in it when the DMA engine is not expecting it.  
// Due to this, the MFifo needs to be properly managed (flushed) by the system SW 
// prior to starting a new measurement sequence, 
// otherwise the prior MFifo data will be included in the transfer.  
// This control is provided by a flush command in the DMA control register.
//
// Table 29. DMA MFifo to CPU of first N values
//
// AD   Descriptor      ARG             Description
// --   --------------- --------------- --------------------------------------------------------------------
// 0    CpuAdrL         CpuAdr[31:0]    Set CPU address (lower 32 bits)
// 1    CpuAdrH         CpuAdr[63:32]   Set CPU address (upper 32 bits). 
// 2    XfrMFifoCpu     Block_Size      Initiate transfer of Block_size values from MFifo to Cpu memory. 
//                                      Data collector accepts data as it arrives until count is received.
//                                      There is NO time-out on the wait period.
// 3    CpuAdrL         CpuAdr[31:0]    Set CPU address (lower 32 bits), next block of data.
// 4    CpuAdrH         CpuAdr[63:32]   Set CPU address (upper 32 bits). 
// 5    XfrMFifoCpu     Block_Size      Initiate collection and transfer of next block to Cpu memory.
// 6    CpuAdrL         CpuAdr[31:0]    Set CPU address (lower 32 bits), next block of data.
// 7    CpuAdrH         CpuAdr[63:32]   Set CPU address (upper 32 bits). 
// 8    XfrMFifoCpu     Block_Size      Initiate collection and transfer of next block to Cpu memory.
// 9    TblEnd  -       End of DMA
//
// If the transfer completes normally, the Dma Count will be the valid samples in CPU memory, 
// which must GE to the DataSequencer measure count.  
// If not, the CPU will need to shutdown the DMA and the Data-Sequencer 
// measure count will indicate the number of values that are valid in CPU memory.
//
// Table 30. DMA MFifo to CPU of last N values (infinite loop)
//
// AD   Descriptor      ARG             Description
// --   --------------- --------------- --------------------------------------------------------------------
// 0    CpuAdrL         CpuAdr[31:0]    Set CPU address (lower 32 bits)
// 1    CpuAdrH         CpuAdr[63:32]   Set CPU address (upper 32 bits). 
// 2    XfrMFifoCpu     Block_Size      Initiate transfer of Block_size values from MFifo to Cpu memory. 
//                                      Data collector accepts data as it arrives until count is received.
//                                      There is NO time-out on the wait period.
// 3    CpuAdrL         CpuAdr[31:0]    Set CPU address (lower 32 bits), next block of data.
// 4    CpuAdrH         CpuAdr[63:32]   Set CPU address (upper 32 bits). 
// 5    XfrMFifoCpu     Block_Size      Initiate collection and transfer of next block to Cpu memory.
// 6    CpuAdrL         CpuAdr[31:0]    Set CPU address (lower 32 bits), next block of data.
// 7    CpuAdrH         CpuAdr[63:32]   Set CPU address (upper 32 bits). 
// 8    XfrMFifoCpu     Block_Size      Initiate collection and transfer of next block to Cpu memory.
// 10   LoopTo          0x0             Create an infinite loop to the beginning, 
//                                      starting an over-write of Cpu memory with the next set of MFifo measured values.
//
// Here the transfer will never complete and will always require CPU termination.  
// The DMA count indicates the size of the memory block.  
// The Data-Sequencer contains the values captured.  If the capture count is 
// LE the transfer size, only the transfer size values are valid relative to location 0 in the table.  
// If the capture count is greater than the transfer count, the last value 
// transferred is == CaptureCount % TransferSize, and the prior values  
// (with wrap-around) represent the last N values of the measurement.
//
// Discussion with Bill:
//
// Typical use case: capture a million but just examine last small N
// Not sure how to set this up from user language but easy to test at driver level.
// Need a change to DataSequencer interface to make this available
// 
// - postDmaRead(additional args to specify first N, last N, or all?)
// - or new interfaces?
//
// If requesting the last N then no other capture read commands will be allowed.
// CPU memory allocation changes required for capture first N versus last N ???
// Need to work with Russ
// - need DMA to be a posted dma access
// 
// Once I am in steps 4 (flush mfifo) and 5 (if needed program DMA ...) then external use of dma should throw an exception.
// - handled in RegisterBus object: _dataSequencerActive
// - Once I am in this mode it needs to be an exception if anyone else tries to dma
// - mutexed to be thread safe, needs to be protected. done at atomic level
// - e.g. DmaAccessBuffer::dmaWrite if _dataSequencerActive throw
// 
// The differences are
//
// if in dma normal mode 
// - DMA sould be complete
// 
// if in last-n mode I have to shut down dma continuous loop:
// - Test runs to completion
// - Verify dma was still active
// - Error if dma is complete (not in continuous mode)
// - turn off dma
// - verify at least N captures in buffer e.g. N=500
// - we don't know which one is the first one
// -- examine measure counter e.g. 1,000,521 values
// -- need to extract it correctly, mod with buffer size
//
// Additional tests to cover with the MFIFO:
//
// - reads just up to limit of mfifo. run without and with dma.
// - reads just over  limit of mfifo. run without and with dma.
//
// - ~1000 arbitrary individual reads
// - dma read of ~2000 values
// - capture first ~100 values
// - capture last  ~100 values
// - Illegal condition: I am capturing last N and someone else wants to do dma for anything else

//      unsigned int dsqCtlDmaen(0); Following register write is implemented by kernel driver
//      dsqCtlDmaen |= DSQ_CTL_DMAEN_WE;
//      dsqCtlDmaen |= (1 << DSQ_CTL_DMAEN_OFFSET) & DSQ_CTL_DMAEN; // 1= MFifo Read port controlled by DMA interface. 
//      reg.write(DSQ_CTL, dsqCtlDmaen);
void CpiDataSeqManager::DmaThreadMgr::Exec()
{
    // Build BufferedAccessData array for MFIFO DMA and pass to ioctl
    Core::BufferedAccessData accessBuf[2];

    PHX_IOCTL_PARMS dmaRead;
    int status;
    memset(reinterpret_cast<void*>(&dmaRead), 0, sizeof(PHX_IOCTL_PARMS));
    accessBuf[0].sData.hw.addr = Core::AccessTypeMfifoRd;
    accessBuf[0].sData.hw.data = (_dmaReadBuf.size()); // Number of result DWORDS, twice as many as measure results, include DSQ start
    accessBuf[1].rDma = _dmaReadBuf.getBuffer();
    dmaRead.buf = accessBuf;
    do {
        dmaRead.count = 2;
        status = _cpiRegBus.devIoctl(PHX_IOCTL_DMA_ACCESS_BUFFER, &dmaRead);
    } while (status < 0 && errno == EAGAIN);
    if (dmaRead.count < 0) { // An error occurred
        if ((unsigned int)dmaRead.count & 0x40000000) {
            COSMOS_THROW(Cosmos::HwError, (getName()+"CpiDataSeqManager::MFIFODmaRead error"), "DMA timeout but status reports success");
        }
        else {
            char errBuf[256];
#ifdef _GNU_SOURCE
            char *errCode = strerror_r(dmaRead.count & 0xFFFF, errBuf, sizeof(errBuf));
            COSMOS_THROW(Cosmos::RuntimeError, (getName()+"CpiDataSeqManager::MFIFODmaRead error"), errCode);
#else       
            strerror_r(dmaRead.count & 0xFFFF, errBuf, sizeof(errBuf));
            COSMOS_THROW(Cosmos::RuntimeError, (getName()+"CpiDataSeqManager::MFIFODmaRead error"), errBuf);
#endif
        }
    }
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// declared in CpiRegisterBus.h
//------------------------------------------------------------------------------
CpiRegBus::CpiSeqTranslator::CpiSeqTranslator(CpiRegBus &regBus,
                                              CpiDataSeqManager &cpiDataSeqManager,
                                              CpiDataSequencer& cpiDataSequencer) :
    _parent(regBus),
    _ucodeVector     (cpiDataSequencer.getUcodeVector()),
    _expExecTimeUs   (cpiDataSequencer.getExpExecTimeUs()),
    _mfifoVector     (cpiDataSequencer.getMFifoVector()),
    _regRdIndexVector(cpiDataSequencer.getRegRdIndexVector()),
    _indRdAddrVector (cpiDataSequencer.getIndRdAddrVector()),
    _dmaRdAddrVector (cpiDataSequencer.getDmaRdAddrVector())
{ 
    const int numBufInstr(cpiDataSequencer.size()); 
    const Core::BufferedAccessArray &buf(cpiDataSequencer.getBufferedAccessArray());

    if(numBufInstr == 0)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::CpiSeqTranslator called with empty DataSequencer buffer", "");

    // Save the addresses of the HwStatus::Items objects 
    // that we are allowed to wait for.
    regBus.getPollerItemSet(_statusTags);
    cpiDataSeqManager.getEventFlagItemSet(_eventFlags);

    _expExecTimeUs = 0;
    start();

    // Translate the encoded instructions
    for(int i(0); i < numBufInstr; i++) {

        const Core::DmaScatterData &elem(buf[i].sData);
        unsigned int tcode = elem.hw.addr & Core::AccessTypeFMask;

        if      (tcode == Core::AccessTypeRegWr) translateRegWr(elem);
        else if (tcode == Core::AccessTypeRegRd) translateRegRd(elem);
        else if (tcode == Core::AccessTypeXfrRt) translateXfrRt(elem);
        else if (tcode == Core::AccessTypeSqITm) translateSqITm(elem);
        else if (tcode == Core::AccessTypeSqWTm) translateSqWTm(elem);
        else {
            if (++i >= numBufInstr)
                COSMOS_THROW(Cosmos::RuntimeError,
                             "CpiRegBus::CpiSeqTranslator::CpiSeqTranslator(): corrupt buffer", "");
            
            const Core::BufferedAccessData &data(buf[i]);
            if      (tcode == Core::AccessTypeIndRd) translateIndRd(elem, data);
            else if (tcode == Core::AccessTypeDmaSc) translateDmaSc(elem, data);
            else if (tcode == Core::AccessTypeDmaWr) translateDmaWr(elem, data);
            else if (tcode == Core::AccessTypeDmaRd) translateDmaRd(elem, data);
            else if (tcode == Core::AccessTypeSqWTg) translateSqWTg(data);
            else 
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "CpiRegBus::CpiSeqTranslator::CpiSeqTranslator(): unknown access type", "");
        }
    }

    halt();
    _expExecTimeUs = (_expExecTimeUs+1)/2; // we incremented by 1 for each 500ns RTC
    cpiDataSequencer.addState(Core::DataSequencer::Translated);
}

//-----------------------------------------------------------------------------
CpiRegBus::CpiSeqTranslator::~CpiSeqTranslator()
{ 
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::loadTimeout(unsigned int uSec)
{ 
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::loadTimeout" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    if(uSec > SEQ::InitTimerDelayMaxUs) {
        std::stringstream detail;
        detail << "given value = " << uSec << " us. max value = 524287 us" << std::endl;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiRegBus::CpiSeqTranslator::loadTimeout: timeout out of range", detail.str());
    }
    unsigned int delay(2*uSec); // 500 ns clock

    ucode = 0;
    ucode |= ((SEQ::InitTimerCmd       & SEQ::InitTimerCmdMask)   << SEQ::InitTimerCmdShft);
    ucode |= ((SEQ::InitTimerLdTimeOut & SEQ::InitTimerLdMask)    << SEQ::InitTimerLdShft);
    ucode |= ((delay                   & SEQ::InitTimerDelayMask) << SEQ::InitTimerDelayShft);
    saveMicroCode(ucode, 1+delay);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::loadTime(const Cosmos::ulong64 InitTimerLd, unsigned int uSec)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::loadTime uSec = 0x" << std::hex << uSec << std::dec << " (" << uSec << ")" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    switch(InitTimerLd) {
    case SEQ::InitTimerLdTimer1 :
    case SEQ::InitTimerLdTimer2 :
        break;
    case SEQ::InitTimerLdLpCntr :
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::loadTime: InitTimerLdLpCntr not implemented yet", "");
        break;
    default :
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::loadTime: Invalid InitTimerLd", "");
    }

    unsigned int progDelay(0);
    unsigned int delayUSec(uSec?uSec:1);

    do {
        if (delayUSec <= SEQ::InitTimerDelayMaxUs) {
            progDelay = 2*delayUSec;
            delayUSec = 0; // no remainder
        }
        else {
            progDelay  = 2*SEQ::InitTimerDelayMaxUs;
            delayUSec -=   SEQ::InitTimerDelayMaxUs; // has remainder
        }

        //------------------------------------------------------------------------------
        // InitTimer [63:56] = Cmd = 0x06
        //           [31:30] = LD
        //           [19:00] = Delay = udly
        // Write to MFifo = false
        //------------------------------------------------------------------------------
        ucode = 0;
        ucode |= ((SEQ::InitTimerCmd & SEQ::InitTimerCmdMask)   << SEQ::InitTimerCmdShft);
        ucode |= ((InitTimerLd       & SEQ::InitTimerLdMask)    << SEQ::InitTimerLdShft);
        ucode |= ((progDelay         & SEQ::InitTimerDelayMask) << SEQ::InitTimerDelayShft);
        saveMicroCode(ucode,1);

        if(delayUSec > 0) {
            //------------------------------------------------------------------------------
            // pauseFor [63:56] = Cmd = 0x07    
            //          [27:24] = Cond = timer1done or timer2done
            // Write to MFifo = true
            //------------------------------------------------------------------------------
            ucode = 0;
            ucode |= ((SEQ::PauseForCmd & SEQ::PauseForCmdMask) << SEQ::PauseForCmdShft);
            if (InitTimerLd == SEQ::InitTimerLdTimer1) 
                ucode |= ((SEQ::PauseForCondTm1Done & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
            else            
                ucode |= ((SEQ::PauseForCondTm2Done & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
            saveMicroCode(ucode, 1+progDelay);
            saveMFifoExpect((MFIFO::PauseForType & MFIFO::TypeMask) << MFIFO::TypeShft);
        }
    } while (delayUSec > 0);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateRegWr(const Core::DmaScatterData &elem)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateRegWr" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    unsigned int regAddr = elem.hw.addr & ~(Core::AccessTypeFMask);
    unsigned int data  = elem.hw.data;

    if(regAddr > SEQ::Write32RegAddrMax)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::translateRegWr : register address out of bounds", "");

    //------------------------------------------------------------------------------
    // Write32 [63:56] = Cmd = 0x03
    //         [55:32] = Reg Address: /Rscr/Func (includes xx)
    //         [31:00] = Data
    // Write to MFifo = false
    //------------------------------------------------------------------------------
    ucode = 0;
    ucode |= ((SEQ::Write32Cmd & SEQ::Write32CmdMask)     << SEQ::Write32CmdShft);
    ucode |= ((regAddr         & SEQ::Write32RegAddrMask) << SEQ::Write32RegAddrShft);
    ucode |= ((data            & SEQ::Write32DataMask)    << SEQ::Write32DataShft);
    saveMicroCode(ucode,1);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateRegRd(const Core::DmaScatterData &elem)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateRegRd" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    unsigned int regAddr = elem.hw.addr & ~(Core::AccessTypeFMask);
    unsigned int rdIndex = elem.hw.data;

    if(regAddr > SEQ::Read32RegAddrMax)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::translateRegRd : register address out of bounds", "");

    //------------------------------------------------------------------------------
    // Read32 [63:56] = Cmd = 0x01      
    //        [55:32] = Reg Address: /Rscr/Func (includes xx)
    // Write to MFifo = true
    //------------------------------------------------------------------------------
    ucode = 0;
    ucode |= ((SEQ::Read32Cmd & SEQ::Read32CmdMask)     << SEQ::Read32CmdShft);
    ucode |= ((regAddr        & SEQ::Read32RegAddrMask) << SEQ::Read32RegAddrShft);
    saveMicroCode(ucode,1);
    
    Cosmos::ulong64 expect(0);
    expect |= ((MFIFO::Read32Type & MFIFO::TypeMask)          << MFIFO::TypeShft);
    expect |= ((regAddr           & MFIFO::Read32RegAddrMask) << MFIFO::Read32RegAddrShft);
    expect |= ((MFIFO::RegRdType  & MFIFO::ReadTypeMask)      << MFIFO::ReadTypeShft);
    saveMFifoExpect(expect);

    _regRdIndexVector.push_back(rdIndex);

#if ENABLE_DEBUG
    std::cout << "  _regRdIndexVector.push_back(rdIndex) " << rdIndex << std::endl;
#endif
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateXfrRt(const Core::DmaScatterData &elem)
{
    // Transfer rate is half a meg
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "CpiRegBus::CpiSeqTranslator::translateXfrRt: not implemented", "");
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateSqITm(const Core::DmaScatterData &elem)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateSqITm" << std::endl;
#endif

    unsigned int timer = elem.hw.addr & ~(Core::AccessTypeFMask);
    unsigned int udly  = elem.hw.data; // delay in microseconds

    if ((timer != 1) && (timer != 2))
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::translateSqITm: unexpected timer", "");

    loadTime((timer == 1) ? SEQ::InitTimerLdTimer1 : SEQ::InitTimerLdTimer2, udly);
}

//-----------------------------------------------------------------------------
// DataSequencer wait for timer
void CpiRegBus::CpiSeqTranslator::translateSqWTm(const Core::DmaScatterData &elem)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateSqWTm" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    unsigned int timer = elem.hw.addr & ~(Core::AccessTypeFMask);

    if ((timer != 1) && (timer != 2))
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::translateSqWTm: unexpected timer", "");

    //------------------------------------------------------------------------------
    // pauseFor [63:56] = Cmd = 0x07    
    //          [27:24] = Cond = timer1done or timer2done
    // Write to MFifo = true
    //------------------------------------------------------------------------------
    ucode = 0;
    ucode |= ((SEQ::PauseForCmd & SEQ::PauseForCmdMask) << SEQ::PauseForCmdShft);
    if (timer == 1) 
        ucode |= ((SEQ::PauseForCondTm1Done & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
    else            
        ucode |= ((SEQ::PauseForCondTm2Done & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
    saveMicroCode(ucode,1);
    saveMFifoExpect((MFIFO::PauseForType & MFIFO::TypeMask) << MFIFO::TypeShft);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateIndRd(const Core::DmaScatterData &elem, 
                                                 const Core::BufferedAccessData &data)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateIndRd" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);
    
    unsigned int regAddr = elem.hw.addr & ~(Core::AccessTypeFMask);

    if(regAddr > SEQ::Read32RegAddrMax)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::translateIndRd : register address out of bounds", "");

    //------------------------------------------------------------------------------
    // Read32 [63:56] = Cmd = 0x01      
    //        [55:32] = Reg Address: /Rscr/Func (includes xx)
    // Write to MFifo = true
    //------------------------------------------------------------------------------
    ucode = 0;
    ucode |= ((SEQ::Read32Cmd & SEQ::Read32CmdMask)     << SEQ::Read32CmdShft);
    ucode |= ((regAddr        & SEQ::Read32RegAddrMask) << SEQ::Read32RegAddrShft);
    saveMicroCode(ucode,1);

    Cosmos::ulong64 expect(0);
    expect |= ((MFIFO::Read32Type & MFIFO::TypeMask)          << MFIFO::TypeShft);
    expect |= ((regAddr           & MFIFO::Read32RegAddrMask) << MFIFO::Read32RegAddrShft);
    expect |= ((MFIFO::IndRdType  & MFIFO::ReadTypeMask)      << MFIFO::ReadTypeShft);
    saveMFifoExpect(expect);

    _indRdAddrVector.push_back(&(*data.rDma)); // address to transfer read result from MFifo

#if ENABLE_DEBUG
    std::cout << "  _indRdAddrVector.push_back(&(*data.rDma)) " <<std::setw(8)<< &(*data.rDma) << std::endl;
#endif
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateDmaSc(const Core::DmaScatterData &elem, 
                                                 const Core::BufferedAccessData &data)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateDmaSc" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    unsigned int arrSize = elem.hw.data;
    const Core::DmaScatterData *sDma = data.sDma;

    for(unsigned int ui=0; ui<arrSize; ++ui) {
                unsigned int regAddr, data;
                _parent.extractScatterData(sDma[ui], regAddr, data);
                regAddr &= ~(Core::AccessTypeFMask);

        if(regAddr > SEQ::Write32RegAddrMax)
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "CpiRegBus::CpiSeqTranslator::translateDmaSc : register address out of bounds", "");

        //------------------------------------------------------------------------------
        // Write32 [63:56] = Cmd = 0x03
        //         [55:32] = Reg Address: /Rscr/Func (includes xx)
        //         [31:00] = Data
        // Write to MFifo = false
        //------------------------------------------------------------------------------
        ucode = 0;
        ucode |= ((SEQ::Write32Cmd & SEQ::Write32CmdMask)     << SEQ::Write32CmdShft);
        ucode |= ((regAddr         & SEQ::Write32RegAddrMask) << SEQ::Write32RegAddrShft);
        ucode |= ((data            & SEQ::Write32DataMask)    << SEQ::Write32DataShft);
        saveMicroCode(ucode,1); 
    }
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateDmaWr(const Core::DmaScatterData &elem, 
                                                 const Core::BufferedAccessData &data)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateDmaWr" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    unsigned int regAddr = elem.hw.addr & ~(Core::AccessTypeFMask);
    unsigned int arrSize = elem.hw.data;
    const int *wDma = data.wDma;

    if(regAddr > SEQ::Write32RegAddrMax)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::translateDmaWr : register address out of bounds", "");

    for(unsigned int ui=0; ui<arrSize; ++ui) {
        //------------------------------------------------------------------------------
        // Write32 [63:56] = Cmd = 0x03
        //         [55:32] = Reg Address: /Rscr/Func (includes xx)
        //         [31:00] = Data
        // Write to MFifo = false
        //------------------------------------------------------------------------------
        ucode = 0;
        ucode |= ((SEQ::Write32Cmd & SEQ::Write32CmdMask)     << SEQ::Write32CmdShft);
        ucode |= ((regAddr         & SEQ::Write32RegAddrMask) << SEQ::Write32RegAddrShft);
        ucode |= ((wDma[ui]        & SEQ::Write32DataMask)    << SEQ::Write32DataShft);
        saveMicroCode(ucode,1); 
    }
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateDmaRd(const Core::DmaScatterData &elem, 
                                                 const Core::BufferedAccessData &data)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateDmaRd" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    unsigned int regAddr = elem.hw.addr & ~(Core::AccessTypeFMask);
    unsigned int arrSize = elem.hw.data;
    int *rDma = data.rDma;

    if(regAddr > SEQ::Read32RegAddrMax)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::translateDmaRd : register address out of bounds", "");

    _dmaRdAddrVector.reserve(_dmaRdAddrVector.size()+arrSize);
    
    for(unsigned int ui=0; ui<arrSize; ++ui) {
        //------------------------------------------------------------------------------
        // Read32 [63:56] = Cmd = 0x01  
        //        [55:32] = Reg Address: /Rscr/Func (includes xx)
        // Write to MFifo = true
        //------------------------------------------------------------------------------
        ucode = 0;
        ucode |= ((SEQ::Read32Cmd & SEQ::Read32CmdMask)     << SEQ::Read32CmdShft);
        ucode |= ((regAddr        & SEQ::Read32RegAddrMask) << SEQ::Read32RegAddrShft);
        saveMicroCode(ucode,1);

        Cosmos::ulong64 expect(0);
        expect |= ((MFIFO::Read32Type & MFIFO::TypeMask)          << MFIFO::TypeShft);
        expect |= ((regAddr           & MFIFO::Read32RegAddrMask) << MFIFO::Read32RegAddrShft);
        expect |= ((MFIFO::DmaRdType  & MFIFO::ReadTypeMask)      << MFIFO::ReadTypeShft);
        saveMFifoExpect(expect);

        _dmaRdAddrVector.push_back(&rDma[ui]); // address to transfer DMA read result from MFifo

#if ENABLE_DEBUG
        std::cout << "  regAddr 0x" << std::setfill ('0') <<std::setw(8)<<std::hex << regAddr <<std::dec<<std::endl;
        std::cout << "  expect  0x" << std::setfill ('0') <<std::setw(8)<<std::hex << expect  <<std::dec<<std::endl;  
        std::cout << "  _dmaRdAddrVector.push_back(&rDma[ui]) "<<std::setfill ('0')<<std::setw(8)<<std::hex << &rDma[ui] << std::endl;
#endif
    }
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::waitForStatusResult(const Core::HwStatus::Event &ev)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::waitForStatusResult" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    // Register Status control
    const Core::HwRegisterStatus *sbit(dynamic_cast<const Core::HwRegisterStatus*>(ev.getItem().get()));
    if (!sbit)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::waitForStatusResult: HwRegisterStatus dynamic_cast failed", "");

    unsigned int regAddr = sbit->getFunc();
    unsigned int xorMask = sbit->getXor();
    unsigned int andMask = sbit->getMask();
    bool         nz      = sbit->getNZero();
    
    if(regAddr > SEQ::RdStatus1RegAddrMax)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::waitForStatusResult: regAddr out of range", "");

    if(ev.getCondition() == Core::HwStatus::IsClear)
        nz = !nz;

    //------------------------------------------------------------------------------
    // RdStatus1 [63:56] = Cmd = 0x05
    //           [55:32] = Reg Address: /Rscr/Func (includes xx)
    //           [31:00] = Status Xor Mask
    // Write to MFifo = false
    //------------------------------------------------------------------------------
    ucode = 0;
    ucode |= ((SEQ::RdStatus1Cmd & SEQ::RdStatus1CmdMask)     << SEQ::RdStatus1CmdShft);
    ucode |= ((regAddr           & SEQ::RdStatus1RegAddrMask) << SEQ::RdStatus1RegAddrShft);
    ucode |= ((xorMask           & SEQ::RdStatus1XorMaskMask) << SEQ::RdStatus1XorMaskShft);
    saveMicroCode(ucode,1);
    
    //------------------------------------------------------------------------------
    // RdStatus2 [63:56] = Cmd = 0x85
    //           [31:00] = Status And Mask
    // Write to MFifo = false
    //------------------------------------------------------------------------------
    ucode = 0;
    ucode |= ((SEQ::RdStatus2Cmd & SEQ::RdStatus2CmdMask)     << SEQ::RdStatus2CmdShft);
    ucode |= ((andMask           & SEQ::RdStatus2AndMaskMask) << SEQ::RdStatus2AndMaskShft);
    saveMicroCode(ucode,1);
    
    //------------------------------------------------------------------------------
    // CJump [63:56] = Cmd = 0x08
    //       [52:32] = Inst Branch Address = back to RdStatus1
    //       [31:30] = LE   = BrTrue or BrFalse
    //       [27:24] = Cond = Rslt0  or Rslt1
    // Write to MFifo = true
    //------------------------------------------------------------------------------
    // Note: CJumpInBrAddr is a relative addess that does not need to be adjusted.
    unsigned int instBrAddr = getNumCmds() - 2; // go back to RdStatus1
    
    if(instBrAddr > SEQ::CJumpInBrAddrMax)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::waitForStatusResult: instBrAddr out of range", "");

    ucode = 0;
    ucode |= ((SEQ::CJumpCmd   & SEQ::CJumpCmdMask)      << SEQ::CJumpCmdShft);
    ucode |= ((instBrAddr      & SEQ::CJumpInBrAddrMask) << SEQ::CJumpInBrAddrShft);
    ucode |= ((SEQ::CJumpLeBrFalse & SEQ::CJumpLeMask )  << SEQ::CJumpLeShft);
    if (nz)
        ucode |= ((SEQ::CJumpCondStatRslt0 & SEQ::CJumpCondMask) << SEQ::CJumpCondShft);
    else
        ucode |= ((SEQ::CJumpCondStatRslt1 & SEQ::CJumpCondMask) << SEQ::CJumpCondShft);

    saveMicroCode(ucode,1);
    saveMFifoExpect((MFIFO::CJumpType & MFIFO::TypeMask) << MFIFO::TypeShft);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::waitForEventFlag(const Core::HwStatus::Event &ev)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::waitForEventFlag" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);

    const EventFlagItem *eventFlagItem(dynamic_cast<const EventFlagItem*>(ev.getItem().get()));
    if(!eventFlagItem)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::waitForEventFlag: EventFlagItem dynamic_cast failed", "");

    const std::string &name = eventFlagItem->getName();

    //------------------------------------------------------------------------------
    // pauseFor [63:56] = Cmd = 0x07    
    //          [27:24] = Cond = EventFlag0 .. EventFlag3
    // Write to MFifo = true
    //------------------------------------------------------------------------------
    ucode = 0;
    ucode |= ((SEQ::PauseForCmd & SEQ::PauseForCmdMask) << SEQ::PauseForCmdShft);

    if     (name == "DoneA") ucode|=((SEQ::PauseForCondEvFlg0 & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
    else if(name == "DoneB") ucode|=((SEQ::PauseForCondEvFlg1 & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
    else if(name == "DoneC") ucode|=((SEQ::PauseForCondEvFlg2 & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
    else if(name == "DoneD") ucode|=((SEQ::PauseForCondEvFlg3 & SEQ::PauseForCondMask) << SEQ::PauseForCondShft);
    else
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "CpiRegBus::CpiSeqTranslator::waitForEventFlag: unexpected eventFlag", "");

    saveMicroCode(ucode,1);
    saveMFifoExpect((MFIFO::PauseForType & MFIFO::TypeMask) << MFIFO::TypeShft);
}

//-----------------------------------------------------------------------------
bool findItemName(std::set<Core::HwStatus::Item*> itemPtrs, const std::string &name)
{
    for(auto itr(itemPtrs.begin()), etr(itemPtrs.end()); itr != etr; ++itr) {
        if((*itr)->getName() == name)
            return true;
    }
    return false;
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::translateSqWTg(const Core::BufferedAccessData &data)
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::translateSqWTg" << std::endl;
#endif
    Core::HwStatus::Tag *tag = static_cast<Core::HwStatus::Tag*>(data.pTag);

    //------------------------------------------------------------------------------
    // Insert a timout for the tag
    // If sequence times out then the sequence is terminated and
    // the Measurement FIFO Halt condition will be encoded as 0xF2 = Timeout halt
    //------------------------------------------------------------------------------
    unsigned int timeOutUs = tag->maxTimeOut();
    loadTimeout(timeOutUs);

    const Core::HwStatus::EventTbl &evTbl = tag->getEvents();
    std::vector<Core::HwStatus::Event>::const_iterator it;
    for (it=evTbl.begin(); it < evTbl.end(); it++) {

#if ENABLE_DEBUG
        std::cout << "it->getItem() " << it->getItem() << std::endl;
#endif
        if (_statusTags.count(it->getItem().get()))
            waitForStatusResult(*it);
        else if(_eventFlags.count(it->getItem().get()))
            waitForEventFlag(*it); // pause for event 0-3
        else if (!Core::TesterBusIf().isSimMode()) {
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "CpiRegBus::CpiSeqTranslator::translateSqWTg: unexpected ItemPtr", "");
        } 
        else { 
            // not found and running in simulation
            if(findItemName(_statusTags, (it->getItem())->getName()))
                waitForStatusResult(*it);
            else if(findItemName(_eventFlags, (it->getItem())->getName()))
                waitForEventFlag(*it); // pause for event 0-3
            else { 
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "CpiRegBus::CpiSeqTranslator::translateSqWTg: unexpected ItemPtr", "");
            }
        } 
    }

    // Clear the timout for the Tag
    if(timeOutUs)
        loadTimeout(0);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::start()
{
#if ENABLE_DEBUG
    std::cout << "CpiRegBus::CpiSeqTranslator::start" << std::endl;
#endif
    saveMFifoExpect((MFIFO::StartType & MFIFO::TypeMask) << MFIFO::TypeShft);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::halt()
{
#if ENABLE_DEBUG 
    std::cout << "CpiRegBus::CpiSeqTranslator::halt" << std::endl;
#endif
    Cosmos::ulong64 ucode(0);
    ucode |= (SEQ::HaltCmd & SEQ::HaltCmdMask) << SEQ::HaltCmdShft;
    saveMicroCode(ucode,1);
    saveMFifoExpect((MFIFO::HaltType & MFIFO::TypeMask) << MFIFO::TypeShft);
}

//-----------------------------------------------------------------------------
unsigned int CpiRegBus::CpiSeqTranslator::getNumCmds()
{
    return _ucodeVector.size(); // used for CJump
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::saveMicroCode(const Cosmos::ulong64 ucode, 
                                                unsigned int expExecTime)
{
    _expExecTimeUs += expExecTime; // will be converted to usec at return time
    _ucodeVector.push_back(ucode);
}

//-----------------------------------------------------------------------------
void CpiRegBus::CpiSeqTranslator::saveMFifoExpect(const Cosmos::ulong64 expect)
{
    // Save the MFifo expected value so that it can be compared to the MFifo result.
    // It is an exception if they don't match.
    // The vector can then be used to store the result value for debug.
    _mfifoVector.push_back(expect);
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
