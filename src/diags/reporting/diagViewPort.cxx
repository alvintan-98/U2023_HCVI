/*************************************************************************\
* (c) Copyright 2001-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// Diagnostic View Port for Summary Reporting.
// rrvt 5/9/01

////////////////////////////////////////////////////////////
// A DiagViewPort is a "singleton", i.e. there is only one.
// The singleton normally exists for exactly one run,
// i.e. from StartTest to EndTest, and it then deleted.
//
// The first "new" creates the singleton, and all subsequent
// calls return the exact same pointer.
// The singleton must be forcibly deleted by calling "kill".
//
// In Envision, the DiagController kills the singleton
// and end-of-test (or reset), and re-creates it in startTest.
//
////////////////////////////////////////////////////////////

#include "diagViewPort.hxx"
#include "DcvDlogControl.h"
#include "diagNotation.h"           // for DiagNotation and DCV::GenericMeasurement

#include <stdio.h>
#include <iostream>                 // for std::endl
#include <time.h>
#include <math.h>                   // for fmax()
#ifdef    WIN32
#include <float.h>                  // for _finite() and _isnan()
#define fmax(x,y)	    std::max(x,y)
#define isfinite(x) ( _finite(x) && !_isnan(x) )
#endif /* WIN32 */

#include <cstring>


using namespace DCV;

#define MINIMUM_ATTRIBUTE_WIDTH  11

DiagViewPort* DiagViewPort::singleton = NULL;

DlogColumn DiagViewPort::failColumn;
DlogColumn DiagViewPort::testIDColumn;
DlogColumn DiagViewPort::SlotColumn;
DlogColumn DiagViewPort::ChanColumn;
DlogColumn DiagViewPort::addressColumn;
DlogColumn DiagViewPort::actualColumn;
DlogColumn DiagViewPort::unitColumn;
DlogColumn DiagViewPort::errorColumn;
DlogColumn DiagViewPort::targetColumn;
DlogColumn DiagViewPort::loLimColumn;
DlogColumn DiagViewPort::hiLimColumn;

////////////////////////////////////////////////////////////

DlogColumn::DlogColumn(const char *col_name, int col_wid, bool col_present, int col_precision = 6) :
	name(col_name), col_width(col_wid), isPresent(col_present), col_precision(col_precision)
{
}

// Return true if the column is becoming visible for the first time
// (in which case a header is needed).

bool DlogColumn::setPresent()
{
	bool retVal = !isPresent;
	isPresent = true;
	return retVal;
}

void DlogColumn::init(const char *new_name, int wid, bool present, int precision)
{
	name          = new_name;
	col_width     = wid;
	isPresent     = present;
	setPrecision(precision);
}

void DlogColumn::setWidth(int width) {
	col_width     = width;
}

void DlogColumn::setPrecision(int precision)
{
	col_precision = precision;
}

DlogColumn::DlogColumn() :
	name("noName"),
	col_width(11),
	isPresent(false),
	col_precision(DCV::DlogDefaultPrecision)
{
}

// The prefix " " separates the columns
void DlogColumn::printHeader(FILE *fp, const char *prefix)
{
	if (!isPresent) {
		return;
	}
	const char *columnName = name.c_str();
	fprintf(fp, "%s%s", prefix ? prefix : "", columnName);
}

// Print the scale, left-justified in the field, followed by space (column separator)
void DlogColumn::printScaleUnit(FILE *fp, const GenericMeasurement &meas)
{
	if (!isPresent) {
		return;
	}
	const char *scaleUnits = DiagNotation::getScaledUnits(meas.scale, meas.unitEnum);
	fprintf(fp, "%*s ", -col_width, scaleUnits);
}

// Print a value in a column.
// The value is right justified in the column (left-padded up to col_width),
// followed by a space (as column delimited).
// e.g. " 0x00000011 " or "  -1.000000"
// Scaling, if enabled, has already been done (by the caller).
void DlogColumn::printFormatted(FILE *fp, DLOG_UNIT_ENUM unitEnum, double dblValue)
{
	if (!isPresent) {
		return;
	}

	char fmtbuf[DCV::MAX_DLOG_COMMENT_LEN];
	const char *field;
	switch (unitEnum)
	{
		case DLOG_UNIT_INT:      // "",          Not Scaled, No STDF,    "7"
		case DLOG_UNIT_HEX16:    // "",          Not Scaled, No STDF,    "0x0007"
		case DLOG_UNIT_HEX32:    // "",          Not Scaled, No STDF,    "0x00000007"

			field = DiagNotation::formatInteger(fmtbuf, sizeof(fmtbuf), dblValue, unitEnum, col_width);
			break;

		case DLOG_UNIT_AMP:      // "A",         Scaled,     STDF,       "100.0 uA"
		case DLOG_UNIT_VOLT:     // "V",         Scaled,     STDF,       "100.0 uV"
		case DLOG_UNIT_WATT:     // "W",         Scaled,     STDF,       "100.0 uW"
		case DLOG_UNIT_SEC:      // "Sec",       Scaled,     STDF,       "100.0 uSec"
		case DLOG_UNIT_SIEMENS:  // "Sie",       Scaled,     STDF,       "100.0 uSie"
		case DLOG_UNIT_HZ:       // "Hz",        Scaled,     STDF,       "100.0 uHz"
		case DLOG_UNIT_DBM:      // "dBm",       Scaled,     STDF,       "100.0 udBm"
		case DLOG_UNIT_DB:       // "dB",        Scaled,     STDF,       "100.0 udB"
		case DLOG_UNIT_DBC:      // "dBc",       Scaled,     STDF,       "100.0 udBc"
		case DLOG_UNIT_DBV:      // "dBv",       Scaled,     STDF,       "100.0 udBv"
		case DLOG_UNIT_OHM:      // "Ohm",       Scaled,     STDF,       "100.0 uOhm"
		case DLOG_UNIT_FARAD:    // "F",         Scaled,     STDF,       "100.0 uF"
		case DLOG_UNIT_HENRY:    // "H",         Scaled,     STDF,       "100.0 uH"
		case DLOG_UNIT_DEGREE:   // "Deg",       Not Scaled, STDF,       "0.1 Deg"
		case DLOG_UNIT_RPM:      // "rpm",       Not Scaled, STDF,       "0.1 rpm"
		case DLOG_UNIT_PPM:      // "ppm",       Not Scaled, STDF,       "0.1 ppm"
		case DLOG_UNIT_PERCENT:  // "%",         Not Scaled, STDF,       "0.1 %"
		// Units required by Dctm
		case DLOG_UNIT_VP:       // "Vp",        Scaled,     STDF,       "1.0 Vp"
		case DLOG_UNIT_VPP:      // "Vpp",       Scaled,     STDF,       "1.0 Vpp"
		case DLOG_UNIT_VRMS:     // "Vrms",      Scaled,     STDF,       "100.0 uVrms"
		case DLOG_UNIT_VPV:      // "V/V",       Scaled,     STDF,       "1.0 V/V"
		case DLOG_UNIT_VPUS:     // "V/uS",      Scaled,     STDF,       "1.0 V/uS"
		case DLOG_UNIT_VPR:      // "V/r",       Scaled,     STDF,       "1.0 V/r"
		case DLOG_UNIT_VPRHZ:    // "V/rhz",     Scaled,     STDF,       "1.0 V/rhz"
		case DLOG_UNIT_RAD:      // "rad",       Scaled,     STDF,       "1.0 rad"
		case DLOG_UNIT_GAIN:     // "Gain",      Not Scaled, STDF,       "Gain"
		case DLOG_UNIT_PPMC:     // "ppmC",      Not Scaled, STDF,       "ppmC"
		default:
		case DLOG_UNIT_NONE:     // "",          Not Scaled, STDF,       "0.0001"

			field = DiagNotation::formatDouble(fmtbuf, sizeof(fmtbuf), dblValue, col_width, col_precision);
			break;

	} // end switch (unitEnum)

	fprintf(fp, "%*s ", col_width, field);
	fflush(fp);

} // end DlogColumn::printFormatted()


// Note: these members are not part of the singleton,
// because their lifetime (until Unload)
// is longer than the singleton (until EndOfTest).
// These members store the Ascii filename which is currently open
std::string   DiagViewPort::m_asciiDirectory;
std::string   DiagViewPort::m_asciiFilename; // with timestamp, no .extension

static char* timeStamp(char *buf);
// Returns the current date and time

DiagViewPort* DiagViewPort::diagViewPort()
{
	if (!singleton) {
		singleton = new DiagViewPort;
	}
	return singleton;
}

////////////////////////////////////////////////////////////
// This is the constructor for the singleton.

DiagViewPort::DiagViewPort() :
	fp(stdout),
	summaryReport(*DiagSummaryReport::create()),
	needHeading(true),
	deferEnable(false),
	attributeWidth(0)
{
	setValueColumnWidth(DlogDefaultWidth);
}


// initColumns() is called when the singleton is created,
// and at every TestTitle
void DiagViewPort::initColumns()
{
	// width applies to the data inside the field (it can grow but never shrinks)
	// header is not affected by the width parameter, it is always printed as-is
	//
	// To reduce wasted whitespace,
	// the headers don't align with the columns until after "Actual"
	// Alignment is indicated by "|" in the example below.
	//
	// Note the "scale and units" field is a separate field.
	//
	// column:   fail  testID  Slot Chan   address      actual unit       error
	//           --- ---------- --- --- ---------- ----------- ---- -----------
	// header:  "Fail| TestID |Slot|Chan|  Address |    Actual     |      Error|
	// width:   "-3-|----10----|-3-|-3-|----10----|------11---|----|------11---|
	// example: "-F-|1234567890|128|128|0xffffffff|-100.123456|KOhm|-100.123456|
	//
	//                                            initial
	//                           header            width   present   precision
	failColumn.init            ("Fail",              3,    true);
	testIDColumn.init          (" TestID ",         10,    true,        0);
	SlotColumn.init            ("Slot",              3,    true);
	ChanColumn.init            ("Chan",              3,    true);
	addressColumn.init         ("  Address ",       10,   false);
	actualColumn.init          ("    Actual",       11,   false);
	unitColumn.init            ("    ",              4,   false);           // e.g. "KOhm"
	errorColumn.init           ("      Error",      11,   false);
	targetColumn.init          ("     Target",      11,   false);
	loLimColumn.init           ("      Lower",      11,   false);
	hiLimColumn.init           ("      Upper",      11,   false);

	needHeading = true;
}

// set needHeading if the number of columns changes
void DiagViewPort::setTargetPresent() {
	needHeading |= targetColumn.setPresent();
}

void DiagViewPort::setErrorPresent() {
#if 0
	// In Unison, the full implementation of the Error Column is not (yet)
	// available. As per discussion with Brian Hunter, Ben White & Mike Bruno,
	// the usage of the error column is low value and hence disabling the
	// display of the column header from a central pinch point is the selected behavior.
	needHeading |= errorColumn.setPresent();
#endif
}
void DiagViewPort::setAddressPresent() {
	needHeading |= addressColumn.setPresent();
}
////////////////////////////////////////////////////////////
// DiagViewPort::CloseAndRenameAscii()
// Closes the output file (if any), and renames it,
// updating the optional timestamp (if any),
// and changing the extension from ".txt.tmp" to ".txt".
//
// If there is an existing file with the same name
// (including ".txt" extension and optional timestamp)
// its previous contents will be lost (no backups).
//
// Does not open a new file; the file stays closed
// until the next StartOfTest().
//
// No effect if the output is stdout.
//
// Returns true if there was a file,
// and it was successfully renamed.

bool DiagViewPort::CloseAndRenameAscii()
{
	bool retval = false;
	if (fp && (fp != stdout))
	{
		fclose(fp);
		fp = stdout;
		if ( !m_asciiDirectory.empty() && !m_asciiFilename.empty() )
		{
			std::string old_name = m_asciiDirectory + m_asciiFilename + ".txt.tmp";
			std::string new_name = m_asciiDirectory + GetFileName()   + ".txt";
			int failed = rename(old_name.c_str(), new_name.c_str());
			retval = !failed;
		}
	}
	fp = stdout;
	return retval;
}

////////////////////////////////////////////////////////////
// DiagViewPort::open_Ascii_file()
// Create and open a new ".txt.tmp" file, to store the Ascii output.
//
// Creates a new ascii output file,
// in the directory obtained from DcvDlogControl::GetDirectoryName(),
// and the base filename from DcvDlogControl::GetBasename(),
// plus the ".txt.tmp" extension.
//
// It is explicitly intended if the basename stays the same,
// and timestamps are disabled (default for Envision),
// and this function is called at the start of each run
// that the result of the exactly one full run will be saved.
//
// A run-in-progress will be "DPC_Checker.txt.tmp".
// When the ".txt.tmp" file is closed at end-of-test there will be
// only the latest, complete run in "DPC_Checker.txt".
//
// Note: In Envision: stdout == Dataviewer

void DiagViewPort::open_Ascii_file()
{
	std::string new_dir  = DcvDlogControl::GetDirectoryName();
	std::string new_file = GetFileName(); // With timestamp, no .extension

	if (new_dir.empty() || new_file.empty()) {
		// New destination is "", keep the previous destination.
		return;
	}

	// Close the old file, in case it was inadvertently left open.
	CloseAndRenameAscii();

	std::string new_name = new_dir + new_file + ".txt.tmp";
	fp = fopen(new_name.c_str(), "w");
	if (fp) {
		m_asciiDirectory = new_dir;
		m_asciiFilename  = new_file;
	}
	else /* (!fp) */ {
		fp = stdout; // Can't create the new file: use stdout.
	}
}

const std::string DiagViewPort::GetFileName()
{
	// Ascii files do not append the _SlotN_SN1234
	std::string basename  = DcvDlogControl::GetBaseName(-1);
	std::string timeStamp = DcvDlogControl::GetAsciiTimestampString();
	return basename + timeStamp;
}


////////////////////////////////////////////////////////////

void DiagViewPort::kill() {
	if (singleton) {
		delete singleton; singleton = 0;
	}
}

////////////////////////////////////////////////////////////

DiagViewPort::~DiagViewPort() {};

void DiagViewPort::setPrecision(int new_precision)
{
	if (new_precision < 0) {
		new_precision = DCV::DlogDefaultPrecision;
	}
	else if (new_precision == 0) {
		// double values have at least 1 digit after the decimal.
		// Ignored for DLOG_UNIT_INT, DLOG_UNIT_HEX16, or DLOG_UNIT_HEX32
		new_precision = 1;
	}
	actualColumn.setPrecision(new_precision);
	targetColumn.setPrecision(new_precision);
	errorColumn.setPrecision(new_precision);
	loLimColumn.setPrecision(new_precision);
	hiLimColumn.setPrecision(new_precision);
}

void DiagViewPort::setValueColumnWidth(int width)
{
	if (width <= 0) {
		width = DlogDefaultWidth;
	}
	actualColumn.setWidth(width);
	targetColumn.setWidth(width);
	errorColumn.setWidth(width);
	loLimColumn.setWidth(width);
	hiLimColumn.setWidth(width);
}

void DiagViewPort::setAttributeColumnWidth(int width)
{attributeWidth = width; adjustAttributeWidth();}

// Set titles for attribute column

void DiagViewPort::setAttributeColumnTitle(const char* topLine, const char* bottomLine) {

   if (!bottomLine || !*bottomLine)            attributeTitle1 = topLine;
   else             {attributeTitle = topLine; attributeTitle1 = bottomLine;}

   adjustAttributeWidth();
}


// Make sure column is wide enough for titles

void DiagViewPort::adjustAttributeWidth() {
   int lng;

   lng = attributeTitle.length();  if (lng > attributeWidth) attributeWidth = lng;
   lng = attributeTitle1.length(); if (lng > attributeWidth) attributeWidth = lng;

   if (attributeWidth && attributeWidth < MINIMUM_ATTRIBUTE_WIDTH)
      attributeWidth = MINIMUM_ATTRIBUTE_WIDTH;
}



// Display title -- use once per test.
//
// Field width 49 makes short title lines exactly 80 characters
// 80 = "Test: " + "<49 characters>" + " Mon Nov 27 16:03:15 2007"
// Titles over 49 characters will push the timeStamp to the right.

void DiagViewPort::displayTestTitle(const char* title)
{
	// Clear temporary STDF disable
	DcvDlogControl::SetStdfEnable(true);
	if (!title) {
		return;
	}

	if (!needHeading) {
		// Something was datalogged since the last title
		fputs("\n", fp);
	}
	char timeBuf[30];
	fprintf(fp, "Test: %-49s %s\n", title, timeStamp(timeBuf));
	fflush(fp);
	initColumns();
	summaryReport.setCurrentTest(title);
	needHeading = true;
	deferEnable = DcvDlogControl::GetDeferredSubtitleEnable();
	if (deferEnable) {
		// Dataviewer:Off enables deferral of subtitles
		DCV::DlogLevel dlogLevel = DcvDlogControl::GetDlogLevel();
		deferEnable = (dlogLevel == DLOG_OFF);
	}
	deferredSubtitle.clear();
}

// Display info - use multiple times per program
void DiagViewPort::displayInfo(const char* info) {

   if (info)
	  summaryReport.storeInfo(info);
}

// Intended to be the last call from a test.
//
// Field width 49 aligns the time string with the title.

void DiagViewPort::displayTestSummary()
{
   char timeBuf[30];
   const char*     title = summaryReport.currentTitle();
   const char*     timeStr = timeStamp(timeBuf);
   DiagState state = summaryReport.currentState();
   const char*     noTitle = "NO TITLE";
   const char*     noTime  = "MM/DD/YY  HH:MM:SS";

   if (title == NULL) {
      title = noTitle;
   }
   if (timeStr == NULL) {
      timeStr = noTime;
   }

	const char *stateStr = "??";
	switch (state)
	{
		case DiagPass:
			stateStr = "Passed";
			break;
		case DiagFail:
			stateStr = "Failed";
			break;
		case DiagUntested:
			stateStr = "Untested";
			break;
		case DiagNotRun:
			stateStr = "NotRun";
			break;
		case DiagNotApplicable:
			stateStr = "N/A";
			break;
		// For maximum help from compiler warnings,
		// don't put a default: on this switch
	}

	fprintf(fp, "\nTest: %-49s %s %s\n", title, timeStr, stateStr);
	fflush(fp);

} // end DiagViewPort::displayTestSummary()


// Stores the current date and time in the caller's buffer,
// which must be at least 26 characters long (per the ctime() man page).
// Returns a pointer to the passed-in buffer.

static char* timeStamp(char *buf)
{
	time_t t = time(0);
	ctime_r(&t, buf);
	char*  q = strchr(buf, 0);

	while (q > buf && *q <= ' ') q--;
	if (q) *++q = 0;      // Trim trailing whitespace

	return buf;
}


void DiagViewPort::displaySubTitle(const char* subTitle, bool do_not_defer)
{
	if (subTitle && *subTitle) {
		if (deferEnable && !do_not_defer) {
			deferredSubtitle = subTitle;
			return;
		}
		if (!needHeading) {
			// Something was datalogged since the last title or subtitle
			fputs("\n", fp);
		}
		fprintf(fp, "Subtest: %s\n", subTitle);
		fflush(fp);
		initColumns();
		needHeading = true;
	}
	deferredSubtitle.clear();
} // end DiagViewPort::displaySubTitle()


void DiagViewPort::displayTxt(const char* fmt, va_list& ap) {

	// displayTxt is unconditional (as if a measurement failed)
	// Therefore it prints the deferred Subtitle first

	if ( !deferredSubtitle.empty()) {
		displaySubTitle(deferredSubtitle.c_str(), true /*do_not_defer*/);
	}

	vfprintf(fp, fmt, ap);
	fflush(fp);
}


////////////////////////////////////////////////////////////
// Return true if the measurement being datalogged failed.
bool GenericMeasurement::failed() const
{
	return (diagState == DiagFail);
}

bool GenericMeasurement::isValid(double value) const
{
	bool valid = true;
	if (integerMode && (value == TR_NO_INT)) {
		valid = false;
	}
	if ((value == TR_NO_FLOAT) || !isfinite(value)) {
		valid = false;
	}
	return valid;
}

// Constructor calls init(), which initializes all fields to invalid or "not present"
GenericMeasurement::GenericMeasurement()
{
	init();
}

void GenericMeasurement::init()
{
	Slot = TR_NO_INT;
	Channel = TR_NO_INT;
	actual = TR_NO_FLOAT;
	address = TR_NO_FLOAT;
	target = TR_NO_FLOAT;
	loLim = TR_NO_FLOAT;
	hiLim = TR_NO_FLOAT;
	TestID = 0;
	diagState = DiagNotRun;
	integerMode = false;
	disableScaling = false;
	scale = DLOG_SCALE_AUTO;
	unitEnum = DLOG_UNIT_NONE;
	stdfRatio = STDF_RATIO_LINEAR;
	attribute[0] = '\0';
	breakpointMsg[0] = '\0';
	_endLineComment[0] = '\0';
}

// Returns a pointer to either breakpointMsg[] or _endLineComment[]
// If there are no embedded newline's, returns the former (no need to copy)
// If there are embedded newline's, copies the breakpointMsg[]
// into _endLineComment (up to the first newLine) and returns _endLineComment[]
const char *GenericMeasurement::eolComment()
{
	// SPR 144541: skip leading whitespace
	const char *comment = breakpointMsg;
	while (isspace(*comment)) {
		comment++;
	}
	const char *newLine = strchr(comment, '\n');
	if (!newLine) {
		// No embedded newline, the breakpointMsg is also the eolComment
		return comment;
	}
	size_t len = newLine - comment;
	if (len >= sizeof(_endLineComment)) {
		len = (sizeof(_endLineComment) - 1);
	}
	strncpy(_endLineComment, comment, len);
	_endLineComment[len] = '\0';
	return _endLineComment;

} // end GenericMeasurement::eolComment()

// Prints the message only if dlog level is All (==DLOG_ON)
void DiagViewPort::displayTxtFiltered(const char* fmt, va_list& ap)
{
	DCV::DlogLevel on_off_failsOnly = DcvDlogControl::GetDlogLevel();
	switch (on_off_failsOnly) {
		case DCV::DLOG_ON      : break;
		case DCV::DLOG_ON_FAIL : return;
		case DCV::DLOG_OFF     : return;
	}
	displayTxt(fmt, ap);
} // end DiagViewPort::displayTxtFiltered()


// Returns True if display of the DLog measurement is allowed by max pass/fail counters

bool DiagViewPort::filtered(const GenericMeasurement &meas)
{
	bool retval = true;
	if (meas.failed()) {
		retval = DiagFailFilter::outputLineOk();
	} else {
		retval = DiagPassFilter::outputLineOk();
	}
	return retval;
}


void DiagViewPort::displayEndLineItem(const char* comment)
{
   if (comment && *comment) {
      fprintf(fp, " %s", comment);
   }
   fputs("\n", fp);
   fflush(fp);
}

// DiagViewPort::display
//    Prints one complete datalog line.

void DiagViewPort::displayMeasurement(GenericMeasurement &meas)
{

	if ( !meas.breakpointMsg[0])
	{
		if (meas.unitEnum == DLOG_UNIT_BOOL)
		{
			// Nothing interesting to display.
			// the status has already been set.
			return;
		}
		if (!filtered(meas)) {
			return;
		}
	}

	if ( !deferredSubtitle.empty()) {
		displaySubTitle(deferredSubtitle.c_str(), true /*do_not_defer*/);
	}
	// If a column appeared for the first time (since the title or subtitle),
	// we need a new header line with that field in it.
	// "Fail TestID Slot Chan Actual unit Target ..."

	if (meas.isValid(meas.target)) {
		needHeading |= actualColumn.setPresent();
		needHeading |= targetColumn.setPresent();
		needHeading |= unitColumn.setPresent();
	}

	if (meas.isValid(meas.actual))
	{
		// This can require a new header if the only previous measurement was a DLOG_UNIT_BOOL
		needHeading |= actualColumn.setPresent();
		needHeading |= unitColumn.setPresent();
	}

	if (meas.isValid(meas.loLim) &&
		meas.isValid(meas.hiLim) &&
		meas.isValid(meas.target) &&
		(meas.loLim == meas.target) &&
		(meas.hiLim == meas.target))
	{
		// This is an exact comparison, such as a register test, all we need is a target.
		// The loLim and hiLim columns are redundant; don't set them "present".
		// If they are already present, keep them (to keep the columns aligned)
		needHeading |= actualColumn.setPresent();
		needHeading |= targetColumn.setPresent();
		needHeading |= unitColumn.setPresent();
	}
	else if (meas.isValid(meas.loLim) || meas.isValid(meas.hiLim))
	{
		// This can require a new header if all the previous measurements were exact comparisons
		needHeading |= actualColumn.setPresent();
		needHeading |= unitColumn.setPresent();
		needHeading |= loLimColumn.setPresent();
		needHeading |= hiLimColumn.setPresent();
	}

	bool usePin = false;
	if (needHeading) {
		displayHeading(usePin); // SPR 117573
	}

	// All columns print a trailing space " " as column separator

	if (meas.failed()) {
		fputs("-F- ", fp);                   // Failure mark
	} else {
		fputs("    ", fp);                   // Pass (blank)
	}

	testIDColumn.printFormatted (fp, DLOG_UNIT_NONE,  meas.TestID );
	SlotColumn.printFormatted   (fp, DLOG_UNIT_INT,   meas.Slot   );
	ChanColumn.printFormatted   (fp, DLOG_UNIT_INT,   meas.Channel);

	addressColumn.printFormatted(fp, DLOG_UNIT_HEX32, meas.address);

	// Compute the largest value on which to base the autoscaling.
	// That value will determine the scale(milli, micro, nano),
	// which will be applied to all fields.
	// Scaling is for double's only

	double val = meas.actual;
	double tgt = meas.target;
	double lo  = meas.loLim;
	double hi  = meas.hiLim;

	if ((meas.scale == DLOG_SCALE_AUTO) && !meas.integerMode)
	{
		double largest_val = 0.0;

		if (meas.isValid(lo )) {
			largest_val = fmax(largest_val, fabs(lo ));
		}

		if (meas.isValid(hi )) {
			largest_val = fmax(largest_val, fabs(hi ));
		}

		meas.scale = DiagNotation::Autoscale(largest_val);
	}

	if (!meas.disableScaling)
	{
		double mult = DiagNotation::getMultiplier(meas.scale);
		if (meas.isValid(val)) {
			val = (val / mult);
		}
		if (meas.isValid(tgt)) {
			tgt = (tgt / mult);
		}
		if (meas.isValid(lo )) {
			lo  = (lo  / mult);
		}
		if (meas.isValid(hi )) {
			hi  = (hi  / mult);
		}
	}

    actualColumn.printFormatted (fp, meas.unitEnum, val);
	unitColumn.printScaleUnit   (fp, meas);

    targetColumn.printFormatted (fp, meas.unitEnum, tgt);
    loLimColumn.printFormatted  (fp, meas.unitEnum, lo );
    hiLimColumn.printFormatted  (fp, meas.unitEnum, hi );

	char buf[DCV::MAX_DLOG_COMMENT_LEN];
	const char *combinedComment = DiagNotation::concatenateStrings(
		buf, sizeof(buf), meas.attribute, meas.eolComment(), ":");
	displayEndLineItem(combinedComment);

	fflush(fp);

} // end DiagViewPort::displayMeasurement()



void DiagViewPort::displaySummary()
{
	summaryReport.displaySummary(fp);
	CloseAndRenameAscii();
}

void DiagViewPort::displayStart()
{
	deferEnable = false;
	bool fileEnabled = DcvDlogControl::GetAsciiEnable();
	if (fileEnabled) {
		open_Ascii_file();
	}
	summaryReport.displayStart(fp);
}

void DiagViewPort::displayHeading(bool /*usePin*/)
{
      failColumn.printHeader(fp, "\n"); // parameter is the prefix (printed only if the field is present)
    testIDColumn.printHeader(fp, " ");
      SlotColumn.printHeader(fp, " ");
      ChanColumn.printHeader(fp, " ");
   addressColumn.printHeader(fp, " ");
    actualColumn.printHeader(fp, " ");
	  unitColumn.printHeader(fp, " ");
	 errorColumn.printHeader(fp, " ");
	targetColumn.printHeader(fp, " ");
	 loLimColumn.printHeader(fp, " ");
	 hiLimColumn.printHeader(fp, " ");
	fputs("\n", fp);
	needHeading = FALSE;
}

