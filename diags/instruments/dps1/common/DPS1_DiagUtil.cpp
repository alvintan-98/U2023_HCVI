
/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_DiagUtil.cpp
//
// Purpose: Utility functions for use by DPS1 diags.
//
// History:
//   11/10/2015              Created
//
//////////////////////////////////////////////////////////////////////////

#include "utl_PinML.h"                                     // for utl_IPinML
#include "UDSDiagSupport.h"
#include "UnisonDiag.h"
#include "UnisonDlog.h"
#include "DPS1_DiagUtil.h"                                 // Class definition 

#include "config/phx_dps1/DPS1Globals.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "instrument_generic/i2c/I2cGpio.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/Instrument.h"         // Core::Instrument
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

using LTXC::Cosmos::MicroSecDelay;

using namespace LTXC;
using namespace DCVAPI;
using namespace PHX_DPS1;
using namespace PHX_DPS1::SEG0;
using namespace PHX_DPS1::SEG1::HHOG;
using namespace DCV;

//**************************************************************************
// Time delay in uSec
//**************************************************************************
void DPS1DcvUtil::hdwWait(const utl_IPinML iPins, int delay)
{
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		const Core::ResourceItem &rItem((*sItr).getFirstResourceItem());
		// need to get the regBus for the current slot & segment
		Core::RegisterBus &regBus(rItem.getRegisterBus());
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(delay).get();
	}
	hwc.usDelay().wait();  // wait for queued delays on all segments
}

void DPS1DcvUtil::hdwWait(int slot, int delay)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	const unsigned int segment = 1;  // Use seg 1, it is present in all instruments
	// need to get the regBus for the current slot & segment
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus( regBus );
	hwc.usDelay().wait(reg.getTag(delay).get());
}

//**************************************************************************
// Connect cal bus of the selected DPS1 boards to backplane
//
// Where the argument state could be CAL_BUS_CONNECT, CAL_BUS_DISCONNECT,
// or any other combination of bits in the CPIN::CALBUS register.
//
//**************************************************************************
bool DPS1DcvUtil::connectCalBusToBackplane(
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
	}  // for slotItr

	return true;
}


// Select the Measure Source mux input on the DPS1 daughterboard.
// Full description is in the header file.
void DPS1DcvUtil::setMeasureSourceMux(const utl_IPinML &iPins,
	DPS1MeasureSourceMux state)
{
	using namespace SEG1::HHOG;
	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected pins.  Daughterboard cal bus switch(es) are one
	// per channel.
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr)
	{
		int slot = sItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		reg.setResource( *sItr );
		unsigned data = 0;
		if ( (DPS1MeasureCalbus == state) ) {
		  data = (MEAS_CONFIG_MEAS_SRC_CAL_WE | ((1 << MEAS_CONFIG_MEAS_SRC_CAL_OFFSET) & MEAS_CONFIG_MEAS_SRC_CAL)) |
		         (MEAS_CONFIG_MEAS_SRC_VI_WE | ((1 << MEAS_CONFIG_MEAS_SRC_VI_OFFSET) & MEAS_CONFIG_MEAS_SRC_VI));

		} else if ( (DPS1MeasureCurrent == state) || (DPS1MeasureVoltage == state) ) {
			data = (MEAS_CONFIG_MEAS_SRC_CAL_WE | ((0 << MEAS_CONFIG_MEAS_SRC_CAL_OFFSET) & MEAS_CONFIG_MEAS_SRC_CAL)) |
			       (MEAS_CONFIG_MEAS_SRC_VI_WE | ((state << MEAS_CONFIG_MEAS_SRC_VI_OFFSET) & MEAS_CONFIG_MEAS_SRC_VI));
		} else {
			std::ostringstream buff;
			buff << state;
			COSMOS_THROW(Cosmos::RuntimeError, "Illegal measure mux state requested", buff.str());
		}
		reg.write(MEAS_CONFIG, data);
	}  // for sItr
}

//**************************************************************************
// Connect the selected cal resistor of the selected DPS1 from board FH 
// and FL wires to SenseP and SenseN wires. 
//
// Where the argument state could be CAL_RESISTOR_XXX_CONNECT,
// CAL_RESISTOR_XXX_DISCONNECT or CAL_RESISTOR_DISCONNECT_ALL.
//**************************************************************************
bool DPS1DcvUtil::ConnectCalResistorToBoardCalBus(
	const utl_IPinML 				&iPins,
	DPS1ToCalResistorConnections	state
)
{

	if (state == CAL_RESISTOR_DISCONNECT_ALL)
	{
		// Open all the connections
		DPS1DcvUtil::setupCalSupportSwitches(iPins, 
					CAL_SWITCH_LOW_DISCONNECT_ALL |
					CAL_SWITCH_HIGH_DISCONNECT_ALL
											);
	}
	else
	{
		
		switch (state)
		{
			case CAL_RESISTOR_300K_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_LC_CAL_FH_CONNECT 	|	
						// CAL_FL_TO_CAL_GND_CONNECT		|
						SENSEP_BUS_TO_LC_CAL_HS_CONNECT |	
						SENSEN_BUS_TO_LC_CAL_LS_CONNECT |	
						GND_TO_20UA_LD_CONNECT			
													);
				break;
			case CAL_RESISTOR_30K_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_LC_CAL_FH_CONNECT 	|
						// CAL_FL_TO_CAL_GND_CONNECT		|
						SENSEP_BUS_TO_LC_CAL_HS_CONNECT |
						SENSEN_BUS_TO_LC_CAL_LS_CONNECT |
						P5V0_TO_200UA_LD_CONNECT		
													);
				break;
			case CAL_RESISTOR_3K_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_LC_CAL_FH_CONNECT 	|
						// CAL_FL_TO_CAL_GND_CONNECT		|
						SENSEP_BUS_TO_LC_CAL_HS_CONNECT |
						SENSEN_BUS_TO_LC_CAL_LS_CONNECT |
						P5V0_TO_2MA_LD_CONNECT			
													);
				break;
			case CAL_RESISTOR_300_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|
						// CAL_FL_TO_CAL_GND_CONNECT		|
						SENSEP_BUS_TO_HC_CAL_HS_CONNECT |
						SENSEN_BUS_TO_HC_CAL_LS_CONNECT |
						P5V0_TO_20MA_FET_ON_CONNECT
													);
				break;
			case CAL_RESISTOR_30_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|
						// CAL_FL_TO_CAL_GND_CONNECT		|
						SENSEP_BUS_TO_HC_CAL_HS_CONNECT |
						SENSEN_BUS_TO_HC_CAL_LS_CONNECT |
						P5V0_TO_200MA_FET_ON_CONNECT
													);
				break;
			case CAL_RESISTOR_3_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|
						// CAL_FL_TO_CAL_GND_CONNECT		|
						SENSEP_BUS_TO_2A_CAL_HS_CONNECT	|
						SENSEN_BUS_TO_2A_CAL_LS_CONNECT |
						P5V0_TO_2A_FET_ON_CONNECT
													);
				break;
			case CAL_RESISTOR_0P1875_CONNECT:
			DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|
						// CAL_FL_TO_CAL_GND_CONNECT		|
						// SENSEP_BUS_TO_2A_CAL_HS_CONNECT	|
						// SENSEN_BUS_TO_2A_CAL_LS_CONNECT |
						SENSEP_BUS_TO_8A_CAL_HS_CONNECT	|
						SENSEN_BUS_TO_8A_CAL_LS_CONNECT |
						P5V0_TO_2A_FET_ON_CONNECT	|
						P5V0_TO_8A_FET_ON_CONNECT
													);
				break;
			case CAL_RESISTOR_0P2_CONNECT:
			DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|
						// CAL_FL_TO_CAL_GND_CONNECT		|
						SENSEP_BUS_TO_8A_CAL_HS_CONNECT	|
						SENSEN_BUS_TO_8A_CAL_LS_CONNECT |
						P5V0_TO_8A_FET_ON_CONNECT
													);
				break;
		}
	}

	return true;
}

//**************************************************************************
// Connect the cal resistor of the selected DPS1 to SENSEp_BUS.
//
// Where the argument state could be connect (true) or disconnect (false).
//
// Close switch U011 CAL_SW9 to connect SenseP Bus to HC_CAL_HS
//**************************************************************************
bool DPS1DcvUtil::ConnectChSensePToHcCalResistor(
	const utl_IPinML &ipins,
	unsigned int      state
)
{
	return setupCalSupportSwitches(ipins, SENSEP_BUS_TO_HC_CAL_HS_CONNECT);
}

//**************************************************************************
// Connect the cal resistor of the selected DPS1 to SENSEn_BUS.
//
// Where the argument state could be connect (true) or disconnect (false).
//
// Close switch U020 CAL_SW17 to connect SenseN bus to HC_CAL_LS
//**************************************************************************
bool DPS1DcvUtil::ConnectChSenseNToHcCalResistor(
	const utl_IPinML &ipins,
	unsigned int      state
)
{
	return setupCalSupportSwitches(ipins, SENSEN_BUS_TO_HC_CAL_LS_CONNECT);
}

bool DPS1DcvUtil::setupCalSupportSwitches(
	const utl_IPinML  &ipins, 
	unsigned long long data
)
{
	// Separate the 64-bit data into two 32-bit register words.
	unsigned int   state_low_word  = (data & 0xFFFFFFFF);
	unsigned int   state_high_word = (data >> 32) & 0xFFFFFFFF;
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Phoenix::CpiStatusPooler status(hwc, "CAL_SW_BUSY");

	//***************************************************
	// Confirm the cal switches are not busy
	//***************************************************
	if (status.waitAndCheckTimeout(groupRsrc).any())
	{
		return false;
	}

	// Loop through all selected pins.  Daughterboard cal bus switch(es) are one
	// per channel.
	Core::Register  &reg(hwc.getRegister());
	for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr)
	{
		reg.setResource(segItr.getFirstResourceItem());
		//*********************************************************
		// Write the switch contorl registers and fire them
		//*********************************************************
		reg.write(CAL_SW_LO, state_low_word);
		reg.write(CAL_SW_HI, state_high_word);
		// Transfer contents of CAL_SW_LO & CAL_SW_HI to MAX395
		reg.write(CAL_SW_CSR, CAL_SW_CSR_PROG);

		while (status.waitAndCheckTimeout(groupRsrc).any()) ;
		reg.write(CAL_SW_CSR, CAL_SW_CSR_PROG); // Extra -- CWLEE
		
		//********************************************************
		// Setup waiting period
		//********************************************************
		unsigned int timeout = 50000; // in microseconds
		status.append(reg, timeout);
	}

	if (status.waitAndCheckTimeout(groupRsrc).any())
	{
		return false;
	}

	return true;
}

// This function selects the DPS1 per-channel voltage force to use local
// (per-channel) or remote (cal bus) sense.
// Full description is in the header file.
void DPS1DcvUtil::SelectLocalSense(const utl_IPinML &ipins, bool local)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		// For local sense, connect VSENSEp_CH to FORCEp_DISCONNECT by setting
		// CAL_CONNECT_EN to 0 and OUTPUT_CONNECT_CH to 0.  For remote sense, set
		// the opposite bit values.
		//
		// This for loop is a hack to handle the fact that the CAL_CONNECT_EN
		// bit-field controls multiple channels / pins, but is not a
		// resource-based register.  The HIGH_EN bit-field, on the other hand, is
		// global (per board).
		unsigned data = CAL_CONNECT_EN_WE;
		data |= ((!local) << CAL_CONNECT_EN_OFFSET);
		reg.write(CAL_CONNECT, data);
		data = ((! local) << DPS_CTRL_OUTPUT_CONNECT_OFFSET) | DPS_CTRL_OUTPUT_CONNECT_WE;
		reg.write(DPS_CTRL, data);
	}  // for sItr
}

// This function connects or disconnects the HC (high-current) cal bus to each
// channel.  
// Full description is in the header file.
void DPS1DcvUtil::connectHCCalBus(const utl_IPinML &ipins, bool state)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		unsigned data = ((!!state) << CAL_SW_CSR_HIGH_EN_OFFSET) | CAL_SW_CSR_HIGH_EN_WE;  // !! ensures that value is 0 or 1 only.
		reg.write(CAL_SW_CSR, data);
	}  // for sItr
}

// These functions turn on or off the Range Gate FET switch Q2007.
// Full description is in the header file.
void DPS1DcvUtil::rangeGateControl(const utl_IPinML &ipins, bool state)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		// Turn off Range FET gate.  !! ensures that value is 0 or 1 only.
		unsigned data = (((!!state) << DPS_CTRL_HRNG_FET_SW_OFFSET) | DPS_CTRL_HRNG_FET_SW_WE);
		reg.write(DPS_CTRL, data);
	}  // for sItr
}

// These functions turn on or off the output gate FET switches Q2008, Q2009.
// Full description is in the header file.
void DPS1DcvUtil::outputGateControl(const utl_IPinML &ipins, bool state)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		// Turn off FETs.  !! ensures that value is 0 or 1 only.
		unsigned data = (((!!state) << DPS_CTRL_OUTPUT_CONNECT_OFFSET) | DPS_CTRL_OUTPUT_CONNECT_WE);
		reg.write(DPS_CTRL, data);
	}  // for sItr
}

// Enable or disable the per-channel current sink feature.
// Full description is in the header file.
void DPS1DcvUtil::enableCurrentSinking(const utl_IPinML &ipins, bool enable)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		unsigned data = (((! enable) << DPS_CTRL_ISNK_DISABLE_OFFSET) | DPS_CTRL_ISNK_DISABLE_WE);
		reg.write(DPS_CTRL, data);
	}  // for sItr
}

void DPS1DcvUtil::enableIddqToOutput(const utl_IPinML &ipins, bool enable)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

#if (1)
		if (enable)
		{
			reg.write(MEAS_CONFIG, MEAS_CONFIG_IDDQ_FET_SW_WE | MEAS_CONFIG_IDDQ_FET_SW); 
		}
		else
		{
			reg.write(MEAS_CONFIG, MEAS_CONFIG_IDDQ_FET_SW_WE);
		}
#else
		if (enable)
		{
			reg.write(DPS_CTRL, DPS_CTRL_IDDQ_EN_WE | DPS_CTRL_IDDQ_EN); 
		}
		else
		{
			reg.write(DPS_CTRL, DPS_CTRL_IDDQ_EN_WE); 
		}

#endif
	}  // for sItr
}

// Enable the low current range output to mezzanine board.
// Full description is in the header file.
void DPS1DcvUtil::enableLowRangeOutput(const utl_IPinML &ipins, bool enable)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		//  !! ensures that value is 0 or 1 only.
		unsigned data = (((!!enable) << DPS_CTRL_IDDQ_EN_OFFSET) | DPS_CTRL_IDDQ_EN_WE);
		reg.write(DPS_CTRL, data);
	}  // for sItr
}

// Check any of the alarm signals are on.
// This routine usually is called after measurement is made.
#if (ALARM_CHECK_ENABLE)
void DPS1DcvUtil::AlarmClear(const utl_IPinML &ipins)
{
	PinML	pins = UTL_GetPinMLFromPgid(ipins.GetPgid());
	VI.ReadAlarms(pins, VI_ALARM_ALLBITS);
}

void DPS1DcvUtil::AlarmCheck(const utl_IPinML &ipins, int test_id, bool test_clamp, bool ignore_Kelvin)
{
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	IntM1D	alarm;
	PinML	pins = UTL_GetPinMLFromPgid(ipins.GetPgid());

	alarm = VI.ReadAlarms(pins);

	int index	= 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int		data	= 0;
		int		expect	= 0;
		int 	chan	= rItr.getInstrRelativeId() + 1;
		int 	slot	= rItr.getSlotId();

        data = alarm[SITE_1][index];
		if (test_clamp)
		{
			expect	= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;
			// data	= data & 0x7FF;
		}

		if (ignore_Kelvin)
		{
			data = data & 0x07FF;
		}

		GenericDlog::DLog(test_id, slot, chan, data, expect, expect, expect,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, "Alarm signal check");
		index++;
	}

	// VI.ReadAlarms(pins, VI_ALARM_ALLBITS);

}
#else	// ALARM_CHECK_ENABLE
void DPS1DcvUtil::AlarmClear(const utl_IPinML &ipins)
{
}

void DPS1DcvUtil::AlarmCheck(const utl_IPinML &ipins, int test_id, bool test_clamp, bool ignore_clamp)
{
}
#endif

using namespace PowerMonTest;

/********************************************************************
 * Power Monitor Test for device MAX16046
 ********************************************************************/
//-------------------------------------------------------------------
//                  MAX16046 I2C slave address
//-------------------------------------------------------------------
//  A0   |  Slave Address |  MAX16046 Addr  |  ChipId
//-------------------------------------------------------------------
//  0    |  1010 00XR     |  SEQ A    0xA0  |  0
//  1    |  1010 01XR     |  SEQ B    0xA4  |  2
//-------------------------------------------------------------------
// Note: X = Don't care, 
//       R = Read/Write select bit
//-------------------------------------------------------------------

// Command Codes for block read, block write, and others
#define MAX16046_WRITE_BLOCK             0x94
#define MAX16046_READ_BLOCK              0x95
#define MAX16046_REBOOT_EEPROM           0x96
#define MAX16046_TRIGGER_FAULT           0x97
#define MAX16046_EXTENDED_ACCESS_ON      0x98
#define MAX16046_EXTENDED_ACCESS_OFF     0x99
#define MAX16046_EEPROM_ACCESS_ON        0x9A
#define MAX16046_EEPROM_ACCESS_OFF       0x9B

// ADC Conversion Register Address
#define MAX16046_EXTENDED_ADDR_ADC1      0x00
#define MAX16046_EXTENDED_ADDR_ADC9      0x10 

// Voltage Range Selections
#define MAX16046_RANGE_SELECT_START      0x0F 
#define MAX16046_RANGE_SELECT_0          5.46e-3
#define MAX16046_RANGE_SELECT_1          2.73e-3
#define MAX16046_RANGE_SELECT_2          1.36e-3
#define MAX16046_RANGE_SELECT_3          0.0

// Total number of channels
#define MAX16046_TOTAL_CHANNELS          12

bool MyDcvPowerMonitor::PwrMonTest_MAX16046(const mydcvPwrMonInfo &pwrInfo, const utl_IPinML &pinsToTest, const int verbose)
{
    bool status=true, simMode=false;
    int  baseAddr=0xA0, devAddr, chipId;
    int  voltMSB[MAX16046_TOTAL_CHANNELS];
    int  voltLSB[MAX16046_TOTAL_CHANNELS];
    double rangeSel[MAX16046_TOTAL_CHANNELS];
    double voltage=0.0;
    const char* busName;
    unsigned char adc1[17], adc9[9], adcCfg[5];
    char  dlogMsg[128];
    char  dlogAdcStr[128];
    char  dlogAdcMsg[128];

    // Check the size of the chanList[] array
    if (pwrInfo.numOfChToTest > MAX16046_TOTAL_CHANNELS) {
        snprintf(dlogMsg, sizeof(dlogMsg),
            "ERROR: the requested number of channels(%zd) exceeds maximum(%d) for the MAX16046",
            pwrInfo.numOfChToTest, MAX16046_TOTAL_CHANNELS);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        return false;
    }

    // Get test mode
    simMode = SYS.TesterSimulated();

    // Get test info
    busName = pwrInfo.busName.c_str();
    devAddr = pwrInfo.devAddr;
    chipId  = (devAddr & ~baseAddr) / 2;

    // Get tester bus resource
    Core::Resource rsrc;    
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    std::set <int >slotsToTest;
    for (utl_IPinMLIter iPinsIter = pinsToTest.Begin(); !iPinsIter.End(); iPinsIter++)
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
    }

    std::set <int > ::iterator slot_iter;
    for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
    {
        int slot = (*slot_iter++);
        int voltNum=0;
        int j=0;

        // regFmt = 0: bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        // I2C setup
        Core::I2C_Bus       &i2c(instr->getBus().getI2cBus(busName));
        Core::I2C_Gpio      cmdI2c(i2c, devAddr);
        Core::I2C_EepromT0  eepI2c(instr->getInstrInfo(), "PwrMon", i2c, chipId, 512);

        // Enable Extened Access and disable EEPROM Access
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ACCESS_ON);
        cmdI2c.setGpio(hwc, MAX16046_EEPROM_ACCESS_OFF);

        // Do block read of 16 bytes + count (ADC 1-8)
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ADDR_ADC1);
        eepI2c.read(hwc, MAX16046_READ_BLOCK, adc1, sizeof(adc1));

        // Do block read of 8 bytes + count (ADC 9-12)
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ADDR_ADC9);
        eepI2c.read(hwc, MAX16046_READ_BLOCK, adc9, sizeof(adc9));

        // Disable Extened Access and enable EEPROM Access
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ACCESS_OFF);
        cmdI2c.setGpio(hwc, MAX16046_EEPROM_ACCESS_ON);

        // Do block read of 3 bytes + count (eeprom addr 0x0F, ADC range)
        cmdI2c.setGpio(hwc, MAX16046_RANGE_SELECT_START);
        eepI2c.read(hwc, MAX16046_READ_BLOCK, adcCfg, sizeof(adcCfg));

        // Disable eeprom access
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ACCESS_OFF);
 
        // Debug print
        if (verbose) {
            dlogAdcMsg[0] = '\0'; //just to be sure
            for (int i=1; i<sizeof(adc1)-1; i=i+2) {
                snprintf(dlogAdcStr, sizeof(dlogAdcStr), "0x%02X%02X ",
                        adc1[i], adc1[i+1]);
                strcat (dlogAdcMsg, dlogAdcStr);
            }
            snprintf(dlogMsg, sizeof(dlogMsg),  "adc 1-8 : %s", dlogAdcMsg);
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);

            dlogAdcMsg[0] = '\0';
            for (int i=1; i<sizeof(adc9)-1; i=i+2) {
                snprintf(dlogAdcStr, sizeof(dlogAdcStr), "0x%02X%02X ",
                        adc9[i], adc9[i+1]);
                strcat (dlogAdcMsg, dlogAdcStr);
            }
            snprintf(dlogMsg, sizeof(dlogMsg),  "adc 9-12: %s", dlogAdcMsg);
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);

            dlogAdcMsg[0] = '\0';
            for (int i=1; i<sizeof(adcCfg)-1; i=i+2) {
                snprintf(dlogAdcStr, sizeof(dlogAdcStr), "0x%02X%02X ",
                        adcCfg[i], adcCfg[i+1]);
                strcat (dlogAdcMsg, dlogAdcStr);
            }
            snprintf(dlogMsg, sizeof(dlogMsg),  "adc cfg : %s", dlogAdcMsg);
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        }

        // ADC 1-8 MSB/LSB Conversion
        for (int i=1; i<sizeof(adc1)-1; i=i+2) {
            voltMSB[voltNum] = adc1[i];
            voltLSB[voltNum] = adc1[i+1];
            voltNum++;
        }

        // ADC 9-12 MSB/LSB Conversion
        for (int i=1; i<sizeof(adc9)-1; i=i+2) {
            voltMSB[voltNum] = adc9[i];
            voltLSB[voltNum] = adc9[i+1];
            voltNum++;
        }

        // Voltage range selection
        for (int k=0; k<voltNum; k++) {
          if (simMode) { // simulation mode
            rangeSel[k] = MAX16046_RANGE_SELECT_0;
          }
          else{
            int idx = (k/4)+1; //0,1,2
            int shiftBy= (k % 4) *2; //0,2,4,6
            int vRange=0;

            if (idx<sizeof(adcCfg))
              vRange= (adcCfg[idx] >> shiftBy) & 0x3;
 
            switch 	(vRange){
            case ( 0):   rangeSel[k] = MAX16046_RANGE_SELECT_0;
              break;
            case ( 1):   rangeSel[k] = MAX16046_RANGE_SELECT_1;
              break;
            case ( 2):   rangeSel[k] = MAX16046_RANGE_SELECT_2;
              break;
            case ( 3):   rangeSel[k] = MAX16046_RANGE_SELECT_3;
              break;

            }
            // std:cout<<"in PowerMon idx="<<idx<<" shiftBy="<<shiftBy<<" vRange="<<vRange
            //    <<" adcCfg["<<idx<<"] ="<<adcCfg[idx]
            //    <<" rangeSel["<<k<<"]="<<rangeSel[k]<<std::endl;
          }//else
        }

        int chNum = 0;
        const mydcvPwrMonChInfo * it = 0;

        // loop on all the channels in the vector
        int idx;
        for (it = pwrInfo.chanList, idx = 0; idx < pwrInfo.numOfChToTest; ++it, ++idx)
        {
            chNum = it->channelNum;

            // No connection, skip
            if ((rangeSel[chNum] == MAX16046_RANGE_SELECT_3) ||
                (it->voltageName.empty()))
            {
                // The input array (chanList) should not contain any unused elements; ignore them.
                continue;
            }

            // Calculate voltages
            if (simMode) {
                voltage = it->voltageExpt;
            } else {
                voltage = ((voltMSB[chNum]<<2) +
                          ((voltLSB[chNum]>>6)&0x3))*rangeSel[chNum];
            }
            voltage = voltage * it->factor;

            double expected(it->voltageExpt);
            double loLim   (it->volLowLimit);
            double hiLim   (it->volHighLimit);

            DiagSupportLib::GetTaskLimits(
                it->voltageName.c_str(), expected, loLim, hiLim,
                it->voltageExpt, it->volLowLimit, it->volHighLimit);
            
            status &= DCV::GenericDlog::DLog(
                /* testID   */ ((it->powerDownTest ? 10000 : 0) + (100 * devAddr) + (chNum + 1)),
                /* slot     */ slot,
                /* chan     */ TR_NO_INT,
                /* value    */ voltage,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ it->voltageName.c_str(),
                /* digits   */ 3);
        }
    } //for( slot_iter

    return status;

} // end PwrMonTest_MAX16046()

/********************************************************************
 * Common Function: doPowerMonitorTest()
 ********************************************************************/

bool MyDcvPowerMonitor::doPowerMonitorTest(const mydcvPwrMonInfo &pwrMonCtxt, const utl_IPinML &pinsToTest, const int verbose)
{
    bool status=true;

    // Device: MAX16046
    if (pwrMonCtxt.partName == "MAX16046") {
        status &= PwrMonTest_MAX16046(pwrMonCtxt, pinsToTest, verbose);
    } 

    // Device: TBD
    else if (pwrMonCtxt.partName == "TBD") {
        // Add different device here
    } 
    
    else { 
        DCV::GenericDlog::DLogTestMessage(1, "ERROR in MyDcvPowerMonitor() Unrecognized component name", pwrMonCtxt.partName.c_str());
        status = false;
    }
 
    return status;
}
