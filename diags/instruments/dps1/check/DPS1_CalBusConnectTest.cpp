/*************************************************************************\
* (c) Copyright 2015-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_CalBusConnectTest.cpp
//
// Purpose: Check the connectivity of cal bus
//
// History:
//  11/10/2015 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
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
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "config/phx_dps1/DPS1Globals.h"

static const int	SAMPLE_COUNT		= 100;
static const double	MEASURE_DELAY		= 2.0e-3;
static const double	THC_FORCE_VALUE		= 5.0;
static const double	THC_FORCE_RANGE		= 5.0;
static const int	FIRST_THCTL_SLOT	= 30;
static const int	SECOND_THCTL_SLOT	= 62;

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;

LTXC::DCVAPI::DiagStatus DPS1_CalBusConnectTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	int		verbose = 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Cal Bus Connect Chk");

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

   	PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);	// Select any available channel on the slot
   	utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

	DPS1DcvUtil *dcv_util = DPS1DcvUtil::getInstance();  // TODO - Can this line be deleted?

	SlotIPinMLMap::iterator slotItr;

	for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
	{
		int 		slot		= (*slotItr).first;
		utl_IPinML	slot_IPinML = ((*slotItr).second);   

		PinML 		pin 		= UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());

		FloatM1D 	reading(slot_IPinML.GetNumPins(), 5.0);

		int			cage((slot <= FIRST_THCTL_SLOT)	? 0 : 1);

		g_pmu->init(slot);
		g_pmu->gate_off(slot, 1);

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		// Force 5.0 V from THCTL voltage source
		g_pmu->force(slot, 1, THC_FORCE_VALUE, THC_FORCE_RANGE, 0.01, 0.01, DcvPmu::ForceVoltage);
		g_pmu->close_relay_cal_bus(slot, 1);
		// g_pmu->gate_on(slot, 1);
		// hwc.usDelay().wait(reg.getTag(2000).get());

		// Set measure points are CALP and CALN
		DPS1DcvUtil::setMeasureSourceMux(slot_IPinML, DPS1DcvUtil::DPS1MeasureCalbus);
	
		VI.SetMeasureSamples(pin, SAMPLE_COUNT);
		VI.SetMeasureVRange(pin, 8.0);
		VI.SetMeasureDelay(pin, MEASURE_DELAY);

		hwc.usDelay().wait(reg.getTag(1000).get());

		//*************************************
		// Check connection of FH
		//*************************************
		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_HF_CONNECT);
		hwc.usDelay().wait(reg.getTag(1000).get());

		// Connect U010 CAL_SW5 to connect CAL_FH to CALP
		DPS1DcvUtil::setupCalSupportSwitches(slot_IPinML, CAL_FH_TO_CALP_CONNECT);
		// CALN connect to GND in hardwire

		g_pmu->gate_on(slot, 1);
		hwc.usDelay().wait(reg.getTag(2000).get());

		// GenericDlog::DLogPassMessage(slot, 0, 0, "CWLEE FH break 1",  "");
		VI.MeasureVAverage(pin, reading, 5.0/*simVal*/);
		// GenericDlog::DLogPassMessage(slot, 0, 0, "CWLEE FH break 2",  "");

		if (verbose)
		{
			GenericDlog::DLogPassMessage(slot, 0, 0, "Break point after measurement for FH",  "");
		}

		/*bool ret =*/ GenericDlog::DLog(test_id + 20, slot, TR_NO_INT, reading[SITE_1][0],
									5.0, 4.5, 5.5,
    								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
									"FH Backplane Connectivity");

        g_pmu->gate_off(slot, 1);
        g_pmu->open_relay_cal_bus(slot, 1);

		DPS1DcvUtil::setupCalSupportSwitches(slot_IPinML, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);

		//*************************************
		// Check connection of FL
		//*************************************
		// The following statement is a dummy statement to force the cache to be renewed.
		g_pmu->force(slot, 1, THC_FORCE_VALUE - 1, THC_FORCE_RANGE, -0.0002, -0.0002, DcvPmu::ForceCurrent);

		g_pmu->force(slot, 1, THC_FORCE_VALUE, THC_FORCE_RANGE, 0.0002, 0.0002, DcvPmu::ForceCurrent);
		g_pmu->close_relay_cal_bus(slot, 1);
		// g_pmu->gate_on(slot, 1);

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_LF_CONNECT);
		if (cage == 0)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BHF_20K", true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MHF_BHF_N", true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_GND_N", true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_BLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_RHF_BHF", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_RLF_BLF", false);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_BHF_20K", true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MHF_BHF_N", true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MLF_GND_N", true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MLF_BLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_RHF_BHF", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_RLF_BLF", false);
		}

		g_pmu->gate_on(slot, 1);
		hwc.usDelay().wait(reg.getTag(1000).get());

   		g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
		// hwc.usDelay().wait(reg.getTag(1000).get());

		double gpmu_reading = 0.0;
   		g_pmu->measure(slot, 1, &gpmu_reading);

		if (verbose)
		{
			GenericDlog::DLogPassMessage(slot, 0, 0, "Break point after measurement for FL",  "");
		}

		// Datalog the readings for FL
		/*ret =*/ GenericDlog::DLog(test_id + 40, slot, TR_NO_INT, gpmu_reading,
									4.0, 3.5, 4.5,
    								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
									"FL Backplane Connectivity");
		

        g_pmu->gate_off(slot, 1);
        g_pmu->open_relay_cal_bus(slot, 1);

		if (cage == 0)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BHF_20K", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MHF_BHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_GND_N", false);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_BHF_20K", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MHF_BHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MLF_GND_N", false);
		}

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);

		//*************************************
		// Check connection of SH
		//*************************************
		VI.ClearMeasurements(pin);
		VI.SetMeasureVRange(pin, 8.0);

		g_pmu->force(slot, 1, THC_FORCE_VALUE, THC_FORCE_RANGE, 0.01, 0.01, DcvPmu::ForceVoltage);
		g_pmu->close_relay_cal_bus(slot, 1);
		// g_pmu->gate_on(slot, 1);
		// hwc.usDelay().wait(reg.getTag(2000).get());

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_HS_CONNECT);

		if (cage == 0)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BHS_BHF", true);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_BHS_BHF", true);
		}

		// Close U011 CAL_SW14 to connect LC_CAL_SH
		// Close U010 CAL_SW4 to connect LC_CAL_FH and CAL_FH
		// Close U010 CAL_SW5 to connect CAL_FH to CALP
		DPS1DcvUtil::setupCalSupportSwitches(slot_IPinML,
					CAL_SH_TO_LC_CAL_HS_CONNECT | CAL_FH_TO_LC_CAL_FH_CONNECT |
					CAL_FH_TO_CALP_CONNECT);

		// Set measure points are CALP and CALN
		DPS1DcvUtil::setMeasureSourceMux(slot_IPinML, DPS1DcvUtil::DPS1MeasureCalbus);

		g_pmu->gate_on(slot, 1);
		hwc.usDelay().wait(reg.getTag(2000).get());
		// hwc.usDelay().wait(reg.getTag(1000).get());

		VI.MeasureVAverage(pin, reading, 5.0/*simVal*/);

		if (verbose)
		{
			GenericDlog::DLogPassMessage(slot, 0, 0, "Break point after measurement for SH",  "");
		}

		// Datalog the readings for SH
		/*ret =*/ GenericDlog::DLog(test_id + 60, slot, TR_NO_INT, reading[SITE_1][0],
									5.0, 4.8, 5.2,
    								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
									"SH Backplane Connectivity");

		if (cage == 0)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BHS_BHF", false);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_BHS_BHF", false);
		}

		g_pmu->gate_off(slot, 1);
		g_pmu->open_relay_cal_bus(slot, 1);

		DPS1DcvUtil::setupCalSupportSwitches(slot_IPinML, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);

		//*************************************
		// Check connection of SL
		//*************************************
		g_pmu->force(slot, 1, THC_FORCE_VALUE, THC_FORCE_RANGE, 0.001, 0.001, DcvPmu::ForceCurrent);

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_LS_CONNECT);

		if (cage == 0)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "IHF_BHF",		true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_BHF_BLF_N",	true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BLS_BLF",		true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_GND_N",	true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MHF_BHF_N",	true);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "IHF_BHF",		true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_BHF_BLF_N",	true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_BLS_BLF",	true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MLF_GND_N",	true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MHF_BHF_N",	true);
		}
		
		DPS1DcvUtil::setupCalSupportSwitches(slot_IPinML, 	CAL_SL_TO_LC_CAL_LS_CONNECT	|
															CAL_SL_TO_HC_CAL_LS_CONNECT);

		g_pmu->gate_on(slot, 1);

   		g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
		hwc.usDelay().wait(reg.getTag(1000).get());

		double sl_reading = 0.0;
   		g_pmu->measure(slot, 1, &sl_reading);

		/*ret =*/ GenericDlog::DLog(test_id + 80, slot, TR_NO_INT, sl_reading,
									0.16, 0.02, 0.34,
    								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
									"SL Backplane Connectivity");


		g_pmu->gate_off(slot, 1);

		DPS1DcvUtil::setupCalSupportSwitches(slot_IPinML, 	CAL_SL_TO_LC_CAL_LS_DISCONNECT	|
															CAL_SL_TO_HC_CAL_LS_DISCONNECT);

		if (cage == 0)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "IHF_BHF",		false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_BHF_BLF_N",	false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BLS_BLF",		false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_GND_N",	false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MHF_BHF_N",	false);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "IHF_BHF",		false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_BHF_BLF_N",	false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "R_BLS_BLF",	false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MLF_GND_N",	false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MHF_BHF_N",	false);

		}
		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);


#if (0)		// Decided not to cover this wire from David Leip
		//*************************************
		// Check connection of Guard
		//*************************************

		g_pmu->force(slot, 1, THC_FORCE_VALUE, THC_FORCE_RANGE, 0.04, 0.04, DcvPmu::ForceCurrent);
		g_pmu->close_relay_cal_bus(slot, 1);
		g_pmu->gate_on(slot, 1);

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_G_CONNECT);

		if (cage == 0)
		{
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_IHG_BHG_N", true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "IHF_BHF", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MHF_BHG_N", true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_GND_N", true);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_BLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MHF_BHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_RHG_BHG_N", false);
		}
		else
		{
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_IHG_BHG_N", true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "IHF_BHF", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MHF_BHG_N", true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MLF_GND_N", true);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MLF_BLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_MHF_BHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(SECOND_THCTL_SLOT, "O_RHG_BHG_N", false);
		}

		hwc.usDelay().wait(reg.getTag(1000).get());

		// GenericDlog::DLogPassMessage(slot, 0, 0, "CWLEE G break 1",  "");
   		g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
		GenericDlog::DLogPassMessage(slot, 0, 0, "CWLEE G break 2",  "");

		if (is_sim)
		{
			gpmu_reading = 1.0;
		}
		else
		{
   			g_pmu->measure(slot, 1, &gpmu_reading);
		}

		// Datalog the readings for SH
		/*ret =*/ GenericDlog::DLog(test_id + 100, slot, TR_NO_INT, gpmu_reading,
									1.0, 1.0 * (1 - 0.20), 1.0 * (1 + 0.20),
    								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
									"High Guard Backplane Connectivity");
	
		g_pmu->gate_off(slot, 1);
		g_pmu->open_relay_cal_bus(slot, 1);
		g_pmu->force(slot, 1, 0.0, THC_FORCE_RANGE, 0.01, 0.01, DcvPmu::ForceVoltage);

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);

		DPS1DcvUtil::setMeasureSourceMux(slot_IPinML, DPS1DcvUtil::DPS1MeasureCurrent);
#endif
	}

	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_CalBusConnectTest::Execute()

void DPS1_CalBusConnectTest::TaskCleanup(const utl_IPinML& iPins)
{
    PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);    // Select any available channel on the slot
    utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
    SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

    SlotIPinMLMap::iterator slotItr;

    for ( slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ ) {
      int         slot        = (*slotItr).first;
      utl_IPinML  slot_IPinML = ((*slotItr).second);
      PinML       pin         = UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());

      int         thctlSlot((slot <= FIRST_THCTL_SLOT) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);

      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1 /*chan*/);
      g_pmu->force(slot, 1, 0.0, 1.0, -100e-3,  100e-3, DcvPmu::ForceVoltage);

      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BHF_20K", false);
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", false);
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MLF_GND_N", false);
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BHS_BHF", false);
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_BHF_BLF_N", false);
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "R_BLS_BLF", false);
      // TODO - Cleanup from Guard testing

      DPS1DcvUtil::setMeasureSourceMux(slot_IPinML, DPS1DcvUtil::DPS1MeasureCurrent);  // restore default ADC input source
      DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);
      DPS1DcvUtil::setupCalSupportSwitches(slot_IPinML, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

   	  VI.ForceV(pin, 0.0, 6.0);       // restore default force condition
   	  VI.Gate(pin, VI_GATE_OFF_LOZ);  // restore default gate condition

      VI.SetMeasureIRange(pin, 2.0);  // restore default current sense range
   	  VI.SetMeasureVRange(pin, 8.0);  // restore default vmeas range
      VI.SetMeasureSamples(pin, 1);   // restore default sample count
      VI.SetMeasureDelay(pin, FloatM(UTL_VOID) /*min delay*/);  // restore default sample rate
    }
}
