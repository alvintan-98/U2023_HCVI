//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Adel Sawaya
// Module: GX1_Manual_DriveAlign_Vfy.cpp
// Created: May 15, 2014
// Description:
//		Class definition for manual verification of Drive Alignment using a scope.
//		This is used for debug purposes only. 
//		It is in engineering mode.
// History:
//		2014/05/15  Created
//		2014/06/10  Revised, Sam Kirk
//		2014/06/17  Sam Kirk - Renamed from "GX1_UserPat" to allow for the Compare Alignment counterpart
//		2014/06/25			 - Added automatic sequencer mode for easy scope probing
//
//////////////////////////////////////////////////////////////////////////////////////

#include "GX1_Manual_DriveAlign_Vfy.h"				// class definition.
#include <iostream>
#include <string>

// These header files include various API's useful for diagnostics.

#include "core/testerbus/manager/TesterBusIf.h"		// for TesterBusIf
#include "GX1_TCal_TestID_Registry.h"				// for GX1_TCal_Registry  

#include "DCVDatalog/genericDlog.h"					// for GenericDlog::
#include "UDSDiagSupport.h"        				    // for DiagSupportLib::GetTaskParameter
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "libdiags/DcvUtils/DcvUtils.h"				// RegWrite(), RegRead(), RegWriteVector()
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "instruments/gx1/t_cal/GX1_TCal_Support.h"	// for GX1_LoadTimingCal
#include "dev/UTLPropertyManager.h"                             // for UTL_PROPERTY_MANAGER
#include "digital/diag/DIGITAL.h"  // for  UTL_DIGITALDIAG::instance()->SetMoonPeriod
#include "dcvFindLib.h"

using namespace LTXC;
using namespace std;
using namespace DCV;
using namespace DCV::GX1;					// for private support functions
using namespace DCVAPI;						// for PinGroupFilter
using namespace PHX_GX1;					// general Phoenix registers
using LTXC::Cosmos::MicroSecDelay;
using namespace Core;
using namespace UTL;

#define TEST_ID 10000

#define SCOPE_REF_CHECK 0		// Used once to check the reference level on the scope.

namespace {

	int status;

	// User parameters
	int Verbose;
	bool AutoSequencer;
	int ChannelSelect;
	bool HighSpeedMode;
	int DriveMode;
	double Frequency;
	double Vil;
	double Vih;
	double Vtt;
	double Voh_and_Vol;

	enum CHAN_SELECT { EvenChans=0, OddChans, AllChans, nChanSelects };
	enum POWER_MODE  { HS=0, HV, nPowerModes};
	enum DRV_MODE    { NL=0, CK, DLvtt, DHvtt, nDrvModes }; // Normal, Clock Mode, DL/vtt, DH/vtt 
		// Note - This is for Drive Alignment *Verify* different from DRV_MODE in Drive Alignment *Cal*
		// in that calibration doesn't made a different between DLvtt and DHvtt.
		// There is just VT in calibration.

	// Internal control parameters
	int theChannels;	// CHAN_SELECT 
	int thePowerMode;	// POWER_MODE
	int theDriveMode;	// DRV_MDOE
	double theFrequency; 
	double theVil;
	double theVih;
	double theVoh;
	double theVtt;
	double theVoh_and_Vol;

	PinML pins;

	std::ostringstream dLogOMsg;
	std::ostringstream dLogOMsgFake;
	std::string thePattern;

	Core::HWContext	HWC;

	void SetLevels (bool realValues){
		// If fake values and not Vtt, return. 
		if (realValues == false) {
			switch (theDriveMode) {
				case(DLvtt): 
				case(DHvtt):
					break;
				default:
					return;
			}
		}
		theVih = Vih;
		theVil = Vil;
		theVtt = Vtt;
		theVoh_and_Vol = Voh_and_Vol;

		if (realValues) {
			// Real values: Switch levels for DLvtt and DHvtt cases.
			switch (theDriveMode) {
				case(DLvtt): 
					theVih = Vtt;
				//	theVil = Vil;
					theVtt = Vih;
					break;
				case(DHvtt):
				//	theVih = Vih;
					theVil = Vtt;
					theVtt = Vil;
					break;
			}
			dLogOMsg << ", Vih= " << theVih << ", Vil= " << theVil 
				<< ", Vtt= " << theVtt 
				<< ", Voh=Vol= "  << theVoh_and_Vol; 
		} else {  // 
			// Fake values: no need to switch levels.
			// But we must scale 2x and perhaps also offset by -0.5V
			switch (theDriveMode) {
					case(DLvtt): 
					case(DHvtt):
						GX1_TCal_Calculate_HyperVttLevels(
							Vih, Vil, Vtt, Voh_and_Vol,
							theVih, theVil, theVtt, theVoh_and_Vol);
						break;
			}
			dLogOMsgFake << ", Vih= " << theVih << ", Vil= " << theVil 
				<< ", Vtt= " << theVtt 
				<< ", Voh=Vol= "  << theVoh_and_Vol;
			if (Verbose != 0) {
				std::cout << "Hyper-adjusted Vtt levels for TCal App: " << dLogOMsgFake.str() << std::endl;
			}
		}
		DIGITAL.SetVih  (pins, theVih);			// Drive high
		DIGITAL.SetVil  (pins, theVil);			// Drive low
		DIGITAL.SetVref (pins, theVtt);			// Vtt / Vref
		DIGITAL.SetVoh  (pins, theVoh_and_Vol); // Compare high
		DIGITAL.SetVol  (pins, theVoh_and_Vol); // Compare low
	}

	void SetMeasurementCase(const utl_IPinML& iPins) {
	// Figure out which pattern to run and what to annotate in the data log msg,
	// and take care of specifc measurement case setup.

		dLogOMsg.str("");  		// Reset the output stream to the data log.
		dLogOMsgFake.str("");	// Reset the output stream to the data log.
		thePattern = "Toggle";	// Reset the output stream to the data log.

		switch(theChannels) {
			case(EvenChans):
				dLogOMsg << "Even chans"; thePattern += "Evn";	
				break;
			case(OddChans):
				dLogOMsg << "Odd chans";  thePattern += "Odd";	
				break;
			case(AllChans):
				dLogOMsg << "All chans";  thePattern += "All";	
				break;
		}
		switch (thePowerMode) {
			case(HS):
				dLogOMsg << ", HS";
				break;
			case(HV):
				dLogOMsg << ", HV";
				break;
		}
		switch(theDriveMode) {
			case(NL):
				dLogOMsg << ", Normal Drive Mode"; thePattern += "NL";	
				break;
			case(CK):
				dLogOMsg << ", Clock Drive Mode"; thePattern += "CK";	
				break;
			case(DLvtt):
				dLogOMsg << ", DL/vtt IO Enable"; thePattern += "DLvtt";	
				break;
			case(DHvtt):
				dLogOMsg << ", DH/vtt IO Enable"; thePattern += "DHvtt";	
				break;
		}

		dLogOMsg << ", Pat= " << thePattern;
#if 0	// Really not needed
		if (AutoSequencer) {
			dLogOMsg << ", Auto Case Sequence";
		} else {
			dLogOMsg << ", Manual Case Select";
		}
#endif

		dLogOMsg << ", Freq= " << Frequency << " MHz";	// Global but handy to do here.
		theFrequency = Frequency * 1.0e6;		// MHz
		Core::TesterBusIf().setMasterClockFreq(theFrequency, static_cast<int64_t>(0));


		pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
		DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);

		// This is a global set up, but we do it here because "pins" is handy. 
		DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
		DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
		LTXC::Cosmos::MicroSecDelay::wait(25000); // wait 25 msec

		// NOTE: Set the Power Mode first, and *then* levels.

		// First. Power Mode

		switch (thePowerMode) {
			case(HS):
				DIGITAL.SetInstrumentMode(pins, "GX1:PWRMODE:HISPEED");
				break;
			case(HV):
				DIGITAL.SetInstrumentMode(pins, "GX1:PWRMODE:HIVOLTAGE");
				break;
		}
		using namespace LTXC::PHX_GX1::SEG1::STG;  // StgPat registers on the first segment

		switch (theDriveMode) {
			case(CK):
				// Set pin driver mode for clock mode
				DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (1 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
			break;

			case(NL): 
			case(DHvtt):
			case(DLvtt):
				// Set pin driver mode for normal mode
				DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
			break;
		}

		// Second. Levels

		SetLevels(false);	// Fake levels if Vtt.
	}

	void DoOneMeasurementCase(const utl_IPinML& iPins, int testID, int theSlot, int theChan) {
		// First, set the measurement for the current case.
		// Use "fake" levels for Vtt cases.
		SetMeasurementCase(iPins);

		// Second, apply the proper calibration.
		DCV::GX1::GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_DRV, false, false);
			// Do not use default cal values.
			// Do not set the default power mode nor the default levels.

		// Third, set the levels again use real values in the case of Vtt.
		SetLevels(true);

#if SCOPE_REF_CHECK
		dLogOMsg << " SCOPE REF CHK"; 
#else
		// Run the pattern
		GX1DiagPatternLoader::instance()->start(thePattern.c_str(), HWC, 0.0);
#endif
		// log a record of the measurement made.
		status &= GenericDlog::DLog(testID, theSlot, theChan, 0, 0, 0, 0,   // actual, expect, lower, upper
			DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, dLogOMsg.str().c_str());
		// Stop the pattern, so the next one can start cleanly.
		GX1DiagPatternLoader::instance()->stop(HWC);
	}
}

LTXC::DCVAPI::DiagStatus GX1_Manual_DriveAlign_Vfy::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(GX1_TCal_Registry);
	GenericDlog::DLogTestTitle("TVrf: Manual Drive Align Verify");

	status = true;
	Verbose = 0;

	// Pattern selection:
	// internal control variables  <->  user input parameters
	theChannels = EvenChans; 			ChannelSelect = EvenChans;
	thePowerMode = HS;					HighSpeedMode = true;
	theDriveMode = NL;					DriveMode = NL;

	AutoSequencer = true;

	// Internal user parameter defaults to safe-guard against his entry mistakes.
	Frequency = 50.0;
	Vil = 0.0;
	Vih = 3.0;
	Vtt = 1.5;
	Voh_and_Vol = 1.5;

	// Get user's input.

	DiagSupportLib::GetCharParameter("Verbose", Verbose);
	DiagSupportLib::GetCharParameter("Auto_Sequencer", AutoSequencer);

	// If auto sequencing, these are overridden (repeatedly)
	// So let's translate them into the internal control variables.
	DiagSupportLib::GetCharParameter("Channel_Select", ChannelSelect);
		theChannels = (CHAN_SELECT) ChannelSelect;
	DiagSupportLib::GetCharParameter("High_Speed_Mode", HighSpeedMode);
		if (HighSpeedMode == true) {
			thePowerMode = HS;
		} else {
			thePowerMode = HV;
		}
	DiagSupportLib::GetCharParameter("Drive_Mode", DriveMode);
		theDriveMode = (DRV_MODE) DriveMode;
	
	DiagSupportLib::GetCharParameter("Frequency", Frequency);

	// If auto sequencing, VIL, VIH and VTT are changed in the Vtt measurements cases.
	DiagSupportLib::GetCharParameter("Vil", Vil);
	DiagSupportLib::GetCharParameter("Vih", Vih);
	DiagSupportLib::GetCharParameter("Vtt", Vtt);

	DiagSupportLib::GetCharParameter("Voh_and_Vol", Voh_and_Vol);

	// Do input parameter checking. TODO

	// Disable constraint checking.
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false);

	// Global Setup - Load the pattern file and get it parsed.
	const Core::Resource RSRC(iPins.GetFilteredTesterBusResource());
		// Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(HWC, RSRC);
		// And set them into the HWC. Note:  This is not a stack.
	// Stop any pattern that may be running.
	GX1DiagPatternLoader::instance()->stop(HWC);
	MicroSecDelay::wait(1000000);

	// Now load the file of patterns.
	std::string tempFilePath = GetPatternFilePath("gx1","GX1_TCal_Manual_DriveAlign_Vfy.xml");
	GX1DiagPatternLoader::instance()->load(tempFilePath.c_str(), HWC);
		// TODO this path should be a function of $CUSTOMER_DIR. See Lew's email of 10/21.  There are methods for this.
		// A discussion a with Lew and Ben W using the 3pdi as a model.  Should the patterns
		// be in a sibling dir of the DCV tasks?
		// When putting together the correct path, this should be done as an std::string !
	MicroSecDelay::wait(1000000);
// DCV::GenericDlog::DLogPassMessage(0, 0, 0, "immediately after pattern load.  Dump the pattern memory to check it now.", "");
  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
  UTL_DIGITALDIAG::instance()->SetMoonPeriod(pins_Ml, 1.0e-6); // set moon period to 1 uSec and issue an Msync.

	// By-pass the DDSCLK on this slot using master clock from the main street test head controller.
	using namespace LTXC::PHX_GX1::SEG1::STG;  // StgPat registers on the first segment
	DcvUtils::RegWrite(iPins, DDSCSR, DDSCSR_EN_WE | ( 0 << DDSCSR_EN_OFFSET ), 0);

	PinGroupFilter filtGrpBySlot(iPins, 1);  // <==1; filtGrpBy Slot==>
		//	A filter (map) of the pins by slot == slotFilter
	SlotIPinMLMap  slotPinGrpBySlot(filtGrpBySlot.SlotPinMLGroupMap()); 
		// <==FiltGrpBySlot; slotPinGrpBySlot==>
		// Map the attributes for all those pins  == attrOfPinsBySlot

		// The test IDs will be unique but that of the manual test won't correspond to the automatic test.
		// In particular:
		// 	- The test ID will be 1,..,16 for auto sequencer mode,
		// 	- and will always be zero for manual mode.
	if (AutoSequencer) { // Do the automatic measurements for all each pins.
		for (SlotIPinMLMap::iterator slotItr = slotPinGrpBySlot.begin(); slotItr!= slotPinGrpBySlot.end(); slotItr++ ) {
			int theSlot = (*slotItr).first;  // Get the slot number of the iPin.
			utl_IPinML ThisSlotPinMl =((*slotItr).second);		// List of all the pins in that slot.
			int testID(0);
			for (utl_IPinMLIter pinIter (ThisSlotPinMl.Begin()); !pinIter.End(); ++pinIter) {
				int theChan = (*pinIter).GetBoardChannel(); // Get the chan number for logging.
				for (theChannels = EvenChans; theChannels <= OddChans; ++theChannels) {
					if (theChannels == OddChans) {
						// In the case of odd channels, the next higher channel is driving.
						++pinIter; ++theChan;
					}
					for (thePowerMode = HS; thePowerMode < nPowerModes; ++thePowerMode) {
						for (theDriveMode = NL; theDriveMode < nDrvModes; ++theDriveMode) {
							Vil = 0.0; Vih = 3.0; Vtt = 1.5; Voh_and_Vol = 1.5;
							//	This will be 8 measurement cases per pin!
							DoOneMeasurementCase(iPins, ++testID, theSlot, theChan);
							Vil = 0.0; Vih = 1.5; Vtt = 0.75; Voh_and_Vol = 0.75;
							//	This will be another 8 measurement cases per pin!
							DoOneMeasurementCase(iPins, ++testID, theSlot, theChan);
						}
					}
					testID += TEST_ID;
				}
			std::cout << "Move the probe!!!" << std::endl;
			}
		}
	} else {			 // Do only the single measurement case given by the user's parameters for each slots
		for (SlotIPinMLMap::iterator slotItr = slotPinGrpBySlot.begin(); slotItr!= slotPinGrpBySlot.end(); slotItr++ ) {
			int theSlot = (*slotItr).first;  // Get the slot number of the iPin.
			// For each slot/board do the measurement case for the user's selected case.
			//		There will be one measurement case for each slot.
			DoOneMeasurementCase(iPins, 0, theSlot, 0);
		}
	}

	// Return DDSCLK to its normal state.
	DcvUtils::RegWrite(iPins, DDSCSR, DDSCSR_EN_WE | ( 1 << DDSCSR_EN_OFFSET ), 0);

	// Return pin driver mode to normal.
	DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (1 << TG_MODE_DRV_CLKMODE_OFFSET), 0);

	// Stop the pattern.
	GX1DiagPatternLoader::instance()->stop(HWC);
	// Unload the pattern.
	GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
  
	// Enable constraint checking
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);

	return  DCVAPI::DIAGSTATUS_PASS ;
}

void GX1_Manual_DriveAlign_Vfy::TaskCleanup(const utl_IPinML& iPins){
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true); // Restore Property Validation
}
