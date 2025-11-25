#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"
#include "core/instrument_generic/generic/Instrument.h" // Core::Instrument
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "cosmos/cosmlib/time/MicroSecDelay.h"

#include "gx1_ppmu_hwaccess.h"
#include "registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h" // for MAX_CHANNELS_PER_SECTION

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1::STG;

//**************************************************************************
// Connect cal bus of the selected Stinger boards to backplane
// Code taken from GX1_DiagUtils.cpp
//**************************************************************************
void GX_PpmuHwAccess::connectCalBusToBackplane(const utl_IPinML &ipins, bool connect)
{
	unsigned int data = 0;
	if (!connect)
		data = (SEG0::CPIN::CALBUS_HF_WE ) |
			(SEG0::CPIN::CALBUS_HS_WE  ) |
			(SEG0::CPIN::CALBUS_LF_WE  ) |
			(SEG0::CPIN::CALBUS_LS_WE  );
	else
		//all relays closed
		data = (SEG0::CPIN::CALBUS_HF_WE ) |
			(SEG0::CPIN::CALBUS_HF )     |
			(SEG0::CPIN::CALBUS_HS_WE  ) |
			(SEG0::CPIN::CALBUS_HS )     |
			(SEG0::CPIN::CALBUS_LF_WE  ) |
			(SEG0::CPIN::CALBUS_LF )     |
			(SEG0::CPIN::CALBUS_LS_WE  ) |
			(SEG0::CPIN::CALBUS_LS );
	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected boards.
	// This iterator selects one pin per board from the pin (resource) list.
	// That's appropriate, because the cal bus relays, are per-board resources.
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		// This is a "bus" register on segment 0.  Set "reg" to use the segment 0 bus.
		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segNum*/0));
		reg.setRegisterBus( regBus  );
		reg.write(SEG0::CPIN::CALBUS, data);
	} // for slotItr
}

//******************************************************************************
// Coonect/Disconnect selected channels to CAL_FH bus
//
// The switch A is used in this routine to connect channel to FH bus.
// Code taken from GX1_DiagUtils.cpp
//******************************************************************************
void GX_PpmuHwAccess::connectPpmuToPeCalBusFH(const utl_IPinML &pins, bool connect)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		
		int ch = rItr->getInstrRelativeId() % 8;
		unsigned int reg_data = reg.read(PE::CALBUS_FRC);

		if (connect)
		{
			// Connect channel to CAL_FH
			reg_data = reg_data | PE::CALBUS_FRC_SEL_WE | (0x01 << ch) |
					   PE::CALBUS_FRC_OUT_ENA_WE | PE::CALBUS_FRC_OUT_ENA;
		}
		else
		{
			// Disconnect Force Hi
            reg_data &= ~(0x1 << ch);
			if ((reg_data & 0xFF) != 0) reg_data |=  PE::CALBUS_FRC_OUT_ENA; // other pins are still connected
            else 				        reg_data &= ~PE::CALBUS_FRC_OUT_ENA; // all pins are disconnected
			reg_data |= (PE::CALBUS_FRC_OUT_ENA_WE | PE::CALBUS_FRC_SEL_WE);
		}
		reg.write(PE::CALBUS_FRC, reg_data);
	} // for rItr
}

//*****************************************************************************
//* Connect board cal bus HF to cal resistor MUX.
//*
//* Code taken from GX1_DiagUtils.cpp
//*****************************************************************************
bool GX_PpmuHwAccess::connectCalBusHfToCalResistor(const utl_IPinML &pins, bool connect)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		unsigned int reg_data = 0;
		for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
		{
			int ch  = rItr->getInstrRelativeId();
			if (ch >= (2*MAX_CHANNELS_PER_SECTION)) {
				// Segment 3
				reg_data |= STG::RLYCTRL1_R18_WE | (connect ? STG::RLYCTRL1_R18 : 0);
			}
			else if (ch >= MAX_CHANNELS_PER_SECTION) {
				// Segment 2
				reg_data |= STG::RLYCTRL1_R17_WE | (connect ? STG::RLYCTRL1_R17 : 0);
			} else {
				// Segment 1
				reg_data |= STG::RLYCTRL1_R16_WE | (connect ? STG::RLYCTRL1_R16 : 0);
			}
		}

		// Connect or disconnect CAL_HF_(A,B,C)
		//**************************************************************
		// RLYCTRL1 is on SEG1 only
		//**************************************************************
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);
		reg.write(STG::RLYCTRL1, reg_data | RLYCTRL1_DIRTY); // Start shifting out
	}

	// Wait for the serial shifter
	bool busy = true;
	int timeOutMax(10); // loops * 5us each = 50us
	for (int t = 0; busy; ++t)
	{
		busy = false;
		for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
		{
			int slot = slotItr.getSlotId();
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
			reg.setRegisterBus(regBus);
			unsigned int regVal = reg.read(STG::RLYCTRL1);
			if (regVal & RLYCTRL1_DIRTY) {
				busy = true;
			}
		}
		if (t >= timeOutMax) {
			return false;
		}
		Cosmos::MicroSecDelay::wait(5);
	}

	return true;
}
