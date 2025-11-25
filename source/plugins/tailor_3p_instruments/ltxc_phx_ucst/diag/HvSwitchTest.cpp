
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     HvSwitchTest.cpp
/// \brief    Test for UCST High-Voltage switches.
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cstdlib>
#include "dev/PinSupport.h"
#include "HvSwitchTest.h"
#include "UnisonDriver.h"
#include "PHX_UCST.h"                  // XDB bit charts
#include "include/Ucst.h"             // adrivers
#include "dev/DcvApiPmu.h"

#include "testerbus/manager/TesterBusIf.h"
#include "tailor/config/infrastructure/TailorHwInterface.h"

// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "UcstDiagUtil.h"
#include "testerbus/resource/SlotRsrcIter.h"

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

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/


HvSwitchTest::HvSwitchTest()
{
}

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void HvSwitchTest::InitParams(const utl_IPinML&)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void HvSwitchTest::TaskSetup(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
}

//
// Diag Utility Functions
//



// Enable (or disable) diagnostic mode for the ST and HT switches on the UCST.
// Args:
//   ucstIpins - UCST board(s) to enable / disable
//   enable    - true == enable, false == disable
void HvSwitchTest::enableDiagMode(const utl_IPinML& ucstIpins, bool enable)
{
	using namespace LTXC::PHX_UCST::SEG1::UCST_B;

	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
	unsigned const seg1 = 1;

	enable = !!enable;  // ensure enable == 1 or 0 only;
	Core::Resource rsrc(ucstIpins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
	{
		int slot    = sItr.getSlotId();
		Core::Instrument *instr = UcstDiagUtil::getInstrumentForSlot(slot);
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
		// Disable diag mode using EVNT_CSR register bits 8:9
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(regBus);
		unsigned data = (enable << EVNT_CSR_FRC_EC_OFFSET) | (EVNT_CSR_FRC_EC_WE);
		reg.write(EVNT_CSR, data);
	}
}


// Enable (or disable) diagnostic mode for the ST & HV switches on the UCST.
// A single utility function is provided to control both switches, to avoid
// illegal states, and to simplify the source code.
// Args:
//   ucstRsrc - UCST single pin to test
//   gxRsrc   - GX1 single pin (switch pair) to test
//   state    - true == diag mode, false == normal (apps) mode.
//              Diag mode == both switches closed, apps mode == HV open, ST
//              closed. 
void HvSwitchTest::SetSTHVSwitch(Core::Resource const & ucstRsrc,
	Core::Resource const & gxRsrc, bool hv_state, bool lv_state)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

  // Procedure for access to an individual Stinger channel resource on the
	// UCST.
	//
	// Set the desired data and WE bits in the FRC_ST-CTRL register.  CH0 to 9
	// correspond to UCST-C FPGAs 0 to 9, which in turn control GX1 slots 0 to 9
	// (i.e. the first 10 GX1 boards in the crate).
	//
	// Set the HV_MODE bit in the desired UCST-C FPGA, for the desired channel.
	//

	// Map GX1 pin to the proper UCST-channel FPGA (1 of 10).
	// GX1 slots for UCST are (per IMA):  2,5,6,9,10,13,14,17
	// but slot selection is scrambled:  see config/UcstCommon.h
	int gx1Slot = gxRsrc.getSlotId();
	int gx1Chan = gxRsrc.getInstrRelativeId();
	// Given a GX1 tester slot, determine the bit field offset to set in the
	// FRC_ST_CTRL register.  0 <= offset <= 9 (per the UCST-C func spec).
	int gx1SlotOffset = UcstDiagUtil::gx1SlotToUcstBitfield()[gx1Slot];

	// ST is closed for both diag and normal mode.  HV is closed only for diag
	// mode.
	unsigned STstate = 1;        // 0 == ST switch closed.
	unsigned HVstate = 0;  

	if (lv_state) STstate = 0;
	if (hv_state) HVstate = 1;

	// If there are 2 or more selected pins in the same slot, it's okay to
	// set the same bit twice.
	unsigned data = (STstate << gx1SlotOffset) |
		((PHX_UCST::SEG1::UCST_B::FRC_ST_CTRL_CH0_WE << gx1SlotOffset));
	reg.setResource(ucstRsrc);
	reg.write(PHX_UCST::SEG1::UCST_B::FRC_ST_CTRL, data);
	data = (HVstate << gx1SlotOffset) |
		((PHX_UCST::SEG1::UCST_B::FRC_HV_CTRL_CH0_WE << gx1SlotOffset));
	reg.write(PHX_UCST::SEG1::UCST_B::FRC_HV_CTRL, data);

	// Switch controls for each IMA must be handled using the proper UCST
	// board (one UCST per IMA).  Get UCST Instrument object.
	int ucstSlot    = ucstRsrc.getSlotId();
	Core::Instrument *instr = UcstDiagUtil::getInstrumentForSlot(ucstSlot);

	// Compose bus name as string, and set active register bus.  For example,
	// "UCST_C0BusA".
	char AB = 'A';
	if (gx1Chan > 95)
		AB = 'B';
	ostringstream busName;
	busName << "UCST_C" << gx1SlotOffset << "Bus" << AB ;
	reg.setRegisterBus(instr->getRegisterBusByName(busName.str()));

	// Select the proper instance of HV_MODE_* register based on GX1 channel.
	unsigned regAddr = UcstDiagUtil::selectHvReg(gx1Chan);
	// A '1' in the DATA field of HV_MODE_n puts the selected channel in listen
	// mode (i.e.  listens to FRC_ST_CTRL and FRC_HV_CTRL).  A '0' in the DATA
	// field returns that channel to the "normal" Stinger switch configuration.
	// This is true when the UCST_B is in diag mode.
	data = (HVstate << PHX_UCST::SPIBUS::UCST_C::HV_MODE_1_DATA_OFFSET)    << (gx1Chan % 8)  |
				((1     << PHX_UCST::SPIBUS::UCST_C::HV_MODE_1_DATA_WE_OFFSET) << (gx1Chan % 8)) ;
	reg.write(regAddr, data);

	// Queue the required settling delay (wait once per slot).  This delay
	// includes switch settling time, plus the serialization delay for the SPI
	// bus.
	// TODO:  Ask hardware engr to determine the correct value to use here.
	hwc.usDelay() |= reg.getTag(600).get();

	hwc.usDelay().wait(); // Wait for all queued delays.
}

//
// End of Diag Utility Functions
//

namespace {

// Connect or disconnect the backplane cal bus relays on the Tuxedo.  The cal
// bus goes straight through from there to the Clipon pogo pins.
// Note:  this function changes the current register bus; the caller may need
// to restore it.
// Args:
//   slot      - slot # of UCST board (18 or 50)
//   sourceNum - which of the 4 HV sources to test
//   enable    - true == connect, false == disconnect
void connectCalBustoBackplane(int slot, int sourceNum, bool enable)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
	unsigned const seg0 = 0;
	unsigned const seg1 = 1;
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Instrument *instr(UcstDiagUtil::getInstrumentForSlot(slot));    
	Tailor::TailorHwInterface *tailorHw(Tailor::TailorHwInterface::getInterface(instr));
    if (!tailorHw) return; // Not on a Tailor Instrument. Do not know how to connect to backplane.
	Core::Register &reg(hwc.getRegister());

	// Do connection to backplane.
    tailorHw->connectToCalBus(hwc, enable);

	// Now connect UCST to cal bus via the temporary rework wires.
	// Then, enable one of the four HV sources onto the UCST cal bus lines.
	{
		using namespace LTXC::PHX_UCST::SEG1::UCST_B; 
		reg.setRegisterBus((instr->getRegisterBusByIndex(seg1)));
        unsigned data = ((enable << sourceNum) << PREC_HV_ATTEN_TO_CAL_DATA_OFFSET);
		reg.write(PREC_HV_ATTEN_TO_CAL, data);
	}
}

// This delay value was determined by margin testing on 3 different UCST
// boards.
unsigned const VFORCE_DELAY = 110000;   // microseconds

// Force voltage from UCST HV source, make measurement with GX1 PPMU, and
// datalog the results.
//
// Args:
//   gxPin - a single GX1 Pin (single-site)
//   testID - unique test ID for datalogging
//   limitSet - name of limit set to look up in the XML file
//   comment  - datalog comment string
//   vmeas    - return the measured voltage to caller
//   status   - return datalog status to caller
void forceAndMeasureVoltage(double vforce,
	PinML gx1Pin, int testID, std::string limitSet, std::string comment,
	double & vmeas, bool * status)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
	PinMLIter gx1Itr = gx1Pin.Begin();
	int gx1Slot = (*gx1Itr).GetSlotNumber()[SITE_1];
	int gx1Chan = (*gx1Itr).GetSlotChannel()[SITE_1];

	// Drive the requested level  from the Tophat HV source. 
	// Scale the voltage range if the attenuator is active.
	double vexpect = vforce;
	VI.SetMeasureVRange (*gx1Itr, vexpect);
	// Wait for Vforce to settle, referenced to CPIn
	VI.StartMeasure(*gx1Itr, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM	vmeasM(0.0);
	VI.ReadMeasureAverage(*gx1Itr, vmeasM, FloatM(vexpect));
	if (VI.Wait(*gx1Itr).AnyEqual(true)) {
		DLOG::DLogFailMessage(gx1Slot, gx1Chan, 998,
			"ReadMeasureAverage timed out", __PRETTY_FUNCTION__);
	}
	vmeas = vmeasM[SITE_1];
	double expect(0.0), lowLimit(0.0), highLimit(0.0);
	DiagSupportAPI::GetTaskLimits(limitSet.c_str(), expect, lowLimit, highLimit, 0.0, 0.0, 0.0);
	// Yes, the Dlog slot is correct.  Data are logged against the GX1 slot,
	// even though this is a UCST diagnostic.
	// The expect value does not == the vforce value when the attenuator is in
	// the path.
	bool s = DLOG::DLog(testID, gx1Slot, gx1Chan,
		vmeas,
		expect,                   // expected value
		lowLimit, highLimit,      // lower & upper limits
		DLOG::DLOG_SCALE_AUTO,
		DLOG::DLOG_UNIT_VOLT,
		comment.c_str());
	if (status) {
		// Update the dlog status from the caller, only if the status pointer is
		// not null.
		(*status) &= s;
	}
}

// get an instance of the DCV generic PMU.
DCVAPI::DcvPmu *getPmu()
{
	static DcvPmu *g_pmu = 0;
	static bool first_time = true;
	if (first_time) {
		g_pmu = new DCVAPI::DcvPmu;
		first_time = false;
	}
	return g_pmu;
}

// Force voltage from UCST HV source, and measure using THCTL MV over
// the cal bus.
//
// Args:
//   gxPin     - a single GX1 Pin (single-site)
//   testID    - unique test ID for datalogging
//   sourceNum - which of the 4 HV sources to test
//   limitSet  - name of limit set to look up in the XML file
void forceAndMeasureViaTHCTL(double vforce,
	int ucstSlot, int sourceNum, int testID, std::string limitSet)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	// Slot # for pmu is used to select correct THCTL.  It can be a gx1
	getPmu()->set_measure_mode_voltage(ucstSlot, 1 /*gpmu chan*/, vforce /*range*/);

	// Wait for Vforce to settle, referenced to CPIn (the caller sets the
	// Vforce).

	double vmeas=0.0;
	if (reg.isSimMode()) {
		vmeas = vforce / 2.0;
	}
	else {
		getPmu()->measure(ucstSlot, 1, vmeas);
	}

	ostringstream comment;
	comment << "HV source " << sourceNum;
	comment << " Vforce = " << vforce << "V" << endl;
	double vexpect(0.0), lowLimit(0.0), highLimit(0.0);
	DiagSupportAPI::GetTaskLimits(limitSet.c_str(), vexpect, lowLimit, highLimit, 0.0, 0.0, 0.0);
	// Div by 2 because of precision voltage divider on UCST.
	vexpect = vforce / 2;
	// In this case, the test limits are relative to the expected value.
	bool s = DLOG::DLog(testID, ucstSlot, 0,
		vmeas,
		vexpect,
		vexpect + lowLimit, vexpect + highLimit,      // lower & upper limits
		DLOG::DLOG_SCALE_AUTO,
		DLOG::DLOG_UNIT_VOLT,
		comment.str().c_str());
}

}


// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus DacAccuracy::Execute(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
	Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
	DLOG::DLogTestTitle("DAC Accuracy Chk", 200000, 300000);

	// Generic Driver API's require a PinML object, so convert:

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Resource ucstSelectedRsrc(ucstIpins.GetFilteredTesterBusResource());
	Core::Register &reg(hwc.getRegister());

	for (utl_IPinMLIter iPinItr = ucstIpins.Begin(); !iPinItr.End(); ++iPinItr) {
		int prevUcstSlot = -1;
		bool dlogStatus = true;
		// Enable diag mode for all Tophat boards.
		//enableDiagMode(ucstIpins, true);

		// Switch controls for each IMA must be handled using the proper UCST
		// board (one UCST per IMA).
		int ucstSlot = (*iPinItr).GetBoardSlot();
		ostringstream buff;
		buff << "Slot" << ucstSlot;
		Core::Resource ucstSlotRsrc(buff.str());
		if (! ucstSelectedRsrc.hasIntersect(ucstSlotRsrc)) 
		if (prevUcstSlot != ucstSlot) {
			prevUcstSlot = ucstSlot;
		}

		double minVoltage = 6.0;
		double maxVoltage = 16.0;
		DCVAPI::DiagSupportAPI::GetTaskParameter("minVoltage", minVoltage, 6.0);
		DCVAPI::DiagSupportAPI::GetTaskParameter("maxVoltage", maxVoltage, 16.0);

		int testID = 10000;
		for (double v = minVoltage; v <= maxVoltage; v += 1.0, testID += 10) {
			UCST.SetHvLevel(v);
			hwc.usDelay().wait(reg.getTag(1 * VFORCE_DELAY).get());
			for (int sourceNum = 0; sourceNum < 4; ++sourceNum) {
				// init() sets the generic PMU to Voltage measure mode.
				// close_relay_cal_bus() will connect the VM to the cal bus.
				getPmu()->init(ucstSlot);
				getPmu()->close_relay_cal_bus(ucstSlot, 1 /*gpmu chan*/);
				// Connect backplane cal bus to Clipon.  Then Connect UCST cal bus to
				// Clipon.
				connectCalBustoBackplane(ucstSlot, sourceNum, true /*connect*/);

				forceAndMeasureViaTHCTL(v, ucstSlot, sourceNum, testID, "Test10000");
				connectCalBustoBackplane(ucstSlot, sourceNum, false /*disconnect*/);
			}   // for sourceNum
		}   // for v
		// Restore Vforce to zero.
		UCST.SetHvLevel(0.0);
		hwc.usDelay().wait(reg.getTag(VFORCE_DELAY).get());
	} // for iPinItr
		
	// Return value does not really matter:  it is not used by the DCV
	// datalogger, nor by SMC+.
	return  DCVAPI::DIAGSTATUS_PASS ;
}


// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void DacAccuracy::TaskCleanup(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML ucstUserPins = UTL_GetPinMLFromPgid(ucstIpins.GetPgid()); 
	Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();

	try {
		//enableDiagMode(ucstIpins, false);

		UCST.SetHvLevel(0.0);
	}
	catch (Cosmos::OutOfBounds &e) {
			// Do not throw exceptions during TaskCleanup, and do not datalog a fail.
			// Doing so causes inconsistencies between the dataviewer summary and
			// the SMC+ GUI summary.  Just log the message and return.
			DCVAPI::DLOG::DLogTestMessage(1, "Task Cleanup Error: %s", e.what());
			return;
	}
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus HvSwitchTest::Execute(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
	Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
	DLOG::DLogTestTitle("HV Switches Chk", 100000, 200000);

	// Generic Driver API's require a PinML object, so convert:
	// 'ucstUserPins' is the UCST pin list.
	UTL::PinML ucstUserPins = UTL_GetPinMLFromPgid(ucstIpins.GetPgid()); 

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Resource ucstSelectedRsrc(ucstIpins.GetFilteredTesterBusResource());
	Core::Register &reg(hwc.getRegister());
	PinMLIter pinIter = ucstUserPins.Begin();

	// These test points should be low-voltage (GX1 PPMU compatible voltages)
	// only.
	double const testPoints[]		= { 4.5 };
	std::string  limitSets[]	= { "Test120", "Test140", "Test160" };
	int  testIDs[]				= { 120, 140, 160};

	std::string varNumStr = ucstSelectedRsrc.getFirstResourceItem().getInstrInfo().getId().variationId();
	int varNum = std::stoi (varNumStr);
	if (varNum >=10)
	{
		limitSets[2] ="Test165";
		testIDs[2] = 165;
	}

	unsigned const NUM_TEST_POINTS	= sizeof(testPoints) / sizeof(testPoints[0]);
	unsigned const NUM_TEST_MODE	= sizeof(limitSets)	 / sizeof(limitSets[0]);

	for (int tp=0; tp < NUM_TEST_POINTS; ++tp)
	{
		double vforce = testPoints[tp];
		UCST.SetHvLevel(vforce);  // adriver
		hwc.usDelay().wait(reg.getTag(VFORCE_DELAY).get());

		// Find the GX1 pin list.  These are the "associated pins" as selected by
		// the SMC+ user.
		int assocPgid = DCVAPI::DiagSupportAPI::GetAssociatedPgid();
		UTL::PinML allGx1Pins = UTL_GetPinMLFromPgid(assocPgid);
		utl_IPinML gx1Ipins = UTL_GetInternalPinML(allGx1Pins);
		gx1Ipins.SetFilter(DCVAPI::DiagSupportAPI::GetTaskAssociatedHWAttr());
		// Get the filtered PinML.  Since this is based on a filtered utl_IPinML
		// object, its lifetime is limited to the enclosing scope / code block.
		allGx1Pins = UTL_GetPinMLFromPgid(gx1Ipins.GetPgid());
		utl_IPinMLIter igxItr = gx1Ipins.Begin();
		int gx1FirstSlot = -1;
		int prevUcstSlot = -1;
		// This is the GX1 pin loop.
		for (PinMLIter gxItr = allGx1Pins.Begin(); !gxItr.End(); ++gxItr, ++igxItr)
		{
			bool dlogStatus = true;
			int gx1Slot = (*igxItr).GetBoardSlot();
			int gx1Chan = (*igxItr).GetBoardChannel();

			// Enable diag mode for all Tophat boards.
			enableDiagMode(ucstIpins, true);

			int gx1Cage = -1;
			xlator.systemSlot2physicalCageSlot(gx1Slot, gx1Cage);
			// Switch controls for each IMA must be handled using the proper UCST
			// board (one UCST per IMA).
			int ucstSlot = UcstDiagUtil::ucstCageMap()[gx1Cage];
			ostringstream buff;
			buff << "Slot" << ucstSlot;
			Core::Resource ucstSlotRsrc(buff.str());
			if (! ucstSelectedRsrc.hasIntersect(ucstSlotRsrc)) {
				// GX1 pins can be in both cages / crates
				// If this UCST slot was not selected by the SMC+ user, skip it.
				continue;
			}
			Core::Resource gxRsrc((*igxItr).GetTesterBusResourceItem());
			Core::Resource gxIma0("IMA0_UCST_GX");
			Core::Resource gxIma1("IMA1_UCST_GX");
			switch (gx1Cage) {
				case 0:
					gxRsrc &= gxIma0;
					break;
				case 1:
					gxRsrc &= gxIma1;
					break;
			};
			if (gxRsrc.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
				// If the current GX1 pin is not one of the UCST-supported pins, skip
				// it.
				continue;
			}
			if (prevUcstSlot != ucstSlot) {
				gx1FirstSlot = -1;
				prevUcstSlot = ucstSlot;
			}
			if (gx1FirstSlot < 0)
				gx1FirstSlot = gx1Slot;

			// GX1 PPMU setup.  Doing this 1 pin at a time is inefficient, but we want
			// to set only UCST-related pins, not all GX1 pins.
			// VI_MODE_VM connects the PPMU in high-Z mode for a voltage measurement.
			VI.Connect(*gxItr, VI_TO_DUT, VI_MODE_LOCAL);
			VI.InitializeMeasure(*gxItr);
			VI.SetTimeout(FloatS(0.1));
			VI.SetMeasureIRange(*gxItr, 2.0e-3);
			VI.SetClampsI(*gxItr, 13.5e-3);
			VI.SetClampsV(*gxItr, 5.6, -1.6);
			VI.SetMeasureSamples(*gxItr, 10 /*# samples*/);
			VI.SetMeasureMethod(MEASURE_SERIAL);

			VI.ForceI(*gxItr, -1.0e-3);
			VI.Gate(*gxItr, VI_GATE_ON);

			// Convert a single GX1 utl_IPinML to a testerBus resource item.
			int channel = ((*igxItr).GetBoardChannel());
			Core::Resource gxRsrcItem(igxItr->GetTesterBusResourceItem());

			// mode = 3 : Close HV; close LV
			// mode = 2 : Close HV; open  LV
			// mode = 1 : Open  HV; close LV
			for (int mode = NUM_TEST_MODE; mode > 0; mode--)
			{
				std::string limitName = limitSets[mode - 1];
				double testID = testIDs[mode - 1];

				bool hv_s = false;
				bool lv_s = false;

				if (mode & 0x02) hv_s = true;
				if (mode & 0x01) lv_s =	true;

				SetSTHVSwitch(ucstSlotRsrc, gxRsrcItem, hv_s, lv_s);

				// Drive test voltage from the UCST HV source.  Measure current with GX1 PPMU and
				// dlog as "nnn V PPMUMV" value.
				// value of 0V and 4.5V from the UCST-HV source.
				double vmeas;
				ostringstream comment;
				switch (mode)
				{
					case 1:	comment << vforce << "V PPMUMV, HV open; LV close";
							break;
					case 2:	comment << vforce << "V PPMUMV, HV close; LV open";
							break;
					default:
					case 3:	comment << vforce << "V PPMUMV, HV close; LV close";
							break;
				}
				forceAndMeasureVoltage(vforce, *gxItr, testID, limitName, 
				comment.str().c_str(), vmeas, &dlogStatus);
				// Dlog a pass or fail for the UCST slot, so the diag summary (in the
				// dataviewer as well as SMC+) will show that the UCST was tested.
				// Failures for individual channels, if any, will be logged against the
				// appropriate GX1 slot, in the call to forceAndMeasureVoltage().
				if (dlogStatus) {
					DLOG::DLogPassMessage(ucstSlot, 0 /*chan*/, 0 /*testID*/, "", "");
				}
				else {
					DLOG::DLogFailMessage(ucstSlot, 0 /*chan*/, 0 /*testID*/, "", "");
				}
			}

			VI.ForceI(*gxItr, 0.0);
			VI.Gate(*gxItr, VI_GATE_OFF_LOZ);

			// Run the voltage accuracy test on channel 0 only, to reduce execution
			// time.

			// Return the switches to the correct state for normal operation.
			SetSTHVSwitch(ucstSlotRsrc, gxRsrcItem, false, true);
			VI.Disconnect(*gxItr);
		}  // for gxItr
		UCST.SetHvLevel(0.0);
		hwc.usDelay().wait(reg.getTag(VFORCE_DELAY).get());
	} // for tp
		
	// Return value does not really matter:  it is not used by the DCV
	// datalogger, nor by SMC+.
	return  DCVAPI::DIAGSTATUS_PASS ;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void HvSwitchTest::TaskCleanup(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML ucstUserPins = UTL_GetPinMLFromPgid(ucstIpins.GetPgid()); 
	int assocPgid = LTXC::DCVAPI::DiagSupportAPI::GetAssociatedPgid();
	UTL::PinML allGx1Pins = UTL_GetPinMLFromPgid(assocPgid);
	Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();

	try {
		enableDiagMode(ucstIpins, false);

		const utl_IPinML &gx1Ipins = UTL_GetInternalPinML(allGx1Pins);
		utl_IPinMLIter igxItr = gx1Ipins.Begin();
		for (PinMLIter gxItr = allGx1Pins.Begin(); !gxItr.End(); ++gxItr, ++igxItr) {
			int gx1Slot = (*igxItr).GetBoardSlot();
			int gx1Chan = (*igxItr).GetBoardChannel();
			int gx1Cage = -1;
			xlator.systemSlot2physicalCageSlot(gx1Slot, gx1Cage);
			// Switch controls for each IMA must be handled using the proper UCST
			// board (one UCST per IMA).
			int ucstSlot = UcstDiagUtil::ucstCageMap()[gx1Cage];
			ostringstream buff;
			buff << "Slot" << ucstSlot;
			Core::Resource ucstSlotRsrc(buff.str());
			Core::Resource ucstSelectedRsrc(ucstIpins.GetFilteredTesterBusResource());
			if (! ucstSelectedRsrc.hasIntersect(ucstSlotRsrc)) {
				// GX1 pins can be in both cages / crates
				// If this UCST slot was not selected by the SMC+ user, skip it.
				continue;
			}
			Core::Resource gxRsrc((*igxItr).GetTesterBusResourceItem());
			Core::Resource gxIma0("IMA0_UCST_GX");
			Core::Resource gxIma1("IMA1_UCST_GX");
			switch (gx1Cage) {
				case 0:
					gxRsrc &= gxIma0;
					break;
				case 1:
					gxRsrc &= gxIma1;
					break;
			};
			if (gxRsrc.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
				// If the current GX1 pin is not one of the UCST-supported pins, skip
				// it.
				continue;
			}
			VI.Disconnect(*gxItr);

		}  // for gxItr

		UcstDiagUtil::resetUcstChannels(ucstIpins);  // this resets the switches
		UCST.SetHvLevel(0.0);
	}
	catch (Cosmos::OutOfBounds &e) {
			// Do not throw exceptions during TaskCleanup, and do not datalog a fail.
			// Doing so causes inconsistencies between the dataviewer summary and
			// the SMC+ GUI summary.  Just log the message and return.
			DCVAPI::DLOG::DLogTestMessage(1, "Task Cleanup Error: %s", e.what());
			return;
	}
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void HvSwitchTest::UpdateCharParams(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
}


