
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DiagUtil.cpp
//
// Purpose: Utility functions for use by GX1 diags.
//
// History:
//   04/11/2013              Created
//
//////////////////////////////////////////////////////////////////////////

#include "utl_PinML.h"                                          // for utl_IPinML
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "libdiags/DcvUtils/DcvUtils.h"                         // for DmaRead

#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "GX1_DiagUtil.h"                                       // Class definition (must be first #include)
#if (0)
#endif

#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"// for isSpearRevABorC()


#define DISPLAY_EXECUTION_TIME	0

using LTXC::Cosmos::MicroSecDelay;

using namespace LTXC;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace PHX_GX1;
using namespace PHX_GX1::SEG0;
using namespace PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace UTL;

// No constructor/destructor.
// This prevents redundant "object" from being created, causing new/delete bugs.
//***************************************************************************
// For function description, see the header file (class declaration).
//
// highConnect:
//			RLYCTRL0 register bits to control the resistor high connections
//
// lowForce:
//			RLYCTRL0 register bits to control the resistor common connection (Force)
//			Options are GND_RLY, VREF_RLY, or OPEN_RLY
//			Note: This function prevents shorting (or glitching) Vref to Ground
// lowSense:
//			RLYCTRL1 register bits to control the resistor common connections (Sense)
//			Options are LOCAL_CALBUS or OPEN_RLY
//***************************************************************************
bool GX1DcvUtil::connectResistorToCalBus(
	const utl_IPinML &ipins,
	unsigned int      highConnect,
	unsigned int      lowForce,
	unsigned int      lowSense
)
{
	bool retval(true);

	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected boards.
	// This iterator selects one pin per board from the pin
	// (resource) list.  That's appropriate, because the cal resistors, and the
	// cal bus relays, are per-board resources.
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		//**************************************************************
		// RLYCTRL0 and RLYCTRL1 are on SEG1 only
		//**************************************************************
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		// Avoid shorts (and temporary shorts) between Vref and ground
		unsigned int new_rly0 = highConnect | lowForce;
		unsigned int prev_rly0 = reg.read(RLYCTRL0);
		unsigned int short_condition =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R13 |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R14;
		if ((new_rly0 & short_condition) == short_condition)
		{
			// Treat a request to close both as a request to open both (diag will fail)
			new_rly0 &= ~(short_condition);
			// Return false (but the caller will probably not look at it)
			retval = false;
		}
		unsigned int transition = (new_rly0 | prev_rly0);
		if ((transition & short_condition) == short_condition)
		{
			// Turn them both off, then turn one of them on. (aka "break before make")
			unsigned int regval =
				LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R13_WE |
				LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R14_WE;
			reg.write(RLYCTRL0, regval | RLYCTRL0_DIRTY); // Start shifting out
			// Do a read, then start a timer to give the shifter enough time to finish.
			regval = reg.read(RLYCTRL0);
			// TODO: Use a tagged delay.
			MicroSecDelay::wait(5); // Generous but not a problem; 600nS should be enough
		}

		reg.write(RLYCTRL0, highConnect | lowForce | RLYCTRL0_DIRTY);
		reg.write(RLYCTRL1, lowSense | RLYCTRL1_DIRTY); // Start shifting out

	} // for slotItr

	// Wait for the serial shifter (can we use a poller?)
	bool busy = true;
	int timeOutMax(10); // loops * 5us each = 50us
	for (int t = 0; busy; ++t)
	{
		busy = false;
		for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
		{
			int slot = slotItr.getSlotId();
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
			reg.setRegisterBus(regBus);

			unsigned int regVal_0 = reg.read(STG::RLYCTRL0);
			unsigned int regVal_1 = reg.read(STG::RLYCTRL1);
			if ((regVal_1 & RLYCTRL1_DIRTY) || (regVal_0 & RLYCTRL0_DIRTY)) {
				busy = true;
			}
		}
		if (t >= timeOutMax) {
			// TODO: should have a timeout message
			return false;
		}
		MicroSecDelay::wait(5);
	}

	return retval;
}

//**************************************************************************
// Connect cal bus of the selected Stinger boards to backplane
//
// Where the argument state could be CAL_BUS_CONNECT, CAL_BUS_DISCONNECT,
// or any other combination of bits in the CPIN::CALBUS register.
//
//**************************************************************************
bool GX1DcvUtil::connectCalBusToBackplane(
	const utl_IPinML &ipins,
	unsigned int      state
)
{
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
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segNum*/0));
		reg.setRegisterBus( regBus  );
		// The passed in value is the exact value written to the register.
		reg.write(SEG0::CPIN::CALBUS, state);
	};  // for slotItr

	return true;
}

//*****************************************************************************
//   Spear cal bus connection matrix
//
//
//                     |        |        |        |        |
//   PMU_CH0 MH -------+--------B--------+--------+--------+---------------
//           ML -------+--------+--------+--------B--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//   PMU_CH1 MH -------B--------+--------+--------+--------+---------------
//           ML -------+--------+--------B--------+--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//   PMU_CH2 MH -------+--------B--------+--------+--------+---------------
//           ML -------+--------+--------+--------B--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//   PMU_CH3 MH -------B--------+--------+--------+--------+---------------
//           ML -------+--------+--------B--------+--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//   PMU_CH4 MH -------+--------B--------+--------+--------+---------------
//           ML -------+--------+--------+--------B--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//   PMU_CH5 MH -------B--------+--------+--------+--------+---------------
//           ML -------+--------+--------B--------+--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//   PMU_CH6 MH -------+--------B--------+--------+--------+---------------
//           ML -------+--------+--------+--------B--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//   PMU_CH7 MH -------B--------+--------+--------+--------+---------------
//           ML -------+--------+--------B--------+--------+---------------
//           FH -------+--------+--------+--------+--------A---------------
//                     |        |        |        |        |
//                     |        |        |        |        |
//                     |        |        |        |        |
//              -------C--------C--------+--------+--------+--------D------ CAL_MH
//                     |        |        |        |        |
//              -------+--------+--------C--------C--------+--------D------ CAL_ML
//                     |        |        |        |        |
//                     |        |        |        |        E
//                     |        |        |        |        |
//                    ADC      ADC      ADC      ADC     CAL_FH
//                    MH1      MH0      ML1      ML0
//*****************************************************************************

//*****************************************************************************
// Select the source of ADC measured signals
//
// The definitions of group and select are all under GX1_DiagUtil.h
//*****************************************************************************

bool GX1DcvUtil::selectAdcMeasTarget(const utl_IPinML &pins, AdcConnectGroup MhGroup, int MhSelect,
                                                             AdcConnectGroup MlGroup, int MlSelect)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(PE::CHAN_BUS, PE::CHAN_BUS_MH_SEL_WE | (MhGroup << 13) | (MhSelect << 8) |
								PE::CHAN_BUS_ML_SEL_WE | (MlGroup << 5)  | (MlSelect));
	}
	return true;
}

//******************************************************************************
// Enable/Disable the cal correction for PMU measurement
//******************************************************************************
bool GX1DcvUtil::applyPmuCorrection(utl_IPinML pins, bool do_it)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	if (do_it)
    {
      // Loop through all selected PPMU's.
      for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());
        
        reg.write(STG::ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE);
      };  // for rItr
    }
  
  else
    {
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
          // Push resource into the hardware context for access.
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          reg.setResource(hwc.getResource());
          
          reg.write(STG::ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_INH);
        }
    } 
  return true;
}

//******************************************************************************
// Coonect/Disconnect selected channels to CAL_FH bus
//
// The switch A is used in this routine to connect channel to FH bus.
//******************************************************************************
bool GX1DcvUtil::connectPpmuToPeCalBusFH(const utl_IPinML &pins, bool connect)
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

		int          ch       = rItr->getInstrRelativeId() % 8;

		unsigned int reg_data = 0;

		if (connect)
		{
			// Connect channel to CAL_FH
			reg_data = reg_data | PE::CALBUS_FRC_SEL_WE | (0x01 << ch);
		}
		else
		{
			// Disconnect Force Hi
			reg_data = reg_data | PE::CALBUS_FRC_SEL_WE & ~(0x01 << ch);
		}
		reg.write(PE::CALBUS_FRC, reg_data);
	};  // for rItr

	return true;
}

//***************************************************************************************
// Connect/Disconnect PPMU sense lines to PE internal cal bus sense lines
//
// The switch B is used in this routine to connect channel to MH and ML bus in the
// internal of PE
// type = 0  ==> connect both MH and ML
//        1  ==> connect ML only
//        2  ==> connect MH only
//***************************************************************************************
bool GX1DcvUtil::connectPpmuToPeCalBusSense(const utl_IPinML &pins, bool connect, int type)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);

		reg.setResource(hwc.getResource());

		int             ch       = rItr->getInstrRelativeId();
		unsigned int    reg_data = reg.read(PE::ADCBUS_SEL);
		unsigned short	mask;

		if (type == 0)
		{
			mask = 0x0101 << (ch % 8);
		}
		else if (type == 1)	// ML only
		{
			mask = 0x0100 << (ch % 8);
		}
		else
		{
			mask = 0x0001 << (ch % 8);
		}

		if (connect)
		{
			reg_data = reg_data | mask;     // Connect MH and ML
		}
		else
		{
			reg_data = reg_data & ~mask;    // Disconnect MH and ML
		}
		reg.write(PE::ADCBUS_SEL, reg_data);
	};  // for rItr

	return true;
}

//**************************************************************************************
// Connect/Disconnect PE internal cal bus sense lines to ADC
//
// The switch C is used in this routine to connect board MH and ML to ADC bus
//**************************************************************************************
bool GX1DcvUtil::connectPeCalBusSenseToAdc(const utl_IPinML &pins, bool connect)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);

		reg.setResource(hwc.getResource());

		int            ch       = rItr->getInstrRelativeId();
		unsigned int   reg_data = reg.read(PE::ADCBUS_XCTRL);
		unsigned short ml       = 0x01 << (PE::ADCBUS_XCTRL_MXL_ENA_OFFSET + (ch % 2));
		unsigned short mh       = 0x01 << (PE::ADCBUS_XCTRL_MXH_ENA_OFFSET + (ch % 2));
		if (connect)
		{
			if (!(reg_data & ml) || !(reg_data & mh))
			{
				reg_data = reg_data | PE::ADCBUS_XCTRL_MXL_ENA_WE | PE::ADCBUS_XCTRL_MXH_ENA_WE |
													ml | mh;
				reg.write(PE::ADCBUS_XCTRL, reg_data);
			}
		}
		else
		{
			if ((reg_data & ml) || (reg_data & mh))
			{
				reg_data = (reg_data & (~ml) & (~mh)) | PE::ADCBUS_XCTRL_MXL_ENA_WE |
												PE::ADCBUS_XCTRL_MXH_ENA_WE ;
				reg.write(PE::ADCBUS_XCTRL, reg_data);
			}
		}
	};  // for rItr

	return true;
}

//***************************************************************************
//* Connect board cal bus HS and LS to cal resistor MUX
//*
//* NOTE: The registers RLYCTRL0 and RLYCTRL1 only exist under seg1.
//***************************************************************************
bool GX1DcvUtil::connectCalBusSenseToCalResistor(const utl_IPinML &pins, bool connect)
{

	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		//**************************************************************
		// RLYCTRL0 and RLYCTRL1 are on SEG1 only
		//**************************************************************
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		unsigned int	reg_data0 = 0;
		unsigned int	reg_data1 = 0;

		for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int sl	= rItr->getSlotId();

			if (sl == slot)
			{
				int ch  = rItr->getInstrRelativeId();

				if (ch >= (2*MAX_CHANNELS_PER_SECTION))
				{
					// Segment 3
					reg_data0 = STG::RLYCTRL0_R08_WE | (connect ? STG::RLYCTRL0_R08 : 0);
				}
				else if (ch >= MAX_CHANNELS_PER_SECTION)
				{
					// Segment 2
					reg_data0 = STG::RLYCTRL0_R07_WE | (connect ? STG::RLYCTRL0_R07 : 0);
				} else
				{
					// Segment 1
					reg_data0 = STG::RLYCTRL0_R06_WE | (connect ? STG::RLYCTRL0_R06 : 0);
				}

				reg_data1 = RLYCTRL1_R15_WE | (connect ? RLYCTRL1_R15 : 0); // Start shifting out
			}
		}

		// Connect or disconnect CAL_MH_(A,B,C) and CAL_ML_(A,B,C)
		reg.write(STG::RLYCTRL0, reg_data0 | RLYCTRL0_DIRTY); // Start shifting out
		reg.write(STG::RLYCTRL1, reg_data1 | RLYCTRL1_DIRTY); // Start shifting out
	}
	// Wait for the serial shifter (can we use a poller?)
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

			unsigned int regVal_0 = reg.read(STG::RLYCTRL0);
			unsigned int regVal_1 = reg.read(STG::RLYCTRL1);
			if ((regVal_1 & RLYCTRL1_DIRTY) || (regVal_0 & RLYCTRL0_DIRTY)) {
				busy = true;
			}
		}
		if (t >= timeOutMax) {
			// TODO: should have a timeout message
			return false;
		}
		MicroSecDelay::wait(5);
	}

	return true;
}


//*****************************************************************************
//* Connect board cal bus HF to cal resistor MUX.
//*
//* NOTE: The registers RLYCTRL0 and RLYCTRL1 only exist under seg1.
//*****************************************************************************
bool GX1DcvUtil::connectCalBusHfToCalResistor(const utl_IPinML &pins, bool connect)
{

	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		//**************************************************************
		// RLYCTRL1 are on SEG1 only
		//**************************************************************
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		unsigned int	reg_data = 0;

		for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int sl	= rItr->getSlotId();

			if (sl == slot)
			{
				int ch  = rItr->getInstrRelativeId();

				if (ch >= (2*MAX_CHANNELS_PER_SECTION)) {
					// Segment 3
					reg_data = STG::RLYCTRL1_R18_WE | (connect ? STG::RLYCTRL1_R18 : 0);
				}
				else if (ch >= MAX_CHANNELS_PER_SECTION) {
					// Segment 2
					reg_data = STG::RLYCTRL1_R17_WE | (connect ? STG::RLYCTRL1_R17 : 0);
				} else {
					// Segment 1
					reg_data = STG::RLYCTRL1_R16_WE | (connect ? STG::RLYCTRL1_R16 : 0);
				}
			}
		}

		// Connect or disconnect CAL_HF_(A,B,C)
		reg.write(STG::RLYCTRL1, reg_data | RLYCTRL1_DIRTY); // Start shifting out
	}

	// Wait for the serial shifter (can we use a poller?)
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
			// TODO: should have a timeout message
			return false;
		}
		MicroSecDelay::wait(5);
	}

	return true;
}


//***************************************************************************
// connectSpearGroupToCalBus()
// Connects one or more groups of 8 Spear's to the board calbus,
// by closing the per-segment relays.
//
// The board hard-wires 8 Spear's together, connecting Spear CAL_MH
// to DCCAL_MH_{A,B,C}, likewise for DCCAL_ML_{A,B,C}.
// Segment names A, B, and C correspond to pins 0-63, 64-127, 128-191
//
// This function connects the Spear group to the board calbus:
//   DCCAL_MH_{A,B,C} to DC_CAL_HS and
//   DCCAL_ML_{A,B,C} to DC_CAL_LS
//
// Parameters:
//   true = connect
//   false = disconnect
//***************************************************************************
bool GX1DcvUtil::connectSpearGroupToCalBus(const utl_IPinML &iPins, bool connect)
{
	// Note: The relay-control register is a per-slot register.
	//
	// Algorithm:
	// Loop through the slots
	//   Loop through the segments
	//     Decide which segment(s) to connect
	//   Close the relays on that slot (if any)

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		const Core::Resource slotRsrc(*slotItr);

		unsigned int rlyctrl0_data(RLYCTRL0_DIRTY);
		for (Core::SegmentRsrcIter segItr(slotRsrc); !segItr.atEnd(); ++segItr)
		{
			// At least one pin is selected, in this segment.
			Core::RsrcItemIter rItr(*segItr);
			// Which segment is it?
			int ch  = rItr->getInstrRelativeId();
			if (ch >= (2*MAX_CHANNELS_PER_SECTION)) {
				// Segment 3
				rlyctrl0_data |= (RLYCTRL0_R08_WE | (connect ? RLYCTRL0_R08 : 0));
			}
			else if (ch >= MAX_CHANNELS_PER_SECTION) {
				// Segment 2
				rlyctrl0_data |= (RLYCTRL0_R07_WE | (connect ? RLYCTRL0_R07 : 0));
			} else {
				// Segment 1
				rlyctrl0_data |= (RLYCTRL0_R06_WE | (connect ? RLYCTRL0_R06 : 0));
			}

		}

		// RLYCTRL0 is a per-slot, non-resource register on SEG1
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		reg.write(STG::RLYCTRL0, rlyctrl0_data);
	}

	// Wait for the serial shifter (can we use a poller?)
	bool busy = true;
	int timeOutMax(10); // loops * 5us each = 50us
	for (int t = 0; busy; ++t)
	{
		busy = false;
		for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
		{
			int slot = slotItr.getSlotId();
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
			reg.setRegisterBus(regBus);

			unsigned int regVal = reg.read(STG::RLYCTRL0);
			if (regVal & RLYCTRL0_DIRTY) {
				busy = true;
			}
		}
		if (t >= timeOutMax) {
			// TODO: should have a timeout message
			return false;
		}
		MicroSecDelay::wait(5);
	}

	return true;

}; // end connectSpearGroupToCalBus()


//****************************************************************************
// Connect/Disconnect cal bus force high to PE cal bus
// This function operates completely within the Spear.
//
// The switch E is used in this routine to connect the internal PE cal bus
// to CAL_FH, which is the board's per-segment cal bus.
//****************************************************************************
bool GX1DcvUtil::connectSpearToCalBusForce(const utl_IPinML &pins, bool connect)
{
	PinGroupFilter filtGrpBy8(pins, NUM_CHANNELS_PER_PE);
	utl_IPinML pinGrpBy8(filtGrpBy8.PinMLGroup());
	const Core::Resource rsrc(pinGrpBy8.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Connect CAL_FH
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		unsigned int	reg_data = 0;

		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);

		reg.setResource(hwc.getResource());

		if (connect)
		{
			reg_data = PE::CALBUS_FRC_OUT_ENA_WE  | PE::CALBUS_FRC_OUT_ENA;
		}
		else
		{
			reg_data = PE::CALBUS_FRC_OUT_ENA_WE;
		}
		reg.write(PE::CALBUS_FRC,   reg_data);

	};  // for rItr

	return true;
}

//****************************************************************************
// Connect/Disconnect PE cal bus to per-Segment cal bus
// This function operates completely within the Spear.
//
// The switch D is used in this routine to connect the internal PE cal bus
// to CAL_MH/CAL_ML, which is the board's per-segment cal bus.
//****************************************************************************
bool GX1DcvUtil::connectSpearToCalBusSense(const utl_IPinML &pins, bool connect)
{
	PinGroupFilter filtGrpBy8(pins, NUM_CHANNELS_PER_PE);
	utl_IPinML pinGrpBy8(filtGrpBy8.PinMLGroup());
	const Core::Resource rsrc(pinGrpBy8.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Connect CAL_MH, CAL_ML
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);

		reg.setResource(hwc.getResource());

		unsigned int reg_data1 = reg.read(PE::ADCBUS_XCTRL);

		if (connect)
		{
			reg_data1 = reg_data1 | PE::ADCBUS_XCTRL_CALML_ENA_WE | PE::ADCBUS_XCTRL_CALML_ENA |
									PE::ADCBUS_XCTRL_CALMH_ENA_WE | PE::ADCBUS_XCTRL_CALMH_ENA;
		}
		else
		{
			reg_data1 = reg_data1 & (~PE::ADCBUS_XCTRL_CALML_ENA) & (~PE::ADCBUS_XCTRL_CALMH_ENA) |
									PE::ADCBUS_XCTRL_CALML_ENA_WE | PE::ADCBUS_XCTRL_CALMH_ENA_WE;
		}
		reg.write(PE::ADCBUS_XCTRL, reg_data1);
	};  // for rItr

	return true;
}

// Connect B & C
bool GX1DcvUtil::connectPpmuToAdc(const utl_IPinML &pins, bool connect)
{

	connectPpmuToPeCalBusSense(pins, connect);
	connectPeCalBusSenseToAdc(pins, connect);

	return true;
}


bool GX1DcvUtil::readADCVoltageMeasure(
	const utl_IPinML &iPins,
	unsigned          numSamples,
	UTL::FloatS1D&    results,
	double            simValue,
	bool			  do_cal
	)
{
	bool ret_val = true;
	unsigned int totalPins = iPins.GetNumSRecs();
	results.Resize(totalPins, SV_CONTENT_LOSE);

#	if (DISPLAY_EXECUTION_TIME)
	Cosmos::CpuTickTime	exec_time;
#	endif
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	if (numSamples > MAX_ADC_SAMPLES) {
		// TODO: support large samples sizes with multiple requests
		numSamples = MAX_ADC_SAMPLES;
	}

	// If running in sim, copy the caller-supplied simulated value to the
	// results. (does not start the ADC or poll for busy).
	if (Core::TesterBusIf::isSimMode()) {
		results = simValue;
		return true;
	}

	// Disable cal correction
	if (do_cal) // CWLEE20150320
	{
		applyPmuCorrection(iPins, false);
	}

	// In this loop:
	// a) Start all of the ADC measurements, on all segments
	// b) Add polling tags for each segment, into the hwc.usDelay(), but don't wait for them.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(ADC_MEAS_STIME, 0x2710); // Wait for 100uS
		// reg.write(ADC_MEAS_STIME, 0x4E20); // Wait for 200uS
		// reg.write(ADC_MEAS_STIME, 0xFFFF); // Wait for MAX

		// Clear trigger bit
		reg.write(PMU_ADC, PMU_ADC_TRIGGERED);

#		if (DISPLAY_EXECUTION_TIME)
		{
			double my_time(Cosmos::CpuTickTime().time(exec_time));
			std::cout<<"Before ADC trigger " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
		}
#			endif
		// Set the number of ADC samples and start the ADC sampler (ie "CSR_GO")
		unsigned int data = (PMU_ADC_CSR_SMPL_WE | (((numSamples-1) << PMU_ADC_CSR_SMPL_OFFSET) & PMU_ADC_CSR_SMPL) | PMU_ADC_CSR_GO);
		reg.write(PMU_ADC_CSR, data);

		// Generate a segment-specific tag, after the last register write, with zero delay.
		// (the delay starts at the end of the write).
		// This is used by the hwc.usDelay().wait() which occurs outside the end of the segment loop.
		// There is no need to add 11 uSec per sample, which is accomplished by polling for ADC_BUSY.
		Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);

		// Append a status polling event for ADC_BUSY, specific to this segment's tag.
		// Polling will start at the end of the delay.
		unsigned int timeout = 46000; // in microseconds
		Core::HwStatus::ItemPtr status_ADC_BUSY = reg.getStatusItem("ADC_BUSY");
		tag->append(Core::HwStatus::Event(status_ADC_BUSY, Core::HwStatus::IsClear), timeout);

		// Add the tag for this segment into the delay accumulator.
		hwc.usDelay() |= tag.get();

	}
#	if (DISPLAY_EXECUTION_TIME)
	{
		double my_time(Cosmos::CpuTickTime().time(exec_time));
		std::cout<<"Before ADC wait for done " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
	}
#	endif

	// Call wait() once; it waits for the last tags, of all segments.
	// Also includes the embedded polling events.
	hwc.usDelay().wait();
#	if (DISPLAY_EXECUTION_TIME)
	{
		double my_time(Cosmos::CpuTickTime().time(exec_time));
		std::cout<<"After ADC Done " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
	}
#	endif
	//***************************************************************
    // CWLEE_TEST MicroSecDelay::wait(50000); // 50mS delay for debug, should not be here.
    // MicroSecDelay::wait(5000); // 5mS delay for debug
	//***************************************************************
	UnsignedS1D adcRawData(totalPins, 0);

	if (totalPins < 4)
	{
		DcvUtils::RegRead(iPins, PMU_ADC, adcRawData, 0);
	}
	else
	{
		DcvUtils::DmaRead(iPins, PMU_ADC, adcRawData);
	}

#	if (DISPLAY_EXECUTION_TIME)
	{
		double my_time(Cosmos::CpuTickTime().time(exec_time));
		std::cout<<"After ADC Read " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
	}
#	endif
	int idx = 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		if ((adcRawData[idx] & PMU_ADC_TRIGGERED) == 0)
		{
			printf("ADC failed to be triggered, index=%d\n", idx);
			ret_val = false;
		}
		idx++;
	}

	// Enable cal correction
 	if (do_cal) // CWLEE20150320
	{
		applyPmuCorrection(iPins, true);
	}

	int sign_bit = STG::PMU_ADC_ADC ^ (STG::PMU_ADC_ADC >> 1);

	idx = 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int data = (adcRawData[idx] & STG::PMU_ADC_ADC);
		if (data & sign_bit)
		{
			data |= (~STG::PMU_ADC_ADC); // sign-extend
		}
		results[idx] = data * STG::PMU_ADC_ADC_LSB;

		if (do_cal)
		{
			int		chan	= rItr.getInstrRelativeId();
			int		slot	= rItr.getSlotId();
			int		adc_idx;
			double	gain;
			double	offset;

			// Get cal factors from container and apply cal on the readings
	 		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	 		LTXC::PHX_GX1::GX1BoardCalData &caldata(LTXC::PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
			adc_idx = (chan / 8) * 2 + ((chan % 2)? 1:0);
			gain    = caldata.adcTransfer.adc.accessElement()[adc_idx].getD(1);
			offset  = caldata.adcTransfer.adc.accessElement()[adc_idx].getD(0);
			// results[idx] = (results[idx] / gain) - offset;
			results[idx] = (results[idx] - offset)/ gain;
		}
		idx++;
	}
#	if (DISPLAY_EXECUTION_TIME)
	{
		double my_time(Cosmos::CpuTickTime().time(exec_time));
		std::cout<<"After ADC Cal " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
	}
#	endif

	return ret_val;
}

//**************************************************************************************
// Set the mode of ADC measurement
// mode = 0   ==> Measure voltage
//        1   ==> Measure current
//***************************************************************************************
bool GX1DcvUtil::setMvMi(const utl_IPinML &iPins, unsigned int mode)
{
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(PMU_CFGN, PMU_CFGN_MI_MV_WE | mode << PMU_CFGN_MI_MV_OFFSET);
	}

	return true;
}


bool GX1DcvUtil::readADCMeasure(
	const utl_IPinML &iPins,
	unsigned          numSamples,
	UTL::UnsignedS1D& results,
	unsigned          simValue
	)
{
	unsigned int totalPins = iPins.GetNumSRecs();
	results.Resize(totalPins, SV_CONTENT_LOSE);

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	MicroSecDelay::wait(25); // Settling delay for ADC filter
//  MicroSecDelay::wait(10000); // 10mS delay for debug
//  MicroSecDelay::wait(100000); // 100mS delay for debug

	if (numSamples > MAX_ADC_SAMPLES) {
		// TODO: support large samples sizes with multiple requests
		numSamples = MAX_ADC_SAMPLES;
	}

	// If running in sim, copy the caller-supplied simulated value to the
	// results. (does not start the ADC or poll for busy).
	if (Core::TesterBusIf::isSimMode()) {
		results = simValue;
		return true;
	}

	// In this loop:
	// a) Start all of the ADC measurements, on all segments
	// b) Add polling tags for each segment, into the hwc.usDelay(), but don't wait for them.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

#if (0)
		// Bypass the calibration polynomial.
		// This is probably the wrong place, since we do not want to do this for Verify.
		// TODO: Move this register write to the calling function.
		unsigned int data =
			ADC_CAL_MODE_ADC_CAL_INH_WE |
			ADC_CAL_MODE_ADC_CAL_INH |
			ADC_CAL_MODE_ADC_CAL_CM_INH_WE |
			ADC_CAL_MODE_ADC_CAL_CM_INH;
		reg.write(ADC_CAL_MODE, data);
#endif

		reg.write(ADC_MEAS_STIME, 0x2710); // Wait for 100uS
		// reg.write(ADC_MEAS_STIME, 0x4E20); // Wait for 200uS

		// Set the number of ADC samples and start the ADC sample
		unsigned int data = PMU_ADC_CSR_SMPL_WE | (((numSamples-1) << PMU_ADC_CSR_SMPL_OFFSET) & PMU_ADC_CSR_SMPL);
		reg.write(PMU_ADC_CSR, data);

		// Start measureing
		data = PMU_ADC_CSR_GO;
		reg.write(PMU_ADC_CSR, data);

		// Generate a segment-specific tag, after the last register write, with zero delay.
		// (the delay starts at the end of the write).
		// This is used by the hwc.usDelay().wait() which occurs outside the end of the segment loop.
		// There is no need to add 5 uSec per sample, which is accomplished by polling for ADC_BUSY.
		Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);

		// Append a status polling event for ADC_BUSY, specific to this segment's tag.
		// Polling will start at the end of the delay.
		unsigned int timeout = 10000; // in microseconds
		Core::HwStatus::ItemPtr status_ADC_BUSY = reg.getStatusItem("ADC_BUSY");
		tag->append(Core::HwStatus::Event(status_ADC_BUSY, Core::HwStatus::IsClear), timeout);

#if 0
		Only one status polling event should actually be needed.
		// Also poll for LEVEL_BUSY
		Core::HwStatus::ItemPtr status_LEVEL_BUSY = reg.getStatusItem("LEVEL_BUSY");
		tag->append(Core::HwStatus::Event(status_LEVEL_BUSY, Core::HwStatus::IsClear), timeout);
#endif /* 0 */

		// Add the tag for this segment into the delay accumulator.
		hwc.usDelay() |= tag.get();
	}

	// Call wait() once; it waits for the last tags, of all segments.
	// Also includes the embedded polling events.
	hwc.usDelay().wait();

	//***************************************************************
    // MicroSecDelay::wait(1000); // 1mS delay for debug
    // MicroSecDelay::wait(100000); // 100mS delay for debug
	//***************************************************************

	UnsignedS1D adcRawData(totalPins);
	if (totalPins < 4)
	{
		DcvUtils::RegRead(iPins, PMU_ADC, adcRawData, 0);
	}
	else
	{
		DcvUtils::DmaRead(iPins, PMU_ADC, adcRawData);
	}

	int sign_bit = STG::PMU_ADC_ADC ^ (STG::PMU_ADC_ADC >> 1);

	int idx	= 0;

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int data = (adcRawData[idx] & STG::PMU_ADC_ADC);
		if (data & sign_bit)
		{
			data |= (~STG::PMU_ADC_ADC); // sign-extend
		}
		results[idx] = data;
		idx++;
	}

	return true;
}

//*****************************************************************************
// Connect driver to DUT output
//
// Note: Require do DUT_CONNECT to activate settings
//
// driver_type = 0  ==> DRVH
//             = 1  ==> DRVL
//             = 2  ==> VTT
//             = 9  ==> Disconnect driver
//*****************************************************************************
bool GX1DcvUtil::connectDriverToDut(const utl_IPinML &pins, int driver_type, bool do_spear)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (driver_type == 9)	// Disconnect Driver
		{
			reg.write(TG_PEFMT, TG_PEFMT_FIOE_WE | (0x02 << TG_PEFMT_FIOE_OFFSET));
			// CWLEE : remove it when SPR153171 is resolved
			// hwc.usDelay() |= reg.getTag(1).get();
			// hwc.usDelay().wait();
			reg.write(TG_MODE_DRV, TG_MODE_DRV_TERM_VTT_WE | TG_MODE_DRV_TERM_RLOAD_WE);
			// CWLEE : remove it when SPR153171 is resolved
			// hwc.usDelay() |= reg.getTag(1).get();
			// hwc.usDelay().wait();

			// Disconnect driver to DUT
			if (do_spear)
			{
				reg.write(DUT_CONNECT, DUT_CONNECT_DCL_CON_WE);
			}
			
		}
		else if (driver_type > 3)	// Exit and Do nothing
		{
			break;
		}
		else
		{
			if (driver_type == 0)		// DRVH
			{
				reg.write(TG_PEFMT, TG_PEFMT_FIOE_WE | (0x03 << TG_PEFMT_FIOE_OFFSET) |
       	                          TG_PEFMT_FDAT_WE | (0x03 << TG_PEFMT_FDAT_OFFSET));
			}
			else if (driver_type == 1)	// DRVL
			{
				reg.write(TG_PEFMT, TG_PEFMT_FIOE_WE | (0x03 << TG_PEFMT_FIOE_OFFSET) |
       	                          TG_PEFMT_FDAT_WE | (0x02 << TG_PEFMT_FDAT_OFFSET));
			}
			else if (driver_type == 2)	// VTT
			{
				reg.write(TG_PEFMT, TG_PEFMT_FIOE_WE | (0x02 << TG_PEFMT_FIOE_OFFSET));
				// CWLEE : remove it when SPR153171 is resolved
				// hwc.usDelay() |= reg.getTag(1).get();
				// hwc.usDelay().wait();
				reg.write(TG_MODE_DRV, TG_MODE_DRV_TERM_VTT_WE | (0x01 << TG_MODE_DRV_TERM_VTT_OFFSET) |
        									TG_MODE_DRV_TERM_RLOAD_WE);
				// CWLEE : remove it when SPR153171 is resolved
				// hwc.usDelay() |= reg.getTag(1).get();
				// hwc.usDelay().wait();
			}

			// Connect driver to DUT
			if (do_spear)
			{
				reg.write(DUT_CONNECT, DUT_CONNECT_DCL_CON_WE | DUT_CONNECT_DCL_CON);
			}
		}
	}

	return true;
}

//*****************************************************************************
//* Turn on/off the force driver
//
// Note: Require do DUT_CONNECT to activate settings
//*****************************************************************************
bool GX1DcvUtil::setForceDriverOn(const utl_IPinML &pins, bool enable)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	unsigned int reg_data;

	if (enable)
	{
		reg_data = TG_PEFMT_FIOE_WE | TG_PEFMT_FIOE;
	}
	else
	{
		reg_data = TG_PEFMT_FIOE_WE | (0x02 << TG_PEFMT_FIOE_OFFSET);
	}

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());
		reg.write(TG_PEFMT, reg_data);
	}
	return true;
}

//*****************************************************************************
//  Power on driver for normal operation
//  mode = 1  ==> High speed
//         0  ==> High voltage
//         2  ==> Super speed  
//*****************************************************************************
bool GX1DcvUtil::powerOnDriver(const utl_IPinML &pins, bool on, int mode)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());
		int	slot = segItr.getSlotId();

		if (on)
		{
			if (mode == 1)
			{
				reg.write(PE::PWRCTL, PE::PWRCTL_DRVCTRL_WE  | (0x3 << PE::PWRCTL_SLEW_OFFSET) | (0x01 << PE::PWRCTL_BIAS_OFFSET) |
                          PE::PWRCTL_COMP_ENA_WE | PE::PWRCTL_COMPH_ENA | PE::PWRCTL_COMPL_ENA | PE::PWRCTL_DRV_ENA_WE |
						  PE::PWRCTL_DRV_ENA);
			}
			else if (mode == 2)
			{
                          int slewVal = 0; // RevD and above the Slew is 0
                          if (gx1SuppRef.isLessThanRevD(slot))
                            slewVal=3;

                          reg.write(PE::PWRCTL, PE::PWRCTL_DRVCTRL_WE  | (slewVal << PE::PWRCTL_SLEW_OFFSET) | (0x03 << PE::PWRCTL_BIAS_OFFSET) |
                          PE::PWRCTL_COMP_ENA_WE | PE::PWRCTL_COMPH_ENA | PE::PWRCTL_COMPL_ENA | PE::PWRCTL_DRV_ENA_WE |
						  PE::PWRCTL_DRV_ENA);
			}
			else
			{
				reg.write(PE::PWRCTL, PE::PWRCTL_DRVCTRL_WE  | (0x2 << PE::PWRCTL_SLEW_OFFSET) | (0x00 << PE::PWRCTL_BIAS_OFFSET) |
                          PE::PWRCTL_COMP_ENA_WE | PE::PWRCTL_COMPH_ENA | PE::PWRCTL_COMPL_ENA | PE::PWRCTL_DRV_ENA_WE |
						  PE::PWRCTL_DRV_ENA);
			}
		}
		else
		{
			reg.write(PE::PWRCTL, PE::PWRCTL_COMP_ENA_WE | PE::PWRCTL_DRV_ENA_WE);
		}
	}

	return true;
}

//*****************************************************************************
//  Connect PPMU output to DUT in normal PMU operation
//
// Note: Require do DUT_CONNECT to activate settings
//
//  connect = true   ==> connect
//            false  ==> disconnect
//*****************************************************************************
bool GX1DcvUtil::connectPmuToDut(const utl_IPinML &pins, bool connect, bool do_spear)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (connect)
		{
			reg.write(TG_PMU_CFG, TG_PMU_CFG_CONNECT_WE | TG_PMU_CFG_CONNECT |
                                  TG_PMU_CFG_LOOP_WE    | TG_PMU_CFG_LOOP);

			// Connect driver to DUT
			if (do_spear)
			{
				reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE | DUT_CONNECT_PMU_CON);
			}
		}
		else
		{
			reg.write(TG_PMU_CFG, TG_PMU_CFG_CONNECT_WE | TG_PMU_CFG_LOOP_WE);

			// Disconnect driver to DUT
			if (do_spear)
			{
				reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE);
			}
		}
	}

	return true;
}


//*****************************************************************************
// Copy the ppmu settings and/or driver settings to Spear
//*****************************************************************************
bool GX1DcvUtil::doDutConnect(const utl_IPinML &pins, bool ppmu, bool driver, bool on)
{
	unsigned reg_data = 0;

	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	if (on)
	{
		if (ppmu)
		{
			reg_data = reg_data | DUT_CONNECT_PMU_CON_WE | DUT_CONNECT_PMU_CON;
		}
		if (driver)
		{
			reg_data = reg_data | DUT_CONNECT_DCL_CON_WE | DUT_CONNECT_DCL_CON;
		}
	}
	else
	{
		if (ppmu)
		{
			reg_data = reg_data | DUT_CONNECT_PMU_CON_WE;
		}
		if (driver)
		{
			reg_data = reg_data | DUT_CONNECT_DCL_CON_WE;
		}
	}

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(DUT_CONNECT, reg_data);
	}

	return true;
}

//*****************************************************************************
// Enable/Disable DUT_CONNECT safe mode
//*****************************************************************************
bool GX1DcvUtil::setSafeMode(const utl_IPinML &pins, bool on)
{

	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Wait until the level is not busy.
	bool	clean = false;
	for (int n = 0; n < 60; n++)
	{
		bool status = checkLevAdcBusy(pins);

		if (status == true)
		{
			clean = true;
			break;
		}
		MicroSecDelay::wait(20);
	}
	if (clean == false)
	{
		return false;
	}

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (on)
		{
			reg.write(DUT_CONNECT, DUT_CONNECT_SAFE_EN_WE | DUT_CONNECT_SAFE_EN);
		}
		else
		{
			reg.write(DUT_CONNECT, DUT_CONNECT_SAFE_EN_WE);
		}
	}

	// Wait until the level is not busy.
	clean = false;
	for (int n = 0; n < 60; n++)
	{
		bool status = checkLevAdcBusy(pins);

		if (status == true)
		{
			clean = true;
			break;
		}
		MicroSecDelay::wait(20);
	}
	if (clean == false)
	{
		return false;
	}

	return true;
}


//*****************************************************************************
//*****************************************************************************
bool GX1DcvUtil::powerOnPmu(const utl_IPinML &pins, bool on)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (on)
		{
			reg.write(PE::PWRCTL, PE::PWRCTL_PMU_ENA_WE | PE::PWRCTL_PMU_ENA);
		}
		else
		{
			reg.write(PE::PWRCTL, PE::PWRCTL_PMU_ENA_WE);
		}
	}

	return true;
}

//*****************************************************************************
// field  0x01 VTT
//        0x02 Drive Low
//        0x04 Drive High
//        0x08 Comp Low
//        0x10 Comp High
//        0x20 Force Voltage
//        0x40 Comp Current
//*****************************************************************************
bool GX1DcvUtil::powerOnDac(const utl_IPinML &pins, bool on, unsigned int field)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
	unsigned reg_data = 0;

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	if (field & 0x01)
	{
		if (on)
		{
			reg_data |= (PE::DAC_PWRCTL_VTT_ENA_WE | PE::DAC_PWRCTL_VTT_ENA);
		}
		else
		{
			reg_data |= PE::DAC_PWRCTL_VTT_ENA_WE;
		}
	}
	if (field & 0x02)
	{
		if (on)
		{
			reg_data |= (PE::DAC_PWRCTL_DVL_ENA_WE | PE::DAC_PWRCTL_DVL_ENA);
		}
		else
		{
			reg_data |= PE::DAC_PWRCTL_DVL_ENA_WE;
		}
	}
	if (field & 0x04)
	{
		if (on)
		{
			reg_data |= (PE::DAC_PWRCTL_DVH_ENA_WE | PE::DAC_PWRCTL_DVH_ENA);
		}
		else
		{
			reg_data |= PE::DAC_PWRCTL_DVH_ENA_WE;
		}
	}
	if (field & 0x08)
	{
		if (on)
		{
			reg_data |= (PE::DAC_PWRCTL_CL_ENA_WE | PE::DAC_PWRCTL_CL_ENA);
		}
		else
		{
			reg_data |= PE::DAC_PWRCTL_CL_ENA_WE;
		}
	}
	if (field & 0x10)
	{
		if (on)
		{
			reg_data |= (PE::DAC_PWRCTL_CH_ENA_WE | PE::DAC_PWRCTL_CH_ENA);
		}
		else
		{
			reg_data |= PE::DAC_PWRCTL_CH_ENA_WE;
		}
	}
	if (field & 0x20)
	{
		if (on)
		{
			reg_data |= (PE::DAC_PWRCTL_FV_ENA_WE | PE::DAC_PWRCTL_FV_ENA);
		}
		else
		{
			reg_data |= PE::DAC_PWRCTL_FV_ENA_WE;
		}
	}
	if (field & 0x40)
	{
		if (on)
		{
			reg_data |= (PE::DAC_PWRCTL_FI_ENA_WE | PE::DAC_PWRCTL_FI_ENA);
		}
		else
		{
			reg_data |= PE::DAC_PWRCTL_FI_ENA_WE;
		}
	}

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(PE::DAC_PWRCTL, reg_data);
	}

	return true;
}


//**************************************************
// Note: Require do DUT_CONNECT to activate settings
//**************************************************
bool GX1DcvUtil::setIRange(const utl_IPinML& iPins, int range)
{

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Default cal table must be loaded befre these.
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(TG_PMU_IRNG,   0x8FC0 | (1 << range));
	}
	return true;
}

//*********************************************************************
//
//*********************************************************************
bool GX1DcvUtil::initDacCtrl(const utl_IPinML& iPins, unsigned val)
{
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(DAC_CTRL, val);
	}
	return true;
}

//*********************************************************************
//
//*********************************************************************
bool GX1DcvUtil::tempTouchDacCtrl(const utl_IPinML& iPins, unsigned val)
{
#if (0)
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Default cal table must be loaded befre these.
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		reg.write(DAC_CTRL, val);
	}
#endif
	return true;
}

//*****************************************************************************
//  Turn on remote snese mode
//
// Note: Require do DUT_CONNECT to activate settings
//
//*****************************************************************************
bool GX1DcvUtil::setRemoteSense(const utl_IPinML &pins, bool on)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
  
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (on)
		{
			reg.write(TG_PMU_CFG, TG_PMU_CFG_REMOTE_WE | TG_PMU_CFG_REMOTE);
		}
		else
		{
			reg.write(TG_PMU_CFG, TG_PMU_CFG_REMOTE_WE);
		}
	}

	return true;
}

//*****************************************************************************
// Check level/ADC busy status, timeout period= 10 mS.
//*****************************************************************************
bool GX1DcvUtil::checkLevAdcBusy( const utl_IPinML &ipins)
{

	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	unsigned int timeout = 10000; // in microseconds
	typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;
	HwStatusItems adcBusys, levelBusys;
  
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *segItr);
			reg.setResource(hwc.getResource());
			// Generate a segment-specific tag, after the last register write, with zero delay.
			// (the delay starts at the end of the write).
			// This is used by the hwc.usDelay().wait() which occurs outside the end of the segment loop.
			// There is no need to add 5 uSec per sample, which is accomplished by polling for ADC_BUSY and level Busy.

			// Append a status polling event for ADC_BUSY, specific to this segment's tag.
			// Polling will start at the end of the delay.
			Core::HwStatus::ItemPtr status_ADC_BUSY ( reg.getStatusItem("ADC_BUSY").get());
			Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
			adcTag->append(Core::HwStatus::Event(status_ADC_BUSY, Core::HwStatus::IsClear), timeout);
			adcBusys.push_back(status_ADC_BUSY);
     
			Core::HwStatus::ItemPtr status_LEVEL_BUSY ( reg.getStatusItem("LEVEL_BUSY").get());
			Core::HwStatus::TagPtr levelTag = reg.getTag(0 /*delay*/);
			levelTag->append(Core::HwStatus::Event(status_LEVEL_BUSY, Core::HwStatus::IsClear), timeout);
			levelBusys.push_back(status_LEVEL_BUSY);

			hwc.usDelay() |= adcTag.get();
			hwc.usDelay() |= levelTag.get();
		} // for (Core::SegmentRsrcIter segItr(groupRsrc); 

  hwc.usDelay().wait();
  
  for (HwStatusItems::const_iterator adcStr(adcBusys.begin()), sEnd(adcBusys.end()); adcStr != sEnd; ++adcStr)
    if ((*adcStr)->isSet())
      return false;

  for (HwStatusItems::const_iterator str(levelBusys.begin()), sEnd(levelBusys.end()); str != sEnd; ++str)
    if ((*str)->isSet())
      return false;

  return true;
}

//*****************************************************************************
// Set TSet value for Drive, IOEnable and Strobe
// Type = 0 ==> Drive
//      = 1 ==> IOEnable
//      = 2 ==> Strobe
//*****************************************************************************
bool GX1DcvUtil::setTSetVal(const utl_IPinML &pins, int type, int tset_number, int value)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected channels.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

#		if (0)
		reg.write(TGPTR, tset_number);
		switch (type)
		{
			case 0:
			default:
				reg.write(TGDRV, value & 0x1FF);
				break;
			case 1:
				reg.write(TGIOE, value & 0x1FF);
				break;
			case 2:
				reg.write(TGSTB, value & 0x1FF);
				break;
		}
#		else
		reg.write(TG_TIMESET_P, TG_TIMESET_P_ADR_WE | tset_number);
		switch (type)
		{
			case 0:
			default:
				reg.write(TG_DRV, value + 512);
				break;
			case 1:
				reg.write(TG_IOE, value + 512);
				break;
			case 2:
				reg.write(TG_STB, value + 512);
				break;
		}

#		endif
	}

	return true;
}


//*****************************************************************************
// Do PPMU compensation
//
// Note: Require do DUT_CONNECT to activate settings
//
//*****************************************************************************
bool GX1DcvUtil::setPpmuComp(const utl_IPinML &pins, bool on, bool use_50mA)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (on)
		{
			reg.write(TG_PMU_CFG, TG_PMU_CFG_CON_COMP_RSEN_WE | (0x03 << TG_PMU_CFG_CON_COMP_RSEN_OFFSET) |
        						  TG_PMU_CFG_FB_WE            | (0x01 << TG_PMU_CFG_FB_OFFSET));
		}
		else
		{
			reg.write(TG_PMU_IRNG, TG_PMU_CFG_FB_WE);

		}
	}

	return true;
}

//*****************************************************************************
//  Setup DRV_ROUT register
//
//*****************************************************************************
bool GX1DcvUtil::setupRout(const utl_IPinML &pins, unsigned int source, unsigned int sink)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(DRV_ROUT, DRV_ROUT_RO_SRC_WE  | (source <<  DRV_ROUT_RO_SRC_OFFSET) |
        						DRV_ROUT_RO_SINK_WE |(sink    <<  DRV_ROUT_RO_SINK_OFFSET));
	}
	return true;
}


//*****************************************************************************
// Set RO_SRCSINK of register ANA_MISC
//*****************************************************************************
bool GX1DcvUtil::setROutPortion(const utl_IPinML &pins, unsigned int value)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(ANA_MISC, ANA_MISC_RO_SRCSINK_WE |
					((value << ANA_MISC_RO_SRCSINK_OFFSET) & ANA_MISC_RO_SRCSINK));
		
	}

	return true;
}

//*****************************************************************************
// Set ROUT_CAL register
//*****************************************************************************
bool GX1DcvUtil::setROutCal(const utl_IPinML &pins, UnsignedS1D hs_val, UnsignedS1D hv_val)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	int index = 0;
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(ROUT_CAL,
				ROUT_CAL_HS_RO_SRCSINK_WE | (hs_val[index] << ROUT_CAL_HS_RO_SRCSINK_OFFSET) |
				ROUT_CAL_HV_RO_SRCSINK_WE | (hv_val[index] << ROUT_CAL_HV_RO_SRCSINK_OFFSET));
		
		index++;
	}

	return true;
}

//*****************************************************************************
// Enable Voltage Clamp
//*****************************************************************************
bool GX1DcvUtil::enableVClamp(const utl_IPinML &pins, bool enable)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (!enable)
		{
			reg.write(PMU_FI_VCH, PMU_FI_VCH_CLH_DIS_WE | PMU_FI_VCH_CLH_DIS);
			reg.write(PMU_FI_VCL, PMU_FI_VCL_CLL_DIS_WE | PMU_FI_VCL_CLL_DIS);
		}
		else
		{
			reg.write(PMU_FI_VCH, PMU_FI_VCH_CLH_DIS_WE);
			reg.write(PMU_FI_VCL, PMU_FI_VCL_CLL_DIS_WE);
		}
	}

	return true;
}

//*****************************************************************************
// Setup RLOAD cal environments
//*****************************************************************************
bool GX1DcvUtil::setRLoadCal(const utl_IPinML &pins, unsigned value, bool vch)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		if (vch)
		{
			reg.write(PMU_FI_VCH, PMU_FI_VCH_RLOAD_SRC_WE  | 
						((value & 0x0F) << PMU_FI_VCH_RLOAD_SRC_OFFSET));
		}
		else
		{
			reg.write(PMU_FI_VCL, PMU_FI_VCL_RLOAD_SINK_WE  | 
						((value & 0x0F) << PMU_FI_VCL_RLOAD_SINK_OFFSET));

		}
		reg.write(CMP_CFG,    CMP_CFG_RLOAD_SRCSINK_WE |
						(((value >> 4) & 0x0F) << CMP_CFG_RLOAD_SRCSINK_OFFSET));
	}

	return true;
}

//*****************************************************************************
// Setup I Clamp Level (ICL) in register PMU_FV_ICLMP
//*****************************************************************************
bool GX1DcvUtil::setupIClampLevel(const utl_IPinML &pins, unsigned value)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(PMU_FV_ICLMP, PMU_FV_ICLMP_ICL_WE | (value &PMU_FV_ICLMP_ICL));
	}

	return true;
}

//*****************************************************************************
// Init register TGFMT
//*****************************************************************************
bool GX1DcvUtil::initTGFMT(const utl_IPinML &pins)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(TGFMT, TGFMT_FIOE_WE | (0x02 << TGFMT_FIOE_OFFSET) |
						 TGFMT_FDAT_WE | TGFMT_HOLD_WE |
						 TGFMT_SIOE_WE | TGFMT_SDAT_WE);

		reg.write(TG_PEFMT, TG_PEFMT_FIOE_WE | TG_PEFMT_FDAT_WE | TG_PEFMT_HOLD_WE |
							TG_PEFMT_SIOE_WE | TG_PEFMT_SDAT_WE);
	}

	return true;
}

void GX1DcvUtil::FiltBoardUnderTest(const utl_IPinML &iPins, FiltTypes types, PinML &PinML_return)
{
	bool first = false;

	int	slot_num[40];
	int	slot_count 	= 0;

	Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();

	std::set <int >slotsToTest;
	for (utl_IPinMLIter iPinsIter = iPins.Begin(); !iPinsIter.End(); iPinsIter++)
	{
		int slotNum = (*iPinsIter).GetBoardSlot();
		slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
	}

	std::set <int > ::iterator slot_iter;
	for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); slot_iter++)
	{
		BoolS   valid	= false;
		IntS  	slot	= (*slot_iter);
		BoardInfoStruct boardInfo 	= SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, valid);

		if (valid == true)
		{
			int	  rev_val = boardInfo.Variation;

			if (types == GX1DcvUtil::LOW_CURRENT_FOR_BETA_SPEAR)
			{
				// These three revs 10, 11 and 1 are hardcoded. Since future is not so easy
				// to predict, this might be a not too bad way to do.
				if ((rev_val != 10 /*Alpha 256*/) && (rev_val != 11 /*Beta 256*/) && (rev_val != 1 /*Beta 128*/))
				{
					slot_num[slot_count] = slot;
					slot_count++;
				}
			}
		}
	} // slot loop

	PinML this_slot_pinML;

	PinGroupFilter	filtGrpBy1(iPins, 1);
	SlotIPinMLMap	slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = slotPinGrpBy1Map.begin(); slotItr != slotPinGrpBy1Map.end(); slotItr++)
	{
		int this_slot = (*slotItr).first;

		bool	target = false;
		for (int m = 0; m < slot_count; m++)
		{
			if (slot_num[m] == this_slot)
			{
				target = true;
				break;
			}
		}
		if (target)
		{
			const utl_IPinML this_slot_ipins = (*slotItr).second;

			this_slot_pinML = UTL_GetPinMLFromPgid(this_slot_ipins.GetPgid());

			if (first == false)
			{
				PinML_return = this_slot_pinML;
				first = true;
			}
			else
			{
				PinML_return += this_slot_pinML;
			}
		}
	}

	return;
};


