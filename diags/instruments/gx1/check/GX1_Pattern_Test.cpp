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
// Module : GX1_Pattern_Test.cpp
// Purpose: GX1 Pattern Test
// History: 10/29/2013 Sam Kirk  Rev. 1.0  Created
//			01/30/2013 Sam Kirk - renamed
//
//	This test runs a single pattern file:
//		patterns/GX1_Chk_Pattern.xml
//	on the StgPat pattern processor so that
//	the per pin fail count is on board channel N has a value of 4 x (N + 1).
//	See
//		patterns/GX1_Chk_Gen_Pats.py
//
//	All GX1 boards selected for testing are treated exactly the same way.
//
//	This test requires that training on the DDR links between StgPat and SPEAr.
//////////////////////////////////////////////////////////////////////////

/* REFERENCES
 * [REF1] StgPat v0.25
 */

#include "GX1_Pattern_Test.h"					// class definition (must be first #include)
// #include "GX1_Checker.h"						// class definition.
#include "utl_PinML.h"							// creation of a singleton IPinMLs.
#include "libdiags/DcvUtils/DcvUtils.h"			// RegWrite(), RegRead(), RegWriteVector()
// #include "libdiags/DcvUtils/DcvUtils2.h"		// the real generic search w/ a .cpp implementation

#include "DCVDatalog/genericDlog.h"				// for DCV::GenericDlog::
// #include "UnisonDlog.h"						// for UnisonDlog::  the latest logging interface in /vobs/diags 
												// See also genericDlog.h for DCV::GenericDlog; complete description of its ancestor
#include "GX1_Check_TestID_Registry.h"			// for GX1_ck_Registry
#include "UDSDiagSupport.h"						// for DiagSupportLib::GetTaskParameter
												// and DiagSupportLib::GetTaskLimits
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
												// for Stinger diagnostic pattern loader API
												// for Core::Resource
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"		// GX1 Cal File Handler, aka Instrument CalData Facility
#include <iomanip>								// for std::setfill(); Note: no ".h"
#include <string>								// for std::string
#include <iostream>								// for std::cout
#include <sstream>								// for std::stringstream
#include "digital/diag/DIGITAL.h"  // for  UTL_DIGITALDIAG::instance()->SetMoonPeriod
#include "dcvFindLib.h"

#define DPL_HUT_ONLY	0	// == 1 ==> compile this code to run only as an HUT for the DPL
							// i.e., only pattern load and start are the only actions in this
							// entire checker, except for:
							// - enabling the history RAM so we can debug the pattern burst.
							// - PATTERN_UNLOAD_STOP
#define PATTERN_STOP_UNLOAD	1	// == 1 ==> stop and unload the pattern. 

#define ENABLE_HISTORY_RAM	0	// == 1 if debugging with this StgPat dump tool:
								// /vobs/idrivers/digital/type_gx_digital/inhouse/DumpBurstInfo.py
								// Note: Other tools there do *not* require this.

using namespace LTXC;
using namespace DCV;		// for DLOG
using namespace DCVAPI;		// for PinGroupFilter

using namespace UTL;
using namespace Core;		// for WaitForTaggedDelay and CheckForTaggedTO in GX1_TCal_Support.h 
using namespace PHX_GX1;


//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables 

	int verbose(0);			// Number of pins, elapse run-times
	bool debug(false);		// Highly detailed, very repetitive information
	char dlogMsg[256];

	Core::HWContext	HWC;

	double PATTERN_TIMEOUT(0.025); // 25 msecs.
		// DPL will return as soon as possible after start() within this time period,
		// after which it will declare a time-out error.

//	UnisonDlog *PatternTestLogger = new UnisonDlog();
		// data logger for this calibration

	std::string baseMsg("Pattern Test");
	std::string testMsg("");

	enum testCase{DL=0, DH, nTestCases};

	int testID(0); 

}	// END of namespace for private variables 

//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define DIAG_INFO(x)                                            \
do {                                                            \
    if (verbose) {                                              \
        std::cout << (x) << std::endl;                                    \
    }                                                           \
} while(false)


LTXC::DCVAPI::DiagStatus GX1_PatternTest::Execute(const utl_IPinML& iPins)
{
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("Debug", debug);

	bool Error(true);
		// true == ERROR; false == no ERROR
		// General utility and I/O support routine errors

	bool dlogPassed(true);
		// true == PASS;  false == FAIL

	DIAG_INFO("Pattern Test in verbose mode...");

	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Pattern");	
		// Must be the same as the Description in the registry. 
#if (DPL_HUT_ONLY == 0)
	// Setup the levels...
	// See NOTED - Existing Levels-Setting Code
	//		Convert the task-level iPins parameter to the external user form
	PinML levPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DIGITAL.SetVih(levPins, 3.0);
	DIGITAL.SetVil(levPins, 0.0);

	DIGITAL.SetVoh(levPins, 1.5);	// Compare HI
	DIGITAL.SetVol(levPins, 1.5);	// Compare LO
	DIGITAL.SetVref(levPins,1.5);	// Vtt
	DIGITAL.SetDriveMode(levPins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.Connect(levPins, DIGITAL_DCL_TO_DUT);
	LTXC::Cosmos::MicroSecDelay::wait(25000); // wait 25 msec

//	TODO - The foregoing register write needs to be restored by the setup and cleanup Task level routines.

	// Set the drivers so that they do not disable when the channel is strobed
	using namespace LTXC::PHX_GX1::SEG1::PE;		// SPEAr digital registers.
	DcvUtils::RegWrite(iPins, TGFMT, TGFMT_FIOE_WE | (3 << TGFMT_FIOE_OFFSET), 0);
		// Force Driver ON
#endif

#if ENABLE_HISTORY_RAM
	// Enable the history RAM to collect all cycles. By default, this is without wrapping (WRAP ==  0).
	// TODO Do we need to do this for each pattern?
	using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers  
	DcvUtils::RegWrite(iPins, HIST_CSR, HIST_CSR_ALL_WE | (1 << HIST_CSR_ALL_OFFSET), 0);
		// Log all cycles (including fails) 
#endif

	// Load the pattern file and get it parsed.
	// Get the board/slot hardware resource from the utl_IPinML
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	// And push them into the HWC stack. The stack is popped automatically when this object goes out of scope.
	Core::HWContext::ResourcePusher myPush(HWC, rsrc);
    std::string tempFileName = GetPatternFilePath("gx1","GX1_Chk_Pattern.xml");
	GX1DiagPatternLoader::instance()->load(tempFileName.c_str(), HWC);
  LTXC::Cosmos::MicroSecDelay::wait(10000);
  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
  UTL_DIGITALDIAG::instance()->SetMoonPeriod(pins_Ml, 1.0e-6); // set moon period to 1 uSec and issue an Msync.
  LTXC::Cosmos::MicroSecDelay::wait(10000);

		// TODO this path should be a function of $CUSTOMER_DIR. See Lew's email of 10/21.  There are methods for this.
		// A discussion a with Lew and Ben W using the 3pdi as a model.  Should the patterns
		// be in a sibling dir of the DCV tasks?
		// When putting together the correct path, this should be done as an std::string !

	GX1DiagPatternLoader::instance()->start("PatternTest", HWC, PATTERN_TIMEOUT);
		// NOTE: In simulation, you will probably get:
		//		"Sequencer failed to prime."

//	using LTXC::Cosmos::MicroSecDelay;         // for MicroSecDelay
//	MicroSecDelay::wait(25000); // wait 25 msec
 
#if (DPL_HUT_ONLY == 0)
	//	Read the fail counters off all channels
	using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat FPGA registers.
	// SEG1 is a proxy for all three segments since they are all identical.
	// Note: the size of failCounts == size of iPinML because DmaRead guarantees this.
	UTL::UnsignedS1D failCounts;
	DcvUtils::DmaRead(iPins, PFC_FAIL_CNTA, failCounts); // Note: no verbose flag! Lew wants it this way
#endif

	//	Check the results and log any fails.
	int iChan(0);
	size_t lastPin = iPins.GetNumPins() - 1;
	for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); ++pinIter, ++iChan) {
		// TODO
#if 0
		if (iChan > 15 ) {
			std::cout << "WARNING! Testing only 16 channels for the GX1 Spearlet." << std::endl;
			break;
		}
#endif
		// Get slot number and the chan number for calData access.
		int theSlot = (*pinIter).GetBoardSlot();
		int theBrdChan = (*pinIter).GetBoardChannel();
		int value(4 * (theBrdChan + 1));
		// Temporary Enable/Disable to allow breaktool only on the last pin
		// DCV::DcvDlogControl::SetBreakpointEnable(iChan == lastPin);		// TODO - try this out.
		dlogPassed &= DCV::GenericDlog::DLog(
			/* testID   */ 100,
			/* slot     */ theSlot,
			/* chan     */ theBrdChan,
#if (DPL_HUT_ONLY == 1)
			/* double   */ 0.0,
#else
			/* double   */ failCounts[iChan],
#endif
			/* expected */ value,
			/* loLimit  */ value,
			/* hiLimit  */ value,
			/* scaling  */ DCV::DLOG_SCALE_NONE,
			/* baseUnit */ DCV::DLOG_UNIT_INT,
			/* comment  */ baseMsg.c_str());
	}
  //DIGITAL.SetDriveMode(levPins, DIGITAL_DRV_MODE_OFF); 
  // DIGITAL.Disconnect(levPins, DIGITAL_DCL_TO_DUT);


#if (PATTERN_STOP_UNLOAD == 1)
	// TODO No need to stop the pattern used in this test since it runs very quickly.
	GX1DiagPatternLoader::instance()->stop(HWC);

	// Unload the pattern.
	GX1DiagPatternLoader::instance()->unloadPatterns(HWC);
#endif

	// TODO Throughout the code: If an error occurs, DoBadChannel() and continue;

	if (dlogPassed && !Error) {
		dlogPassed = true;
	} else {
		dlogPassed = false;
	}
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/*** NOTES @EOF ***************** NOTES @EOF ****************** NOTES @EOF ***

NOTED - Existing Levels-Setting Code
	/vobs/diags/instruments/mpt/cal/MPT_TCalBase.cpp
	MPT_TCalBase::setupLevels()
See also email from Adel on 10/3/2013.
*/

