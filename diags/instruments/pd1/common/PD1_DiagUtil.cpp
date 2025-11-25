
/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*                                                                         *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_DiagUtil.cpp
//
// Purpose: Utility functions for use by PD diags.
//
// History:
//   10/13/2014 Anthony T.     Created
//
//////////////////////////////////////////////////////////////////////////



// Linux system header files
#include <math.h>
#include <ostream>
#include <map>
#include <set>
#include <string.h>   // memcmp

// Unison & LTXC header files
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.
#include "common/PD1_DiagUtil.h"

#include "utl_PinML.h"               // for utl_IPinML
#include "dev/PinGroupFilter.h"
#include "phx_pd1/PD1CalData.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

using std::vector;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::PHX_PD1::SEG1;
using namespace LTXC::PHX_PD1::SEG1::PDIG;
using LTXC::Cosmos::MicroSecDelay;
// TODO:  Register namespace must change when we switch to the PD final board.
//using namespace LTXC::PHX_MP1::SEG1::PAT;

PDDcvUtil *PDDcvUtil::getInstance()
{
    static PDDcvUtil *instance = 0;

    if (instance == 0) {
        instance = new PDDcvUtil();
    }
    return instance;
}

PDDcvUtil::~PDDcvUtil()
{
    // Do not delete the singleton instance in the destructor (nor from anywhere
    // else).  As a singleton, it is not a significant memory leak.  More
    // importantly, I suspect that deleting it is not thread-safe.

}

// For function description, see the header file (class declaration).

bool PDDcvUtil::connectCalBusToBackplane(
    utl_IPinML pins,
    PDCalBusConnections state)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());
    const unsigned seg0 = 0;

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "Core::Instrument object not found", detail.str());
        }  // if instr
        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
        reg.setRegisterBus(regBus);

        switch (state) {
        case CAL_BUS_CONNECT:
        case CAL_BUS_DISCONNECT:
            // The enum values are defined in the header file as a set of constants,
            // whose values correspond to the CALBUS register values for all relays
            // closed, or all relays open.  No further masking of bits is required
            // here.
            reg.write(LTXC::PHX_PD1::SEG0::CPIN::CALBUS, state);
            break;
        default:
            std::ostringstream buff;
            buff << "Illegal Cal Bus connect state requested (" << state << ") ." ;
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
            break;
        };
    };  // for sItr
    return true;
}

bool PDDcvUtil::connectDactoCalBus(
    utl_IPinML pins,
    PDDacConnections state)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "Core::Instrument object not found", detail.str());
        }  // if instr

        reg.write(CPSW_ST0, state);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }

        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
    }
    return true;
}

bool PDDcvUtil::connectHvDactoCalBus(
    utl_IPinML pins,
    PDHvDacConnections state)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "Core::Instrument object not found", detail.str());
        }  // if instr

        reg.write(CPSW_ST3, state);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }

        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
    }
    return true;
}

bool PDDcvUtil::connectVcomtoCalBus(
    utl_IPinML pins,
    PDVcomConnections state)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "Core::Instrument object not found", detail.str());
        }  // if instr

        reg.write(CPSW_ST0, state);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }

        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
    }
    return true;
}

void PDDcvUtil::GetPinMLFromIPinMLForPdx(
    const utl_IPinML & iPins,
    PinML & pd1Pins,
    PinML & pd2Pins)
{
    const Core::Resource allPd1Rsrc("PD1");
    const Core::Resource allPd2Rsrc("PD2");
    Core::Resource pd1Rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource pd2Rsrc(iPins.GetFilteredTesterBusResource());
    pd1Rsrc &= allPd1Rsrc;
    pd2Rsrc &= allPd2Rsrc;
    if (pd1Rsrc.any()) {
        for (Core::SlotRsrcIter slotItr(pd1Rsrc); !slotItr.atEnd(); ++slotItr) {
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
	        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
	        int pgid = pinRec.GetPgid();
	        pd1Pins += UTL_GetPinMLFromPgid(pgid);
            }
        }
    }
    if (pd2Rsrc.any()) {
        for (Core::SlotRsrcIter slotItr(pd2Rsrc); !slotItr.atEnd(); ++slotItr) {
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
	        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
	        int pgid = pinRec.GetPgid();
	        pd2Pins += UTL_GetPinMLFromPgid(pgid);
            }
        }
    }
}

void PDDcvUtil::GetHighSampleRatePinML(
    const utl_IPinML & iPins,
    Core::Resource const & pdPinMode160Rsrcs,
    UTL::PinML & highSampleRatePins)
{
    Core::Resource highSampleRateRsrc(iPins.GetFilteredTesterBusResource());
    highSampleRateRsrc &= pdPinMode160Rsrcs;
    if (highSampleRateRsrc.any()) {
        for (Core::SlotRsrcIter slotItr(highSampleRateRsrc); !slotItr.atEnd(); ++slotItr) {
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
	        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
	        int pgid = pinRec.GetPgid();
	        highSampleRatePins += UTL_GetPinMLFromPgid(pgid);
            }
        }
    }
}

void PDDcvUtil::ConnectAdcCal(utl_IPinML pins, bool isHighVoltage, bool connState)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "Core::Instrument object not found", detail.str());
        }  // if instr

        if (isHighVoltage) { // high voltage (20V range)
            if (connState) { // connect
                // connect buffer 0 to cal bus hs
                reg.write(CPSW_ST3, CPSW_ST3_CDACHVOUT0_WE | CPSW_ST3_CDACHVOUT0);
                // TBD: connect buffer 0 to 1kohms, done by VI.Connect
                reg.write(CPSW_ST3, CPSW_ST3_K_HVOS0_WE | CPSW_ST3_K_HVOS0);
                // disconnect other 3 buffer outputs
                reg.write(CPSW_ST3, CPSW_ST3_K_HVOS1_WE | CPSW_ST3_K_HVOS2_WE | CPSW_ST3_K_HVOS3_WE);
                reg.write(CPSW_ST1,
                    CPSW_ST1_VF_OS_3_TIE_PT_WE | CPSW_ST1_VF_OS_3_TIE_PT |
                    CPSW_ST1_VF_OS_2_TIE_PT_WE | CPSW_ST1_VF_OS_2_TIE_PT |
                    CPSW_ST1_VF_OS_1_TIE_PT_WE | CPSW_ST1_VF_OS_1_TIE_PT |
                    CPSW_ST1_VF_OS_0_TIE_PT_WE | CPSW_ST1_VF_OS_0_TIE_PT);
            } else { // disconnect
                reg.write(CPSW_ST1,
                    CPSW_ST1_VF_OS_3_TIE_PT_WE | 
                    CPSW_ST1_VF_OS_2_TIE_PT_WE |
                    CPSW_ST1_VF_OS_1_TIE_PT_WE |
                    CPSW_ST1_VF_OS_0_TIE_PT_WE );
                // TBD: disconnect buffer 0 from 1kohms, done by VI.Connect
                reg.write(CPSW_ST3, CPSW_ST3_K_HVOS0_WE);
                // disconnect buffer 0 from cal bus hs
                reg.write(CPSW_ST3, CPSW_ST3_CDACHVOUT0_WE);
            }
        } else { // low voltage (10V range)
            if (connState) { // connect
                reg.write(CPSW_ST0, CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE | CPSW_ST0_VFDAC_OS_BD_CAL_HS);
                reg.write(CPSW_ST2, CPSW_ST2_VF_BUF_OS0_WE | CPSW_ST2_VF_BUF_OS0);
                reg.write(CPSW_ST1,
                    CPSW_ST1_VF_OS_3_TIE_PT_WE | CPSW_ST1_VF_OS_3_TIE_PT |
                    CPSW_ST1_VF_OS_2_TIE_PT_WE | CPSW_ST1_VF_OS_2_TIE_PT |
                    CPSW_ST1_VF_OS_1_TIE_PT_WE | CPSW_ST1_VF_OS_1_TIE_PT |
                    CPSW_ST1_VF_OS_0_TIE_PT_WE | CPSW_ST1_VF_OS_0_TIE_PT);
            } else { // disconnect
                reg.write(CPSW_ST1,
                    CPSW_ST1_VF_OS_3_TIE_PT_WE | 
                    CPSW_ST1_VF_OS_2_TIE_PT_WE |
                    CPSW_ST1_VF_OS_1_TIE_PT_WE |
                    CPSW_ST1_VF_OS_0_TIE_PT_WE );
                reg.write(CPSW_ST2, CPSW_ST2_VF_BUF_OS0_WE);
                reg.write(CPSW_ST0, CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE);
            }
        }
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
        
        // connect OS resistors
        reg.write(CHSW_STATE, CHSW_STATE_OSSW_ST_WE | CHSW_STATE_LKSW_ST_WE | (connState ? CHSW_STATE_OSSW_ST : 0));

        reg.write(CHSW_CSR, CHSW_CSR_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
    }
}

void PDDcvUtil::ConnectAdcVrf(utl_IPinML pins, bool connState)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "Core::Instrument object not found", detail.str());
        }  // if instr

        if (connState) { // connect
            // TBD: connect buffer 0 to 1kohms, done by VI.Connect
            reg.write(CPSW_ST3, CPSW_ST3_K_HVOS0_WE | CPSW_ST3_K_HVOS0);
            // disconnect other 3 buffer outputs
            reg.write(CPSW_ST3, CPSW_ST3_K_HVOS1_WE | CPSW_ST3_K_HVOS2_WE | CPSW_ST3_K_HVOS3_WE);
            reg.write(CPSW_ST1,
                CPSW_ST1_VF_OS_3_TIE_PT_WE | CPSW_ST1_VF_OS_3_TIE_PT |
                CPSW_ST1_VF_OS_2_TIE_PT_WE | CPSW_ST1_VF_OS_2_TIE_PT |
                CPSW_ST1_VF_OS_1_TIE_PT_WE | CPSW_ST1_VF_OS_1_TIE_PT |
                CPSW_ST1_VF_OS_0_TIE_PT_WE | CPSW_ST1_VF_OS_0_TIE_PT);
        } else { // disconnect
            reg.write(CPSW_ST1,
                CPSW_ST1_VF_OS_3_TIE_PT_WE | 
                CPSW_ST1_VF_OS_2_TIE_PT_WE |
                CPSW_ST1_VF_OS_1_TIE_PT_WE |
                CPSW_ST1_VF_OS_0_TIE_PT_WE );
            // TBD: disconnect buffer 0 from 1kohms, done by VI.Connect
            reg.write(CPSW_ST3, CPSW_ST3_K_HVOS0_WE);
        }
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
        
        // connect OS resistors
        reg.write(CHSW_STATE, CHSW_STATE_OSSW_ST_WE | CHSW_STATE_LKSW_ST_WE | (connState ? CHSW_STATE_OSSW_ST : 0));

        reg.write(CHSW_CSR, CHSW_CSR_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
    }
}

void PDDcvUtil::ConnectToDut(utl_IPinML pins, bool connState)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());
    const Core::Resource allPd2Rsrc("PD2");
    if (!allPd2Rsrc.hasIntersect(groupRsrc))
        return;

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "Core::Instrument object not found", detail.str());
        }  // if instr

        // connect to DUT 
        reg.write(CHSW_STATE, CHSW_STATE_DUTCONN_WE | (connState ? CHSW_STATE_DUTCONN : 0));

        reg.write(CHSW_CSR, CHSW_CSR_DUTCONN_PROG);
        {
            Core::HwStatus::TagPtr tag = reg.getTag(0);
            tag->append(Core::HwStatus::Event(reg.getStatusItem("DUTCONN_BUSY"), Core::HwStatus::IsClear), 8000);
            reg.waitForTag(tag);
        }
    }
}

void PDDcvUtil::ConnectCpswChsw(utl_IPinML pins, bool connState)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());

        reg.write(CPSW_ST3, CPSW_ST3_K_HVOS1_WE | CPSW_ST3_K_HVOS2_WE | CPSW_ST3_K_HVOS3_WE);
        if (connState) { // connect
            reg.write(CPSW_ST1,
                CPSW_ST1_VF_OS_0_TIE_PT_WE | CPSW_ST1_VF_OS_0_TIE_PT |
                CPSW_ST1_VF_OS_1_TIE_PT_WE | CPSW_ST1_VF_OS_1_TIE_PT |
                CPSW_ST1_VF_OS_2_TIE_PT_WE | CPSW_ST1_VF_OS_2_TIE_PT |
                CPSW_ST1_VF_OS_3_TIE_PT_WE | CPSW_ST1_VF_OS_3_TIE_PT);
            reg.write(CPSW_ST4,
                CPSW_ST4_VCOM_OFST0_WE | CPSW_ST4_VCOM_OFST0 |
                CPSW_ST4_VCOM_OFST1_WE | CPSW_ST4_VCOM_OFST1 |
                CPSW_ST4_VCOM_OFST2_WE | CPSW_ST4_VCOM_OFST2 |
                CPSW_ST4_VCOM_OFST3_WE | CPSW_ST4_VCOM_OFST3);
            reg.write(CHSW_STATE, CHSW_STATE_OSSW_ST_WE | CHSW_STATE_OSSW_ST);
        } else { // disconnect
            reg.write(CPSW_ST1,
                CPSW_ST1_VF_OS_0_TIE_PT_WE |
                CPSW_ST1_VF_OS_1_TIE_PT_WE |
                CPSW_ST1_VF_OS_2_TIE_PT_WE |
                CPSW_ST1_VF_OS_3_TIE_PT_WE);
            reg.write(CPSW_ST4,
                CPSW_ST4_VCOM_OFST0_WE |
                CPSW_ST4_VCOM_OFST1_WE |
                CPSW_ST4_VCOM_OFST2_WE |
                CPSW_ST4_VCOM_OFST3_WE);
            reg.write(CHSW_STATE, CHSW_STATE_OSSW_ST_WE);
        }
        reg.write(CHSW_CSR, CHSW_CSR_PROG);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
    }
}
