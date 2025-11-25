/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// This file implements the the DcvDlogControl class,
// which centralizes the DCV datalogger and its controls.

// Up to 4 outputs are available, one Immediate and 3 files:
//
//   ------------------------------------------------------------------------
//   Immediate (stdout or Dataviewer equivalent)
//     * Intent: Shows failures instantly
//       - always up to date, especially at breakpoints
//     * Logs the entire session.
//       - Definition of Session:
//         For Envision, session ends at diagnostic unload (e.g. qtmu_ck, all slots)
//         For ASLX, session is one "StartTest" (e.g. DPC_Checker, one slot)
//         For SMC, session ends when SMC exits.
//     * Single output, not per-slot or per-instrument
//     * On/Off control    (for ASLX)
//     * FailsOnly v.s All (default is failsOnly)

//   ------------------------------------------------------------------------
//   Three file outputs are available: (Ascii, CSV, STDF)
//     * All file outputs ignore "fails only" setting.
//     * Individual enables
//       - Can be temporarily enabled/disabled during run
//       - Defaults "enables" are different, see below.
//     * No "header only" files generated if no measurements are logged.
//     * Results of at least one full session will be available (if anabled)
//       - Temporary file created during run, renamed at EndOfTest()
//       - By default, output file from previous run is overwritten at EndOfTest()
//     * Option to specify output filename from within diag
//       - Default filenames are different, see below.
//     * Option to apply timestamp at EndOftest()
//       - Uses strftime format string for flexiblity
//         (e.g. For ASLX: "_%Y-%m-%d %H:%M:%S_x")
//       - Preserves multiple runs (ASL convention)

//   ------------------------------------------------------------------------
//   Ascii file:
//     * Intent: Use at breakpoint to compare new value against saved values.
//     * Must be up to date at breakpoints.
//     * Automatically enabled at every StartTest
//     * One output file per session to reduce filename clutter.

//   ------------------------------------------------------------------------
//   STDF file:
//     * Intent: Post-session Cpk analysis (floating-point only)
//     * Binary file, no known tools available to read at breakpoints.
//     * Automatically enabled at every StartTest
//     * Integer datalogs (e.g. register read/writes) are not saved
//     * Default: One output file per diag (e.g. qtmu_cal)
//     * Option to supports multiple output files per diag
//       - Diag (e.g. the SMC XLM file) selects the current output file, by name

//   ------------------------------------------------------------------------
//   CSV file:
//     * Intent: Breakpoint or post-session debugging
//     * Must be up to date at breakpoints.
//     * Excel-compatible format (also human readable)
//       - Compatible with text editors, grep, perl, etc.
//       - Number of output columns does not change.
//       - Definition of output columns does not change.
//       - No target or error columns.
//       - Values are not scaled (e.g. 0.0005, not 500uV).
//       - Fields and units are in separate columns (0.0005,V,0.01,A).
//     * Automatically disabled at every StartTest.
//       - Enable from within diag (e.g. use char parameter)
//     * Integer datalogs (e.g. register read/writes) are not saved
//     * Default: One output file per session ("diagnostics.csv")
//     * Option to supports multiple output files
//       - Diag (e.g. the SMC XLM file) selects the current output file, by name

//   File Naming features:
//   -------------------------
//     Set Output directory
//     Set programName

#ifndef   WIN32
#include <unistd.h>                     // For gethostname()

#else  /* WIN32 */
#include <Windows.h>
#endif /* WIN32 */

#include "DcvDlogControl.h"
#include "genericDlog.h"
#include "DcvSTDF.h"                    // For class DcvSTDF
#include "diagViewPort.hxx"
#include <ctype.h>                      // for isDigit()
#include <string>                       // for std::string
#include <sstream>                      // for std::ostringstream
#include <sys/types.h>                  // for regex, regexec
#include <regex.h>                      // for regex, regexec

#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "testerbus/manager/InstrumentTable.h"    // for Core::InstrumentTable
#include "instrument_generic/generic/Instrument.h"      // for Core::Instrument

#include <cstring>
#include <cstdlib>

using std::string;
using namespace LTXC;
using namespace DCV;

string   DcvDlogControl::m_output_directory;  // Directory only, with trailing /
string   DcvDlogControl::m_stdfName;          // Caller-specified STDF Filename (no timestamp, no .extension)
string   DcvDlogControl::m_progName;          // Name of .una or top-level task group (minus .una)
string   DcvDlogControl::m_taskName;          // Name of current task
int DcvDlogControl::m_taskCalInterval = 0;           

#ifndef   WIN32
bool     DcvDlogControl::m_asciiEnable          = false;
bool     DcvDlogControl::m_TimestampEnable      = false;
string   DcvDlogControl::m_asciiTimestampFormat = "";
string   DcvDlogControl::m_csvTimestampFormat   = "";
string   DcvDlogControl::m_stdfTimestampFormat  = "_%Y-%m-%d_%H.%M.%S";
#else  /* WIN32 */
bool     DcvDlogControl::m_asciiEnable          = true;
bool     DcvDlogControl::m_TimestampEnable      = true;
string   DcvDlogControl::m_asciiTimestampFormat = "_%Y-%m-%d %H.%M.%S_x";
string   DcvDlogControl::m_csvTimestampFormat   = "_%Y-%m-%d %H.%M.%S_x";
string   DcvDlogControl::m_stdfTimestampFormat  = "_%Y-%m-%d %H.%M.%S_x";
#endif /* WIN32 */

string   DcvDlogControl::m_tester_type;
string   DcvDlogControl::m_testerName;
string   DcvDlogControl::m_targetName;
string   DcvDlogControl::m_hostName;

FILE    *DcvDlogControl::m_activeAscii;
FILE    *DcvDlogControl::m_activeCSV;
DcvSTDF *DcvDlogControl::m_activeSTDF;

bool     DcvDlogControl::m_enableDeferredSubtitles(true);

// bp == Breakpoint
bool          DcvDlogControl::bp_temporary_Disable;
std::string   DcvDlogControl::bp_testId;
double        DcvDlogControl::bp_percent;
bool          DcvDlogControl::bp_OnThisTask; // SMC+ only
////////////////////////////////////////////////////////////
// Callback functions for OS-specific datalog and breakpoint control

bool           (*DcvDlogControl::m_GetResetPushed)();     // Has Reset been pushed?
DCV::DlogLevel (*DcvDlogControl::m_GetDlogLevel)();       // Datalog On/FailsOnly/Off
bool           (*DcvDlogControl::m_GetBinaryDlog)();      // Dlog to STDF
int            (*DcvDlogControl::m_GetMaxFailsPerTitle)(); // max fails to display per task
int            (*DcvDlogControl::m_GetMaxLinesPerTitle)(); // max lines to display per task
bool           (*DcvDlogControl::m_GetHaltOnFail)();      // halt execution on fail

bool           (*DcvDlogControl::m_GetBreakEnable)();     // Global Breakpoint Enable
bool           (*DcvDlogControl::m_GetBreakOnFail)();     // break on fail enable
double         (*DcvDlogControl::m_GetBreakOnPercent)();  // Multiplier for spec limits
std::string    (*DcvDlogControl::m_GetBreakOnTestID)();   // break on TestID range
bool           (*DcvDlogControl::m_GetBreakOnTask)();     // Break on defined Task/s

// Function which is called at breakpoints
void           (*DcvDlogControl::m_BreakpointLaunchBreakTool)(const char *bpText, const evR_DiagLoopDef *loopDefs, const int& loopSize);

const std::string & (*DcvDlogControl::m_GetDiagName)();   // Gets top-level task group name
const std::string   (*DcvDlogControl::m_GetTaskName)();   // Gets task name
const std::string & (*DcvDlogControl::m_GetStdfName)();   // Gets STDF name from .xml file


////////////////////////////////////////////////////////////
// Methods to register the OS-specific callback methods.

void DcvDlogControl::SetCallback_GetResetPushed     (bool           (*ptr_GetResetPushed)()     ) {
	m_GetResetPushed = ptr_GetResetPushed;
}

void DcvDlogControl::SetCallback_GetDlogLevel       (DCV::DlogLevel (*ptr_GetDlogLevel)()       ) {
	m_GetDlogLevel       = ptr_GetDlogLevel;
}
void DcvDlogControl::SetCallback_GetBinaryDlog      (bool           (*ptr_GetBinaryDlog)()      ) {
	m_GetBinaryDlog      = ptr_GetBinaryDlog;
}


void DcvDlogControl::SetCallback_GetBreakEnable     (bool           (*ptr_GetBreakEnable)()     ) {
	m_GetBreakEnable     = ptr_GetBreakEnable;
}
void DcvDlogControl::SetCallback_GetBreakOnFail     (bool           (*ptr_GetBreakOnFail)()     ) {
	m_GetBreakOnFail     = ptr_GetBreakOnFail;
}
void DcvDlogControl::SetCallback_GetBreakOnPercent  (double         (*ptr_GetBreakOnPercent)()) {
	m_GetBreakOnPercent  = ptr_GetBreakOnPercent;
}
void DcvDlogControl::SetCallback_GetBreakOnTestID   (std::string    (*ptr_GetBreakOnTestID)()   ) {
	m_GetBreakOnTestID   = ptr_GetBreakOnTestID;
}
void DcvDlogControl::SetCallback_GetBreakOnTask     (bool           (*ptr_GetBreakOnTask)()     ) {
	m_GetBreakOnTask     = ptr_GetBreakOnTask;
}
void DcvDlogControl::SetCallback_LaunchBreakTool    (
	void (*ptr_BreakpointBIF)(const char *bpText, const evR_DiagLoopDef *loopDefs, const int& loopSize) )
{
	m_BreakpointLaunchBreakTool = ptr_BreakpointBIF;
}

void DcvDlogControl::SetCallback_GetDiagName        (const std::string & (*ptr_GetDiagName)()        ) {
	m_GetDiagName        = ptr_GetDiagName;
}
void DcvDlogControl::SetCallback_GetTaskName        (const std::string   (*ptr_GetTaskName)()        ) {
	m_GetTaskName        = ptr_GetTaskName;
}
void DcvDlogControl::SetCallback_GetStdfName        (const std::string & (*ptr_GetStdfName)()        ) {
	m_GetStdfName        = ptr_GetStdfName;
}

////////////////////////////////////////////////////////////
// Functions to control datalog and breakpoints

////////////////////////////////////////////////////////////
// ResetWasPushed()
//   Replaces (tr_sp->reset_flag != EVs_RUN_MODE)
//	 #define RESET_PUSHED DcvDlogControl::ResetWasPushed()

bool DcvDlogControl::GetResetPushed()
{
	return m_GetResetPushed && (*m_GetResetPushed)();
}

////////////////////////////////////////////////////////////
// GetDlogLevel() - On/Off/FailsOnly

DCV::DlogLevel DcvDlogControl::GetDlogLevel()
{
	DCV::DlogLevel retval = DCV::DLOG_ON_FAIL; // Default
	if (m_GetDlogLevel) {
		retval = (*m_GetDlogLevel)();
	}
	return retval;
} // end DcvDlogControl::GetDlogLevel()

////////////////////////////////////////////////////////////
// bool        GetBinaryDlog();        // Enable Dlog to STDF

////////////////////////////////////////////////////////////
// GetMaxFailsPerTitle() - max fails to display per title

int DcvDlogControl::m_MaxFailsPerTitle(-1); // default is -1 (no limit)
int DcvDlogControl::GetMaxFailsPerTitle()
{
	int retval = m_MaxFailsPerTitle;
	if (m_GetMaxFailsPerTitle) {
		retval = (*m_GetMaxFailsPerTitle)();
	}
	return retval;
} // end DcvDlogControl::GetMaxFailsPerTitle()

void DcvDlogControl::SetMaxFailsPerTitle(int maxFails)
{
	m_MaxFailsPerTitle = maxFails;
} // end DcvDlogControl::SetMaxFailsPerTitle()

////////////////////////////////////////////////////////////
// GetMaxLinesPerTitle() - max lines to display per title

int DcvDlogControl::m_MaxLinesPerTitle(-1); // default is -1 (no limit)
int DcvDlogControl::GetMaxLinesPerTitle()
{
	int retval = m_MaxLinesPerTitle;
	if (m_GetMaxLinesPerTitle) {
		retval = (*m_GetMaxLinesPerTitle)();
	}
	return retval;
} 
// end DcvDlogControl::GetMaxLinesPerTitle()

void DcvDlogControl::SetMaxLinesPerTitle(int maxLines)
{
	m_MaxLinesPerTitle = maxLines;
} // end DcvDlogControl::SetMaxLinesPerTitle()

////////////////////////////////////////////////////////////
// bool EnableDeferredSubtitles() - enable or disable deferred subtitles
void DcvDlogControl::EnableDeferredSubtitles(bool enable)
{
	m_enableDeferredSubtitles = enable;
} 
// end DcvDlogControl::EnableDeferredSubtitles()

////////////////////////////////////////////////////////////
// bool GetDeferredSubtitleEnable()
// returns true if deferred subtitles are enabled
bool DcvDlogControl::GetDeferredSubtitleEnable()
{
	return m_enableDeferredSubtitles;
} 
// end DcvDlogControl::GetDeferredSubtitleEnable()

////////////////////////////////////////////////////////////

bool     DcvDlogControl::m_csvEnable   = false;
bool     DcvDlogControl::m_stdfEnable  = true;

DcvSTDF *DcvDlogControl::GetActiveSTDF()
{
	if (!m_stdfEnable) {
		return NULL;
	}
	if (!m_activeSTDF) {
		m_activeSTDF = new DcvSTDF();
	}
	return m_activeSTDF;
}


// STDF datalog file control
void DcvDlogControl::SetStdfEnable(bool enabled)
{
	// Disables are assumed temporary.
	// The file, if any, is left open for later use.
	m_stdfEnable = enabled;
}

bool DcvDlogControl::GetStdfEnable()
{
	return m_stdfEnable;
}

// Ascii Datalog file control
void DcvDlogControl::SetAsciiEnable(bool enabled)
{
	// Disables are assumed temporary.
	// The file, if any, is left open for later use.
	m_asciiEnable = enabled;
}

bool DcvDlogControl::GetAsciiEnable()
{
	return m_asciiEnable;
}


void DcvDlogControl::SetTimestampEnable(bool enabled)
{
	if (m_TimestampEnable != enabled) {
		if (m_activeSTDF) {
			m_activeSTDF->close_and_rename();
			delete m_activeSTDF; // Forces creation of a new stdf_map
			m_activeSTDF = 0;
		}
		DiagViewPort* view = DiagViewPort::diagViewPort();
		view->CloseAndRenameAscii();
	}
	m_TimestampEnable = enabled;
}

bool DcvDlogControl::GetTimestampEnable()
{
	return m_TimestampEnable;
}


string DcvDlogControl::GetAsciiTimestampString()
{
	if (m_TimestampEnable)
		return GetTimeString(m_asciiTimestampFormat.c_str());
	return "";
}


string DcvDlogControl::GetStdfTimestampString()
{
	if (m_TimestampEnable)
		return GetTimeString(m_stdfTimestampFormat.c_str());
	return "";
}


string DcvDlogControl::GetTimeString(const char *fmt)
{
	char chTimeStg[128];
	time_t timeNow = time((time_t *)NULL);
	struct tm resultBuf;
	struct tm *sts = localtime_r(&timeNow, &resultBuf);
	if (sts && fmt && *fmt) {
		strftime(chTimeStg, sizeof(chTimeStg), fmt, sts);
	} else {
		chTimeStg[0] = '\0';
	}
	return chTimeStg;
}

// Currently only one STDF file can be open at a time,
// selecting a different name or directory closes the old file.

void DcvDlogControl::SetDirectoryName(const string &dir)
{
	if (dir != m_output_directory) {
		if (m_activeSTDF) {
			m_activeSTDF->close_and_rename();
		}
		DiagViewPort* view = DiagViewPort::diagViewPort();
		view->CloseAndRenameAscii();
	}

	m_output_directory = dir;
}

const string &DcvDlogControl::GetDirectoryName()
{
#ifndef   WIN32
	if (m_output_directory.empty())
	{
		const char *sysname = GetTesterName();
		const char *ltxhome = getenv("LTXHOME");
		if (!ltxhome) {
			ltxhome = "/opt/ltx";
		}
		string checker_dlog_dir(ltxhome);     // - /opt/ltx
		checker_dlog_dir += "/testers/";      // - /opt/ltx/testers/
		checker_dlog_dir += sysname;          // - /opt/ltx/testers/ca-dcvlx
		checker_dlog_dir += "/checker_dlog/"; // - /opt/ltx/testers/ca-dcvlx/checker_dlog
		SetDirectoryName(checker_dlog_dir);
	}
#endif /* WIN32 */
	return m_output_directory;
}

void DcvDlogControl::SetStdfName(const string &stdfbase)
{
	// TBD: should we close the old CSV and Ascii files
	// when the filename changes?
	m_stdfName = stdfbase;

	if (m_activeSTDF) {
		// Close and rename the STDF files when the basename changes.
		// TODO: This should be part of an "event".
		m_activeSTDF->SetBaseName(stdfbase, 0);
	}
}


// The same BaseName's are used for the STDF, Ascii, and CSV files.
// For SMC+, the basename is in the XML file.
// For Optool, the basename is the same as the diag name
// The suffix "_SlotN_SNxxx" is appended when Timestamps are Enabled.
const std::string DcvDlogControl::GetBaseName(int slot)
{
	std::string retval;
	// Get caller-specified STDF name
	if (!m_stdfName.empty()) {
		retval = m_stdfName;
	}
	// Get STDF name from registered callback function (if any)
	else if (m_GetStdfName) {
		retval = (*m_GetStdfName)();
	}
	// No STDF specified; use the program name as the STDF name
	else {
		retval = GetProgramName();
	}
#ifndef    WIN32
	// In VisualATE, the base name already has the Slot number.
	// Legal STDF slots are 0..255
	if (m_TimestampEnable && (slot >= 0) && (slot <= 255))
	{
		char slotNum[32];
		sprintf(slotNum, "%i", slot);
		retval += "_Slot";
		retval += slotNum;
		const Core::Instrument *p_slot = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		if (p_slot) {
			const std::string serialNum = p_slot->getId().serialNum();
			retval += "_SN";
			retval += serialNum;
		}
	}
#endif /* !WIN32 */
	return retval;

} // end GetBaseName(int slot)

const char *DcvDlogControl::GetTesterType()
{
	if (m_tester_type.size() == 0)
	{
		SetTesterType(LTXC::Core::TesterBusIf().getSystemTypeName());
		if (m_tester_type.size() == 0)
		{
			return "UNKNOWN";
		}
	}
	return m_tester_type.c_str();
}

void DcvDlogControl::SetTesterType(const string &typString)
{
	if ( !typString.compare("PHX")) {
		m_tester_type = "DMDx";
		return;
	}
	m_tester_type = typString;
}

void DcvDlogControl::SetProgramName(const string &progName)
{
	m_progName = progName;
}

// For SMC+, the "program name" is the top-level task group.
// For Optool, the program name is set by DcvController
const std::string &DcvDlogControl::GetProgramName()
{
	if (m_progName.empty()) {
		if (m_GetDiagName) {
			return (*m_GetDiagName)();
		}
	}
	return m_progName;
}

void DcvDlogControl::SetTaskName(const string &taskName)
{
	m_taskName = taskName;
}

const std::string DcvDlogControl::GetTaskName()
{
	if (m_taskName.empty()) {
		if (m_GetTaskName) {
			return (m_GetTaskName)();
		}
	}
	return m_taskName;
}

void DcvDlogControl::SetTaskCalInterval(int calInterval)
{
    m_taskCalInterval = calInterval;
}

int DcvDlogControl::GetTaskCalInterval()
{
    return m_taskCalInterval;
}

const char *DcvDlogControl::GetHostName()
{
	if (m_hostName.empty()) {
		char hostname_buf[100];
		hostname_buf[0] = '\0';
		gethostname(hostname_buf, sizeof(hostname_buf));
		m_hostName = hostname_buf;
	}
	return m_hostName.c_str();
}

void DcvDlogControl::SetTesterName(const string &sysName) {
	m_testerName = sysName;
}

const char *DcvDlogControl::GetTesterName()
{
	if (m_testerName.empty()) {
		const char *ltxtester = getenv("LTX_TESTER");
		if (ltxtester) {
			SetTesterName(ltxtester);
		}
	}
	return m_testerName.c_str();
}

void DcvDlogControl::SetTargetName(const string &TargetName)
{
	m_targetName = TargetName;
}

const char *DcvDlogControl::GetTargetName()
{
	if (m_targetName.empty()) {
#ifdef    WIN32
		SetTargetName("visualATE");
#else  /* WIN32 */
		const char *tgt = getenv("TARGET_NAME");
		SetTargetName( (tgt && *tgt) ? tgt : "Unison");
#endif /* WIN32 */
	}
	return m_targetName.c_str();
}

////////////////////////////////////////////////////////////
// Breakpoint methods:

// This method provides a diagnostic breakpoint,
// conditional only on BreakEnable() and BreakOnTask().
// It uses the registered callback function (if any).
// No break occurs if there is no callback function.
// It also is used in "if" statements inside genericDlog(),
// but could be used by diags which have their own breakpoints.

void DcvDlogControl::BreakTool(const char *msg, const evR_DiagLoopDef *loopDefs, int loopSize)
{
#ifndef   WIN32
	if (m_BreakpointLaunchBreakTool)
	{
		(*m_BreakpointLaunchBreakTool)(msg, loopDefs, loopDefs ? 0 : loopSize);
	}
#else  /* WIN32 */
	// VisualATE
	// Note: System.Diagnostics is part of VisualStudio, not DCV.
	// System::Diagnostics::Debugger.Break();
	// __asm int 3;
	__debugbreak();
#endif /* WIN32 */
}

bool DcvDlogControl::SetBreakpointEnable(bool enable)
{
	// Internally, the "enable" is stored inverted as a "disable".
	bool oldEnable = !bp_temporary_Disable;
	bp_temporary_Disable = !enable;
	return oldEnable;
}

void DcvDlogControl::SetBreakpointPercent(double exceedsPercent)
{
	bp_percent = exceedsPercent;
}

// Setting the breakpoint string non-empty disables the callback.
// Set it to "" (or NULL) to release control of the breakpoint
void DcvDlogControl::SetBreakpointTestID(std::string testIdList)
{
	bp_testId = testIdList;
}

bool DcvDlogControl::GetBreakEnable()
{
	if (bp_temporary_Disable) {
		return false;
	}
	if (m_GetBreakEnable) {
		bool retVal = (*m_GetBreakEnable)();
		return retVal;
	}
	return false;
}

bool DcvDlogControl::GetBreakOnFail()
{
	if (m_GetBreakOnFail) {
		bool retVal = (*m_GetBreakOnFail)();
		return retVal;
	}
	return false;
}

double DcvDlogControl::GetBreakOnPercent()
{
	if (m_GetBreakOnPercent) {
		double retVal = (*m_GetBreakOnPercent)();
		return retVal;
	}
	return 0.0;
}

bool DcvDlogControl::GetBreakOnTask()
{
	if (bp_temporary_Disable) {
		return false;
	}
	if (m_GetBreakOnTask) {
		bool retVal = (*m_GetBreakOnTask)();
		return retVal;
	}
	return false;
}

// Break on testID
// The breakpoint string should contain one or more comma-separated ranges,
// such as 1-10, 18, 16, 14, 3000000000-4000000000
// To match, a testID must be within one of the ranges, inclusive of the end points.
// An empty string "" matches all, because breakpoint "if" statements use AND (vs OR),
// A range containing a single testID (e.g. 20) can be represented by either "20-20" or "20".
// There is no assumption that the comma-separated ranges are in ascending order.
// An inverted range (25-22) is not considered an error, but matches nothing.
bool DcvDlogControl::IsTestIdInBreakpointRange(unsigned int testID)
{
	// TODO: convert the string it to a static collection of start/end pairs.
	// TODO: Don't parse the string unless it changes.
	// TODO: Use the start/end pairs here instead of a stringstream
	const std::string idList = DcvDlogControl::GetBreakOnTestID();
	if (idList.empty()) {
		// empty string matches all
		return true;
	}
	std::stringstream idParse(idList);
	while (!idParse.eof()) {
		// skip spaces ' ' and commas ','
		char nextChar = idParse.peek();
		while ((nextChar == ' ') || (nextChar == ',')) {
			idParse >> nextChar; // discard it
			if (idParse.eof())
				return false;
			nextChar = idParse.peek();
		}
		// first number (the "12" in 12-34)
		if (!isdigit(nextChar)) {
			return false;
		}
		unsigned int rangeStart;
		idParse >> rangeStart;
		unsigned int rangeEnd(rangeStart);
		// Skip whitespace
		nextChar = idParse.peek();
		while (nextChar == ' ') {
			idParse >> nextChar; // skip whitespace
			nextChar = idParse.peek();
		}
		// Separator (the "-" in 12-34)
		if (nextChar == '-') {
			idParse >> nextChar; // skip over the '-'
			// second number (the "34" in 12-34)
			idParse >> rangeEnd;
		}
		// In this range?
		if ((rangeStart <= testID) && (testID <= rangeEnd)) {
			return true;
		}
	}
	return false;
}

const std::string DcvDlogControl::GetBreakOnTestID()
{
	if (!bp_testId.empty()) {
		return(bp_testId);
	}
	if (m_GetBreakOnTestID) {
		const std::string retVal = (*m_GetBreakOnTestID)();
		return retVal;
	}
	return "";
}

////////////////////////////////////////////////////////////

////////////////////////////////
// Output to diagnostic panel log and tester log
// Public for use by SMCEventsNotifier

void DcvDlogControl::setLogFiles(DiagState rslt, const char* progPathName)
{
	if ((rslt == DiagUntested) || !progPathName)
	{
		return;
	}

	char        progPath[1024];
	char*       progName;
	char*       p;
	char        path[1024];
	char        name[1024];
	char        line[1024];
	char        tmpname[1024];
	time_t      t        = time(0);
	struct tm   resultBuf;
	struct tm*  tm       = localtime_r(&t, &resultBuf);
	int         mon      = tm->tm_mon + 1;
	int         day      = tm->tm_mday;
	int         year     = tm->tm_year;            if (year < 1900) year += 1900;
	int         hour     = tm->tm_hour;
	int         min      = tm->tm_min;
	int         sec      = tm->tm_sec;
	char        timeStg[40];

	strcpy(progPath, progPathName);

	for (p = progPath, progName = p; *p; p++) if (*p == '/') progName = p;

	if (progName > progPath) *progName++ = 0;

	snprintf(timeStg,sizeof(timeStg), "%02i-%02i-%4i %02i:%02i:%02i", mon, day, year, hour, min, sec);

	sprintf(line, "%s %s %s\n", progPathName, (rslt == DiagFail) ? "F" : ((rslt == DiagPass) ? "P" : "H"), timeStg);

	const char *ltxhome    = getenv("LTXHOME");
	const char *ltx_tester = getenv("LTX_TESTER");
	if (!ltxhome || !ltx_tester) {
		return;
	}
	snprintf(path,sizeof(path), "%s/testers/%s/user_data/", ltxhome, ltx_tester);

	snprintf(name,sizeof(name), "%sdiag_log_1",    path);
	snprintf(tmpname,sizeof(tmpname), "%sdiag_log_1.bk",    path); 

	FILE* diag_log_1_bk = fopen(tmpname, "a+");
	if (diag_log_1_bk){
		fclose(diag_log_1_bk);
		// Clearing out test program old status run before updating.
		unlink(tmpname);
	}

	FILE* log_1 = fopen(name, "a+");
	if (!log_1){
		return; // Can't append to the diag_log_1 file
	}

	// Close it, rename it, grep contents back to original

	fclose(log_1);

	int renameError = rename(name, tmpname);
	if (renameError) {
		// Can't rename, just keep appending
		log_1 = fopen(name, "a+");
		if (log_1) {
			fputs(line, log_1);
			fclose(log_1);
		}
		return;
	}

	// The remainder of this function does the equivalent of:
	// "grep -i -v progName < tmpname > name"

	// ... open output file: "> name"
	log_1 = fopen(name, "w+");
	if (!log_1) {
		return; // Can't re-create diag_log_1
	}

	// ... open input file:  "< tmpname"
	FILE* old_log = fopen(tmpname, "r");

	// ... create and compile the regular expression
	char oldLine[1024];
	char match_Expr[1024];
	snprintf(match_Expr, sizeof(match_Expr), "\\<%s\\>", progName);
	regex_t compiled_Expr;
	regcomp(&compiled_Expr, match_Expr, REG_ICASE|REG_NOSUB);

	while ((p = fgets(oldLine, sizeof(oldLine), old_log)) != 0)
	{
		// grep -v = keep mismatching lines
		int mismatch = regexec(&compiled_Expr, oldLine, 0, 0, 0);
		if (mismatch) {
			fputs(oldLine, log_1);
		}
	}
	fclose(old_log);
	regfree(&compiled_Expr);

	fputs(line, log_1);
	fclose(log_1);

} // end setLogFiles()


////////////////////////////////////////////////////////////
// StartOfTest()
// Notifies the DCV datalogger of a "start test" event.
//
// Also generates the "Begin" block.

void DcvDlogControl::StartOfTest(const string &flowname)
{
	DiagMaxLineFilter::kill();
	DiagSummaryReport::kill();

	DiagViewPort::kill();
	DiagViewPort* view = DiagViewPort::diagViewPort();
	view->displayStart();

	// Clear the leftover registry pointer - to detect errors.
	GenericDlog::useRegistry(NULL);

	// No action is needed for STDF
	// File creation, and PIR records, are deferred to first output.

	bp_temporary_Disable = false;
	EnableDeferredSubtitles(true);
	// Clear any leftover MaxFails or MaxLines
	// (also done at every DLogTestTitle)
	SetMaxFailsPerTitle(-1);
	SetMaxLinesPerTitle(-1);
}


////////////////////////////////////////////////////////////
// EndOfTest displays the diag summary,
// and closes the Ascii file, if any.
// it also generates PRR's in the STDF file.
void DcvDlogControl::EndOfTest()
{
	GenericDlog::sendPdbTaskResults();
	DiagViewPort* view = DiagViewPort::diagViewPort();
	view->displaySummary();
	DiagViewPort::kill();

	GenericDlog::useRegistry(NULL);

	if (m_activeSTDF) {
		m_activeSTDF->EndOfTest(); // Generates PRR records
	}
}


////////////////////////////////////////////////////////////
// ExecEnd()
// Notifies the DCV datalogger of a "Unload" event.
// (Close and rename all output files)

void DcvDlogControl::ExecEnd()
{
	if (m_activeSTDF) {
		m_activeSTDF->ExecEnd(); // Close and rename
	}
}

