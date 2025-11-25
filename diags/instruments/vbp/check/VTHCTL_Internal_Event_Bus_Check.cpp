/*************************************************************************\
* (c) Copyright 2010-2021 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Eric Lau
// Module: InternalEventBusCheck.cpp
// Created: January 27, 2021
// Description:
//             Tests the connection between the CPIN and the FPGA. This is done
//             by triggering on the CPIN then reading back from the event register
//             and vice-versa.
//
// History:
//      2021/01/27  -elau- Created. Copied from existing PHX Common Test. Need this to
//                         support VBP, as the PHX Internal Event Bus Test has been
//                         modified.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_Internal_Event_Bus_Check.h"
#include "system/diag/SYSTEMDiag.h"  // UTL_SYSTEMDIAG
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"  //for CPIN
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "TestIDRegistry.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace UTL;
using namespace std;

namespace
{
    void RegWrite(LTXC::XDB::REG_ADDR_TYPE regAddr, unsigned int slot, unsigned int segment, unsigned int data)
    {
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if (instr) {
            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
            reg.setRegisterBus( regBus );
            reg.write(regAddr, data);
        }
        else {
            std::stringstream detail;
            detail<<"Slot="<<slot;
            COSMOS_THROW(Cosmos::RuntimeError,
                        "system_phx_diag::PhxWriteReg instrument does not exist.", detail.str());
        }
    }

    unsigned int RegRead(LTXC::XDB::REG_ADDR_TYPE regAddr, unsigned int slot, unsigned int segment, unsigned int simData)
    {
        unsigned int data = 0;
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if (instr) {
            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
            reg.setRegisterBus( regBus );
            data = reg.read(regAddr);
        }
        else {
            std::stringstream detail;
            detail<<"Slot="<<slot;
            COSMOS_THROW(Cosmos::RuntimeError,
                "system_phx_diag:PhxReadReg instrument does not exist.", detail.str());
        }
        return data;
    }
}

void VTHCTL_Internal_Event_Bus_Test::InitParams()
{
    // Intentionally left blank
}

void VTHCTL_Internal_Event_Bus_Test::TaskSetup()
{
    // Intentionally left blank
}

void VTHCTL_Internal_Event_Bus_Test::DCVTaskExecute()
{
    int testID = 0;

    int wrDat   = 0;
    int frcDat  = 0;
    int XDAT    = 0;
    int rdDat   = 0;
    int REG1 = CPIN_ONLY::SEG0::CPIN::EV2DBG;
    int REG2 = CPIN_ONLY::SEG1::CPIN::EVRDBG;

    int REG1_Seg = 0;
    int REG2_Seg = 2;
    std::string instName = "";

    //Get all pins that match the Hardware Type Attribute in Task Description
    const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType != "PHX")
        return;  //Don't run this test on non-Phoenix systems

    DCV::GenericDlog::useRegistry(localRegistry);
    DCV::GenericDlog::DLogTestTitle("Internal Event Bus Test");

    std::set <int >slotsToTest;
    for (utl_IPinMLIter iPinsIter = taskConfiguredIPinML.Begin(); !iPinsIter.End(); iPinsIter++)
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
    }

    std::set <int > ::iterator slot_iter;
    for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
    {
        int slotCnt = (*slot_iter++);

        instName = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slotCnt);

        frcDat = CPIN_ONLY::SEG0::CPIN::EV1DBG_FRC_WE | CPIN_ONLY::SEG0::CPIN::EV1DBG_FRC;  //Enable force in EV1DBG

        for (int cnt = 0;  cnt < 6;  cnt++)
        {
            XDAT = (1 << cnt) <<  CPIN_ONLY::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
            wrDat = frcDat | XDAT;
            RegWrite(REG1, slotCnt, REG1_Seg, wrDat);

            TIME.QueueDelay("EVENT BUS DELAY", 100e-6);
            TIME.Wait("EVENT BUS DELAY");

            std::ostringstream logMsg;
            logMsg << "Internal Event Bus test send from CPIN -> FPGA";
            logMsg << " (wr EV2DBG, rd EVRDBG)";

            rdDat = RegRead(REG2, slotCnt, REG2_Seg, XDAT) & XDAT;
            DCV::GenericDlog::DLog(testID, slotCnt, 0,
                                   rdDat, XDAT, XDAT, XDAT,
                                   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                   logMsg.str().c_str(),  0);
        }

        RegWrite(REG1, slotCnt, REG1_Seg, CPIN_ONLY::SEG0::CPIN::EV1DBG_FRC_WE);  //Force off

        frcDat = CPIN_ONLY::SEG1::CPIN::EVRDBG_FRC_WE | CPIN_ONLY::SEG1::CPIN::EVRDBG_FRC;  //Enable force in EVRDBG

        for (int cnt = 0;  cnt < 6;  cnt++)
        {
            XDAT = (1 << cnt) <<  CPIN_ONLY::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
            wrDat = frcDat | XDAT;
            RegWrite(REG2, slotCnt, REG2_Seg, wrDat);

            TIME.QueueDelay("EVENT BUS DELAY", 100e-6);
            TIME.Wait("EVENT BUS DELAY");

            std::ostringstream logMsg;
            logMsg << "Internal Event Bus test send from FPGA -> CPIN";
            logMsg << " (wr EVRDBG, rd EV2DBG)";

            rdDat = RegRead(REG1, slotCnt, REG1_Seg, XDAT) & XDAT;
            DCV::GenericDlog::DLog(testID, slotCnt, 0,
                                   rdDat, XDAT, XDAT, XDAT,
                                   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                   logMsg.str().c_str(),  0);
        }

        RegWrite(REG2, slotCnt, REG2_Seg, CPIN_ONLY::SEG0::CPIN::EV1DBG_FRC_WE);  //Force off

    } // slotCnt loop
}

void VTHCTL_Internal_Event_Bus_Test::TaskCleanup(bool /*is_reset*/)
{
    // Intentionally left blank
}

void VTHCTL_Internal_Event_Bus_Test::UpdateCharParams()
{
    // Intentionally left blank
}
