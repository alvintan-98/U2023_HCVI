///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2024 by LTX-Credence, Milpitas, California.             //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_HVAuthzdAndLBPresent.cpp
// Purpose: Implementation of VI100_HVAuthzdAndLBPresent and LB_PRESENT task
//
///////////////////////////////////////////////////////////////////////////

#include "VI100_HVAuthzdAndLBPresent.h"
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h" // VI100 registers
#include "XDB/Phoenix/derived/registers/SDU.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "DCVBase.h"
#include "/vobs/lc-comp/core/instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::PHX_VI100::SEG0::CPIN;
using namespace LTXC::SDU::SEG1::SDU;

namespace {
  // Find the first SDU slot as it may not always be in the first slot of the cage
  int findFirstSduSlot(int cageNum){
    int	startSlot(IMA_BASE_SLOT[cageNum]);
    int	endSlot(IMA_BASE_SLOT[cageNum]+30);
    for (int testSlot = startSlot; testSlot <= endSlot; ++testSlot){
      if ((UTL_SYSTEMDIAG::GetInstrumentNameForSlot(testSlot) == "PHX_SDU") || (UTL_SYSTEMDIAG::GetInstrumentNameForSlot(testSlot) == "PHX_SDU3")) // this always exist in VTAP
        return testSlot;
    } 
    // If SDU not found in the cage, return -1
    return -1;
  }
}
//-----------------------------------------------------------------------
//VI100 HVAUTHZD Check

//1. Turn off the Override for HVAUTHZD
//2. Check SDU type and slot (Dmdx or DxV)
//3. Read BP_HVAUTHZD (bit 7) and in the CPIQ SEG0_CTL register and VIC.STAT HVAUTHZD, HVAUTHZD_ERR and check that it is Low
//4. Force HVAUTHZD High by writing the SDU LB_CSR register HVAUTHZD_FRC bit
//5. Check that BP_HVAUTHZD and VIC.STAT HVAUTHZD, HVAUTHZD_ERR is High
//6. Unforce HVAUTHZD in the SDU
//7. Check that BP_HVAUTHZD and VIC.STAT HVAUTHZD, HVAUTHZD_ERR is again Low

//VI100 LB PRESENT Check

//1.Turn off the Override for LB_PRESENT from VIC
//2.Check SDU type and slot (Dmdx or DxV)
//3.Read VIC.STAT LB_PRESENT, and LB_PRESENT_ERR to check the status, all statuses expect 0.
//4.Force LB_PRESENT High by writing the SDU LB_CSR register LB_CSR_LB_PRESENT_WE, LB_CSR_LB_PRESENT_OE, LB_CSR_LB_PRESENT_FRC, LB_CSR_LB_PRESENT_OVR bit
//5.Read LB_PRESENT, and LB_PRESENT_ERR to check the status, LB_PRESENT statuses expect 1 and LB_PRESENT_ERR statuses expect 0.
//6.Force LB_PRESENT Low by writing the SDU LB_CSR register LB_CSR_LB_PRESENT_WE, LB_CSR_LB_PRESENT_OE, LB_CSR_LB_PRESENT_FRC, LB_CSR_LB_PRESENT_OVR bit
//7.Read LB_PRESENT, and LB_PRESENT_ERR to check the status, all statuses expect 0.
//8.In the Task Cleanup, Turn back on the Override for LB_PRESENT from VIC


// Part1: HVAUTHZD signal path SDU --> Backplane --> CPIN --> VI100 FPGA
bool VI100_HVAuthzdAndLBPresent::HVAUTHZDTest(const utl_IPinML& iPins)
{
    bool testPassed(true);

    // generic parameters
    double regDelay(0);
    int verbose(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SDURegDelay", regDelay);

    int bpHVAuthzdDlogId(0);
    int vicHVAuthzdDlogId(1000);
    int vicHVAuthzdErrDlogId(2000);

    int testPoints(3);
    int BpHVAuthzdExpect[testPoints] = {0, 1, 0};
    int vicHVAuthzdExpect[testPoints] = {0, 1, 0};
    int vicHVAuthzdErrExpect = 0;

    int const seg0(0);
    int const SDUsegment(1);

    int setHVAuthzdSDU(0);
    int SDUslot(0);
    int unsetHVAuthzdSDU(0);
    int readBpHVAuthzd(0);
    int readVicHVAuthzd(0);
    int readVicHVAuthzdErr(0);
    // Register value for LB_CSR
    setHVAuthzdSDU = LB_CSR_HVAUTHZD_FRC | LB_CSR_HVAUTHZD_OE | LB_CSR_HVAUTHZD_WE;
    unsetHVAuthzdSDU = LB_CSR_HVAUTHZD_OE | LB_CSR_HVAUTHZD_WE;

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    VI100_DcvUtil::EnableHvAuthorized(iPins, VI100_DcvUtil::Bypass);
    
    // Search SDU slotId
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        SDUslot = findFirstSduSlot(thisCage);
        // No SDU found in this cage, skip this test
        if (SDUslot == -1)
          continue;
        
        std::stringstream bpHVAuthzdDlogMsg;
        std::stringstream vicHVAuthzdDlogMsg;
        std::stringstream vicHVAuthzdErrDlogMsg;
        bpHVAuthzdDlogMsg << "BackPlane HV Authorize state Low";
        for(int highLowSwap = 0; highLowSwap < testPoints; highLowSwap++) { // 0:Low / 1:High / 2:Low
          if(highLowSwap == 1) {
            UTL_SYSTEMDIAG::WriteRegister(LB_CSR, SDUslot, SDUsegment, setHVAuthzdSDU);
            bpHVAuthzdDlogMsg.str("");
            bpHVAuthzdDlogMsg << "BackPlane HV Authorize state High";
            vicHVAuthzdDlogMsg.str("");
            vicHVAuthzdDlogMsg << "VIC HV Authorize state High";
            vicHVAuthzdErrDlogMsg.str("");
            vicHVAuthzdErrDlogMsg << "VIC HV Authorize Error state High";
          }
          else if(highLowSwap == 0 || highLowSwap == 2) {
            if(highLowSwap != 0)
              UTL_SYSTEMDIAG::WriteRegister(LB_CSR, SDUslot, SDUsegment, unsetHVAuthzdSDU);
            bpHVAuthzdDlogMsg.str("");
            bpHVAuthzdDlogMsg << "BackPlane HV Authorize state Low";
            vicHVAuthzdDlogMsg.str("");
            vicHVAuthzdDlogMsg << "VIC HV Authorize state Low";
            vicHVAuthzdErrDlogMsg.str("");
            vicHVAuthzdErrDlogMsg << "VIC HV Authorize Error state Low";
          }
          Core::Resource cageRsrc(thisCageiPinML.GetFilteredTesterBusResource());
          for (Core::SlotRsrcIter sItr(cageRsrc); !sItr.atEnd(); ++sItr) {
            if(highLowSwap != 0)
              hwc.usDelay().wait(reg.getTag((int)(regDelay * 1e6)).get());

            int slot = (*sItr).getSlotId();
            int chan = ((*sItr).getFirstResourceItem().getInstrRelativeId()) / NUM_RESOURCES_PER_CHANNEL + 1;

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (! instr) {
              std::stringstream detail;
              detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
              COSMOS_THROW(Cosmos::RuntimeError,
                  "Core::Instrument object not found", detail.str());
            }  // if instr

            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
            reg.setRegisterBus(regBus);
            readBpHVAuthzd = (UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0) & SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD) >> SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD_OFFSET;

            if (verbose) {
              int const checkBP_HVOne(UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0));
              std::cout << "SEG0_CTL: 0x" << std::hex << checkBP_HVOne << std::dec << std::endl;
            }

            if (VI100_DcvUtil::isSim())
              readBpHVAuthzd = BpHVAuthzdExpect[highLowSwap];
            testPassed &= GenericDlog::DLog(
                /* testID   */ bpHVAuthzdDlogId+highLowSwap,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ readBpHVAuthzd,
                /* expected */ BpHVAuthzdExpect[highLowSwap],
                /* loLim    */ BpHVAuthzdExpect[highLowSwap],
                /* hiLim    */ BpHVAuthzdExpect[highLowSwap],
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_INT,
                /* comment  */ bpHVAuthzdDlogMsg.str().c_str());

            for (Core::SegmentRsrcIter segItr(*sItr); !segItr.atEnd(); ++segItr) {
              reg.setResource(*segItr);
              int segChan = ((*segItr).getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) +1;
              int readVicStat = reg.read(VIC_STAT);
              readVicHVAuthzd = (readVicStat & VIC_STAT_HVAUTHZD) >> VIC_STAT_HVAUTHZD_OFFSET;
              readVicHVAuthzdErr = (readVicStat & VIC_STAT_HVAUTHZD_ERR) >> VIC_STAT_HVAUTHZD_ERR_OFFSET;
              if (VI100_DcvUtil::isSim()) {
                readVicHVAuthzd = vicHVAuthzdExpect[highLowSwap];
                readVicHVAuthzdErr = vicHVAuthzdErrExpect;
              }
              testPassed &= GenericDlog::DLog(
                  /* testID   */ vicHVAuthzdDlogId+highLowSwap,
                  /* slot     */ slot,
                  /* chan     */ segChan,
                  /* value    */ readVicHVAuthzd,
                  /* expected */ vicHVAuthzdExpect[highLowSwap],
                  /* loLim    */ vicHVAuthzdExpect[highLowSwap],
                  /* hiLim    */ vicHVAuthzdExpect[highLowSwap],
                  /* scaling  */ DCV::DLOG_SCALE_NONE,
                  /* units    */ DCV::DLOG_UNIT_INT,
                  /* comment  */ vicHVAuthzdDlogMsg.str().c_str());

              testPassed &= GenericDlog::DLog(
                  /* testID   */ vicHVAuthzdErrDlogId+highLowSwap,
                  /* slot     */ slot,
                  /* chan     */ segChan,
                  /* value    */ readVicHVAuthzdErr,
                  /* expected */ vicHVAuthzdErrExpect,
                  /* loLim    */ vicHVAuthzdErrExpect,
                  /* hiLim    */ vicHVAuthzdErrExpect,
                  /* scaling  */ DCV::DLOG_SCALE_NONE,
                  /* units    */ DCV::DLOG_UNIT_INT,
                  /* comment  */ vicHVAuthzdErrDlogMsg.str().c_str());
            } // segItr: read VIC HV Authzd
          } // sItr
            } // highLowSwap
    } // cageItr

    VI100_DcvUtil::EnableHvAuthorized(iPins, VI100_DcvUtil::OvrDrive1, 100.0e-3);
    
    return testPassed;
}

//------------------------------------------------------------------------
// Part 2: LB Present signal SDU --> Backplane --> VI100 Fpga
bool VI100_HVAuthzdAndLBPresent::LBPresentTest(const utl_IPinML& iPins)
{
    bool testPassed(true);

    // generic parameters
    double regDelay(0);
    int verbose(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SDURegDelay", regDelay);

    int LBPresentDlogId(10000);
    int LBPresentErrDlogId(11000);

    int testPoints(3);
    int vicLBPresentExpect[testPoints]  = {0, 1, 0};
    int vicLBPresentErrExpect  = 0;

    int const seg0(0);
    int const SDUsegment(1);

    int setLBPresentSDU(0);
    int SDUslot(0);
    int unsetLBPresentSDU(0);
    int readVicLBPresent(0);
    int readVicLBPresentErr(0);
    // Register value for LB_CSR
    //setLBPresentSDU = LB_CSR_LB_PRESENT_WE | LB_CSR_LB_PRESENT_OE | LB_CSR_LB_PRESENT_FRC | LB_CSR_LB_PRESENT_OVR;
    //unsetLBPresentSDU = LB_CSR_LB_PRESENT_WE | LB_CSR_LB_PRESENT_OE;
    setLBPresentSDU = LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_BP_LB_PRESENT_OVR | LB_CSR_DIAG_MODE_WE | LB_CSR_DIAG_MODE;
    unsetLBPresentSDU = LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_DIAG_MODE_WE;
    
    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    VI100_CommonUtil::LbPresentReset(iPins);
    
    // Search SDU slotId
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        SDUslot = findFirstSduSlot(thisCage);
        // No SDU found in this cage, skip this test
        if (SDUslot == -1)
          continue;

        std::stringstream vicLBPresentDlogMsg;
        std::stringstream vicLBPresentErrDlogMsg;

        for(int highLowSwap = 0; highLowSwap < testPoints; highLowSwap++) {// 0:Low / 1:High / 2:Low
          if(highLowSwap == 1) {
            UTL_SYSTEMDIAG::WriteRegister(LB_CSR, SDUslot, SDUsegment, setLBPresentSDU);
            vicLBPresentDlogMsg.str("");
            vicLBPresentDlogMsg << "VIC LB Present state High";
            vicLBPresentErrDlogMsg.str("");
            vicLBPresentErrDlogMsg << "VIC LB Present Error state High";
          }
          else if(highLowSwap == 0 || highLowSwap == 2) {
            if(highLowSwap != 0)
              UTL_SYSTEMDIAG::WriteRegister(LB_CSR, SDUslot, SDUsegment, unsetLBPresentSDU);
            vicLBPresentDlogMsg.str("");
            vicLBPresentDlogMsg << "VIC LB Present state Low";
            vicLBPresentErrDlogMsg.str("");
            vicLBPresentErrDlogMsg << "VIC LB Present Error state Low";
          }
          Core::Resource cageRsrc(thisCageiPinML.GetFilteredTesterBusResource());
          for (Core::SlotRsrcIter sItr(cageRsrc); !sItr.atEnd(); ++sItr) {
            if(highLowSwap != 0)
              hwc.usDelay().wait(reg.getTag((int)(regDelay * 1e6)).get());

            int slot = (*sItr).getSlotId();
            int chan = ((*sItr).getFirstResourceItem().getInstrRelativeId()) / NUM_RESOURCES_PER_CHANNEL + 1;

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (! instr) {
              std::stringstream detail;
              detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
              COSMOS_THROW(Cosmos::RuntimeError,
                  "Core::Instrument object not found", detail.str());
            }  // if instr

            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
            reg.setRegisterBus(regBus);

            if (verbose) {
              int const checkBP_HVOne(UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0));
              std::cout << "SEG0_CTL: 0x" << std::hex << checkBP_HVOne << std::dec << std::endl;
            }
            for (Core::SegmentRsrcIter segItr(*sItr); !segItr.atEnd(); ++segItr) {
              reg.setResource(*segItr);
              chan = ((*segItr).getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) +1;
              int readVicStat = reg.read(VIC_STAT);
              readVicLBPresent = (readVicStat & VIC_STAT_LB_PRESENT) >> VIC_STAT_LB_PRESENT_OFFSET;
              readVicLBPresentErr = (readVicStat & VIC_STAT_LB_PRESENT_ERR) >> VIC_STAT_LB_PRESENT_ERR_OFFSET;
              if (VI100_DcvUtil::isSim()) {
                readVicLBPresent = vicLBPresentExpect[highLowSwap];
                readVicLBPresentErr = vicLBPresentErrExpect;
              }
              testPassed &= GenericDlog::DLog(
                  /* testID   */ LBPresentDlogId+highLowSwap,
                  /* slot     */ slot,
                  /* chan     */ chan,
                  /* value    */ readVicLBPresent,
                  /* expected */ vicLBPresentExpect[highLowSwap],
                  /* loLim    */ vicLBPresentExpect[highLowSwap],
                  /* hiLim    */ vicLBPresentExpect[highLowSwap],
                  /* scaling  */ DCV::DLOG_SCALE_NONE,
                  /* units    */ DCV::DLOG_UNIT_INT,
                  /* comment  */ vicLBPresentDlogMsg.str().c_str());

              testPassed &= GenericDlog::DLog(
                  /* testID   */ LBPresentErrDlogId+highLowSwap,
                  /* slot     */ slot,
                  /* chan     */ chan,
                  /* value    */ readVicLBPresentErr,
                  /* expected */ vicLBPresentErrExpect,
                  /* loLim    */ vicLBPresentErrExpect,
                  /* hiLim    */ vicLBPresentErrExpect,
                  /* scaling  */ DCV::DLOG_SCALE_NONE,
                  /* units    */ DCV::DLOG_UNIT_INT,
                  /* comment  */ vicLBPresentErrDlogMsg.str().c_str());
            } // segItr: read VIC HV Authzd
          } // sItr
        } // highLowSwap
    } // cageItr

    VI100_CommonUtil::LbPresentBypass(iPins);
    
    return testPassed;
}

LTXC::DCVAPI::DiagStatus VI100_HVAuthzdAndLBPresent::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    
    bool hvauthzdTest(true);
    bool lbPresentTest(true);
    DiagSupportLib::GetCharParameter("HVAUTHZDTest", hvauthzdTest);
    DiagSupportLib::GetCharParameter("LBPresentTest", lbPresentTest);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Subtask
    if (hvauthzdTest == true) {
        DCV::GenericDlog::DLogSubtitle("HVAUTHZD Test (HVAUTHZD signal path SDU --> Backplane --> CPIN --> VI100 FPGA)");
        totalTestPassed &= HVAUTHZDTest(iPins);
    }
    
    if (lbPresentTest == true) {
        DCV::GenericDlog::DLogSubtitle("LB Present Test (LB Present signal SDU --> Backplane --> VI100 Fpga)");
        totalTestPassed &= LBPresentTest(iPins);
    }
    
    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//------------------------------------------------------------------------

void VI100_HVAuthzdAndLBPresent::TaskCleanup(const utl_IPinML& iPins) {

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::GetOnePinPerSlot(iPins, viAPins, viAiPins, -1);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    int unsetHVAuthzdSDU = LB_CSR_HVAUTHZD_OE | LB_CSR_HVAUTHZD_WE;
    int unsetLBPresentSDU = LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_DIAG_MODE_WE;
    int const SDUsegment(1);
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int SDUslot = findFirstSduSlot(thisCage);
        // No SDU found in this cage, skip this test
        if (SDUslot == -1)
          continue;        
        UTL_SYSTEMDIAG::WriteRegister(LB_CSR, SDUslot, SDUsegment, unsetHVAuthzdSDU | unsetLBPresentSDU);
    }
    hwc.usDelay().wait(reg.getTag(100000).get()); // wait 100ms

    VI100_DcvUtil::EnableHvAuthorized(viAiPins, VI100_DcvUtil::OvrDrive1); // Turn on for recover
    VI100_CommonUtil::LbPresentBypass(viAiPins);
}
