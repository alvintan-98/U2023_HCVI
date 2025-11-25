/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// Generic base class for Diagnostic datalogger.
// DiagCriteria is derived from this.
// Lew Mullen 6/21/2010
//
// History:
//   Extracted subset of old diagCriteria into this base class,
//   to reduce the amount of clutter carried forward,
//   where Clutter = obsolete methods, features, and bugs.

#include "genericDlog.h"
#include "diagNotation.h"              // for DiagNotation::
#include "diagRegistry.hxx"
#include "diagViewPort.hxx"         // for DiagViewPort

#include "DcvDlogControl.h"
#include "DcvSTDF.h"

#include "cosmos/cap/area/CapArea.h"       // For CapArea::Pointer
#include "testerbus/manager/TesterBusIf.h"  // For Simulation mode

#include "DcvApiDiagSupport.h"  // For IsUDSProgram

#include <limits>                   // for NaN and infinity
#include <stdarg.h>                 // for va_start
#include <math.h>                   // for pow(), fabs()
#include <string>                   // for std::string
#include <iostream>                 // for std::endl
#include <sstream>                  // for std::ostringstream

#define DEFAULT_END 4294967295u        /* An arbitrary large end-of-range number */

#ifdef    WIN32
#include <stdarg.h>
#include <float.h>
#endif /* WIN32 */

using namespace DCV;
using namespace LTXC;
using namespace Cosmos;

namespace /*static*/ {
	// These structures and methods are local (static) to this module.

	// These are not members of GenericDlog:: for 2 reasons:
	//   1) They are only used from within this module, and
	//   2) To avoid inheriting <CapArea> and <BitMask> in every file which includes genericDlog.h

	//////////////////////////////////////////////////////////////////

	bool    pdb_debug = false; // Set true in debugger or by setenv DCVDATALOG_DEBUG_PDB = 1

#ifdef DEBUG
	bool    debug_build(true);
#else
	bool    debug_build(false);
#endif

	//////////////////////////////////////////////////////////////////
	// getPdbCapArea()
	//   Connects to CAP
	//   Prints debug messages on first connection
	//   Returns a pointer to the DCV.PDB cap area.
	CapArea::Pointer getPdbCapArea()
	{
		// Initialize on first use:
        static std::map<int, CapArea::Pointer> topMap;
        static std::map<int, CapArea::Pointer> pdbMap;
		topMap[pthread_self()] = Cosmos::CapArea::rootArea("");
		pdbMap[pthread_self()] = topMap[pthread_self()]->getArea("DCV.PDB");
        // std::cout << "getPdbCapArea tid=" << pthread_self() << std::endl;
		static bool printedDebugOutput = false;
		if ( !printedDebugOutput)
		{
			std::string debugMessage;
			if (pdb_debug)
			{
			    pdbMap[pthread_self()]->getS("CAP.RootNavigator.Display", debugMessage);
				std::cout << debugMessage << std::endl;
			}
			printedDebugOutput = true; // change in debugger to print again
		}
		return pdbMap[pthread_self()];
	}

	//////////////////////////////////////////////////////////////////
	// sendPdbSlotResult()
	//   Call this to send results to PDB.
	// Notes:
	// * Copied directly from an example in email from Andranik.
	//
	//========================================================
	// sendPdbSlotResult()
	//   Called from PDB CAP client to write data to PDB
	//   Writes the per-pin results for one slot of one task.
	// input:
	// 		strTask   	- UDS task description internal name returned by UTL_UDSTaskDesc::GetInternalName()
	// 					  (e.g. "SDU_ck_TopLevel.SDU_Checker_Tasks.SDU_Register_Check")
	//
	// 		iSlot		- slot number for which the strTask has been executed.
	//                    If the iSlot is -1 it means that task is not slot related.
	//
	// 		strPassChnls - pass channel numbers (e.g "1,4,9,33-64") of the iSlot.
	// 
	// 		strFailChnls - fail channel numbers (e.g "2,3,5-8") of the iSlot.
	// 
	bool sendPdbSlotResult(
		const std::string& strTask,
		const int iCalInt,
		int iSlot, 
		const std::string& strPassChnls,
		const std::string& strFailChnls,
		time_t timeStamp,
		bool   slotCal
	)
	{
		try {
			// To get CAP area pointer
			CapArea::Pointer pdbArea = getPdbCapArea();

			// To set the executed task name for entring data on subsequent steps: 
			pdbArea->setS("TaskName", strTask);

			// To set calInt number:
			pdbArea->setI("SetTaskCalInt", iCalInt);

			// To set slot number:
			pdbArea->setI("SlotNum", iSlot);

			// To set pass channel numbers:
			pdbArea->setS("PassChannels", strPassChnls);

			// To set fail channel numbers:
			pdbArea->setS("FailChannels", strFailChnls);

			if (timeStamp != 0)
				pdbArea->setI("WriteTime", timeStamp);
			if (slotCal == true)
				pdbArea->setB("SetSlot2SlotCalFlag", true);

			// To write results
			pdbArea->invoke("WriteResults");

			if (timeStamp != 0)
				// Reset timestamp to default behavior (current time).
				pdbArea->setI("WriteTime", 0);


		} catch (Cosmos::BaseException &err) {
			std::cerr << "CAP error:" << std::endl << err.what() << std::endl;
			return false;
		}

		return true;
	}



	//////////////////////////////////////////////////////////////////

	class PdbSlotResult
	{
		// This mini-class holds task results for one slot, while the task is running.
		BitMask                 testedPins;
		BitMask                 failPins;
		// Result time is ordinarly the time of day when the task is executed.
		// However, in certain circumstances (e.g. Nighthawk checker), the
		// resultTime can be overriden.
		time_t                  resultTime;
		// flag indicating whether this task is a slot-to-slot cal task.
		bool                    slotCal;
		// default constructor creates both BitMasks empty
		// default destructor  deletes them

	public:
		// Constructor
		PdbSlotResult();
		// Call this to accumulate results for this slot:
		void setResult(unsigned int pin, bool failed);
		// This function allows setting an alternate timestamp for this slot &
		// task.
		void setResultTime(time_t timeStamp);
		// This function sets the Slot2SlotCal attribute for a given task (to
		// indicate if it is a slot cal task).
		void setSlotCalAttr(bool bVal);
		// Send the slot results to PDB
		void sendPdbResults(const std::string PdbTaskName, int slot) const;
		// Call this to get the overall task state
		DiagState getSlotState() const;
	};

	// Collection of slot results, indexed by task name.
	std::map<std::string,std::map<int,PdbSlotResult> > PdbResult;

	PdbSlotResult::PdbSlotResult()
		: testedPins()
		, failPins()
		, resultTime(0)
		, slotCal(false)
	{
		static char *pdb_debug_env = getenv("DCVDATALOG_DEBUG_PDB");
		if (pdb_debug_env && (*pdb_debug_env == '1')) {
			pdb_debug = true;
		}
	}

	// sendPdbSlotResults()
	//   Sends the results of one slot of the current task, to PDB
	void PdbSlotResult::sendPdbResults(const std::string PdbTaskName, int slot) const
	{
		const std::string failString = failPins.str();
		BitMask pass_pinset(testedPins ^ failPins);
		const std::string passString = pass_pinset.str();

		if (pdb_debug)
		{
			bool hasFail = failPins.any();
			bool hasPass = pass_pinset.any();
			GenericDlog::DLogTestMessage(1, "Task:\"%s\" Slot:%d%s%s%s%s time-stamp 0x%x slotCal=%s\n",
				PdbTaskName.c_str(), slot,
				passString.empty() ? "" : " PassPins:", passString.c_str(),
				failString.empty() ? "" : " FailPins:", failString.c_str(),
				resultTime,
				(slotCal ? "true" : "false"));
		} // end if (pdb_debug)

		sendPdbSlotResult(PdbTaskName, DcvDlogControl::GetTaskCalInterval(), slot, passString, failString, resultTime, slotCal);

	}; // end sendPdbSlotResults()

	void PdbSlotResult::setResult(unsigned int pin, bool pinFailed)
	{
		testedPins += pin;
		if (pinFailed) {
			failPins += pin;
		}
	}
	void PdbSlotResult::setResultTime(time_t timeStamp)
	{
		resultTime = timeStamp;
	}
	void PdbSlotResult::setSlotCalAttr(bool bVal)
	{
		slotCal = bVal;
	}

	DiagState PdbSlotResult::getSlotState() const
	{
		if (failPins.any()) {
			return DiagFail;
		}
		if (testedPins.any()) {
			return DiagPass;   // At least one pin passed
		}
		return DiagUntested;   // Can't happen
	}

}; // end no-name (static) namespace


// setPdbTaskResult()
//   Sets the buffered per-slot, per-pin PDB task result for one pin.
void GenericDlog::setPdbTaskResult(std::string taskName, int Slot, int Channel, bool pinFailed)
{
	int pdbSlot = Slot;
	if ((Slot    < 0) || (Slot    == TR_NO_INT)) {
		pdbSlot = -1; // PDB uses -1 to represent "No Slot Number"
	}
	unsigned int pdbChan = Channel;
	if ((Channel < 0) || (Channel == TR_NO_INT)) {
		pdbChan =  0; // PDB uses 0 for both channel 0 and "No Pin Number"
	}

	std::map<int,PdbSlotResult> &slotDataSet = PdbResult[taskName];
	PdbSlotResult &slotData = slotDataSet[pdbSlot];
	slotData.setResult(pdbChan, pinFailed);
}


// sendPdbTaskResults()
//   Sends the per-slot, per-pin task results to PDB, for all tasks,
//   and clears the accumulated tests in preparation for future task(s).
//
//   When running from SMC+, this is called after each task,
//   i.e. the datalogger will accumulate results for one SMC+ task at a time.
//
//   When running from Optool, this is called at EndOfTest,
//   i.e. the datalogger will accumulate results for all tasks in the diag.

void GenericDlog::sendPdbTaskResults()
{
	std::map<std::string,std::map<int,PdbSlotResult> >::iterator task_it;
	for (task_it = PdbResult.begin(); task_it != PdbResult.end(); task_it++)
	{
		std::string taskName                        = (*task_it).first;
		std::map<int,PdbSlotResult> &allSlotResults = (*task_it).second;

		std::map<int,PdbSlotResult>::iterator  slot_it;
		for (slot_it = allSlotResults.begin(); slot_it != allSlotResults.end(); slot_it++)
		{
			const int slot                  = (*slot_it).first;
			const PdbSlotResult &slotResult = (*slot_it).second;
			slotResult.sendPdbResults(taskName, slot);
		}
	}

	// Get ready for the next task:
	PdbResult.clear();
}


////////////////////////////////////////////////////////////
// Convert_DiagState_to_TmRslt()
// Implemented as local (static) function for easy debugging
static tm_rslt Convert_DiagState_to_TmRslt(DiagState state)
{
   switch (state)
   { 
      case DiagPass:     return PASS; 
      case DiagUntested: return NO_TEST;
      case DiagNotApplicable:  return NO_TEST;
      case DiagNotRun:   return NO_TEST;
      case DiagAborted:  return NO_TEST;
      default:
      case DiagFail:     return FAIL; 
   }
}

////////////////////////////////////////////////////////////
// Static members
////////////////////////////////////////////////////////////

// The testIDRegistry pointer allows switching to a diag-specific DiagRegistry.
// Default is the one in diagCriteria.hxx
// SPR 118305
DiagRegistry *GenericDlog::testIDRegistry = DCV::diagRegistry;

unsigned int  GenericDlog::testID = 0;               // Current test ID
int           GenericDlog::testIDIncrement = 1;      // test ID Increment

//=============GenericDlog Native Breakpoint support data
// Set by DecideToBreak(), used in displayMeasurement()

bool          GenericDlog::bp_breakOnThisMeasurement;

//====================================================================

// Terminology note: for ID's 0-9, start=0, end=10, last=9
// Initial values avoid "exceeds range" errors,
// until the titles are put into the registry.
unsigned int  GenericDlog::startTestID = 0;          // starting test ID for the current title
unsigned int  GenericDlog::endTestID = DEFAULT_END;  // End test ID (last+1) for current title

// Simulation Mode variables
bool GenericDlog::IsSimMode = false;          // false by default. Set in Initialize() from TesterBus Interface
bool GenericDlog::UseTargetInSimMode = false; // false by default. Can be set true/false in initialize() via CAP by SMC+ Preference "Datalog target value when simulating"

// default to SlotChan display
DisplayType             GenericDlog::displayType = SlotChanDisplay;

////////////////////////////////////////////////////////////
// static globals (private within this file)
////////////////////////////////////////////////////////////

static int  debugMode = 0;
#define     DebugTitles   0x0002
#define     DebugTestID   0x0004

////////////////////////////////////////////////////////////
// GenericDlog class member functions
////////////////////////////////////////////////////////////

// Constructor
GenericDlog::GenericDlog() 
{
	initialize();
}

GenericDlog::~GenericDlog()
{
}

void GenericDlog::SetUseTargetInSim()
{
	if (( IsSimMode ) && ( DCVAPI::DiagSupportAPI::IsUDSProgram() ))
	{
		// Locate CAP and Get SMC+ Datalog Preferences
		GenericDlog::UseTargetInSimMode = false;
		try
		{
			LTXC::Cosmos::CapArea::Pointer capDlogPreferencesArea( LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.PREFERENCES"));
			if( debugMode ) 
			{
				std::cerr<<" Generic DLog Cap created: area = "<< capDlogPreferencesArea->getAreaName().c_str()<<std::endl;
				//std::cerr<<" Help out:"<< capDlogPreferencesArea->help("*")<<std::endl;
			}

			// "Datalog target value when simulating" boolean preference
			bool bValue;
			capDlogPreferencesArea->getB("DLogUseTargetInSim", bValue);
			GenericDlog::UseTargetInSimMode = bValue;
			if( debugMode ) 
				std::cerr << "capDlogPreferencesArea->getB(\"DLogUseTargetInSim\", " << GenericDlog::UseTargetInSimMode << ")" << std::endl;
		}
		catch( Cosmos::RuntimeError &err )
		{
			GenericDlog::UseTargetInSimMode = false;
			std::cerr << "CAP Error: DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim: " << std::endl << err.what() << std::endl << ", Defaulting to " << UseTargetInSimMode << std::endl;	
		}
		catch( ... )
		{
			GenericDlog::UseTargetInSimMode = false;
			std::cerr << "CAP Error: DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim: Unknown error detected, Defaulting to " << UseTargetInSimMode << std::endl;
		}  
	}
	else
	{
		GenericDlog::UseTargetInSimMode = false;
	}
}

// Return the test ID offset, within the current test title
unsigned int GenericDlog::getTestID() {
	return testID;
}

// Return the final test ID, which will be put into the STDF file.
unsigned int GenericDlog::getEffectiveTestID()
{
	// The effective ID is the sum of:
	// The first part is Controlled by DLog() and setTestID() parameters
	unsigned int ID = getTestID();
	// The second part is from the testID Registry, based on the TestTitle
	ID += startTestID;    
	// The (obsolete) third part was for unique test ID's
	// which were based on slot and channel,
	return ID;
}

// Needed to get "Datalog target value when simulating" option
static LTXC::Cosmos::CapArea::Pointer capDatalogPreferencesArea;

void GenericDlog::initialize()
{
	setPrecision();
	setValueWidth();

	const char *dbug = getenv("DCV_DATALOG_DEBUG");
	debugMode = dbug ? (1 | atoi(dbug)) : 0;

	// determine if the tester is in simulation mode
	IsSimMode = LTXC::Core::TesterBusIf().isSimMode();

}

////////////////////////////////////////////////////////////

// DLog() : New version for Unison
//   Use this overload for both Integers and Floats
// Returns true on pass, false upon fail.

bool GenericDlog::DLog(
   int                   testINumber,
   int                   slot,
   int                   channel,
   double                value,
   double                tgt,
   double                loLimit,
   double                hiLimit,
   DCV::DLOG_SCALE_ENUM  scale,
   DCV::DLOG_UNIT_ENUM   baseUnit,
   const char           *comment,
   int                   numDigits,
   DCV::STDF_RATIO_ENUM  stdfRatio
)
{
	// Properties of the measurement currently being logged:
	GenericMeasurement meas;

	setTestID(testINumber);
	setPrecision(numDigits);

	meas.Slot            = slot;
	meas.Channel         = channel;
	meas.unitEnum        = baseUnit;
	strncpy(meas.breakpointMsg, comment ? comment : "", sizeof(meas.breakpointMsg));

	meas.integerMode     = (baseUnit == DLOG_UNIT_INT);
	meas.integerMode    |= (baseUnit == DLOG_UNIT_HEX16);
	meas.integerMode    |= (baseUnit == DLOG_UNIT_HEX32);
	meas.integerMode    |= (baseUnit == DLOG_UNIT_BOOL);

	meas.disableScaling  = meas.integerMode;
	meas.disableScaling |= (baseUnit == DLOG_UNIT_NONE);
	meas.disableScaling |= (baseUnit == DLOG_UNIT_DEGREE);
	meas.disableScaling |= (baseUnit == DLOG_UNIT_RPM);
	meas.disableScaling |= (baseUnit == DLOG_UNIT_PPM);
	meas.disableScaling |= (baseUnit == DLOG_UNIT_PERCENT);
	meas.disableScaling |= (baseUnit == DLOG_UNIT_DB);
	meas.disableScaling |= (baseUnit == DLOG_UNIT_DBM);
	meas.disableScaling |= (baseUnit == DLOG_UNIT_DBC);

	meas.scale = (meas.disableScaling) ? DLOG_SCALE_NONE : scale;

	// Datalog the target value when simulating if specified by SMC+ via CAP
	if( IsSimMode && UseTargetInSimMode )
	{
		meas.actual = tgt;
	}
	else
	{
		meas.actual = value;
	}

	if (meas.unitEnum == DLOG_UNIT_BOOL) {
		meas.target = TR_NO_FLOAT;
		meas.loLim  = TR_NO_FLOAT;
		meas.hiLim  = TR_NO_FLOAT;
	} else {
		meas.target = tgt;
		meas.loLim  = loLimit;
		meas.hiLim  = hiLimit;
	}

	meas.stdfRatio = stdfRatio;  // used in logStdf()

	return displayMeasurement(meas);

} // end DLog(testID,slot,chan,value,tgt,lo,hi,scaling,baseUnit,comment,numDigits,stdfRatio)

////////////////////////////////////////////////////////////
// DLog() - Unison replacement for tester->DLog();
// * Parameters are in the same order as StiTesterApi::DLog().
// Algorithm:
// * Convert STI_UNITS to DLOG_UNIT_ENUM,
// * Use default values for numDigits and stdfRatio,
// * Call the above method (marked New version for Unison)

bool GenericDlog::DLog (
	int          testINumber,
	const char  *comment1,
	double       value,
	double       minVal,
	double       maxVal,
	STI_UNITS    units,
	const char  *comment2,
	int          slot,
	int          chan)
{
	DLOG_UNIT_ENUM unitEnum = DiagNotation::StiUnit_to_DlogUnit(units);
	char buf[DCV::MAX_DLOG_COMMENT_LEN];
	const char *comment = DiagNotation::concatenateStrings(buf, sizeof(buf), comment1, comment2, ":");

	// Datalog the target value when simulating if specified by SMC+ via CAP
	if( IsSimMode && UseTargetInSimMode )
	{
		value = (maxVal+minVal)/2.0;
	}

	bool retval = DLog(
		/* int                   testINumber */ testINumber,
		/* int                   slot        */ slot,
		/* int                   channel     */ chan,
		/* double                value       */ value,
		/* double                tgt         */ TR_NO_FLOAT,
		/* double                loLimit     */ minVal,
		/* double                hiLimit     */ maxVal,
		/* DCV::DLOG_SCALE_ENUM  scale       */ DLOG_SCALE_AUTO,
		/* DCV::DLOG_UNIT_ENUM   baseUnit    */ unitEnum,
		/* const char           *comment     */ comment
		/* int                   numDigits   */ /* default */
		/* DCV::STDF_RATIO_ENUM  stdfRatio   */ /* default */
	);
	return retval;
}

////////////////////////////////////////////////////////////
// DLog() - similar to above but accepts std::strings
// * Parameters are in the same order as StiTesterApi::DLog().
// Implemented by calling the above method

bool GenericDlog::DLog (
	int          testINumber,
	std::string  comment1,
	double       value,
	double       minVal,
	double       maxVal,
	STI_UNITS    units,
	std::string  comment2,
	int          slot,
	int          chan)
{
	bool retval = DLog (testINumber, comment1.c_str(),
		value, minVal, maxVal,
		units, comment2.c_str(), slot, chan);
	return retval;
}

////////////////////////////////////////////////////////////
// DLogPassMessage() / DLogFailMessage()
// See comments in genericDlog.h
//
// Implemented by calling DLog() DLOG_UNIT_BOOL,
// with true (=pass) for the value, or false (=fail) for DLogFailMessage()

bool GenericDlog::DLogFailMessage(int slot, int chan, int testId, const char *msg1, const char *msg2)
{
	char buf[DCV::MAX_DLOG_COMMENT_LEN];
	const char *msg = DiagNotation::concatenateStrings(buf, sizeof(buf), msg1, msg2, ":");
	return DLog(testId, slot, chan, false,
		TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DLOG_SCALE_NONE, DLOG_UNIT_BOOL, msg);
}

bool GenericDlog::DLogPassMessage(int slot, int chan, int testId, const char *msg1, const char *msg2)
{
	char buf[DCV::MAX_DLOG_COMMENT_LEN];
	const char *msg = DiagNotation::concatenateStrings(buf, sizeof(buf), msg1, msg2, ":");
	return DLog(testId, slot, chan, true,
		TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DLOG_SCALE_NONE, DLOG_UNIT_BOOL, msg);
}

bool GenericDlog::DLogAbortMessage(int slot, int chan, int testId, const char *msg1, const char *msg2)
{
	char buf[DCV::MAX_DLOG_COMMENT_LEN];
	const char *msg = DiagNotation::concatenateStrings(buf, sizeof(buf), msg1, msg2, ":");
	DiagSummaryReport::create()->DCV::DiagSummaryReport::setSlotState(slot, DCV::DiagAborted);
	return DLog(testId, slot, chan, true,
		TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DLOG_SCALE_NONE, DLOG_UNIT_BOOL, msg);
}

bool GenericDlog::DLogAbortTaskMessage(int slot, int chan, int testId, const char *what , const char *taskName)
{
	DCV::GenericDlog::DLogAbortMessage(slot, chan, testID, "Exception in DCV Task", taskName);
	DCV::GenericDlog::DLogTestMessage(1, "\nDetail: %s", what);
	time_t timeNow = time(0);
	char timeStr[30];
	ctime_r(&timeNow,timeStr);
	DCV::GenericDlog::DLogTestMessage(1, "\nSkipping to next task - %s", timeStr);
	return TRUE;
}


////////////////////////////////////////////////////////////

// displayMeasurement(meas)
// This method makes all pass/fail decisions for all DCV dataloggers.
// It also makes the breakpoint decisions,
// logs the output (dataviewer, ascii, STDF, and CSV),
// throws an exception when RESET has been pushed,
// updates the summary, and stops at breakpoints.
//
// This method has a special case for connect_ck
// (it calls DiagCriteriaInt::equal(), which calls this method),
// which changes the summary from DiagNotRun to DiagUntested.
// Special case:
//   actual  == TR_NO_INT, and
//   target  == TR_NO_INT, and
//   slot    != TR_NO_INT, and
//   channel == 0
// Note the special case has (actual == target), which is normally
// a pass, but it is downgraded from DiagPass to DiagUntested.

bool GenericDlog::displayMeasurement(GenericMeasurement &meas)
{
	meas.TestID    = getEffectiveTestID();
	meas.diagState = DiagPass; // Assume pass

	if (isnan(meas.actual)) {
		meas.diagState = DiagFail; // NaN always fails
	}

	if (isnan(meas.loLim )) {
		if (debug_build) DLogTestMessage(1,
			"DCV::DLog Error in testID %u: Low Limit is NaN", meas.TestID);
		meas.diagState = DiagFail; // NaN always fails
	}
	if (isnan(meas.hiLim )) {
		if (debug_build) DLogTestMessage(1,
			"DCV::DLog Error in testID %u: High Limit is NaN", meas.TestID);
		meas.diagState = DiagFail; // NaN always fails
	}
	if (isnan(meas.target)) {
		if (debug_build) DLogTestMessage(1,
			"DCV::DLog Error in testID %u: Target is NaN", meas.TestID);
		meas.diagState = DiagFail; // NaN always fails
	}

	if (meas.isValid(meas.target) && (meas.loLim == TR_NO_FLOAT) && (meas.hiLim == TR_NO_FLOAT))
	{
		// Target was specified, but no High or Low limit; use the target as both limits
		// This is intended for register tests, where the value must be exact
		meas.loLim = meas.target;
		meas.hiLim = meas.target;
	}

	if (meas.unitEnum == DLOG_UNIT_BOOL)
	{
		// Boolean (Pass/Fail) has no value, no target, nolimits, just a comment.
		//           "Fail  TestID  Slot Chan "
		//     pass: "    1234567890   2   1 Message"
		//     fail: "-F- 1234567890   2   1 Message"
		// The passed-in actual value is not printed,
		// however it directly controls the "-F-" (0 = fail, non-zero = pass)
		//
		// Note: if the message string is empty, nothing will be printed to the dataviewer,
		// it will simply update the pass/fail status.
		if (meas.actual == 0)
			meas.diagState = DiagFail;
		meas.actual    = TR_NO_FLOAT;
	}
	else if ( (meas.integerMode) &&
	     !meas.isValid(meas.actual) &&
		 (meas.Slot != TR_NO_INT) &&
		 (meas.Channel == 0))
	{
		// Special case to change summary state from DiagNotRun to DiagUntested
		// integerMode is set by DLOG_UNIT_INT or DiagCriteriaInt
		// !isValid(actual) is set by TR_NO_INT (or TR_NO_FLOAT or nan or INFINITE)
		meas.diagState = DiagUntested;
	}
	else if (!meas.isValid(meas.actual))
	{
		meas.diagState = DiagFail;
	}
	else if ((meas.unitEnum == DLOG_UNIT_HEX16) ||
	         (meas.unitEnum == DLOG_UNIT_HEX32))
	{

		// Compare HEX as unsigned long long (64 bit)
		unsigned long long val = DiagNotation::roundDoubleToULL(meas.actual, meas.unitEnum);
		unsigned long long lo  = DiagNotation::roundDoubleToInt(meas.loLim,  meas.unitEnum);
		unsigned long long hi  = DiagNotation::roundDoubleToInt(meas.hiLim,  meas.unitEnum);
		unsigned long long tgt = DiagNotation::roundDoubleToInt(meas.target, meas.unitEnum);

		// SPR 129267 - don't cast TR_NO_FLOAT, nan, or inf
		if (meas.isValid(meas.actual)) {
			meas.actual = static_cast<double>(val);
		}

		if (meas.isValid(meas.loLim )) {
			meas.loLim  = static_cast<double>( lo);
			if (val < lo) {
				meas.diagState = DiagFail;
			}
		}

		if (meas.isValid(meas.hiLim )) {
			if (hi > UINT_MAX) {
				// Upper limit still has more then 32 bits.
				hi = UINT_MAX;
			}
			meas.hiLim  = static_cast<double>( hi);
			if (val > hi) {
				meas.diagState = DiagFail;
			}
		}

		if (meas.isValid(meas.target)) {
			meas.target = static_cast<double>(tgt);
		}

	}
	else if (meas.integerMode)
	{

		// Compare DLOG_UNIT_INT as long long (signed 64 bit integer)

		long long val = DiagNotation::roundDoubleToLL (meas.actual, meas.unitEnum);
		int       lo  = DiagNotation::roundDoubleToInt(meas.loLim,  meas.unitEnum);
		int       hi  = DiagNotation::roundDoubleToInt(meas.hiLim,  meas.unitEnum);
		int       tgt = DiagNotation::roundDoubleToInt(meas.target, meas.unitEnum);

		// SPR 129267 - don't cast TR_NO_FLOAT, nan, or inf
		if (meas.isValid(meas.actual)) {
			// Note: Any actual value with more than 32-bits will fail.
			meas.actual = static_cast<double>(val);
		}

		if (meas.isValid(meas.loLim )) {
			meas.loLim  = static_cast<double>( lo);
			if (val < lo) {
				meas.diagState = DiagFail;
			}
		}

		if (meas.isValid(meas.hiLim )) {
			meas.hiLim  = static_cast<double>( hi);
			if (val > hi) {
				meas.diagState = DiagFail;
			}
		}

		if (meas.isValid(meas.target )) {
			meas.target = static_cast<double>( tgt);
		}
	}
	else
	{
		// Compare as double
		if (meas.isValid(meas.loLim) && (meas.actual < meas.loLim))
		{
			meas.diagState = DiagFail;
		}
		if (meas.isValid(meas.hiLim) && (meas.actual > meas.hiLim))
		{
			meas.diagState = DiagFail;
		}

	}
	
	std::ostringstream why;
	bp_breakOnThisMeasurement = DecideToBreak(meas, why);

	// Apply the Dataviewer FailsOnly filter
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	bool filt_enabled = vp->filtered(meas);

	// Send to DataViewer
	if (filt_enabled || bp_breakOnThisMeasurement)
	{
		vp->displayMeasurement(meas);
	}
	// Send to Ascii file
	// asciiFile.display();

	// Send to STDF file
	if ( !meas.integerMode) {
		logStdf(meas); // Integers are not stored in the STDF file
	}

	// Trip up breakpoints before bumping test id.
	if (bp_breakOnThisMeasurement)
	{
		if (!why.str().empty()) {
			why << std::endl;
		}
		if ( meas.breakpointMsg[0] ) {
			why << meas.breakpointMsg << std::endl;
		}
		// There is no need to check reset before Breakpoint().
		// Breaktool checks reset constantly and returns.
		Breakpoint(why.str());
	}

	incrementTestID();
	setSummary(meas);
	if (DcvDlogControl::GetResetPushed()) {
        // CWLEE std::cout << "Throw DcvResetException" << "  tid=" << pthread_self() << std::endl;
		throw DCV::DcvResetException("DCV::DLog() : RESET");
	}
	return !meas.failed();

} // end GenericDlog::displayMeasurement()

////////////////////////////////////////////////////////////

void GenericDlog::logStdf(GenericMeasurement &meas)
{

	bool stdfEnable = DcvDlogControl::GetStdfEnable();
	if (!stdfEnable) {
		return;
	}

	DcvSTDF *dcvstdf = DCV::DcvDlogControl::GetActiveSTDF();
	if (!dcvstdf) {
		return;
	}

	DiagSummaryReport *summaryReport = DiagSummaryReport::create();
	const std::string &progName = DcvDlogControl::GetProgramName();
	const char *titleStr = summaryReport->currentTitle();
	const char *comment = meas.eolComment();
	const char *commentPrefix10Log = "Ratio10Log";
	const char *commentPrefix20Log = "Ratio20Log";

	const char *stdf_msg; // progName / Title / comment
	char buf[DCV::MAX_DLOG_COMMENT_LEN];
	stdf_msg = DiagNotation::concatenateStrings(buf, sizeof(buf), progName.c_str(), titleStr,   "/");
	switch ( meas.stdfRatio )
	{
	case STDF_RATIO_10LOG:
		stdf_msg = DiagNotation::concatenateStrings(buf, sizeof(buf), stdf_msg, commentPrefix10Log, "/");
		break;
	case STDF_RATIO_20LOG:
		stdf_msg = DiagNotation::concatenateStrings(buf, sizeof(buf), stdf_msg, commentPrefix20Log, "/");
		break;
	default:
		break;
	}
	stdf_msg = DiagNotation::concatenateStrings(buf, sizeof(buf), stdf_msg, comment, "/");

	size_t msgLen = strlen(stdf_msg);
	if (msgLen > 255) {
		if (1) {
			printf ("DCV::Datalog Error:"
				" Length of STDF test name (%d) for testID %u exceeds STDF maximum (%d)\n%c%s%c\n",
				msgLen, meas.TestID, 255, '"', stdf_msg, '"');
		}
		buf[255] = '\0';
	}

	// -------------------handle non-linear values and limits--------------------------------------
	// Since CPK analysis assumes a guassian distribution, dB(non-linear) values need to be converted to linear 
	// values using the inverse of 10log or 20log as specified.
	// This section determines the ratio values based on the stdfRatio enum specified in the DLog statement.
	// The ratio value is always calculated to be <1 and the appropriate single sided limit is selected, so that symmetrical limits around 0 can be applied. 
	double stdf_value = meas.actual;
	double stdf_loLim = meas.loLim;
	double stdf_hiLim = meas.hiLim;
	DLOG_UNIT_ENUM stdf_unitEnum = meas.unitEnum;

	if ( (meas.stdfRatio == STDF_RATIO_10LOG) || (meas.stdfRatio == STDF_RATIO_20LOG))
	{
		double dB_Value   = meas.actual;
		double dB_Target  = meas.target;
		double dB_LoLim   = meas.loLim;
		double dB_HiLim   = meas.hiLim;

		double dB_max;
		double dB_divisor;
		if (meas.stdfRatio == STDF_RATIO_10LOG) {
			dB_max     = 3080.0;
			dB_divisor = 10.0;
		}
		else { // (meas.stdfRatio == STDF_RATIO_20LOG)
			dB_max     = 6160.0;
			dB_divisor = 20.0;
		}

		// protect from too large ratio (max 1.7e+308), and avoid comparison vs infinity (or nan)
		if (isfinite(dB_LoLim ) && (dB_LoLim  > dB_max)) dB_LoLim  = dB_max;
		if (isfinite(dB_Value ) && (dB_Value  > dB_max)) dB_Value  = dB_max;
		if (isfinite(dB_Target) && (dB_Target > dB_max)) dB_Target = dB_max;
		if (isfinite(dB_HiLim ) && (dB_HiLim  > dB_max)) dB_HiLim  = dB_max;

		if (isfinite(dB_Value )) stdf_value = pow(10.0, -fabs(dB_Value/dB_divisor));

		if (debug_build && isfinite(dB_Target))
		{
			if (dB_Target > 0.0) {
				if (!isfinite(meas.loLim) && !isnan(meas.loLim)) {
					DLogTestMessage(1, 
						"DCV::DLog() Error in testID %u: Infinite low limit is invalid when expected value (%g) is positive",
						meas.TestID, dB_Target);
				}
			}
			else { // (dB_Target <= 0.0)
				if (!isfinite(meas.hiLim) && !isnan(meas.hiLim)) {
					DLogTestMessage(1, 
						"DCV::DLog() Error in testID %u: Infinite high limit is invalid when expected value (%g) is negative",
						meas.TestID, dB_Target);
				}
			}
		}

		double stdf_tol = 0;
		if( dB_Target>0.0)
			stdf_tol = pow( 10.0, -fabs(dB_LoLim/dB_divisor) );
		else
			stdf_tol = pow( 10.0, -fabs(dB_HiLim/dB_divisor) );

		stdf_loLim = (isfinite(meas.loLim)) ? -stdf_tol : -INFINITY;
		stdf_hiLim = (isfinite(meas.hiLim)) ? +stdf_tol : +INFINITY;
		stdf_unitEnum = DLOG_UNIT_NONE;
	}
	//------------------------------------------------------
	int stdf_site (((meas.Slot    < 0) || (meas.Slot    == TR_NO_INT)) ? 1 : meas.Slot   );
	int stdf_pin  (((meas.Channel < 0) || (meas.Channel == TR_NO_INT)) ? 0 : meas.Channel);

	//------------------------------------------------------

	const char *stdf_unit = DiagNotation::getDlogUnitString(stdf_unitEnum);

	dcvstdf->LogFloat(
		/* unsigned int testID      */ meas.TestID,
		/* int          site        */ stdf_site,
		/* int          pin         */ stdf_pin,
		/* double       values      */ stdf_value,
		/* double       min_data    */ stdf_loLim,
		/* double       max_data    */ stdf_hiLim,
		/* const char  *unit        */ stdf_unit,
		/* const char  *logMsg      */ stdf_msg,
		/* bool         pinResult   */ !meas.failed(),
		/* bool                     */ meas.disableScaling);

} // end GenericDlog::logStdf()

void GenericDlog::setValueWidth(int width) {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->setValueColumnWidth(width);
}

void GenericDlog::setPrecision(int new_precision) {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->setPrecision(new_precision);
}

void GenericDlog::displayFailPinList()
{
	// TBD: Re-implement the fail pin list as a set of {slot,channel} pairs
#if 0
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->displayFailPinList();
#endif /* 0 */
}


// Display info -- use multiple times per program, saved for use in summary.
void GenericDlog::displayInfo(const char* info) 
{
	if (info) {
		DiagViewPort *vp = DiagViewPort::diagViewPort();
		vp->displayInfo(info);
	}
}

// DLogTestTitle()
// Displays a title -- use once per test
void GenericDlog::DLogTestTitle(const char* title)
{
    // Reset counter for number of dlog lines printed in DataViewer
    DiagMaxLineFilter::reset();

    // In Sim Mode read the DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim to determine if Target should be datalogged instead of the value
    SetUseTargetInSim();

    // Cancel the temporary breakpoint override
    DcvDlogControl::SetBreakpointEnable(true);

    // SPR 121577:  A null title string indicates that the caller wishes to
    // reset the max lines displayed counter (above).
    // Do not reset the max fails counter.
    if (!title) {
        return;
    }

    // Clear any temporary MaxLine and MaxFail limits
    DcvDlogControl::SetMaxLinesPerTitle(-1);
    DcvDlogControl::SetMaxFailsPerTitle(-1);

    // Reset counter for number of dlog failures printed in DataViewer
    DiagMaxFailFilter::reset();

    DiagViewPort *vp = DiagViewPort::diagViewPort();
    vp->displayTestTitle(title);
	// Avoid unnecessary post-increment of test ID.  Since we have issued a new
	// test title, there's no reason to maintain the previous increment value.
	testIDIncrement = 0;


   if (!(debugMode & DebugTestID))
   {
      testID = 0;
   }

   for (int testIdx = 0; testIDRegistry[testIdx].testName[0]; testIdx++)
   {
      if (!strncmp (title, testIDRegistry[testIdx].testName, 80))
      {
         unsigned int tmp_start = testIDRegistry[testIdx].startTestID;
         unsigned int tmp_end   = testIDRegistry[testIdx].endTestID;
         // The -1 feature is no longer supported
        if (debug_build && (debugMode & DebugTitles))
        {
          printf ("GenericDlog DCV_DATALOG_DEBUG Warning: Ignoring TestTitle '%s' (test ID %u to %u)\n",
            title, tmp_start, tmp_end-1);
          return; // Found title, ignoring it for debug
        }
        if (tmp_end <= tmp_start)
        {
          printf ("ERR in %s testID registry: end (%u) must be greater than start (%u)\n",
                  (testIDRegistry == diagRegistry) ? "system" : "local", tmp_end, tmp_start);
        }
        startTestID = tmp_start;
        endTestID   = tmp_end;
        if (strchr(title, '/')) {
          printf ("GenericDlog ERR: diagRegistry Title found in %s registry should not contain slashes: (%s)\n", 
                  (testIDRegistry == diagRegistry) ? "diag" : "local", title);
        }
        return; // Found title, used it
      }
   }

   if (debug_build) {
     // issue a warning for the non-existent TestTitle in the diagRegistry 
     printf ("GenericDlog ERR: TestTitle '%s' does not exist in the %s diagRegistry\n",
       title, (testIDRegistry == diagRegistry) ? "diag" : "local");
   }
   // Wipe out the range set by a previous title, to avoid confusing messages.
   startTestID = 0;
   endTestID   = DEFAULT_END;

} // end GenericDlog::DLogTestTitle()

//
// This is much like DLogTestTitle, except that it does not set or initialize
// anything unless there is an entry in the diag registry.
void GenericDlog::DLogSubtitle(const char* subtitle) {
    displaySubTitle(subtitle);
}
void GenericDlog::displaySubTitle(const char* subTitle)
{


    // Reset counter for number of dlog lines printed in DataViewer
    DiagMaxLineFilter::reset();

    // SPR 121577:  A null title string indicates that the caller wishes to
    // reset the max lines displayed counter (above).
    // Do not reset the max fails counter.
    if (!subTitle) {
        return;
    }

    // Reset counter for number of dlog failures printed in DataViewer
    DiagMaxFailFilter::reset();

    DiagViewPort *vp = DiagViewPort::diagViewPort();
    vp->displaySubTitle(subTitle, false /*false = deferred*/ );

   for (int testIdx = 0; testIDRegistry[testIdx].testName[0]; testIdx++)
   {
      if (!strncmp (subTitle, testIDRegistry[testIdx].testName, 80))
      {
         int tmp_start = testIDRegistry[testIdx].startTestID;
         int tmp_end   = testIDRegistry[testIdx].endTestID;
         // The -1 feature is no longer supported
        if (debug_build && (debugMode & DebugTitles))
        {
          printf ("GenericDlog DCV_DATALOG_DEBUG Warning: Ignoring SubTitle '%s' (test ID %d to %d)\n",
            subTitle, tmp_start, tmp_end-1);
          return;
        }
        if (tmp_end <= tmp_start)
        {
          printf ("ERR in %s testID registry: end (%d) must be greater than start (%d)\n",
                  (testIDRegistry == diagRegistry) ? "system" : "local", tmp_end, tmp_start);
        }
        startTestID = tmp_start;
        endTestID   = tmp_end;
        if (debug_build && strstr(subTitle, "/"))
        {
          printf ("GenericDlog ERR: diagRegistry SubTitle found in %s registry should not contain slashes: (%s)\n", 
                  (testIDRegistry == diagRegistry) ? "diag" : "local", subTitle);
        }
        testID = 0;
        return;
      }
   }

   // Do not issue a warning for a non-existent SubTitle in the diagRegistry 

} // end GenericDlog::displaySubTitle() 

void GenericDlog::displayTestSummary() {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->displayTestSummary();
}

void GenericDlog::useRegistry(DiagRegistry *localDiagRegistry)
{
   if (localDiagRegistry) {
     testIDRegistry = localDiagRegistry; // diag-specific
   }
   else {
     testIDRegistry = diagRegistry; // here (see INSTANTIATE_DIAGREGISTRY)
   }
} // end GenericDlog::useRegistry()


// TestID behavior:
//
// DeviceTestObject use cases:
//                                     saved
//                         param  uses  prev  callsCrit       increment
//                         -----  ----  ----  --------------  ---------
//   DevTestObj Constructor                0 
//   tester->DLog(  10)      10     10    10  setTestID( 10)
//   tester->DLog( 100)     100    100   100  setTestID(100)
//   tester->DLog(-100)    -100    200   200  setTestID(200)  ++testID
//   tester->DLog( -10)     -10    210   210  setTestID(210)  ++testID
//
//                                            saved  saved
//                         param  uses         next   incr
//                         -----  ----       ------  -----
// DeviceTestObject flow (above) calls GenericDlog:
//   DiagCrit Constructor     -      -            0      1
//   DiagCrit Title           -      -            0      1
//   setTestID( 10)          10      -           10      -
//   between                  -     10           11      -
//   setTestID(100)         100      -          100      -
//   between                  -    100          101      -
//   setTestID(200)         200      -          200      -
//   between                  -    200          201      -
//   setTestID(200)         210      -          210      -
//   between                  -    210          211      -
//
// Note: GenericDlog post-increments the testID
// but the saved value is never used.

// Legacy X-Series TestMethod diag:
//                                            saved  saved
//                         param  uses         next   incr
//                         -----  ----       ------  -----
//   DiagCrit Title           -      -            0      1
//   between                  -      0            1      -
//   between                  -      1            2      -
//   setTestID               -N      -            3      -
//   between                  -      3            4      -
//   setTestID(200)         200      -          200      -
//   between                  -    200          201      -
//   between                  -    201          202      -
//   setIncrement          1000      -            -   1000
//   between                  -    202         1202      -
//   between                  -   1202         1302      -
//   setTestID                0      -            0      -
//   DiagCrit Title           -      -            0      1
//   setIncrement             0      -            -      0
//   between                  -      0            0      -
//   between                  -      0            0      -
//   setTestID              -10      -            0      -
//
// Note: GenericDlog post-increments the testID
// and the saved value is used on the next between() statement.

// New use cases:
//                                                           saved  saved
//                         param  uses        callsCrit       incr   next
//                         -----  ----        --------------  ----   ----
//  generic Constructor                                          0     
//  generic->DLog(  10)      10     10        setTestID(  10)    -    10   
//  generic->DLog( 100)     100    100        setTestID( 100)    -   100
//  generic->DLog(-100)    -100    200        setTestID(-100)    -   200
//  generic->DLog( -10)     -10    210        setTestID( -10)    -   210
//
// Note: GenericDlog does not post-increment the testID (increment is zero)
// and the saved value is used on the next between() statement.

// Mixed GenericDatalog::DLog() and GenericDlog::between() use cases
//                                                           saved  saved
//                         param  uses        callsCrit       incr   next
//                         -----  ----        --------------  ----   ----
//  generic Constructor                                          0     
//  generic->DLog(  10)      10     10        setTestID(  10)    -    10   
//  generic->DLog( -10)     -10     20        setTestID( -10)    -    20
//
// Note: Mixing datalog usage within the same Title
// will get undefined testID behavior.
// (undefined = deterministic but probably not what you want)

//   Sets the increment to be applied after the next "between()".
int GenericDlog::setTestIDIncrement(int new_increment) {
	return (testIDIncrement = new_increment);
}


void GenericDlog::setTargetPresent() {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->setTargetPresent();
};

void GenericDlog::setErrorPresent() {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->setErrorPresent();
};

void GenericDlog::setAddressPresent() {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->setAddressPresent();
};

// The attribute column title and width.  Note:  width can never be less than the header
// widths.  These functions are just calls on the Singleton ViewPort.  There can never be
// two different attribute column titles in a single test.  
void GenericDlog::setAttributeColumnWidth(int width) {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp ->setAttributeColumnWidth(width);
}
void GenericDlog::setAttributeColumnTitle(const char* topLine, const char* bottomLine) {
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->setAttributeColumnTitle(topLine, bottomLine);
}

void GenericDlog::setDisplayType(DisplayType displayType_arg) {
	if (displayType_arg != DontChangeDisplay) displayType = displayType_arg;
};

// SetTestID()
// Sets the testID (=offset from the Title) to be used on the next test.
// Parameter values:
//   TR_NO_INT        : No change; use the leftover testID from last time
//   Positive or zero : Set the testID immediately
//   Negative         : Increment by the passed-in value (abs value)
//   
int GenericDlog::setTestID(int testID_arg)
{
    if (testID_arg == TR_NO_INT) {
        // Argument is TR_NO_INT.
        // No change; use the leftover testID from last time
        // (testIDIncrement, if non-zero, will be applied after the measurement)
    }
    else if (testID_arg >= 0) {
        // Argument is Positive or 0; set the ID
        testID = testID_arg;
    }
    else {
        // Negative arg = pre-increment ++testID
        // This is the old tester->Dlog() behavior
        testID += (-testID_arg); 
        testIDIncrement = 0;
    }
  
   int effectiveID = startTestID + testID;
   if ((effectiveID < startTestID) || (effectiveID >= endTestID))
   {
      // Don't print more than one copy of the error message
        DiagSummaryReport *summaryReport = DiagSummaryReport::create();
        bool alreadyPrinted = summaryReport->getTestIdOutOfRange(); 
      if (!alreadyPrinted)
      {
        printf ("GenericDlog ERR: testID %d exceeds range (%d to %d) for this test\n",
          effectiveID, startTestID, endTestID-1);
            summaryReport->setTestIdOutOfRange(); 
      }
   }
   return testID;
}

// incrementTestID(increment)
//   Immediately increments the test ID offset from the registry entry
//   Positive values: increment by that number.
//   Negative values: increment by the saved increment value
//   Note: The default parameter (-1) is negative.
//
unsigned int GenericDlog::incrementTestID(int increment)
{
   if (increment > 0)
   {
      // Positive parameter, use parameter value
      return setTestID(testID + increment);
   }

   // Negative parameter (or 0), use class member
   return setTestID(testID + testIDIncrement);
}

// Output an arbitrary printf statement

void GenericDlog::printf(const char* fmt, ...) {
   va_list ap;
   va_start(ap, fmt);
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	vp->displayTxt(fmt, ap);
   va_end(ap);
}

//
// printf function which is affected by the dlog setting in optool
void GenericDlog::dlog_printf(const char* fmt, ...) {
   va_list ap;
   va_start(ap, fmt);
    DiagViewPort *vp = DiagViewPort::diagViewPort();
    vp->displayTxtFiltered(fmt, ap);
   va_end(ap);
}

// DLogTestMessage() adds a newline character (automatically) to the format string
// (if it does not already have one).
void GenericDlog::DLogTestMessage(const int verbose, const char* fmt, ... )
{
	va_list ap;
	va_start(ap, fmt);

	DLogTestMessageV(verbose,fmt,ap);

	va_end(ap);
}

void GenericDlog::DLogTestMessageV(const int verbose, const char* fmt, va_list& ap)
{
	std::string fmtString = fmt;
	std::string::reverse_iterator rit = fmtString.rbegin();
	char lastChar = *(rit);
	if (lastChar != '\n') {
		fmtString += "\n";
	}
	fmt = fmtString.c_str();
	DiagViewPort *vp = DiagViewPort::diagViewPort();
	if (verbose) {
		vp->displayTxt(fmt, ap);
	} else {
		vp->displayTxtFiltered(fmt, ap);
	}
}

//============= diagCriteria Native break point support
void GenericDlog::bp_enableBreakPts() //enable native breakP behavior
{ 
	DcvDlogControl::SetBreakpointEnable(true);
} 
void GenericDlog::bp_disableBreakPts() //disable native breakP behavior
{ 
	DcvDlogControl::SetBreakpointEnable(false);
}

// Obsolete; use DcvDlogControl::SetBreakpointTestID(std::string testID);
void GenericDlog::bp_setBreakPtTestID(unsigned int testID)
{
	std::ostringstream idString;
	idString << testID;
	DcvDlogControl::SetBreakpointTestID(idString.str());
}

void GenericDlog::bp_setBreakPtPercentLimit(double percent)
{
	DcvDlogControl::SetBreakpointPercent(percent);
}


////////////////////////////////////////////////////////////
// DecideToBreak()
// Called after the after the pass/fail decision,
// but before the output is printed to the dataviewer.
// Does not actually stop.
// This allows the break decision to override the "Dataviewer:FailsOnly" option,
// forcing the measurement to be printed prior to the breakpoint.
//
// Algorithm:
//   BreakOnTask is the "master enable", which is "filtered out",
//      to restrict the breakpoint to selected tests.
//      With no filters, BreakOnTask breaks on all measurements.
//   BreakOnFail, BreakOnTestID, and BreakOnPercent
//      are then applied, if enabled,
//      to restrict the breakpoint to a logical "and" of all enabled conditions.

bool GenericDlog::DecideToBreak(const GenericMeasurement &meas, std::ostringstream &why)
{
	bool globalEnable = DcvDlogControl::GetBreakEnable();
	if ( !globalEnable) {
		// Breakpoints are turned off in the GUI
		return false;
	}
	bool onTask = DcvDlogControl::GetBreakOnTask();
	if ( !onTask) {
		// task->BreakPoint is disabled (SMC mode only).  
		return false;
	}

	// Restrict by pass/fail
	bool onFail = DcvDlogControl::GetBreakOnFail();
	if (onFail) {
		if (!meas.failed()) {
			return false;
		}
		why << "OnFail";
	}

	// Further restrict by TestID
	if (!DcvDlogControl::IsTestIdInBreakpointRange(meas.TestID)) {
		return false;
	}

	std::string idString(DcvDlogControl::GetBreakOnTestID());
	if (!idString.empty()) {
		if (!why.str().empty()) {
			why << ", ";
		}
		why << "On TestID " << meas.TestID;
	}

	// Further restrict by percent of limits
	double stop_on_Percent = DcvDlogControl::GetBreakOnPercent();
	if (stop_on_Percent <= 0.0) {
		return true; // no restriction
	}

	////////////////////////////////////////////////////////
	// The rest of this function handles break-on-percent
	////////////////////////////////////////////////////////

	// Can't compute percent when the limits are equal
	if (!meas.isValid(meas.actual)) {
		return true;
	}

	// Logic to handle conditions:
	//   - the actual value is TR_NO_FLOAT, nan, or inf
	//   - the target is TR_NO_FLOAT, nan, or inf
	//   - one or both limit(s) are TR_NO_FLOAT, nan, or inf
	//   - the target is not centered in the limits.

	// Can't compute percent without a value (ignore percent filter)
	if (!meas.isValid(meas.actual)) {
		return false;
	}

	// Percent is interpreted as percent from the target to the limit.
	// For example, with
	//    low limit = -2.0
	//    hi  limit = 10.0
	//    target    = 0
	//    percent   = 30.0
	// the "do not break" region is from -0.6 to +3.0
	//               
	double tgt;
	if (meas.isValid(meas.target))
	{
		tgt = meas.target;
	}
	else
	{
		// Can't compute percent with only one of (lo, hi, tgt)
		if (!meas.isValid(meas.loLim) || !meas.isValid(meas.hiLim)) {
			return false;
		}
		tgt = (meas.loLim + meas.hiLim) / 2.0;
	}

	double measError = fabs(meas.actual - tgt);
	double errPercent;
	if (!why.str().empty()) {
		why << ", ";
	}

	// Each side of the target is considered separately

	// hi-side comparison
	if (meas.isValid(meas.hiLim) && (meas.actual > tgt))
	{
		double hiRange = (meas.hiLim - tgt);
		if (hiRange >= 0.0) {
			errPercent = 100.0 * measError / hiRange;
			bool stopNow = (errPercent > fabs(stop_on_Percent));
			if (stopNow) {
				why << "Value is " << errPercent << "% " << "High";
				return true;
			}
		}
	}

	// lo-side comparison
	if (meas.isValid(meas.loLim) && (meas.actual < tgt))
	{
		double loRange = (tgt - meas.loLim); // Assume lo limit < tgt
		if (loRange >= 0.0) {
			errPercent = 100.0 * measError / loRange;
			bool stopNow = (errPercent > stop_on_Percent);
			if (stopNow) {
				why << "Value is " << errPercent << "% " << "Low";
				return true;
			}
		}
	}

	return false; // Did not exceed the percent limit

} // end GenericDlog::DecideToBreak()


////////////////////////////////////////////////////////////
// Breakpoint()
// Can be called directly by a diagnostic

void GenericDlog::Breakpoint(const std::string why, const evR_DiagLoopDef* loopDefs, int numDefs)
{
	// This makes hard-coded diag breakpoints conditional on the "OnTask" enable.
	bool onTask = DcvDlogControl::GetBreakOnTask();
	if ( !onTask) {
		return;
	}

	// Using a variable-length string to avoid char buffer[] overrun.
	std::ostringstream msg;
	const std::string &diagName = DcvDlogControl::GetProgramName();
	if ( !diagName.empty()) {
		msg << " Diag: " << diagName;
	}
	msg << std::endl;

	DiagSummaryReport *summaryReport = DiagSummaryReport::create();
	const char *titleStr = summaryReport->currentTitle();
	if (titleStr && *titleStr) {
		msg << "Title: " << titleStr << std::endl;
	}

	if ( !why.empty()) {
		msg << why;
	}

	DcvDlogControl::BreakTool(msg.str().c_str(), loopDefs, loopDefs ? numDefs : 0);

} // end GenericDlog::Breakpoint()


//===================================================================

void GenericDlog::setSummary(const GenericMeasurement &meas)
{
	DiagSummaryReport::create()->setSlotState(meas.Slot, meas.diagState); 
	std::string taskName = DcvDlogControl::GetTaskName();
	setPdbTaskResult(taskName, meas.Slot, meas.Channel, meas.failed());
}

void GenericDlog::setResultTime(std::string taskName, int Slot, time_t timeStamp)
{
	int pdbSlot = Slot;
	if ((Slot    < 0) || (Slot    == TR_NO_INT)) {
		pdbSlot = -1; // PDB uses -1 to represent "No Slot Number"
	}

	std::map<int,PdbSlotResult> &slotDataSet = PdbResult[taskName];
	PdbSlotResult &slotData = slotDataSet[pdbSlot];
	slotData.setResultTime(timeStamp);
}

void GenericDlog::setSlotCalAttr(std::string taskName, int Slot)
{
	int pdbSlot = Slot;
	if ((Slot    < 0) || (Slot    == TR_NO_INT)) {
		pdbSlot = -1; // PDB uses -1 to represent "No Slot Number"
	}

	std::map<int,PdbSlotResult> &slotDataSet = PdbResult[taskName];
	PdbSlotResult &slotData = slotDataSet[pdbSlot];
	slotData.setSlotCalAttr(true);
}

////////////////////////////////////////////////////////////
// getTaskState()
// Get combined DiagState of the current task, for all slots.
// The information is retrieved from the PdbResult structure.
DiagState GenericDlog::getTaskState()
{
	std::string taskName = DcvDlogControl::GetTaskName();
	if (taskName.empty()) {
		return DiagNotRun;      // No taskName
	}

	std::map<std::string,std::map<int,PdbSlotResult> >::iterator task_it;
	if ((task_it = PdbResult.find(taskName)) == PdbResult.end()) {
		return DiagUntested;    // No data available for this taskName
	}
	std::map<int,PdbSlotResult> &allSlotResults = (*task_it).second;

	DiagState taskState = DiagUntested;
	std::map<int,PdbSlotResult>::iterator slot_it = allSlotResults.begin();
	while ((taskState != DiagFail) && (slot_it != allSlotResults.end()))
	{
		const PdbSlotResult &slotResult = (*slot_it++).second;
		DiagState slotState = slotResult.getSlotState();
		taskState = combineDiagState(taskState, slotState);
	}

	return taskState;

} // end GenericDlog::getTaskState()


////////////////////////////////////////////////////////////
// Get combined Tm_Rslt of all repetitions of the current test title
tm_rslt GenericDlog::getTestResult()
{
	DiagSummaryReport *summaryReport = DiagSummaryReport::create();
	DiagState slotState = summaryReport->currentState();
	tm_rslt retval = Convert_DiagState_to_TmRslt(slotState);
	return retval;
}

////////////////////////////////////////////////////////////
// Get combined result of all tests for the specified slot
tm_rslt GenericDlog::getSlotResult(int slot)
{
	DiagSummaryReport *summaryReport = DiagSummaryReport::create();
	DiagState state = summaryReport->getSlotState(slot);
	tm_rslt retval = Convert_DiagState_to_TmRslt(state);
	return retval;
} // end getSlotResult(int slot)

////////////////////////////////////////////////////////////
