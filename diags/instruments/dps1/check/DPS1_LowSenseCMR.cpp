/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_LowSenseCMR.cpp
//
// Purpose: Check 500mA current sink w.r.t. low sense line
//
// History:
//  03/08/2017 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include <iostream>
#include <iomanip>
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "UnisonDiagnosticDrivers.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"

#define DISPLAY_MEAS_ENABLE		0  // Warning, Need HW team to confirm these measurements provide meaningful info and don't impact the test 

static const int    SAMPLE_COUNT      = 2048;
static const double MEASURE_DELAY     = 10.0e-6;
static const double HIGH_VOLTAGE      = 6.0;
static const double LOW_VOLTAGE       = 0.0;
static const double VRANGE            = 6.0;
static const double ISINK_CLAMP       = 20.0e-3;
static const double THC_VSRC          = 0.150;
static const int    FIRST_THCTL_SLOT  = 30;
static const int    SECOND_THCTL_SLOT = 62;

using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace PHX_DPS1::SEG0;
using namespace PHX_DPS1::SEG1::HHOG;
using namespace UTL;

namespace
{
// Wait for a hardware-relative delay to elapse.
// Args
//   slot  - slot number where the wait will occur
//   delay - delay in microseconds
void hdwWait(int slot, int delay)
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

void connectChannelToCalBus(const utl_IPinML &ipins, int connect)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );
		unsigned data1 = CAL_CONNECT_EN_WE;

		if (connect)
		{
			data1 |= (connect << CAL_CONNECT_EN_OFFSET);
		}
		reg.write(CAL_CONNECT, data1);
	}  // for sItr
}

void getCurrentSinkState(const utl_IPinML &ipins, BoolS1D &enable)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	int index = 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		reg.setResource( *rItr );

		unsigned data = reg.read(DPS_CTRL);
		if (data & DPS_CTRL_ISNK_ENGAGED)
			enable[index] = true;
		else
			enable[index] = false;
		index++;
	}  // for rItr
}

}  // namespace

LTXC::DCVAPI::DiagStatus DPS1_LowSenseCMRTest::Execute(const utl_IPinML& iPins)
{
	int	verbose = 1;
	int	test_id = 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Low Sense CMR Chk");

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	PinGroupFilter filterPinsPerSlot(iPins, 1);	// Select all available channels for each slot
	utl_IPinML     pinsPerSlot(filterPinsPerSlot.PinMLGroup());
	SlotIPinMLMap  pinsPerSlotMap(filterPinsPerSlot.SlotPinMLGroupMap());

	UTL_SYSTEM::DisconnectAll();

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = pinsPerSlotMap.begin(); slotItr != pinsPerSlotMap.end(); ++slotItr)
	{
		int        slot       = ((*slotItr).first);
		utl_IPinML slot_iPins = ((*slotItr).second);
		PinML      allPins    = UTL_GetPinMLFromPgid(slot_iPins.GetPgid());
		int        numPins    = allPins.GetNumPins();

		VI.SetMeasureSamples(allPins, SAMPLE_COUNT);
		VI.SetMeasureDelay(allPins, MEASURE_DELAY);
		VI.SetMeasureVRange(allPins, 8.0);
		VI.SetClampsI(allPins, ISINK_CLAMP);

		int thc_slot = (slot > FIRST_THCTL_SLOT) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;
		UTL_SYSTEMDIAG::InitDCSubSystem(thc_slot);
		g_pmu->init(thc_slot);

		// Connect THCTL VSRC reference to local ground
		UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_VLS_VLF_N",	true);	// K12
		UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_VLF_GND",		true);	// K15

		// Connect THCTL VSRC to backplane low sense line
		UTL_SYSTEMDIAG::SetRelay(thc_slot, "VHS_BHS_N",		true);	// K9 
		UTL_SYSTEMDIAG::SetRelay(thc_slot, "VHF_BHF",			true);	// K11 
		UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_BHS_BHF",		true);	// K22 
		UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_BHF_BLF",		true);	// K23
		UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_BLS_BLF",		true);	// K26 
		hdwWait(thc_slot, 2000);
		if (verbose)
		{
			std::ostringstream buff;
			buff << "Connect all Slot[" << thc_slot << "] THCTL related switches to force voltage from THCTL voltage source to DPS1x through low sense wire.";
			GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, buff.str().c_str(),  "");
		}

		for (utl_IPinMLIter pinIter(slot_iPins.Begin()); !pinIter.End(); ++pinIter)
		{
			int chan = 1 + (*pinIter).GetBoardChannel();
			PinML test_PinML(UTL_GetPinMLFromPgid((*pinIter).GetPgid()));
			utl_IPinML test_iPinML(UTL_GetInternalPinML(test_PinML));

			connectChannelToCalBus(test_iPinML, 1);
			hdwWait(slot, 2000);
			if (verbose)
			{
				GenericDlog::DLogPassMessage(slot, chan, 0, "Connect channel to cal bus.",  "");
			}

			//******************************************************************
			// Connect cal bus low sense to SENSEn_BUS
			//******************************************************************
			// Connect DPS1x Cal bus low sense to backplane (close KB2=C25_CALBPLSRLYCONT)
			DPS1DcvUtil::connectCalBusToBackplane(test_iPinML, DPS1DcvUtil::CAL_BUS_LS_CONNECT);
			// Connect CAL_SL to SENSEn_BUS (CAL_SW17, CAL_SW21)
			DPS1DcvUtil::setupCalSupportSwitches(test_iPinML, 
						CAL_SL_TO_2A_CAL_LS_CONNECT | SENSEN_BUS_TO_2A_CAL_LS_CONNECT);

			//******************************************************************
			// Connect Force voltage through LC_CAL_BUS to SENSEp_BUS
			//******************************************************************
			// Connect channel to LC_CAL_BUS
			DPS1DcvUtil::connectHCCalBus(test_iPinML, false);
			// Connect channel to SENSEp_BUS to LC_CAL_BUS (SW10)
			DPS1DcvUtil::setupCalSupportSwitches(test_iPinML, SENSEP_BUS_TO_LC_CAL_HS_CONNECT);
			hdwWait(slot, 2000);
			if (verbose)
			{
				GenericDlog::DLogPassMessage(slot, chan, 0, "Connect SW17, SW21, SW10 and LS wire between backplane and DPS1x.",  "");
			}

			BoolS1D	isink1(1, false);
			BoolS1D	isink2(1, false);

			// Force LS to GND potential via THCTL VSRC
			g_pmu->force(thc_slot, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);
			g_pmu->gate_on(thc_slot, 1);

			// Force from channel
			VI.ForceV(test_PinML, HIGH_VOLTAGE, VRANGE);
			VI.Gate(test_PinML, VI_GATE_ON);
			hdwWait(slot, 2000);
			if (verbose)
			{
				GenericDlog::DLogPassMessage(slot, chan, 0, "Force 6.0 V from channel.",  "");
			}

#			if (DISPLAY_MEAS_ENABLE)
			{
				FloatM1D	readings(1, 0.0);
				VI.MeasureVAverage(test_PinML, readings, 6.0);
				std::cout << "Slot= " << slot << ", chan= " << chan << ", FV 6.0 meas= " << readings[SITE_1][0] << std::endl;
			}
#			endif

			getCurrentSinkState(test_iPinML, isink1);
			int state = (isink1[0] == false) ? 0 : 1;

			GenericDlog::DLog(100, slot, chan, state, 0, 0, 0,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
								"500 mA ISINK OFF (w/o LS offset)");

			// Force 0.15 V from THC VSRC
			g_pmu->force(thc_slot, 1, THC_VSRC, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);
			if (verbose)
			{
				GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Force 150 mV from THCTL VSRC.",  "");
			}

#			if (DISPLAY_MEAS_ENABLE)
			{
				FloatM1D	readings(1, 0.0);
				VI.MeasureVAverage(test_PinML, readings, 6.0);
				std::cout << "Slot= " << slot << ", chan= " << chan << ", LS+offset meas= " << readings[SITE_1][0] << std::endl;
			}
#			endif

			getCurrentSinkState(test_iPinML, isink2);
			state = (isink2[0] == false) ? 0 : 1;

			GenericDlog::DLog(200, slot, chan, state, 0, 0, 0,
								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
								"500 mA ISINK OFF (with LS offset)");

			// Cleanup from the test
			g_pmu->force(thc_slot, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);
			g_pmu->gate_off(thc_slot, 1);
			VI.Gate(test_PinML, VI_GATE_OFF_LOZ);
			VI.ForceV(test_PinML, LOW_VOLTAGE, VRANGE);
			hdwWait(slot, 2000);
			if (verbose)
			{
				GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Force 0.0 V & Gate Off.",  "");
			}

			DPS1DcvUtil::setupCalSupportSwitches(test_iPinML, CAL_SWITCH_HIGH_DISCONNECT_ALL | CAL_SWITCH_LOW_DISCONNECT_ALL);
			DPS1DcvUtil::connectCalBusToBackplane(test_iPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);
			connectChannelToCalBus(test_iPinML, 0);
		}

 		UTL_SYSTEMDIAG::InitDCSubSystem(thc_slot);
		g_pmu->init(thc_slot);
		hdwWait(slot, 2000);
		if (verbose)
		{
			GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Check the status of THCTL DC switch panel before exit.",  "");
		}
	}

	return  DCVAPI::DIAGSTATUS_PASS;

} // end DPS1_LowSenseCMRTest::Execute()


void DPS1_LowSenseCMRTest::TaskCleanup(const utl_IPinML& iPins)
{
	PinML	allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

 	PinGroupFilter filtGrpBySlot(iPins, 1);	// Select all available channels for each slot
	utl_IPinML     pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
	SlotIPinMLMap  pinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

	bool first_thc  = false;
	bool second_thc = false;
	SlotIPinMLMap::iterator slotItr;
	for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); ++slotItr)
	{
		int slot = ((*slotItr).first);

		if (slot > FIRST_THCTL_SLOT)	second_thc = true;
		else				first_thc = true;
	}

	if (first_thc)
	{
		g_pmu->force(FIRST_THCTL_SLOT, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);
		g_pmu->gate_off(FIRST_THCTL_SLOT, 1);
 		UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_THCTL_SLOT);
		g_pmu->init(FIRST_THCTL_SLOT);
	}
	if (second_thc)
	{
		g_pmu->force(SECOND_THCTL_SLOT, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);
		g_pmu->gate_off(SECOND_THCTL_SLOT, 1);
 		UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_THCTL_SLOT);
		g_pmu->init(SECOND_THCTL_SLOT);
	}

	VI.Gate(allPins, VI_GATE_OFF_LOZ);
	VI.ForceV(allPins, LOW_VOLTAGE, VRANGE);
	VI.SetMeasureSamples(allPins, 1);
	VI.SetMeasureDelay(allPins, 4.0e-6);
	VI.SetClampsI(allPins, 10.0e-3);

	DPS1DcvUtil::setupCalSupportSwitches(iPins, CAL_SWITCH_HIGH_DISCONNECT_ALL | CAL_SWITCH_LOW_DISCONNECT_ALL);
	DPS1DcvUtil::connectCalBusToBackplane(iPins, DPS1DcvUtil::CAL_BUS_DISCONNECT);
	connectChannelToCalBus(iPins, 0);
}
