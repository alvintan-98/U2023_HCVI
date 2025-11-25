/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: Spearlet_AdcTest.cpp
//
// Purpose: ADC test
//
// History:
//  05/31/2013 Lew Mullen
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // Class definition (must be first #include)
#include "UnisonDiag.h"                                         // For utl_IPinML, FloatS1D
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UnisonDlog.h"                                         // for UnisonDlog::
#include "GX1_Check_TestID_Registry.h"
#include "../common/GX1_DiagUtil.h"

const int ADC_SAMPLE_COUNT = 30;

using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;

//***************************************************************
// state = -1 : Drive off
//       =  0 : Drive low
//       =  1 : Drive high
//***************************************************************
static bool SetDrvState(const utl_IPinML &pins, int state)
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
		
		if (state == 1) 			// drive high
		{
			reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | PE::TGFMT_FIOE |	// Driver on
								 PE::TGFMT_FDAT_WE | PE::TGFMT_FDAT);	// Force high
		}
		else if (state == 0)		// drive low
		{
			reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | PE::TGFMT_FIOE |	// Driver on
								 PE::TGFMT_FDAT_WE | 0x0800);			// Force low
		}
		else						// drive off
		{
			reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | 0x4000 |			// Driver off
								 PE::TGFMT_FDAT_WE | 0x0800);			// Force low
		}
	}
	return true;
}

//**********************************************************************************
// GX1_AdcTest()
// Parallel algorithm
// Spearless board has only one ADC connection
// TODO: Use a parameter to select Spearless v.s. final board
//**********************************************************************************
//
// 1) On every board (in parallel):
// 2) Connect the ADC LS to board-ground at the Contact Resistance Mux (page 21 B8)
//    Connecting to board ground avoids board-to-board ground offset.
// 3) ... deleted ..
// 4) Connect the cal resistor common end to C33_CALR_GND
// 5) Connect the 2K ohm resistor to the on-board calbus BD_CAL_HS
//   5a) C33_CALR_MUX_SEL_A{0,1,2} selects the 2K cal resistor
//   5b) C33_CALR_ENS_N enables the cal resistor Sense MUX
//    ... the cal resistor Force MUX (C33_CALR_ENF_N) is not used.
//
// 6) Enable the per-segment calbuses using C33_CAL_S_{A,B,C}
//    C33_CAL_S_{A,B,C} connects both MH and ML to the Spear's
//    Spearless connects channel 0 directly ... via C33_CRM_CH0_DISCONNECT
//    also makes sure C33_CRM_CH0_DISCONNECT is closed
//    and waits for relay shifter
// 8) Wait for relay (FET) closures and R*C settling time
// 9) Measure all ADC voltages, datalog against first + second pin, expect 0.0V
//    TODO: as implemented, they may not actually be even and odd.
//
// 10) Using "break before make" to avoid shorting 2.5V to ground:
//   10a) Disconnect the cal resistor common end from C33_CALR_GND
//   10b) Connect the cal resistor common end to C33_CALR_CMV (+2.5 Vref) 
// 11) Wait for relay (FET) closures and R*C settling time
// 12) Measure and datalog the ADC voltage
//    Channel 0: expect 2.5V +- THCTL ground offset
//    All others: expect 1.0V +- THCTL ground offset
// 13) Disconnect everything:
//   13a) Disconnect all Spear CAL_{MH,ML}_INT from the CAL_{MH,ML}
//   13b) Disconnect all Spear CAL_{MH,ML}_INT from the ADC_{MH,ML}_INT{0,1}
//   13c) Disconnect all per-segment calbuses DCCAL_{MH,ML}_{A,B,C}
//   13d) Select the default cal resistor using C33_CALR_MUX_SEL_A{0,1,2}
//   13e) Disable the cal resistor MUX using C33_CALR_ENS_N
//
// TODO: Ask Howard if he was expecting everything from CALBUS_LS,
//       all the way to ADC_ML, to go +2.5V above ground during PMU current cal.

LTXC::DCVAPI::DiagStatus Spearlet_AdcTest::Execute(const utl_IPinML& iPins)
{
	bool testPassed(true);

	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Spearlet ADC");

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

	//****************************************************************************
	// There are two ADC per Spear, the first ADC connects to even channels
	// and the second ADC connects to odd channels.
	// Grab needed pin list to generate a IPinML list for ADC related test.
	//****************************************************************************
	// Select the first odd channel of each Spear for ADC0
	// Select the first even channel of each Spear for ADC1
	PinGroupFilter	filtEven(iPins, EvenPins);
	utl_IPinML		evenPins(filtEven.PinMLGroup());	// Channels 0, 2, 4, 8, ...
	PinGroupFilter	filtOdd(iPins, OddPins);
	utl_IPinML		oddPins(filtOdd.PinMLGroup());		// Channels 1, 3, 5, 7, ...

	PinGroupFilter	filtGrpBy8_0(evenPins, 8); 			// Grab first channel of 4 even channels group, 0, 8, 16,...
	PinGroupFilter	filtGrpBy8_1(oddPins, 8); 			// Grab first channel of 4 odd channels group, 1, 9, 17,...

	utl_IPinML 		pinInfoGrpBy8_0(filtGrpBy8_0.PinMLGroup());
	utl_IPinML 		pinInfoGrpBy8_1(filtGrpBy8_1.PinMLGroup());

	PinML 			allpins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	PinML 			pins8_0 = UTL_GetPinMLFromPgid(pinInfoGrpBy8_0.GetPgid());
	PinML 			pins8_1 = UTL_GetPinMLFromPgid(pinInfoGrpBy8_1.GetPgid());

	PinML			pins;
	PinMLIter		pinMlItr;

	for (pinMlItr = allpins.Begin(); !pinMlItr.End(); ++pinMlItr)
	{
		PinML	pin = *pinMlItr;
		if ((pin.HasIntersection(pins8_0)) || (pin.HasIntersection(pins8_1))) // Search the selected channels from all pins list
		{
			pins += pin;
		}
	}
	const utl_IPinML adc_IPinML = UTL_GetInternalPinML(pins);

#define THCTL_BLS_GND 0x40000 // TODO: should be an enum inside DcvPmu 

	////////////////////////////////////////////////////////
	// 1) On every board (in parallel):
	// 2) Connect the ADC LS to board-ground at the Contact Resistance Mux (page 21 B8)
	//    Connecting to board ground avoids board-to-board ground offset.
	// 4) Connect the cal resistor common end to C33_CALR_GND
	// 5) Connect the 2K ohm resistor to the on-board calbus BD_CAL_HS
	//   5a) C33_CALR_MUX_SEL_A{0,1,2} selects the 2K cal resistor
	//   5b) C33_CALR_ENS_N enables the cal resistor Sense MUX
	//    ... the cal resistor Force MUX (C33_CALR_ENF_N) is not used.

	// Use the 33 ohm resistor to discharge any the 1V filter capacitors
	GX1DcvUtil::connectResistorToCalBus(
		adc_IPinML,
		ResistorHighConnect::CAL_RESISTOR_33_OHM_SENSE_ONLY,
		ResistorLowForce::GND_RLY,
		ResistorLowSense::OPEN_RLY | AdcLowSense::LOCAL_GND | CrmPower::CRM_0V);
	// Connect ADC to dirve low
    SetDrvState(iPins, 0);

	// 6) Enable the per-segment calbuses using C33_CAL_S_{A,B,C}
	//    C33_CAL_S_{A,B,C} connects both MH and ML to the Spear's
	GX1DcvUtil::connectSpearGroupToCalBus(adc_IPinML, /*connect*/true);
	// Wait for all segments to complete
	hwc.usDelay().wait();

	// 7) No SPEAR's
	// 8) Wait for relay (FET) closures and R*C settling time
	MicroSecDelay::wait(50000); // 50mSec settling time for 1V power supply "off"

	// Switch to the 2K resistor for the actual measurement:
	GX1DcvUtil::connectResistorToCalBus(
		adc_IPinML,
		ResistorHighConnect::CAL_RESISTOR_2K_OHM_SENSE_ONLY |
		ResistorHighConnect::CAL_RESISTOR_SENSE_OPEN,
		ResistorLowForce::GND_RLY,
		ResistorLowSense::OPEN_RLY | AdcLowSense::LOCAL_GND | CrmPower::CRM_0V | CrmPower::CRM_CH0_CONNECT);

	// Wait for FET closures
	MicroSecDelay::wait(1000);

	//-------------------------------------
	int testID = 2000;
	// Lookup the expected value and limits (from the XML file)
	// Default values:
	double expect_value = 0.0;
	double loLim = -0.125;
	double hiLim =  0.125;
	bool foundLimit = DiagSupportLib::GetTaskLimits("GND",
		/* outputs  */ expect_value, loLim, hiLim,
		/* defaults */ expect_value, loLim, hiLim);

	if (!foundLimit) {
		testID = 1900;
#ifdef DEBUG_BUILD
		std::cout
			<< "Error in Spearlet_AdcTest: Could not find limit "
			<< '"' << "GND" << '"' << " in XML file." << std::endl;
#endif /* DEBUG_BUILD */
	}

	//-------------------------------------
	// 9) Measure all ADC voltages, datalog against first + second pin, expect 0.0V
	//    TODO: as implemented, they may not actually be even and odd.
	FloatS1D results;

	GX1DcvUtil::applyPmuCorrection(iPins, false);

	GX1DcvUtil::readADCVoltageMeasure(
		/* pins         */ adc_IPinML,
		/* numSamples   */ ADC_SAMPLE_COUNT,
		/* &FloatS1D    */ results,
		/* sim_value    */ expect_value);

	testPassed &= DCV::UnisonDlog::DLog(
		/* testID   */ testID,
		/* slot     */ adc_IPinML,
		/* FloatS1D */ results,
		/* expected */ expect_value,
		/* loLimit  */ loLim,
		/* hiLimit  */ hiLim,
		/* scaling  */ DCV::DLOG_SCALE_NONE,
		/* baseUnit */ DCV::DLOG_UNIT_VOLT,
		/* comment  */ "GND");

	//--------------------------------------

	// 10) Using "break before make" to avoid shorting 2.5V to ground:
	//   10a) Disconnect the cal resistor common end using C33_CALR_CMV (+2.5 Vref)
	//   10b) Re-Connect the cal resistor common end to C33_CALR_GND

	GX1DcvUtil::connectResistorToCalBus(
		adc_IPinML,
		ResistorHighConnect::CAL_RESISTOR_33_OHM_SENSE_ONLY |
		ResistorHighConnect::CAL_RESISTOR_SENSE_CLOSE,
		ResistorLowForce::VREF_RLY,
		ResistorLowSense::OPEN_RLY | AdcLowSense::LOCAL_GND | CrmPower::CRM_1V | CrmPower::CRM_CH0_DISC);

    SetDrvState(iPins, 1);

	MicroSecDelay::wait(50000); // 50mSec settling time for 1V power supply "on"

	//--------------------------------------
	// Default value and limits:
	expect_value = 2.5;
	loLim = expect_value * 0.95;
	hiLim = expect_value * 1.05;

	// Now lookup the expected value and limits (from the XML file)
	foundLimit = DiagSupportLib::GetTaskLimits("Vref",
		/* outputs  */ expect_value, loLim, hiLim,
		/* defaults */ expect_value, loLim, hiLim);

	testID = 1000;
	if (!foundLimit) {
		testID = 900;
#ifdef DEBUG_BUILD
		std::cout
			<< "Error in Spearlet_AdcTest: Could not find limit "
			<< '"' << "Vref" << '"' << " in XML file." << std::endl;
#endif /* DEBUG_BUILD */
	}

	// 12) Measure and datalog the ADC voltage
	//    Channel 0: expect 2.5V +- THCTL ground offset
	//    All others: expect 1.0V +- THCTL ground offset

	int idx(0);
	GX1DcvUtil::readADCVoltageMeasure(
		/* pins         */ adc_IPinML,
		/* numSamples   */ ADC_SAMPLE_COUNT,
		/* &FloatS1D    */ results,
		/* sim_value    */ expect_value);

	idx = 0;
	const char *comment = "VRef";
	for (utl_IPinMLIter pinIter(adc_IPinML.Begin()); !pinIter.End(); ++pinIter, ++idx)
	{
		int chan = (*pinIter).GetBoardChannel();

		if (chan >= 64) continue;		// Spearlet has 64 channels only. 

		// In each group of 8 channels, test channels 0 and 1 only (i.e. 0,1,8,9,16,17, etc)
		if ((chan % 8) >> 1) {
			continue; // Skip all other channels
		}
		int slot = (*pinIter).GetBoardSlot();
		testPassed &= DCV::GenericDlog::DLog(
			/* testID   */ testID,
			/* slot     */ slot,
			/* chan     */ chan,
			/* double   */ results[idx],
			/* expected */ expect_value,
			/* loLimit  */ loLim,
			/* hiLimit  */ hiLim,
			/* scaling  */ DCV::DLOG_SCALE_NONE,
			/* baseUnit */ DCV::DLOG_UNIT_VOLT,
			/* comment  */ comment);

		// Change the limits for all channels other than 0
		testID = 1500;
		expect_value = 1.33;
		if (Core::TesterBusIf::isSimMode()) {
			results = expect_value;
		}
		loLim = expect_value * 0.95;
		hiLim = expect_value * 1.05;
		comment = "1V pullup";
	}
	//--------------------------------------

	// 10) Using "break before make" to avoid shorting 2.5V to ground:
	//   10a) Disconnect the cal resistor common end using C33_CALR_CMV (+2.5 Vref)
	//   10b) Re-Connect the cal resistor common end to C33_CALR_GND

	GX1DcvUtil::connectResistorToCalBus(
		adc_IPinML,
		ResistorHighConnect::CAL_RESISTOR_2K_OHM_SENSE_ONLY,
		ResistorLowForce::GND_RLY,
		ResistorLowSense::OPEN_RLY | AdcLowSense::LOCAL_GND | CrmPower::CRM_0V);

	// Wait for relay (FET) closures and partial R*C discharge of 1V supply
	MicroSecDelay::wait(10000);

	// Lower the resistance to discharge the 1V filter capacitors quickly
	// Using 3 resistors in parallel: 500, 125, 33.3
	unsigned int lowResistance =
		ResistorHighConnect::CAL_RESISTOR_500_OHM |
		LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12    |
		LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 closed
		LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11    |
		LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 closed

	GX1DcvUtil::connectResistorToCalBus(
		adc_IPinML,
		lowResistance,
		ResistorLowForce::GND_RLY,
		ResistorLowSense::OPEN_RLY | AdcLowSense::LOCAL_GND | CrmPower::CRM_0V);

    SetDrvState(iPins, -1);

	// Wait for R*C discharge of 1V supply
	MicroSecDelay::wait(250000); // 250 mSec

	// 13) Disconnect everything:
	//   13a) Disconnect all Spear CAL_{MH,ML}_INT from the CAL_{MH,ML}
	//   13b) Disconnect all Spear CAL_{MH,ML}_INT from the ADC_{MH,ML}_INT{0,1}
	// GX1DcvUtil::connectPeCalBusSenseToAdc(adc_IPinML, /*connect*/false);

	//   13c) Disconnect all per-segment calbuses DCCAL_{MH,ML}_{A,B,C}
	GX1DcvUtil::connectSpearGroupToCalBus(adc_IPinML, /*connect*/false);

	//   13d) Select the default cal resistor using C33_CALR_MUX_SEL_A{0,1,2}
	//   13e) Disable the cal resistor MUX using C33_CALR_ENS_N

	GX1DcvUtil::connectResistorToCalBus(
		adc_IPinML,
		ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
		ResistorLowForce::OPEN_RLY,
		ResistorLowSense::OPEN_RLY | AdcLowSense::OPEN_RLY | CrmPower::CRM_OFF);

	// Disconnect all the instruments from the cal bus
	UTL_SYSTEM::DisconnectAll();

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end Spearlet_AdcTest::Execute()
