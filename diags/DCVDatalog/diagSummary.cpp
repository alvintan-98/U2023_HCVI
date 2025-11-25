/*************************************************************************\
* (c) Copyright 2001-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// Diagnostic Summary Report and other supporting classes
// rrvt 5/7/01

#include <set>                          // for std::set
#include <list>                         // for std::list
#include <string>                       // for std::string
#include <sstream>                      // for std::ostringstream

#include "diagSummary.hxx"

#ifdef WIN32 //added for porting to ASLX
#include <afx.h>
#include <WTypes.h>
#include <primitives.h>
#include <WinSock2.h>                   // For gethostname()
#define snprintf        _snprintf
#endif // WIN32 //added for porting to ASLX

#include "DcvDlogControl.h"

// Tester Bus header files
#include "core/testerbus/manager/InstrumentTable.h"    // for Core::InstrumentTable
#include "core/instrument_generic/generic/Instrument.h"         // for Core::Instrument
#include "cosmlib/file/FileUtil.h"   // for getBuildNumber

using namespace LTXC;
using namespace DCV;
using namespace std;

static std::list<std::string> progInfo; // for DiagSummaryReport::DLogInfo

#ifdef   WIN32
//g_DCV_TesterConfig must be initialized once for all slots
//summary output is reading board information and serial number using g_DCV_TesterConfig pointer
//
StiInstrumentConfig* g_DCV_TesterConfig = NULL;
#endif /* WIN32 */

/************************************************************************/
/* class DiagBoardInfo                                                  */
/************************************************************************/
//class DiagBoardInfo is used for printing summary output
//it contains the functionality for working with board data
//this class is like "wrapper"
//it makes easy to working with g_DCV_TesterConfig pointer
//used only for diagSummaryReport
class DiagBoardInfo
{
public:
	DiagBoardInfo(const int _slot);

private:
	int slot;
	const Core::Instrument    *m_instr  ;    // Points to TesterbusIf inventory system
	const Core::InstrumentId  *m_instrId;    // Points to ID inside the above

public:
	const char*			PartNumberString   () const;
	const char*			BoardRevisionString() const;
	const char*			SerialNumberString () const;
	const char*			BoardTypeString	   () const;
};


DiagBoardInfo::DiagBoardInfo(const int _slot)
	: slot(_slot)
	, m_instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot))
	, m_instrId(0)
{

	if (m_instr) {
		m_instrId = &m_instr->getId();
	}
#if 0
	else {
	  std::cerr << "No Instrument object found for slot " << slot << "."
		 << std::endl;
	}
#endif
}  // DiagBoardInfo::DiagBoardInfo()

const char* DiagBoardInfo::PartNumberString() const
{
    // The conditional logic here will attempt to obtain the part num info
    // first from TesterBus, and if non-existent, then from the Testscape
    // IDrivers inventory info.

	if (m_instrId) {
		return m_instrId->partNum().c_str(); // TesterBus: 974-1234-56
	}
	return "";
}

const char* DiagBoardInfo::BoardRevisionString() const
{
	if (m_instrId) {
        return m_instrId->getFullVRev().c_str();
	}
	return "";
}

const char* DiagBoardInfo::SerialNumberString() const
{
	if (m_instrId) {
		return m_instrId->serialNum().c_str();
	}
	return "";
}

const char* DiagBoardInfo::BoardTypeString() const
{
	// SPR 123546:  GetBoardTypeString with slot number as input arg can
	// distinguish between instrument type variations such as Qtmu/Qtmp
	// or Awghsb/Swghsb.
	//
#ifndef   WIN32
	if (m_instrId) {
		return m_instrId->partName().c_str();
	}
	return "";
#else  /* WIN32 */
	if (!g_DCV_TesterConfig) {
		return "";
	}
	return g_DCV_TesterConfig->GetBoardTypeString(slot);
#endif /* WIN32 */
}


/************************************************************************/
/* class DiagSummaryReport                                              */
/************************************************************************/

DiagSummaryReport* DiagSummaryReport::singleton = 0;

// Local functions
static void    printFullLine( FILE* lu = stdout);
static void    printBlankLine(FILE* lu = stdout);

// Constructor
DiagSummaryReport::DiagSummaryReport()
	: cur(NULL)
	, my_tester_name("")
	, tests()
{
}

// Returns pointer to single instance
DiagSummaryReport* DiagSummaryReport::create()
{
   if (!singleton)
      singleton = new DiagSummaryReport;
   return singleton;
}

//////////////////////////////////////////////////////////////////////////
// The constructor is removed I
// Instead of it must be used specific constructors (with specific initialization)
// for each tester type
// The constructors for each tester type are located in specific cxx files
// .\"Tester type"\"Tester type"_Summary.cxx
// For example .\reporting\DNT\DNT_Summary.cxx
//
// ASLX always uses the DNT output type, and some code in DNT_Summary.cxx is #ifdef-ed(look comments in DNT_Summary.cxx)
//////////////////////////////////////////////////////////////////////////

DiagSummaryReport::~DiagSummaryReport()
{
	  // "cur" points to one of the "tests", don't double-delete it
}

// Removes single instance of class
void DiagSummaryReport::kill()
{
   if (singleton)
   {
      delete singleton;
      singleton = 0;
   }
}


// Creates a summary node and sets current ptr (cur) to point to it.
void DiagSummaryReport::setCurrentTest(const char* Name)
{
   DiagTestSummary* previous_cur = cur;

   cur = tests.find(Name);
   if (!cur)
      cur = tests.append(Name);
   if (cur != previous_cur)
      testIdOutOfRange = false;
}

// store info message in the summary.
void DiagSummaryReport::storeInfo(const char* info)
{
   if (info)
 	 progInfo.push_back(info);
}

// store info message in the summary.
void DiagSummaryReport::printInfo(FILE* lu)
{
   if (progInfo.empty())
   {
      fprintf(lu,"	None\n\n");
      return;
   }
   for (list<string>::iterator infoIt = progInfo.begin(); infoIt != progInfo.end(); infoIt++)
   {
      const char *infoStr = (*infoIt).c_str();
	  if (infoStr)
	     fprintf(lu,"\n%s", infoStr);
   }
   fprintf(lu,"\n\n");
   progInfo.clear();
}

// Accumulate per-slot DiagState's in summary node.
void DiagSummaryReport::setSlotState(int slot, DiagState state)
{
	if (cur)
	{
		cur->setSlotState(slot, state);
		cur->setTestState(state);
	}
}


// Get combined state of all tests for the specified slot
DiagState DiagSummaryReport::getSlotState(int slot)
{
   DiagState overallState = DiagNotRun;
   DiagTestSummary* p;
   for (p = tests.startLoop(); p; p = tests.nextNode())
   {
      DiagState testStatus = p->getSlotStatus(slot);
      overallState = combineDiagState(overallState, testStatus);
      if (overallState == DiagAborted) {
         return DiagAborted; // No need to look at more
	  }
   }
   return overallState;
} // end getSlotState(int slot)

// Get combined state of all slots
DiagState DiagSummaryReport::getProgramState()
{
   DiagState overallState = DiagNotRun;
   DiagTestSummary* p;
   for (p = tests.startLoop(); p; p = tests.nextNode())
   {
      // SPR 133940
      // currentState() returns the combined test result
      // for all slots, including "slot -1" (NoSlot).
      DiagState testState = p->currentState();
      overallState = combineDiagState(overallState, testState);
      if (overallState == DiagAborted) {
         return DiagAborted; // No need to look at more
	  }
   }
   return overallState;
} // end getProgramState()


////////////////////////////////////////////////////////////
// diagStateString()
// Converts a DiagState (enum) to string form.
static const char *diagStateString(DiagState state)
{
	if (state == DiagFail)
		return "FAIL";
	if (state == DiagPass)
		return "PASS";
	if (state == DiagUntested)
		return "UNTESTED";
	if (state == DiagNotRun)
		return "NOTRUN";
	if (state == DiagAborted)
		return "ABORTED";
	if (state == DiagNotApplicable)
		return "N/A";
	return    "??";
}


////////////////////////////////////////////////////////////
// slotResultString()
// Returns the string to be placed in the slot result column.
// Strings are all 8-characters long to center them.
static const char *slotResultString(DiagState state)
{
	if (state == DiagFail)
		return " *FAIL* ";
	if (state == DiagPass)
		return "  PASS  ";
	if (state == DiagUntested)
		return "UNTESTED";
	if (state == DiagNotRun)
		return " NOTRUN ";
	if (state == DiagAborted)
		return " ABORTED";
	if (state == DiagNotApplicable)
		return "  N/A   ";
	return    "   ??   ";
}


////////////////////////////////////////////////////////////
// Display start of run.
void DiagSummaryReport::displayStart(FILE* lu /* = stdout */)
{
   fprintf(lu, "\n\n");
   printFullLine(lu);  printFullLine(lu);  printFullLine(lu);
   printBlankLine(lu); printBlankLine(lu); printBlankLine(lu);

   const std::string &progName = DcvDlogControl::GetProgramName();
   const char* p = progName.empty() ? strrchr(progName.c_str(), '_') : 0;
   ostringstream diagType;
   if (!p || !*p || !strcmp(p, "_ck")) {
      diagType << "Diagnostic";
   } else if (!strcmp(p, "_cal")) {
      diagType << "Calibration";
   } else if (!strcmp(p, "_vrf")) {
      diagType << "Verify";
   }
   if (!progName.empty()) {
	   diagType << " (" << progName << ')';
   }

   printTimeStamp(diagType.str().c_str(), "Begins",lu);
   printBlankLine(lu); printBlankLine(lu); printBlankLine(lu);
   printFullLine(lu);  printFullLine(lu);  printFullLine(lu);

   fflush(lu);
}


// Display summary
void DiagSummaryReport::displaySummary(FILE* lu /* = stdout */)
{
	const char *software_revision = DcvDlogControl::GetTargetName();
	const char *testerName        = DcvDlogControl::GetTesterName();
	const char *hostName          = DcvDlogControl::GetHostName();
	const std::string &progName   = DcvDlogControl::GetProgramName();

   // NOTE: This is only valid for X-series testers
   // SPR 125210:  The ev_ts struct is not populated correctly for the CX tester,
   // so use the evC_TesterType global var instead.

#if 0  /* evC_TesterType does not exist for ASLX, Diamond, etc. */
   if (evC_TesterType >= EVX_CX)
#endif /* evC_TesterType does not exist for ASLX, Diamond, etc. */
   {
      fprintf(lu, "\n\n********************* Result Display Format Rev 01 *****************************\n");
      printFullLine(lu);
      fprintf(lu, "\n");
	  DiagState programState = getProgramState();
#if 0  /* Needs baseline support in Unison */
	  fprintf(lu ,"%-19s %-3i\n", "Baseline", ev_ts->TesterHWConfig.GetBaseline());
#endif /* Needs baseline support in Unison */
	  fprintf(lu ,"%-19s %s\n", "Software Revision", software_revision);
	  fprintf(lu ,"%-19s %s\n", "Build Number ", (LTXC::Cosmos::FileUtil::getBuildNumber().c_str()));
	  fprintf(lu ,"%-19s %s %s\n\n", "Summary", progName.c_str(), diagStateString(programState));
	  if (strcmp(testerName, hostName)) {
		  fprintf(lu ,"%-19s %s\n", "Tester Name", testerName);
	  }
      fprintf(lu ,"%-19s %s\n", "Host Name", hostName);
      fprintf(lu, "%-19s %s\n\n", "Run Completed", getTimeStg().c_str());
      fprintf(lu ,"%-19s %s\n\n", "Support Boards", "None"); // add suporting boards here

      if ( !progInfo.empty()) {
         fprintf(lu ,"%-19s", "Program Information");
         printInfo(lu);
      }

      outputSlotSummary(lu);

      printFullLine(lu);  printFullLine(lu);
   }

   fflush(lu);
}
static const char* pinGroupName = "DiagAllPins";

//NOTE: This is only valid for X-series testers
void DiagSummaryReport::outputSlotSummary(FILE* lu)
{

	int           spaceCount;
	int           slot;
	char          line0[512];    // ----- underscores the same length as lines 1,2,3
	char          line1[512];    // 100's digit of slot number
	char          line2[512];    //  10's digit of slot number
	char          line3[512];    //   1's digit of slot number
	char          line4[512];    //
	std::string   slotInstType;
	std::string   instType;

	if (lu == NULL)
		return;

	set<int> testedSlots;
	DiagState slotStatus;

	for (slot = 0; slot < MAX_SLOT; slot++)
	{
		DiagState slotStatus = getSlotState(slot);
		if (slotStatus != DiagNotRun)
			testedSlots.insert(slot);
	}

	if (testedSlots.empty()) // All slots are DiagNotRun
		return;

	// print slot information
	fprintf (lu, "--------------------------------------------------------------------\n");
	fprintf (lu, "| Slot |  Status  |   STG FRU    | VRev  |    S/N     | Type\n");
	fprintf (lu, "--------------------------------------------------------------------\n");
	// Field width|%%%%  | %%%%%%%% | %%%%%%%%%%%%%| %%%%%%|%%%%%%%%%%% | %s
	// Typical    |   9  |   PASS   | 974-1005     | 02.DA |   11378279 | AWGHSB
	// Worst case | 255  | UNTESTED | 888-9999-1234| 003.DA| 4294967295 | LTXC_PHX_INSTRUMENT_TYPE_AWGHSB


	set<int>::iterator slotIt;
	for (slotIt = testedSlots.begin(); slotIt != testedSlots.end(); slotIt++)
	{
		slot = (*slotIt);
		slotStatus = getSlotState(slot);

		const char *slotPassFail = slotResultString(slotStatus);
		DiagBoardInfo boardInfo(slot);
		const char * typeString = boardInfo.BoardTypeString();
		fprintf (lu, "|%4i  | %8s | %-13s| %-6s|%11s | %s\n",
			slot,
			slotPassFail,
			boardInfo.PartNumberString(),
			boardInfo.BoardRevisionString(),
			boardInfo.SerialNumberString(),
			typeString);
	} // end for (slotIt)

	// End delimiter for slot-results (if any).
	fprintf (lu, "--------------------------------------------------------------------\n\n");

	int lastSlot = *(testedSlots.rbegin());
	int numLines;
	if (lastSlot > 99)
		numLines = 3;
	else if (lastSlot > 9)
		numLines = 2;
	else
		numLines = 1;

	snprintf(line0, sizeof(line0), "|-");
	snprintf(line1, sizeof(line1), "| ");
	snprintf(line2, sizeof(line2), "| ");
	snprintf(line3, sizeof(line3), "| ");
	snprintf(line4, sizeof(line4), "|-");

	// print slot number vertically in each column
	char digit_100[2];
	char digit_010[2];
	char digit_001[2];
	char slotStr[32];
	for (slotIt = testedSlots.begin(); slotIt != testedSlots.end(); slotIt++)
	{
		slot = (*slotIt);

		sprintf(slotStr, "%3d", slot);
		sprintf(digit_100, "%c", slotStr[0]);
		sprintf(digit_010, "%c", slotStr[1]);
		sprintf(digit_001, "%c", slotStr[2]);

		strcat(line0, "-");
		strcat(line1, digit_100);
		strcat(line2, digit_010);
		strcat(line3, digit_001);
		strcat(line4, "-");
	}

	spaceCount = 4 - testedSlots.size();
	for (int space = 0; space < spaceCount; space++)
	{
		strcat(line0, "-");
		strcat(line1, " ");
		strcat(line2, " ");
		strcat(line3, " ");
		strcat(line4, "-");
	}

	strcat(line0, "-|\n");
	strcat(line1, " |\n");
	strcat(line2, " |\n");
	strcat(line3, " |\n");
	strcat(line4, "-----------------------\n");

	// line0 to line4 have been prepared but not printed.
	// They will be used as follows:
	//
	// line4  |--------------------------------
	//        | Slot     | Test Title
	// line0  |----------|
	// line1  |        1 |
	// line2  |    12340 |
	// line3  | 12300328 |
	// line4  |--------------------------------
	//        | ...uuuFF | by-test summary (below)
	//        | ...   .. |
	// line4  |--------------------------------

	fprintf(lu, line4);
	fprintf(lu, "| Slot ");
	spaceCount = testedSlots.size() - 4;
	for (int space = 0; space < spaceCount; space++) {
		fprintf(lu," ");
	}
	fprintf(lu, "| Test Title\n");
	fprintf(lu, line0);

	if (numLines == 3) {
		fprintf(lu, line1);
	}
	if (numLines >= 2) {
		fprintf(lu, line2);
	}
	fprintf(lu, line3);
	fprintf(lu, line4);

	// print by-test summary
	for (DiagTestSummary* p = tests.startLoop(); p; p = tests.nextNode())
	{
		set<std::string> ApplicableInstruments;
		for (slotIt = testedSlots.begin(); slotIt != testedSlots.end(); slotIt++)
		{
			slot = (*slotIt);
			DiagBoardInfo boardInfo(slot);

			DiagState slotStatus = p->getSlotStatus(slot);
			if (slotStatus != DiagNotRun)
			{
				instType = boardInfo.BoardTypeString();
				ApplicableInstruments.insert(instType);
			}
		}

		fprintf (lu, "| ");
		for (slotIt = testedSlots.begin(); slotIt != testedSlots.end(); slotIt++)
		{
			slot = (*slotIt);
			if (ApplicableInstruments.empty())
			{
				// Untested for all slots, examples:
				// - Initialization with no datalogs
				// - Checker skipped DUT IO for all slots without marking any slot as Untested
				fprintf(lu,"u");  // Untested/Abort
				continue;
			}
			DiagBoardInfo boardInfo(slot);

			slotInstType = boardInfo.BoardTypeString();

			set<std::string>::iterator it;
			bool found = false;
			for (it = ApplicableInstruments.begin(); it != ApplicableInstruments.end(); it++)
			{
				instType = (*it);
				if (slotInstType == instType)
				{
					found = true;
					DiagState slotStatus = p->getSlotStatus(slot);
					switch (slotStatus)
					{
						case DiagNotRun:
							fprintf(lu,"u");  // Same instType in a different slot was tested
							break;
						case DiagUntested:
							fprintf(lu,"u");  // Specifically marked as Untested
							break;
						case DiagPass:
							fprintf(lu,".");  // Pass
							break;
						case DiagFail:
							fprintf(lu,"F");  // Fail
							break;
						case DiagAborted:
							fprintf(lu,"A");  // Aborted
							break;
						case DiagNotApplicable:
							fprintf(lu," ");  // N/A
							break;
					}
					break;
				} // end if (slotInstType == instType)
			} // end for (ApplicableInstruments)
			if (!found)
				fprintf(lu," ");  // not-applicable
		} // end for (slotIt)

		// pretty print
		spaceCount = 4 - testedSlots.size();
		for (int space = 0; space < spaceCount; space++)
			fprintf(lu," ");

		// print test name
		fprintf(lu," | %s\n", p->name());
	}
	fprintf(lu, line4);
	fprintf(lu,"\".\" = Pass   \"F\" = Fail   \"u\" = Untested   \"A\" = Aborted   \" \" = Not Applicable\n\n");

}


void printFullLine(FILE* lu)
{
  fprintf(lu, "********************************************************************************\n");
}


void printBlankLine(FILE* lu)
{
   fprintf(lu, "***%*s***\n", 74, "");
}

void DiagSummaryReport::printTimeStamp(const char* type, const char* event, FILE* lu)
{
   int   lngT, lngE, left, right;

   lngT = strlen(type);
   lngE = strlen(event);
   left = (66 - lngT - lngE) / 2;
   right = 66 - left - lngT - lngE;
   fprintf(lu, "***%*s%s Run %s At%*s***\n", left, "", type, event, right, "");
   std::string timeNow = getTimeStg();
   lngT = timeNow.length();  // Always exactly 24
   left = (74 - lngT) / 2;   // Always exactly 25
   right = 74 - left - lngT; // Always exactly 25
   fprintf(lu, "***%*s%s%*s***\n", left, "", timeNow.c_str(), right, "");
}

// getTimeStg = Get Time String
// Example: Mon Jan 25 17:23:33 2010 (24 characters plus terminator '\0')
// Returns an empty string "" on error.
std::string DiagSummaryReport::getTimeStg()
{
	char chTimeStg[32];
	time_t start_time = time((time_t *)NULL);
	struct tm timeNow;
	struct tm *sts = localtime_r(&start_time, &timeNow);
	if (sts) {
		strftime(chTimeStg, sizeof(chTimeStg), "%a %b %d %H:%M:%S %Y", sts);
		return chTimeStg;
	}
	return "";
}

