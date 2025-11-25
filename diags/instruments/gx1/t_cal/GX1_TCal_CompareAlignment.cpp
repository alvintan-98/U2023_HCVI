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
// Module : GX1_TCal_CompareAlignment.cpp
// Purpose: GX1 Timing Calibration for Compare Alignment
// History: 04/29/2013 Sam Kirk  Rev. 1.0  Created
//
// References:
// [REF1] "Stinger DCV Timing Calibration SDS", Sam Kirk, v1.1 
// \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\Design Specifications\Stinger_DCV_Timing_Cal_Sfw_Design_Spec.docm
// [REF2] TCAL_task_summary.xlsx, Jeffrey Currin, Ben Brown
// [REF3] "Stinger Gross Hardware Skew Estimates and Trace-Length Measurements", v0.3 
// \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\WorkSheets\Hardware_Skew.xlsx
// [REF4] StgPat v0.26
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_TCal_CompareAlignment.h"			// class definition (must be first #include)
#include "GX1_TCal_CompareBurstTimingSearch.h"	// for GX1_CompareSearch, a real generic search app just for Compare Alignment Cal
#include "UnisonDlog.h"							// for UnisonDlog::  the latest logging interface in /vobs/diags 
												// See also genericDlog.h for DCV::GenericDlog; complete description of its ancestor
#include "GX1_TCal_TestID_Registry.h"			// for GX1_TCal_Registry
#include "UDSDiagSupport.h"						// for DiagSupportLib::GetTaskParameter
												// and DiagSupportLib::GetTaskLimits
#include "GX1_TCal_Support.h"					// GX1 TCal support library
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
												// for Stinger diagnostic pattern loader API
												// for Core::Resource
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"		// GX1 Cal File Handler, aka Instrument CalData Facility
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable

#include <iomanip>								// for std::setfill(); Note: no ".h"
#include <string>								// for std::string
#include <iostream>								// for std::cout
#include <sstream>								// for std::stringstream
#include <math.h>								// for round() and definition of NAN; isnan

													// and for GX1_TcalFB::readCounter()
#include "digital/diag/DIGITAL.h"  // for  UTL_DIGITALDIAG::instance()->SetMoonPeriod
#include "../common/GX1_DiagUtil.h"  //for GX1DcvUtil
#include "dcvFindLib.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using LTXC::Cosmos::MicroSecDelay;

using namespace LTXC;
using namespace DCV;		// for DLOG
using namespace DCV::GX1;	// for private support functions such as the generic search app
using namespace DCVAPI;		// for PinGroupFilter

using namespace UTL;
using namespace Core;		// for WaitForTaggedDelay and CheckForTaggedTO in GX1_TCal_Support.h 
using namespace PHX_GX1;

#define CMP_ALIGN_DEBUG_PART_0		0	// ==1 ==> additional debugging messages are produced.

//------------------------------------------------------------------------
// private namespace support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables 

	bool CMP_ALIGN_DEBUG(true);	// Enables verbose mode
	int CMP_ALIGN_VERBOSE(1);	// Which cases to skip (as in Drive Alignment)? TODO

	std::string errMsg;
	char dlogMsg[256];

	Core::HWContext	HWC;

	// Calibration conditions and cases

	enum CMP_MODE { NL=0, nCmpModes };  // NL = "Normal" is the only mode (unlike Drive Alignment)

	UTL::FloatM VIH[nCmpModes];	// Hi Voltage; Low Voltage (VIL) is *always* 0.0.
	UTL::FloatM VTT[nCmpModes]; // Vtt on the channel
	UTL::FloatM CPL[nCmpModes]; // Channel compare voltage low
	UTL::FloatM CPH[nCmpModes]; // Channel compare voltage hi
		// 1st dim - edge mode

	enum CAL_EDGE_TYPE { EH=0,EL,  EH2,EL2,  nEdgeTypes };
		// Note:  There are many cal cases than there are actual cal registers for compare  de-skew.

	enum POLARITY {RISE = 0, FALL, nPolarities};
		// The polarities of the edge: rising and fallling

	// CalPattern -  associates the correct pattern for given edge type and slice
	std::string CalPattern[nEdgeTypes];
		// The prefix of the names for the pattern in the .xml file
		// The slice number is added to this to get the full name of the pattern sequence that's
		// burst during searching.

	const int nCalCases( 4 );
	//  CalCase - enumerates the order in which all calibration cases are to be done. 
	//		Allows direct association with the pattern that needs to be run: CalPattern.
	//		all calibration points for the same case are listed consecutively
	int CalCase[nCalCases] [4] = {
		// Edge Type, (Drive Mode)
		{ EH,     CMP_MODE::NL, RISE },
		{ EL,     CMP_MODE::NL, FALL },

		{ EH2,    CMP_MODE::NL, RISE},
		{ EL2,    CMP_MODE::NL, FALL }
	};
			
	// *The* Properties of Current Cal Case
	CAL_EDGE_TYPE theEdgeType;
	POLARITY      theEdgePolarity;
	CMP_MODE      theCmpMode(CMP_MODE::NL);

	// Only need a scalars here:
	UTL::FloatM   theVIH;	// the current VIH level
	UTL::FloatM   theVTT;	// the current Vtt level
	UTL::FloatM   theCPL;	// the current VOL level
	UTL::FloatM   theCPH;	// the current VOH level

	std::string  thePattern;
		// the current pattern in use by the search algorithm for the FB slice across all channels

	int nSlices( GX1_N_CHANS_PER_FBNODE );
		// constant number of slices for the GX1 FB board

	utl_IPinML	theSlice;	// aka "thePins"
		// This is an FB slice of iPins.
		// 1/16-ths of iPinML; represents the comparator on each FB which is currently calibrated

	int	theSliceIdx;
		// picks out the current slice; range: 0..15 

	FloatS1D	offsetResults;
		// raw skew search results from the generic search app expressed as a timing marker offsets

	// Some useful global variables
	int theChan(0);		// "the" channel of interest
	int theSlot(0);		// "the" slot of interest
	int nBrds(0);		// number of boards
    int nPins(0);		// the number of channels

	// These are the default values in case there's no XML file (as when running under OpTool
	// rather than SMC+). They are much looser than the XML which reflects the estimates given
	// by hardware engineering.  See REF3.
	// Normally, we run under SMC+ and there is an XML file, so these values are over-written (below).
	// Time unit is nsecs and is properly scaled by the logger which uses these values.
	double EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew;

	std::string baseMsg("CMP ALIGN CAL: ");

//                                                                     1  1  1  1  1  1
//                                       0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5
  const double cmpFudgeFactorPerPin[] ={46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //0..15
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62,     //16..31
                                        53,46,45,48,56,68,50,44,43,47,55,67,61,64,54,48,     //32..47 
                                        46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //48..63
                                        53,46,45,48,56,68,50,44,43,47,55,67,61,64,54,48,     //64..79
                                        46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //80..95
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62,     //96..111
                                        53,46,43,46,54,66,64,63,51,44,42,45,53,65,49,47,     //112..127
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62,     //128..143
                                        53,46,45,48,56,68,50,44,43,47,55,67,61,64,54,48,     //144..159
                                        46,47,54,65,53,45,42,44,51,63,65,67,55,47,45,47,     //160..175
                                        55,64,57,49,45,45,50,60,69,70,58,50,46,46,52,62};    //176..191  

  const double drvToCmpFudgeFactor=50.0; 

}	// END of namespace for private variables and support functions

// TODO - See usage of this macro below. Should I be using this more often?
//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define DIAG_INFO(x)                                            \
do {                                                            \
    if (CMP_ALIGN_VERBOSE) {                                              \
        std::cout << (x) << std::endl;                                    \
    }                                                           \
} while(false)

LTXC::DCVAPI::DiagStatus GX1_TCal_CompareAlignment::Execute(const utl_IPinML& iPinsInit)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
	DiagSupportLib::GetCharParameter("Verbose", CMP_ALIGN_VERBOSE);
	DiagSupportLib::GetCharParameter("Debug", CMP_ALIGN_DEBUG);

	if (CMP_ALIGN_DEBUG == false) { CMP_ALIGN_VERBOSE = 0; }  // Shut off any verbosity if DEBUG is disabled.

	PinGroupFilter filtGrpBy1Init(iPinsInit, 1);
	SlotIPinMLMap slotPinGrpBy1MapInit(filtGrpBy1Init.SlotPinMLGroupMap());

	bool Error(false);
		// true == ERROR; false == no ERROR; accumulate this with |=
		// General utility and I/O support routine errors

	bool dLogPassed(true);
		// true == PASS;  false == FAIL; accumulate this with &=
		// results of limit checking when logging.

	DIAG_INFO("Compare Alignment in verbose mode...");

	// For NL, ... in one FB group, 15 channels drive and the remaining channel compares and terminates  

	CalPattern[EH] = "EH";
	CalPattern[EL] = "EL";
	CalPattern[EH2] = "EH2";
	CalPattern[EL2] = "EL2";

	// Setup the table for VIH levels. See REF2.

	// Edge types are named for the state into which the waveform transitions,
	//		not the state from which it has transitioned.

	//  NL: Normal compare mode
	//		The one sliced channel compares and terminates like so:
	CPL[CMP_MODE::NL] = 1.5;
	CPH[CMP_MODE::NL] = 1.5;
	VTT[CMP_MODE::NL] = 1.5;

	//		The other 15 unsliced channels drive like so:
	VIH[CMP_MODE::NL] = 3.00;  // Note:  VOL default to 0.0V 

	// Note: The drivers and comparators on *all* channels are set the same way 
	//		because its the pattern, not the levels, that does this slicing.
	// Thus, the levels are setup just once for the entire program since *all* edge types
	// have the same levels.

	UnisonDlog::useRegistry(GX1_TCal_Registry);
	UnisonDlog::DLogTestTitle("TCal: Compare Alignment Cal");	
		// Must be the same as the Description in the registry. 

#if CMP_ALIGN_DEBUG_PART_0
std::cout << "Initializing HS mode on all channels..." << std::endl;
#endif
	PinML allTCalPins = UTL_GetPinMLFromPgid(iPinsInit.GetPgid());
	// NOTE:  Must be done *before* any levels are set (below).
	DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
	const Core::Resource rsrc(iPinsInit.GetFilteredTesterBusResource());
		// Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(HWC, rsrc);
		// And set them into the HWC. Note:  This is really a stack.
		// N.B.--- Russ says that the DPL will NOT mutate the HWC variable!  Bill F agrees
		// At this global level here, this pusher will work "once and for all".

	/***************************************************************************/
	// Setup the levels conditions...  See NOTED - Existing Levels-Setting Code
	//		Convert the task-level iPins parameter to the external user form
	// Note: The levels in Compare Alignment are static.

	// ...for the drivers
	theVIH = VIH[theCmpMode];

	DIGITAL.SetVih(allTCalPins, theVIH);
	DIGITAL.SetVil(allTCalPins, 0.0);

	// ...for the comparators
	theCPL = CPL[theCmpMode];
	theCPH = CPH[theCmpMode];
	theVTT = VTT[theCmpMode];

	DIGITAL.SetVoh(allTCalPins, theCPL);
	DIGITAL.SetVol(allTCalPins, theCPH);
	DIGITAL.SetVref(allTCalPins, theVTT);

	// Load default timing cal values for Compare Alignment only.
	GX1_LoadTimingCal(iPinsInit, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, true); // Load real Cal except for S2S
	GX1_LoadTimingCal(iPinsInit, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_STB, true, true); // load default Compare
		// Load only the default cal values for Compare Alignment.	
		// with the default power mode and levels.
		// Essentially, we have zeroed out the STB cal values in the registers
		// so that we can now determine their [new] values via the calibration herein.

	DIGITAL.SetLoadMode(allTCalPins, DIGITAL_LD_MODE_VTT);

#if CMP_ALIGN_DEBUG_PART_0
std::cout << "VIH: " << theVIH << ", VIL: 0.0" 
<< ", CompL: " << theCPL 
<< ", CompH: " << theCPH 
<< ", Vtt: "   << theVTT
<< std::endl;
#endif

	// Set the pin drivers so that the I/O is under pattern control.
	DIGITAL.SetDriveMode(allTCalPins, DIGITAL_DRV_MODE_PATTERN);	

	DIGITAL.Connect(allTCalPins, DIGITAL_DCL_TO_DUT);	

	// Get the test limits from the .xml file.
	// There are four cases for this calibration, but they presently all have the same limits.
	// There is one limit for raw skew and another normalized skew.
	// They are checked by the data logger (below).

	bool foundLimit(false);
	std::string rawSkewLimitName("NormalStrobeSkew");
	foundLimit = DiagSupportLib::GetTaskLimits(rawSkewLimitName.c_str(),
		EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew, 0.0, 0.0, 0.0);
	// Parameters 4~6 is the default.  GetTaskLimits will use those to overwrite
	// parameters 1~3 if doesn't find those in the file. But we will kill the task!
	if (!foundLimit) {
		errMsg = "Could not find limit " + rawSkewLimitName + " in XML file.";
		for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1MapInit.begin(); slotItr!= slotPinGrpBy1MapInit.end(); slotItr++ ){
				int slot = (*slotItr).first;
        GenericDlog::DLogFailMessage(slot, 0, TEST_ID_ERROR, "ERROR", errMsg.c_str());
    }
		return DIAGSTATUS_FAIL;
	}

  std::map<int, utl_IPinML> skipPinMap;
  //bool isAnyFail=false;
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1MapInit.begin(); slotItr!= slotPinGrpBy1MapInit.end(); slotItr++ ){
    int slot = (*slotItr).first;
    if (!LTXC::Core::TesterBusIf().isSimMode()) 
      Error = GX1_TCal_CheckForTCalFBs((*slotItr).second, true);
    else 
      Error=false;// Make it pass in sim to continue with the test.

    if (Error){
      //isAnyFail=true;
      skipPinMap[slot]= (*slotItr).second;
      errMsg = "GX1 FB init Error. Skipping slot";
      GenericDlog::DLogFailMessage(slot, 0, TEST_ID_ERROR, "ERROR ", errMsg.c_str());
    }
  }

  utl_IPinML iPins(iPinsInit);
  
  if (!skipPinMap.empty()){
    for (std::map<int, utl_IPinML>::iterator it=skipPinMap.begin(); it!=skipPinMap.end(); ++it){
      PinGroupFilter passingPins(iPins, it->second);  // remove unwanted pins
      iPins=passingPins.PinMLGroup();
      
    }
  }
  
	if (iPins.GetNumPins() <= 0 ) { // if no pins/slots left then exit.
		return DIAGSTATUS_FAIL;
	}
  
	PinGroupFilter filtGrpBy1(iPins, 1);
	SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());


	/***************************************************************************/
	// Load the pattern file and get it parsed.

#if CMP_DEBUG_PART_0
std::cout << "Making sure that any pattern is stopped *and* unloaded..." << std::endl;
#endif
	GX1DiagPatternLoader::instance()->stop(HWC);
	GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
    std::string tempFilePath = GetPatternFilePath("gx1","GX1_TCal_CompareAlignment_Patterns.xml");
	GX1DiagPatternLoader::instance()->load(tempFilePath.c_str(), HWC);
	MicroSecDelay::wait(10000);

  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
  UTL_DIGITALDIAG::instance()->SetMoonPeriod(pins_Ml, 1.0e-6); // set moon period to 1 uSec and issue an Msync.
		// TODO this path should be a function of $CUSTOMER_DIR. See Lew's email of 10/21.  There are methods for this.
		// A discussion a with Lew and Ben W using the 3pdi as a model.  Should the patterns
		// be in a sibling dir of the DCV tasks?
		// When putting together the correct path, this should be done as an std::string !

	// Note there is no KAP for the Compare Alignment.
	
	bool allPassed(true); // Set all channels to Pass

//	MAIN ROUTINE

	// Loop thru the cal cases as numerated in CalCases
	for (int iCase=0; iCase < nCalCases; ++iCase) {
		// Set the properties of the current calibration case based on the built-in tables.
		// NOTE: The levels do not vary from case to case in Compare Alignment

		theEdgeType     = (CAL_EDGE_TYPE)CalCase[iCase][0];	
		theEdgePolarity =      (POLARITY)CalCase[iCase][2];	

		thePattern = CalPattern[theEdgeType];
			// Suffix the slice number (below) to get the final sequencer name.
#if CMP_ALIGN_DEBUG_PART_0
std::cout << "CASE: " << iCase << ", edge type: " << theEdgeType
          << ", polarity: " << theEdgePolarity << ", pattern: " << thePattern << std::endl; 
#endif
		std::string edgeType;
			// There's no difference in these limits between rising and falling.
			// So edgeTypeLimit uses the "H" case as the designated name 
			// for the limit shared by "L" and "H"
		switch (theEdgeType) {
			case(EH):     edgeType = "EH"  ; break;
			case(EL):     edgeType = "EL"  ; break;

			case(EH2):    edgeType = "EH2" ; break;
			case(EL2):    edgeType = "EL2" ; break;
		}

		std::string rawSkewLogMsg = baseMsg + edgeType + ": raw skew";
#if CMP_ALIGN_DEBUG_PART_0
snprintf(dlogMsg, sizeof(dlogMsg), ", Edge Polarity: %1d", theEdgePolarity);
rawSkewLogMsg += ", Pattern: " + thePattern;
rawSkewLogMsg += dlogMsg;
#endif
		// Loop thru all 16 slices:
#if CMP_ALIGN_DEBUG_PART_0
// std::cout << std::endl << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
// std::cout << "Iterating by THE SLICE IDX (16)..." << std::endl;
#endif
		for (theSliceIdx = 0; theSliceIdx < nSlices; ++theSliceIdx) {
			// Initialize the slice and its index
			PinGroupFilter filtGrpBySlice(iPins, GX1_N_CHANS_PER_FBNODE, theSliceIdx);
			utl_IPinML     theSlice(filtGrpBySlice.PinMLGroup());
			// Note:  RESOURCE (but not HWC) is constant because the pattern operates over all pins.
#if CMP_ALIGN_DEBUG_PART_0
			int widthOf1Slice = theSlice.GetNumPins();
std::cout << "Width of 1 slice is " << widthOf1Slice << std::endl;
			// NOTE: Assumes all pins are uniformly selected. The end user is instructed from
			// selecting arbitrary subsets of channels.  I.e., they must be completre FB node subsets.
#endif

#if CMP_ALIGN_DEBUG_PART_0
std::cout << "Calling Compare Cal generic search app:" << std::endl;
printPins( theSlice, "Pins in the Slice: ");
std::cout << "the pattern: "       << thePattern ;
std::cout << ", the slice index: "   << theSliceIdx ; 
std::cout << ", the edge polarity: "  << theEdgePolarity << std::endl; 
#endif

//set the pins the terminating pins (which the pins that are comparing to SuperSpeed mode)
			int mode=2;
			gx1SuppRef.updateCal(theSlice, mode);
      PinML  theSlicePinML= UTL_GetPinMLFromPgid(theSlice.GetPgid());
			DIGITAL.SetInstrumentMode(theSlicePinML, "GX1:PWRMODE:HISPEED");
			using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
      gx1SuppRef.setSuperSpeedMode(theSlice);
      //So that the levels gets updated with the SuperSpeed mode
      DIGITAL.SetVih(theSlicePinML, theVIH);
      DIGITAL.SetVil(theSlicePinML, 0.0);
      DIGITAL.SetVoh(theSlicePinML, theCPL);
      DIGITAL.SetVol(theSlicePinML, theCPH);
      DIGITAL.SetVref(theSlicePinML, theVTT);

			Error |= GX1_TCal_CompareSearch(theSlice, HWC, thePattern, theSliceIdx, true /* cal */, (bool) theEdgePolarity, offsetResults);
			// Log one slice's worth of results using UnisonDlog,
			// checking the raw compare skew according to the test limits in the .XML SMC+ task file.
			// The test ID is unique to the test setup and/or measurement.
			// For compare deskew, the test ID == the edge type (iCase) under measurement.
			// Note: the channel listing will be by slice.  So not all 192 channels will appear "out of order".
			FloatS1D theAdjustedOffsetResults(offsetResults);

			int aSliceIdx=0; // Simultaneously iterate through the search results and pinIter for just one slice
			for (utl_IPinMLIter pinIter (theSlice.Begin()); !pinIter.End(); ++pinIter, ++aSliceIdx) {
				// Get slot number and the chan number for calData access.
				theSlot = (*pinIter).GetBoardSlot();
				theChan = (*pinIter).GetBoardChannel();		// Is this a board relative channel number?		TODO

				// Get the cal data ready for the current slot
				Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(theSlot));
				GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), InstrCal::FIELD_CAL));

				// Get one data value the data corresponding to that channel
				double cmpFudgeFactorVal=(cmpFudgeFactorPerPin[theChan] *1.0e-12);
				double theAdjustedSkew = theAdjustedOffsetResults[aSliceIdx] -  cmpFudgeFactorVal + ( drvToCmpFudgeFactor*1.0e-12);
#if CMP_ALIGN_DEBUG_PART_0
        snprintf(dlogMsg, sizeof(dlogMsg), "the adjusted raw skew value: %5.4f includes a fudge factor of: %5.4f  ", theAdjustedSkew,  cmpFudgeFactorVal + ( drvToCmpFudgeFactor*1.0e-12) );
DCV::GenericDlog::DLogTestMessage(1, dlogMsg); 
#endif
				dLogPassed = GenericDlog::DLog(
						iCase, theSlot, theChan, theAdjustedSkew,
						EXPECTED_rawSkew, LO_rawSkew, HI_rawSkew, 
						DLOG_SCALE_NANO, DLOG_UNIT_SEC,
						rawSkewLogMsg.c_str());
					// The data logger knows which file (gx1_TCal.stdf) for Galaxy Examinator to use
					// because it launched this task and has a contract with its subordinates.

				if (dLogPassed)
				{
					// Store it... but NOT if the it doesn't pass the limits (as a result of logging it).
					switch (iCase) {
						case EH:  calData.timing.fineDeskew.eh.accessElement()[theChan].setD(theAdjustedSkew, Core::InstrCal::COEFF_C0); break;
						case EL:  calData.timing.fineDeskew.el.accessElement()[theChan].setD(theAdjustedSkew, Core::InstrCal::COEFF_C0); break;
						case EH2: calData.timing.fineDeskew.eh2.accessElement()[theChan].setD(theAdjustedSkew, Core::InstrCal::COEFF_C0); break;
						case EL2: calData.timing.fineDeskew.el2.accessElement()[theChan].setD(theAdjustedSkew, Core::InstrCal::COEFF_C0); break;
					}
				} else {
					allPassed = false;
				}
			} // a slice loop

      // restore the slice pins to normal hispeed.
			mode=1;
			gx1SuppRef.updateCal(theSlice, mode);
			DIGITAL.SetInstrumentMode(theSlicePinML, "GX1:PWRMODE:HIVOLTAGE");
			DIGITAL.SetInstrumentMode(theSlicePinML, "GX1:PWRMODE:HISPEED");
      DIGITAL.SetVih(theSlicePinML, theVIH);
      DIGITAL.SetVil(theSlicePinML, 0.0);
      DIGITAL.SetVoh(theSlicePinML, theCPL);
      DIGITAL.SetVol(theSlicePinML, theCPH);
      DIGITAL.SetVref(theSlicePinML, theVTT);

			// Let's see how long it has taken to process one slice (of one case)
		} // the slice loop
	} // case loop

	GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_STB, false, true);
	GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, true); // Load real Cal except for S2S
		// For the next task (Quick Compare Verify)
		// load only the *real* cal values for Compare Alignment
		// but use the default power mode and levels.

	GX1DiagPatternLoader::instance()->stop(HWC);
	GX1DiagPatternLoader::instance()->unloadPatterns(HWC);

// TODO - Put a copy of the following code in the epilog task as well. 


// Turn the TCal FBs OFF.
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    int slot = (*slotItr).first;
    if (!LTXC::Core::TesterBusIf().isSimMode()) 
      Error = GX1_TCal_CheckForTCalFBs((*slotItr).second, false);
    else 
      Error=false;// Make it pass in sim to continue with the test.

    if (Error){
      errMsg = "GX1 FB init Error. Cannot turn off";
      GenericDlog::DLogFailMessage(slot, 0, TEST_ID_ERROR, "ERROR ", errMsg.c_str());
    }
  }


	if ( (allPassed == true) && (Error == false) ) {
		return DIAGSTATUS_PASS;
	} else {
		return DIAGSTATUS_FAIL;
	}
}

/*** NOTES @EOF ***************** NOTES @EOF ****************** NOTES @EOF ***

NOTEB - Examples of std type string
	/vobs/src/diags/reporting/genericDlog.cxx

NOTED - Existing Levels-Setting Code
	/vobs/diags/instruments/mpt/cal/MPT_TCalBase.cpp
	MPT_TCalBase::setupLevels()
See also email from Adel on 10/3/2013.

NOTEE - Search constraint due to hysteresis on compare strobes 
Discussion with Mike D on Friday, 10/11/2013.
Because of Hysteresis on compare strobes in the SPEAr it is important to search in only one direction:
Either:
	left to right
or:
	right to left

*/

