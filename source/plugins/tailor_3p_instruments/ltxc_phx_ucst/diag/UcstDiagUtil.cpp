/*************************************************************************\
* (c) Copyright 2015-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     UcstDiagUtil.cpp
/// \brief    Utility functions used by UCST checker.
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <cstdlib>
#include "dev/PinSupport.h"
#include "UcstDiagUtil.h"
#include "UnisonDriver.h"
#include "PHX_UCST.h"                  // XDB bit charts
#include "../config/UcstCommon.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"

// These header files include various API's useful for diagnostics.

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace std;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
	// static causes local variable to be "set on first call".
	// After first call, change this variable in the debugger
#if DEBUG_HV_SWITCHES_TEST
	static bool debug_enable = true;
#else
	static bool debug_enable = false;
#endif
	return debug_enable;
}

// Find the UCST for each crate.  The key of the map is crate number (e.g. 0
// or 1), and the second is the testerBus slot number where the UCST is
// located in that crate.
std::map<int, int> & UcstDiagUtil::ucstCageMap()
{
	static std::map<int,int> * instance = new std::map<int,int>();
	static bool initialized = false;
	if (!initialized) {
		Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
		Core::Resource ucstRsrc("UCST");
		for (Core::SlotRsrcIter sItr(ucstRsrc); !sItr.atEnd(); ++sItr) {
			int ucstSlot = sItr.getSlotId();
			int cage = -1;
			xlator.systemSlot2physicalCageSlot(ucstSlot, cage);
			// Initialize the UCST cage map.  The key of the map is crate, and the
			// second is the testerBus slot number.
			(*instance)[cage] = ucstSlot;
		}  // for sItr
		initialized = true;
	}

	return *instance;
}

// Given a GX1 instrument slot (the key), this map shows which bit to set in
// FRC_ST_CTRL, FRC_HV_CTRL, EVNT_CTRL_EN, etc, in order to control the UCST
// resource for that GX1 slot.  GX1 slot is the key, register bit offset is
// the second.
std::map<int, int> & UcstDiagUtil::gx1SlotToUcstBitfield()
{
	static std::map<int,int> * instance = new std::map<int,int>(); 
	static bool initialized = false;
	if (!initialized) {
		Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
		Core::Resource ucstRsrc("UCST");
		for (Core::SlotRsrcIter sItr(ucstRsrc); !sItr.atEnd(); ++sItr) {
			int ucstSlot = sItr.getSlotId();
			int cage = -1;
			xlator.systemSlot2physicalCageSlot(ucstSlot, cage);

			// Initialize the GX1 slot to UCST bitfield translator.  This map shows
			// which bit to set in FRC_ST_CTRL, FRC_HV_CTRL, EVNT_CTRL_EN, etc, in
			// order to control the UCST resource for a particular GX1 slot.  GX1 slot
			// is the map key, and register bit offset is the second.  The GX1 slot
			// assignments are fixed and determined by the UCST hardware design.
			unsigned cageOffset = xlator.getMaxLogicalSlotsPerCage() * cage;
			for (int i=0; i < TailorUcst::MAX_ASSOC_GX_SLOTS; ++i) {
				int gx1Slot = TailorUcst::ucstChannelsToGxSlots[i] + cageOffset;
				(*instance)[gx1Slot] = i;
			}
		}  // for sItr

		initialized = true;
	}

	return *instance;
}

UcstDiagUtil::UcstDiagUtil()
{
}

// Function description comments are in the header file.
XDB::REG_ADDR_TYPE UcstDiagUtil::selectHvReg(unsigned chan)
{
	using namespace PHX_UCST::SPIBUS::UCST_C;
	XDB::REG_ADDR_TYPE const regAddrArray[] = {
		HV_MODE_0,
		HV_MODE_1,
		HV_MODE_2,
		HV_MODE_3,
		HV_MODE_4,
		HV_MODE_5,
		HV_MODE_6,
		HV_MODE_7,
		HV_MODE_8,
		HV_MODE_9,
		HV_MODE_10,
		HV_MODE_11,
	};

	// Channels 96-191 map to the same registers as 0-95.  That's because 0-95
	// are controlled by the 'A' fpga, and 96-191 are controlled by the 'B'
	// fpga.  FPGA selection is controlled by selecting the proper
	// Core::RegisterBus.
	XDB::REG_ADDR_TYPE regAddr = regAddrArray[(chan%96) / 8];
	return regAddr;
}

// Function description comments are in the header file.
// Function description comments are in the header file.
void UcstDiagUtil::resetUcstChannels(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;

	Core::Resource ucstRsrc(ucstIpins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter sItr(ucstRsrc); !sItr.atEnd(); ++sItr) {
		// Switch controls for each IMA must be handled using the proper UCST
		// board (one UCST per IMA).
		int ucstSlot    = sItr.getSlotId();
		Core::Instrument *instr =
			Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ucstSlot);
		if (!instr) {
			std::ostringstream detail;
			detail << ucstSlot << ".";
			COSMOS_THROW(Cosmos::OutOfBounds,
			"Failed to find UCST Instrument object for slot ", detail.str());
		}

		for (unsigned chanFpga=0; chanFpga<8; ++chanFpga) {
			for (char AB='A'; AB <= 'B'; ++AB) {
				ostringstream busName;
				busName << "UCST_C" << chanFpga << "Bus" << AB ;
				reg.setRegisterBus(instr->getRegisterBusByName(busName.str()));
				reg.write(PHX_UCST::SPIBUS::UCST_C::RST, 1);
			}  // for AB
		}  // for chanFpga

		// Queue the required reset delay (wait once per slot).
		// TODO:  Ask hardware engr to determine the correct value to use here.
		hwc.usDelay() |= reg.getTag(100).get();
	}  // for sItr
	hwc.usDelay().wait(); // Wait for all queued delays.
}

// Function description comments are in the header file.
Core::Instrument *UcstDiagUtil::getInstrumentForSlot(int slot)
{
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
	if (!instr) {
		std::ostringstream detail;
		detail << slot << ".";
		COSMOS_THROW(Cosmos::OutOfBounds, "Failed to find UCST Instrument object for slot ", detail.str());
	}
	return instr;
}

// Function description comments are in the header file.
Core::RegisterBus &UcstDiagUtil::getRegbusForSlot(int slot)
{
	unsigned const seg1 = 1;
	Core::Instrument *instr = getInstrumentForSlot(slot);
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
	return regBus;
}

// Convert slot offset to physical slot number of the cage.
unsigned UcstDiagUtil::convertSlotIdxToSlotOffset(unsigned index)
{
	return(TailorUcst::ucstChannelsToGxSlots[index]);
}

// Function description comments are in the header file.
void UcstDiagUtil::writeUcstCReg(Core::Resource const & ucstRsrc,
	unsigned slot_index, unsigned chan, unsigned regAddr, unsigned data)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Switch controls for each IMA must be handled using the proper UCST
	// board (one UCST per IMA).  Get UCST Instrument object.
	int ucstSlot    = ucstRsrc.getSlotId();
	Core::Instrument *instr = getInstrumentForSlot(ucstSlot);

	// Compose bus name as string, and set active register bus.  For example,
	// "UCST_C0BusA".
	char AB = 'A';
	if (chan > 95)
		AB = 'B';
	ostringstream busName;
	busName << "UCST_C" << slot_index << "Bus" << AB ;
	reg.setRegisterBus(instr->getRegisterBusByName(busName.str()));

	reg.write(regAddr, data);
}

// Function description comments are in the header file.
unsigned UcstDiagUtil::readUcstCReg(Core::Resource const & ucstRsrc,
	unsigned slot_index, unsigned chan, unsigned regAddr)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Switch controls for each IMA must be handled using the proper UCST
	// board (one UCST per IMA).  Get UCST Instrument object.
	int ucstSlot    = ucstRsrc.getSlotId();
	Core::Instrument *instr = getInstrumentForSlot(ucstSlot);

	// Compose bus name as string, and set active register bus.  For example,
	// "UCST_C0BusA".
	char AB = 'A';
	if (chan > 95)
		AB = 'B';
	ostringstream busName;
	busName << "UCST_C" << slot_index << "Bus" << AB ;
	reg.setRegisterBus(instr->getRegisterBusByName(busName.str()));

	return(reg.read(regAddr));
}

// Function description comments are in the header file.
bool UcstDiagUtil::isProtoBoard(int slot)
{
	Core::Instrument const *instr = getInstrumentForSlot(slot);
	Core::InstrumentInfo const &instrInfo = instr->getInstrInfo();
	Core::InstrumentId const &instrId = instrInfo.getId();
	std::string partNum = instrId.partNum();
	bool isProtoBoard = (partNum == "979-1642" ? true : false);
	return isProtoBoard;
}
