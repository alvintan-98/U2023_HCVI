
/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_BusAccess.cpp
//
// Purpose: Check the SPI interface to switches and modules on the board.
//
// History:
//          02/10/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"  // PD3x register defs
#include "UnisonDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_BusAccess.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;

bool PD3x_BusAccess::testCalDAC(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    bool status(true);
    int const maxDacBusyTimeout(1000);//uS
    int const stepDacBusyTimeout(10);//uS
    int const triesDacBusy = maxDacBusyTimeout/stepDacBusyTimeout;
    unsigned int const seg1(1);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    // Prepare data patterns consisting of all As, 5s, and 0s 18-bit long.
    unsigned int const writeDataPat[] = {0x0002AAAA, 0x00015555, 0x000000}; //Cal DAC takes 18-bits of data
    int const numDataPat(sizeof(writeDataPat) / sizeof(writeDataPat[0]));

    std::string dacDataPatternBaseStr("CDAC data pattern ");

    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());
        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

        if (!instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError,
                    "Core::Instrument object not found", detail.str());
        }  // if instr

        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
        reg.setRegisterBus(regBus);

        bool isDacBusy(false);
        for (int patIdx = 0; patIdx < numDataPat; ++patIdx) {

            int valDacWrite(writeDataPat[patIdx]);
            int valDacRead(-1);
            int dacDataPatternDlogId = patIdx*500;
            std::stringstream dacDataPatternDlogMsg;
            dacDataPatternDlogMsg << dacDataPatternBaseStr << "0x" << std::hex << valDacWrite << std::dec;

            // Write data pattern to cal DAC.
            //    Do a second write to DAC to shift data in and get a readback from the first write.
            for (int idxWr = 0; idxWr < 2; ++idxWr) {
                if (idxWr == 0)
                    reg.write(DAC0_LVL, valDacWrite);
                else
                    reg.write(DAC0_LVL, 0x0);

                isDacBusy = false;
                for (int idx = 0; idx < triesDacBusy; ++idx) {
                    int regVal = reg.read(DAC0_STIME);
                    if (regVal & DAC0_STIME_BUSY) {
                        isDacBusy = true;
                        hwc.usDelay().wait(reg.getTag(stepDacBusyTimeout).get()); // Delay in uS
                    } else {
                        isDacBusy = false;
                        break;
                    }
                }

                if (isDacBusy)
                    std::cout << "Slot: " << slot << " CDAC timed out. " << std::endl;
            }

            // Read data back from DAC and compare to expected data pattern.
            valDacRead = reg.read(DAC0_READ);
            if (isSim)
                valDacRead = valDacWrite;

            status &= GenericDlog::DLog(
                    /* testID   */ dacDataPatternDlogId,
                    /* slot     */ slot,
                    /* chan     */ 0,
                    /* value    */ valDacRead,
                    /* expected */ valDacWrite,
                    /* loLim    */ valDacWrite,
                    /* hiLim    */ valDacWrite,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX32,
                    /* comment  */ dacDataPatternDlogMsg.str().c_str());
        }
    }

    return status;
}


bool PD3x_BusAccess::testCalSwitches(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    bool status(true);

    PinGroupFilter filtGrpSlotFirstCh(iPins, 0); // get first available channel of each slot
    utl_IPinML iPinSlotFirstCh(filtGrpSlotFirstCh.PinMLGroup());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPinSlotFirstCh.GetFilteredTesterBusResource());

    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    const int switchStateSTOpen(0xAAAAAAAA);
    int switchOpenPrev0(0);
    int switchOpenPrev1(0);
    int switchClosedPrev0(0);
    int switchClosedPrev1(0);
    const unsigned seg1(1);

    // For each Cal Switch IC on the board, selected a unique switch on an unique IC channel (1-8) to close and open on this test.
    // Do not select switches from the same type (e.g. R953KF should not closed at the same time as R953KS, but R200KS can)
    // as a precaution to avoid potential shorts.
    const int switchStateST0 =
        (CPSW_ST0_GS1_TIE_WE | CPSW_ST0_GS1_TIE)       |
        (CPSW_ST0_CAL_SENSE4_WE | CPSW_ST0_CAL_SENSE4) ;

    const int switchStateST1 = 
        (CPSW_ST1_953KF_WE | CPSW_ST1_953KF) |
        (CPSW_ST1_200KS_WE | CPSW_ST1_200KS) ;

    const int switchStateST2 =
        (CPSW_ST2_K_F0_WE | CPSW_ST2_K_F0)           |
        (CPSW_ST2_CDAC2_CF2_WE | CPSW_ST2_CDAC2_CF2) ;

    const int switchStateST3 =
        (CPSW_ST3_CDAC_HR_WE | CPSW_ST3_CDAC_HR) ;

    const int switchSTPrevMask[] = {
        CPSW_PREV0_GS1_TIE,    //ST0_1 U59
        CPSW_PREV0_CAL_SENSE4, //ST0_2 U62
        CPSW_PREV0_953KF,      //ST1_1 U66
        CPSW_PREV0_200KS,      //ST1_2 U69
        CPSW_PREV1_K_F0,       //ST2_1 U58
        CPSW_PREV1_CDAC2_CF2,  //ST2_2 U63
        CPSW_PREV1_CDAC_HR     //ST3_1 U67
    };

    int const numSTChip(sizeof(switchSTPrevMask) / sizeof(switchSTPrevMask[0]));

    std::string calSwitchBaseStr("Cal Switch ST");

    // Loop through all selected boards.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());
        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

        if (!instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError,
                    "Core::Instrument object not found", detail.str());
        }  // if instr

        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
        reg.setRegisterBus(regBus);
        // Set all cal switches to open (CPSW_ST0-3 and CPSW_CSR)
        reg.write(CPSW_ST0, switchStateSTOpen);
        reg.write(CPSW_ST1, switchStateSTOpen);
        reg.write(CPSW_ST2, switchStateSTOpen);
        reg.write(CPSW_ST3, switchStateSTOpen);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);//update switch state

        PD3xDcvUtil::checkBusyStatus(iPinSlotFirstCh, "CPSW_BUSY", 5000, "Cal Switches command 1");

        // Set all selected cal switches to close (CPSW_ST0-3 and CPSW_CSR)
        reg.write(CPSW_ST0, switchStateST0);
        reg.write(CPSW_ST1, switchStateST1);
        reg.write(CPSW_ST2, switchStateST2);
        reg.write(CPSW_ST3, switchStateST3);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);//update switch state

        PD3xDcvUtil::checkBusyStatus(iPinSlotFirstCh, "CPSW_BUSY", 5000, "Cal Switches command 2");

        // Set all cal switches to open (CPSW_ST0-3 and CPSW_CSR)
        reg.write(CPSW_ST0, switchStateST0 & switchStateSTOpen);
        reg.write(CPSW_ST1, switchStateST1 & switchStateSTOpen);
        reg.write(CPSW_ST2, switchStateST2 & switchStateSTOpen);
        reg.write(CPSW_ST3, switchStateST3 & switchStateSTOpen);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);//update switch state

        PD3xDcvUtil::checkBusyStatus(iPinSlotFirstCh, "CPSW_BUSY", 5000, "Cal Switches command 3");

        switchClosedPrev0 = reg.read(CPSW_PREV0);
        switchClosedPrev1 = reg.read(CPSW_PREV1);

        reg.write(CPSW_CSR, CPSW_CSR_PROG);//update switch state

        PD3xDcvUtil::checkBusyStatus(iPinSlotFirstCh, "CPSW_BUSY", 5000, "Cal Switches command 4");


        switchOpenPrev0 = reg.read(CPSW_PREV0);
        switchOpenPrev1 = reg.read(CPSW_PREV1);

        for (int stateIdx = 1; stateIdx > -1; --stateIdx) { //stateIdx = 1 closed ; stateIdx = 0 open
            int baseTestId = (stateIdx == 0) ? 10000 : 0; 
            for (int stIdx = 0; stIdx < numSTChip; ++stIdx) {
                int numSwST = stIdx%2 + 1;
                int switchSTDataDlogId = 100000 + baseTestId + 500*stIdx;
                int valSwSTData(0);
                int valSwSTDataExpect = (stateIdx);
                int swSwSTPrevData(0);
                int numPrevReg = (stIdx > 3) ? 1 : 0;
                std::stringstream switchSTDataDlogMsg;
                switchSTDataDlogMsg << calSwitchBaseStr << stIdx/2 << "_" << numSwST << " switch " << ((stateIdx) ? "closed " : "open ");

                if (numPrevReg)
                    swSwSTPrevData = (stateIdx) ? switchClosedPrev1 : switchOpenPrev1;
                else
                    swSwSTPrevData = (stateIdx) ? switchClosedPrev0 : switchOpenPrev0;

                if (isSim)
                    valSwSTData = valSwSTDataExpect;

                if (switchSTPrevMask[stIdx] & swSwSTPrevData)
                    valSwSTData = 1;


                if (verbose & SUPPORT_INFO) {
                    std::cout << "Slot" << slot << " CPSW_PREV" << numPrevReg << " reg = 0x" 
                        << std::hex << swSwSTPrevData << "   Switch Mask = 0x" << switchSTPrevMask[stIdx] 
                        << std::dec << std::endl;
                }

                status &= GenericDlog::DLog(
                        /* testID   */ switchSTDataDlogId,
                        /* slot     */ slot,
                        /* chan     */ 0,
                        /* value    */ valSwSTData,
                        /* expected */ valSwSTDataExpect,
                        /* loLim    */ valSwSTDataExpect,
                        /* hiLim    */ valSwSTDataExpect,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ switchSTDataDlogMsg.str().c_str());
            }
        }
    }  // for sItr

    return status;
}

bool PD3x_BusAccess::testDUTSwitches(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    bool status(true);
    int switchDUTDlogId(200000);
    // Filter pins
    PinGroupFilter filtByPinPattern10(iPins, MAX_RESOURCES_PER_SEGMENT, 0);
    PinGroupFilter filtByPinPattern01(iPins, MAX_RESOURCES_PER_SEGMENT, 1);
    PinGroupFilter filtByPinPattern00(iPins, MAX_RESOURCES_PER_SEGMENT, 2);
    PinGroupFilter filtByPinPattern11(iPins, MAX_RESOURCES_PER_SEGMENT, 3);

    unsigned int const expDataPattern10(2); // pat: 10
    unsigned int const expDataPattern01(1); // pat: 01
    unsigned int const expDataPattern00(0); // pat: 00
    unsigned int const expDataPattern11(3); // pat: 11

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    VI.Initialize(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    // Get resources
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //For the first channel of each segment close K_ADC and open K_PMU.
    //For the second channel of each segment open K_ADC and close K_PMU.
    //For the third channel of each segment open K_ADC and open K_PMU.
    //For the fourth channel of each segment close K_ADC and close K_PMU.
    utl_IPinML iPinPattern10(filtByPinPattern10.PinMLGroup());
    Core::Resource rsrcPattern10(iPinPattern10.GetFilteredTesterBusResource());

    PD3xDcvUtil::connectChannelSwitch(iPinPattern10, K_ADC, CONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern10, K_PMU, DISCONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern10, K_PMU, DISCONNECT); //repeat last command to shift previous state data into registers

    utl_IPinML iPinPattern01(filtByPinPattern01.PinMLGroup());
    Core::Resource rsrcPattern01(iPinPattern01.GetFilteredTesterBusResource());

    PD3xDcvUtil::connectChannelSwitch(iPinPattern01, K_ADC, DISCONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern01, K_PMU, CONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern01, K_PMU, CONNECT); //repeat last command to shift previous state data into registers

    utl_IPinML iPinPattern00(filtByPinPattern00.PinMLGroup());
    Core::Resource rsrcPattern00(iPinPattern00.GetFilteredTesterBusResource());

    PD3xDcvUtil::connectChannelSwitch(iPinPattern00, K_ADC, DISCONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern00, K_PMU, DISCONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern00, K_PMU, DISCONNECT); //repeat last command to shift previous state data into registers

    utl_IPinML iPinPattern11(filtByPinPattern11.PinMLGroup());
    Core::Resource rsrcPattern11(iPinPattern11.GetFilteredTesterBusResource());

    PD3xDcvUtil::connectChannelSwitch(iPinPattern11, K_ADC, CONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern11, K_PMU, CONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPinPattern11, K_PMU | K_ADC, DISCONNECT); //open all switches and shift previous state data into registers


    //For all selected channel on each segement. Check that the switch state matches to expected states
    switchDUTDlogId += 0;
    for (Core::SlotRsrcIter sItr(rsrcPattern10); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId()+1);
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;

            if (isSim)
                readData = expDataPattern10;

            status &= GenericDlog::DLog(
                    /* testID   */ switchDUTDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ readData,
                    /* expected */ expDataPattern10,
                    /* loLim    */ expDataPattern10,
                    /* hiLim    */ expDataPattern10,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ "DUT Switch Control pattern 0x2");
        }
    }

    switchDUTDlogId += 10000;
    for (Core::SlotRsrcIter sItr(rsrcPattern01); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId()+1);
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;

            if (isSim)
                readData = expDataPattern01;

            status &= GenericDlog::DLog(
                    /* testID   */ switchDUTDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ readData,
                    /* expected */ expDataPattern01,
                    /* loLim    */ expDataPattern01,
                    /* hiLim    */ expDataPattern01,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ "DUT Switch Control pattern 0x1");
        }
    }

    switchDUTDlogId += 10000;
    for (Core::SlotRsrcIter sItr(rsrcPattern00); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId()+1);
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;

            if (isSim)
                readData = expDataPattern00;

            status &= GenericDlog::DLog(
                    /* testID   */ switchDUTDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ readData,
                    /* expected */ expDataPattern00,
                    /* loLim    */ expDataPattern00,
                    /* hiLim    */ expDataPattern00,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ "DUT Switch Control pattern 0x0");
        }
    }

    switchDUTDlogId += 10000;
    for (Core::SlotRsrcIter sItr(rsrcPattern11); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId()+1);
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource()); 
            unsigned int readData = reg.read(CHSW_PREV) & 0x3;

            if (isSim)
                readData = expDataPattern11;

            status &= GenericDlog::DLog(
                    /* testID   */ switchDUTDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ readData,
                    /* expected */ expDataPattern11,
                    /* loLim    */ expDataPattern11,
                    /* hiLim    */ expDataPattern11,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ "DUT Switch Control pattern 0x3");
        }
    }

    return status;
}


bool PD3x_BusAccess::testPMUs(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    bool status(true);
    int dummyVar(0);
    int pmuExpectedID(0xAAAA);
    DiagSupportLib::GetTaskLimits("PmuExpectedID", pmuExpectedID, dummyVar, dummyVar, 0, 0, 0);

    pmuExpectedID = 0x0C2;

    int pmuIDDlogId(300000);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    //Write a PMU SPI command to read the PMU Product ID field on every PMU IC on the board.
    int pmuSPICmd =
        (PE_SPI_CMD_RW_WE   | (0    << PE_SPI_CMD_RW_OFFSET))     |
        (PE_SPI_CMD_PL_WE   | (0    << PE_SPI_CMD_PL_OFFSET))     |
        (PE_SPI_CMD_REG_WE  | (1    << PE_SPI_CMD_REG_OFFSET))    |
        (PE_SPI_CMD_CENT_WE | (1    << PE_SPI_CMD_CENT_OFFSET))   |
        (PE_SPI_CMD_ADDR_WE | (0    << PE_SPI_CMD_ADDR_OFFSET))   |
        (PE_SPI_CMD_DAC_WE  | (0x3  << PE_SPI_CMD_DAC_OFFSET))    |
        (PE_SPI_CMD_RA_WE   | (0x1F << PE_SPI_CMD_RA_OFFSET))     ;

    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());

        reg.write(PE_SPI_CMD, pmuSPICmd);
    }

    PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 5000, "PMU SPI command");

    //The the data returned by the PMU and check bitfields 15 to 4 match to the expected Product ID for PMU IC.
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
        int const slot(segItr.getSlotId());
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId());
            int const chanPMU(chan%8);
            if(chanPMU != 0) continue;
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
            int pmuSPIRead = reg.read(PE_SPI_RDAT);
            int readData = pmuSPIRead >> 4;

            if (verbose & SUPPORT_INFO) {
                std::cout << std::hex << " PE_SPI_RDAT = " << pmuSPIRead << std::dec << std::endl;
            }

            if (isSim)
                readData = pmuExpectedID;

            status &= GenericDlog::DLog(
                    /* testID   */ pmuIDDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ readData,
                    /* expected */ pmuExpectedID,
                    /* loLim    */ pmuExpectedID,
                    /* hiLim    */ pmuExpectedID,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ "PMU ID read");
        }
    }

    return status;
}


bool PD3x_BusAccess::testADCs(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    bool status(true);
    int dummyVar(0);
    int adcRngAExpected(0xAAAA);
    int adcRngBExpected(0xAAAA);
    const int readRngCodeAtOffset(1);

    DiagSupportLib::GetTaskLimits("AdcRngAExpected", adcRngAExpected, dummyVar, dummyVar, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("AdcRngBExpected", adcRngBExpected, dummyVar, dummyVar, 0, 0, 0);

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    VI.InitializeMeasure(pins);
    VI.SetMeasureSamples(pins, 64); //64 samples to ensure the MEMDAT sample buffer will be filled
    VI.SetMeasureDelay(pins, 10e-6);

    for (int idxRng = 0; idxRng < 2; ++idxRng) {

        int rngCode = (idxRng == 0) ?  adcRngBExpected : adcRngAExpected;
        int rngCodeDlogId = (idxRng == 0) ?  410000 : 420000;

        int adcCfgValue = (ADC_CFG_SSCH8_WE | (rngCode << ADC_CFG_SSCH8_OFFSET))    |
            (ADC_CFG_SSCH7_WE | (rngCode << ADC_CFG_SSCH7_OFFSET))    |
            (ADC_CFG_SSCH6_WE | (rngCode << ADC_CFG_SSCH6_OFFSET))    |
            (ADC_CFG_SSCH5_WE | (rngCode << ADC_CFG_SSCH5_OFFSET))    |
            (ADC_CFG_SSCH4_WE | (rngCode << ADC_CFG_SSCH4_OFFSET))    |
            (ADC_CFG_SSCH3_WE | (rngCode << ADC_CFG_SSCH3_OFFSET))    |
            (ADC_CFG_SSCH2_WE | (rngCode << ADC_CFG_SSCH2_OFFSET))    |
            (ADC_CFG_SSCH1_WE | (rngCode << ADC_CFG_SSCH1_OFFSET))    ;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

        const Core::Resource groupRsrc(hwc.getResource());
        Core::Register &reg(hwc.getRegister());

        //Set the ADC Range Code (SoftSpan) to got each ADC channel when a measurement begins
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            reg.setResource(hwc.getResource());

            reg.write(ADC_CFG, adcCfgValue);
            PD3xDcvUtil::waitStatus(reg, "ADC_MODE_BUSY", Core::HwStatus::IsClear, 8000); // wait for STATUS_SS_PEND
        }

        //Triggering a measurement  will update the Range Code in the ADC chip
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES); //this mode allows samples to be placed on the MEMDAT reliably
        VI.Wait(pins);

        //Read MEMDAT reg to to get the resulting sample which contains channel programmed Range Code
        for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
            int const slot(rItr.getSlotId());
            int const chan(rItr.getInstrRelativeId());
            int adcDatRead(0);
            int readData(0);
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());

            //First value read from MEMDAT can be bad; therefore, read multiple time to get good sampel data
            for (int idxOff = 0; idxOff < readRngCodeAtOffset; ++idxOff) {
                adcDatRead = reg.read(ADC_RAW_DAT);

                if (verbose & SUPPORT_INFO) {
                    std::cout << std::hex
                        << "ADC_RAW_DAT raw = 0x" << adcDatRead
                        << " softspan = 0x" << ((adcDatRead >> 21)&0x7)
                        << " ch = 0x" << ((adcDatRead >> 18)&0x7)
                        << " sample data = 0x" << ((adcDatRead >> 0)&0x3FFFF)
                        << std::dec << std::endl;
                }
            }

            readData = (adcDatRead >> 21)&0x7;

            if (isSim)
                readData = rngCode;

            status &= GenericDlog::DLog(
                    /* testID   */ rngCodeDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ readData,
                    /* expected */ rngCode,
                    /* loLim    */ rngCode,
                    /* hiLim    */ rngCode,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ "ADC Range Code read");                    
        }
    }

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_BusAccess::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(PD3x_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    isSim = TesterBusIf::isSimMode();

    bool testStatus(true);

    testStatus &= testCalDAC(iPins);
    testStatus &= testCalSwitches(iPins);
    testStatus &= testDUTSwitches(iPins);
    testStatus &= testPMUs(iPins);
    testStatus &= testADCs(iPins);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_BusAccess::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);
}
