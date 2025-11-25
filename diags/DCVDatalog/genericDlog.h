// GenericDlog::
//   Base class for Diagnostic Criteria and other classes that support reporting from diagnostics.
// Lew Mullen 06/21/2010

#ifndef   GENERICDLOG_H
#define   GENERICDLOG_H

#include "DCVDatalog.h"             // for DCV_DATALOG_DLL
#include "DcvTypedefs.h"            // for DCV::DLOG_SCALE_ENUM, etc.
#include "ExprEnums.0"              // for tm_rslt
#include "diagRegistryClass.hxx"    // for DiagRegistry
#include "StiUnits.h"               // for STI_UNITS and TR_NO_FLOAT
#include <stdarg.h>
#include <string>                   // for std::string

enum DisplayType {
	PinDisplay,
	SlotChanDisplay,
	DontChangeDisplay
};

struct evR_DiagLoopDef; // In primitives.h

namespace DCV {

class GenericMeasurement;         // in DiagNotation.h

class DCV_DATALOG_DLL GenericDlog {

protected:
   //=========diagCriteria native breakpoint generation======================

   // These are set by DecideToBreak(), used in BreakPoint()
   // Note: controls and conditions are in class DcvDlogControl

	static bool  bp_breakOnThisMeasurement;

   //========================================================================

	static unsigned int    testID;  				  // Current test ID, offset above registry base value
	static int             testIDIncrement; 		  // Amount to increment test ID after each test
	static unsigned int    startTestID; 			  // starting test ID for the current test
	static unsigned int    endTestID;

private:
	static DisplayType displayType;
	static DiagRegistry *testIDRegistry;          // For local registry in each diag

protected:
	// displays, handles breakpoints, logs Stdf, and updates the summary 
	static bool displayMeasurement(GenericMeasurement &meas);

	void initialize();

	static bool IsSimMode;          // false by default. Set in Initialize() from TesterBus Interface
	static bool UseTargetInSimMode; // false by default.  Can be set true/false in SetUseTargetInSim() via CAP by SMC+ Preference "Datalog target value when simulating"
   
public:
	// Constructor
	GenericDlog();

	virtual ~GenericDlog();

	static void SetUseTargetInSim(); // from CAP DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim

	//////////////////////////////////////////////////////////////////
	// This is the only DLog() method needed for native Unison diags.

	static bool DLog(
		int                   testINumber,
		int                   slot,
		int                   channel,
		double                value,
		double                expected,
		double                loLimit,
		double                hiLimit,
		DCV::DLOG_SCALE_ENUM  displayScaling,
		DCV::DLOG_UNIT_ENUM   baseUnit,
		const char           *comment,
		int                   numDigits = DCV::DlogDefaultPrecision,
		DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
	);


	//////////////////////////////////////////////////////////////////
	// These 2 DLog() methods replace all varieties of StiTesterApi::DLog().
	// They are especially intended for the dpin96 Diamond Diagnostics
	// which have already been converted to use it.	
	// The "char *" overload is necessary for tests which pass a NULL comment.

	// * For the methods with 2 comment strings, they are concatenated
	//   in the output, for backward compatibility.
	//   e.g. "comment 1" plus "comment 2" becomes "comment 1:comment 2".
	//   Leave either one blank ("") to avoid the ":" separator.
	//
	// * Only a few of the most basic STI_UNITS are supported,
	//   e.g. U_V, U_A, U_Ohms.
	//   The others are amusing but obfuscated and should be avoided
	//
	// * Passing TR_NO_FLOAT as either limit disables that limit,
	//   and the comparison becomes single-sided.  This is not recommended
	//   for values subject to Cpk analysis, which requires two limits.
	//   (Cpk analysis does not apply to Integers).

	static bool DLog (int testINumber, const char *comment1,
		double value, double minVal, double maxVal,
		STI_UNITS units, const char *comment2, int slot, int chan);
	static bool DLog (int testINumber, std::string comment1,
		double value, double minVal, double maxVal,
		STI_UNITS units, std::string comment2, int slot, int chan);

	// Once an Address, Error, or Target column is present,
	// it stays present until the next title.
	// Target appears automatically unless the expected value is TR_NO_FLOAT
	static void     setTargetPresent();
	static void     setErrorPresent();
	static void     setAddressPresent();

	// The attribute column title and width.  Note:  width can never be less than the header
	// widths.  These functions are just calls on the Singleton ViewPort.  There can never be
	// two different attribute column titles in a single test.  
	static void     setAttributeColumnWidth(int width);
	static void     setAttributeColumnTitle(const char* topLine, const char* bottomLine = 0); 

	static void     setDisplayType(DisplayType displayType_arg);

	// Sets the field width for all value columns, 
	// i.e. the Actual, Error, Target, LowerBound, and UpperBound
	static void     setValueWidth(int new_width = DCV::DlogDefaultWidth);

	// Sets the number of digits after the decimal point for all value columns,
	static void     setPrecision(int new_precision = DCV::DlogDefaultPrecision); 


	// Switch to the local DiagRegistry (null = use /vobs/diags/reporting/diagRegistry.hxx)
	static void     useRegistry(DiagRegistry *localRegistry);

	// bp_disableBreakPts() and bp_enableBreakPts() 
	// are a deprecated form of SetBreakpointEnable(disable/enable)
	// which provides a temporary "do not break" zone.
	static void bp_enableBreakPts();
	static void bp_disableBreakPts() ;

	// Deprecated by SMC
	static void 		 bp_setBreakPtTestID(unsigned int testID); //user sets breakpoint on testID using this.
	static unsigned int  bp_getBreakPtTestID();
	static void 		 bp_setBreakPtPercentLimit(double percent);


	// Breakpoint() is intended to be called directly by diags,
	// usually inside an "if" statement.
	// It is enabled by setting Breakpoints On/OnFail/Off
	// to either "On" or "OnFail".
	// both of which can be temporarily disabled
	// with DcvDlogControl::SetBreakpointEnable(false).
	// The filters for OnFail, On TestID, and OnPercent do not apply.
	// The SMC+ Enable and task-selection filters does apply,
	static void     Breakpoint(const std::string why, const evR_DiagLoopDef* loopDefs = NULL, int numDefs = 0);


	//=====================================

	// Display title -- use once per test, saved for use in summary.
	static void 	DLogTestTitle(const char* title);

	// Display info -- use multiple times per program, saved for use in summary.
	static void     displayInfo(const char* info);
	static void     DLogInfo( const char* info ) { displayInfo(info); };
               
	// Intended for column title, but can be used to set any "within test" title.  This title 
	// is not saved.
	static void 	displaySubTitle(const char* subTitle);
	static void 	DLogSubtitle(const char* subtitle);

	// Display Test Summary Line -- intended to the the last criteria call of a test.
	// Displays the Title line, date/time and the overall pass or failure of the test.
	static void      displayTestSummary();
 
	// printf to datalog stream ... three variations:
	// Unconditional
	static void     printf(const char* fmt, ...);
	// Conditional: Dlog ALL
	static void     dlog_printf(const char* fmt, ...);

	////////////////////////////////////////////////////////////
	// DLogTestMessage() prints a formatted message using printf() format
	// to the Dataviewer. It does not affect pass/fail status.
	// Set "verbose" to 0, to make the message conditional on "Dataviewer:All".
	//
	static void     DLogTestMessage(const int verbose, const char* fmt, ... );

	// va-list using version of DLogTestMessage()
	static void     DLogTestMessageV(const int verbose, const char* fmt, va_list& arglist);


	////////////////////////////////////////////////////////////
	// DLogFailMessage() / DLogPassMessage() / DlogAbortMessage() / DlogAbortTaskMessage
	// Call these to set the pass/fail status for both the program
	// and the specified slot (if positive) and channel (if positive).
	// If the message strings are both empty, the fail status will be set
	// but nothing will be printed to the dataviewer,
	// (does not have a "fmt" parameter; does not format the message)
	// DlogAbortMessage additionally sets the slot state to abort.
	// DLogAbortTaskMessage Formats the "what" info from the exception with that task name then calls DlogAbortMessage.
	//   The purpose was to have consistancy across handled task exception messages and handling.
	static bool DLogFailMessage(int slot, int channel, int testId, const char *msg1, const char *msg2);
	static bool DLogPassMessage(int slot, int channel, int testId, const char *msg1, const char *msg2);
	static bool DLogAbortMessage(int slot, int channel, int testId, const char *msg1, const char *msg2);
	static bool DLogAbortTaskMessage(int slot, int channel, int testId, const char *what, const char *taskName);


	// Display the current content of the Failed Pin List and CLEARS list.  Intended to be
	// used at the end of a column or subtest.  Failure to use this function will prevent
	// Failed Pin List from being output.  
	static void     displayFailPinList();

	static int      setTestID(int new_testid); // offset from registry entry
	static unsigned int  getTestID();
	static unsigned int  getEffectiveTestID();      // (offset + registry start) for current title

	// Set postfix increment (applied after each between())
	static int      setTestIDIncrement(int new_increment);

	// incrementTestID() - increment testID immediately
	// default increment uses saved setTestIDIncrement value.
	static unsigned int  incrementTestID(int increment = -1);
	static unsigned int  getStartTestID() { return (startTestID);};
	static unsigned int  getEndTestID() { return (endTestID);};

	// Get combined tm_rslt for all repetitions of the current test title
	static tm_rslt  getTestResult();


	// Get combined DiagState of the current Task
	static DiagState getTaskState();

	// Get combined result of all tests for the specified slot
	static tm_rslt  getSlotResult(int slot); // SPR 121666

private:
	static void     logStdf(GenericMeasurement &meas);
	static void     setPdbTaskResult(std::string taskName, int Slot, int Channel, bool pinFailed);
public:
	// Called from DcvDlogControl::EndOfTest()
	static void     sendPdbTaskResults();
	// Normally, the result time is the time of task execution.  This allows the
	// caller to specify an alternate PDB timestamp in special cases (e.g.
	// Nighthawk checker).
	static void     setResultTime(std::string taskName, int Slot, time_t timeStamp);

	// This function adds the Slot2Slot cal attribute to the PDB task result
	// record.  For example:
	// <Task Name="Phx_Digital.CAL.SlotToSlotCal" CalInt="4320" Release="U1709.A1" Slot2SlotCal="true">
	static void     setSlotCalAttr(std::string taskName, int Slot);

protected:
	// Makes a defered decision to break (or not)
	static bool     DecideToBreak(const GenericMeasurement &meas, std::ostringstream &why);

	// setSummary() updates both the diag Summary (title-based),
	// and the PDB (task-based)
	static void     setSummary(const GenericMeasurement &meas);

}; // end class GenericDlog

} // end namespace DCV

#endif /* GENERICDLOG_H */
