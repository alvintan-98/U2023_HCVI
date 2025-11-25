// Diagnostic View Port for Summary Reporting.
// rrvt 5/9/01
//
// 2009-03-02 Lew Mullen
//   Prevented fp from becoming NULL, no need to check later.


#ifndef diagViewPort_hxx
#define diagViewPort_hxx

#include "diagSummary.hxx"
#include "diagFailFilter.hxx"       // for DiagFailFilter
#include "diagPassFilter.hxx"       // for DiagPassFilter
#include "diagNotation.h"           // for DCV::GenericMeasurement
#include <stdio.h>                  // for FILE*
#include <string>                   // for std::string;

////////////////////////////////////////////////////////////

namespace DCV {

////////////////////////////////////////////////////////////
// DCV::DlogColumn contains the persistent formatting information
// for one column of the display output.
// It is responsible for remembering which columns are beign displayed,
// issuing a column header at the right time,
// and keeping the columns aligned.
//
// For example, when the target field is displayed for the first time,
// a header line will be displayed, labelling the column.
// After that, the target column will be displayed (possible as blank)
// for all subsequent datalog lines, to keep the columns aligned.
// Columns persist until the next title.

class DCV_DATALOG_DLL DlogColumn {
	std::string name;       // Column name, e.g. "Fail" or "Actual"
	int    col_width;       // exact width of the column without leading/trailing spaces
	bool   isPresent;       // false = do not display this column
	int    col_precision;   // digits after the "." (for floats only)

public:
	// Constructor
	DlogColumn();
	DlogColumn(const char *name, int width, bool isPresent, int precision);
	bool setPresent(); // returns true if the column is becoming visible for the first time
	void setWidth      (int width);
	void setPrecision  (int precision);
	void init(const char *new_name, int col_wid = DCV::DlogDefaultWidth, bool col_present = true, int col_precision = DCV::DlogDefaultPrecision);
	void printHeader(FILE *fp, const char *prefix);

	// Print the value, maintaining column alignment.
	// Prints nothing if the column is not marked "present".
	// Prints blanks if the column is present but the value is invalid.
	void printFormatted(FILE *fp, DLOG_UNIT_ENUM unitEnum, double dblValue);
	void printScaleUnit(FILE *fp, const GenericMeasurement &meas);
};

////////////////////////////////////////////////////////////

// DiagViewPort is the base class
//
// There are 3 instances of DiagViewPort,
// DiagFilePort, DiagCsvPort and DiagConsole
//
// DiagFilePort = the unfiltered (=Dlist:all) text file output
// DiagCsvPort  = the unfiltered (=Dlist:all) CSV file output
// DiagConsole  = the dataviewer, which honors the FailsOnly setting
//
// The base class singleton contains all the information
// related to the display,
// e.g. which columns should be displayed,
// and what is the column width and precision of each column

class DCV_DATALOG_DLL DiagViewPort
{
	static DiagViewPort* singleton;

	// Private constructor insures there is only one object.
	DiagViewPort();

	bool      needHeading;

	static DCV::DlogColumn failColumn;
	static DCV::DlogColumn testIDColumn;
	static DCV::DlogColumn SlotColumn;
	static DCV::DlogColumn ChanColumn;
	static DCV::DlogColumn addressColumn;
	static DCV::DlogColumn actualColumn;
	static DCV::DlogColumn unitColumn;
	static DCV::DlogColumn errorColumn;
	static DCV::DlogColumn targetColumn;
	static DCV::DlogColumn loLimColumn;
	static DCV::DlogColumn hiLimColumn;

	bool        deferEnable;            // Defers subtitles
	std::string deferredSubtitle;

	std::string attributeTitle;
	std::string attributeTitle1;
	int         attributeWidth;

	DCV::DiagFailFilter *failFilter;
	DCV::DiagPassFilter *passFilter;

	DiagSummaryReport &summaryReport;      // Ptr to Object to hold summary information and report it later.

	// filename and file pointer for sending output to file
	// default is to send output to stdout
	FILE              *fp;
	static std::string m_asciiDirectory; // Directory of open file
	static std::string m_asciiFilename;  // filename of open file (with .extension)

private:
	// Create a file for Ascii output, using the Directory
	// and filename from DcvDlogControl.
	// Reverts to stdout of the file cannot be created.
	void open_Ascii_file();
	// Compute a filename (no .extension) for open and close.
	const std::string  GetFileName();

public:
	// CloseAndRenameAscii()
	// Closes the Ascii File, renames it from ".txt.tmp" to ".txt",
	// and switches back to stdout, until the next OpenAsciiFile().
	// Returns true if a file was renamed.
	bool CloseAndRenameAscii();

public:
  void add(int slot, int channel);

	// Re-establish the default column widths and "columnPresent" state
	void initColumns();

	// Enable the non-default columns.
	// (they will remain until the next Title)
	void setTargetPresent();
	void setErrorPresent();
	void setAddressPresent();
	// displayStart() creates a new Ascii output file,
	// and writes the Begin header.
	void displayStart();

	// displaySummary() prints the diagSummary,
	// and closes the Ascii file.
	void displaySummary();

  // Create a single instance of the view port and return a pointer to it.

  static DiagViewPort* diagViewPort();

  // kill the port if the single instance is present.

  static void kill();

	~DiagViewPort();

	// Sets the number of digits after the decimal point
	// for the Actual, Error, Target, LowerBound and UpperBound fields.
	void setPrecision(int new_precision);

	// Sets the field width
	// for the Actual, Error, Target, LowerBound and UpperBound fields.
	// Does not affect the width of the scale (m,u,n,p) or Units (V)
	// The default width is 11 bytes which will accomodate a long or hex value.
	// in the form "-123.123456" (11 bytes) or " 0xffffffff" (10 bytes)

	void setValueColumnWidth(int width);

  // The attribute column title and width.  Note:  width can never be less than the title
  // widths.

  void setAttributeColumnWidth(int width);

  void setAttributeColumnTitle(const char* topLine, const char* bottomLine = 0);

  void displayTestTitle(const char* title);           // Display title -- use once per test, saved
                                                // for use in summary.

  void displayInfo(const char* info);           // display program info, i.e. loadboard info
                                                // used multiple times per program , saved for use in summary

  // displaySubTitle()
  // SubTitle's are not saved in the summary or written to STDF.
  // Subtitles are deferred to the next displayMeasurement()
  void displaySubTitle(const char* subTitle, bool do_not_defer);

  void displayTestSummary();                    // Intended to be the last call from a test.

  // Text Messages are deferred to the next displayMeasurement()
  void displayTxt(const char* fmt, va_list& ap); // Display text on screen, does not require
                                                 // heading to be output, see forceHeading()

  // displayTxt that pays attention to the optool "FailsOnly" setting
  void displayTxtFiltered(const char* fmt, va_list& ap);

  void forceHeading() {needHeading = TRUE;}     // Require display heading to be output
                                                // before next data display, if any

  // Display one complete datalog line (or filter it out)
  void displayMeasurement(DCV::GenericMeasurement &meas);

public: // temporarily public until the filter is moved to genericDlog()

  // Returns True if display is allowed by filter parameters

  bool filtered(const DCV::GenericMeasurement &meas);

private:
  // Make sure column is wide enough for titles
  void adjustAttributeWidth();

  void displayEndLineItem(const char* comment);

  void displayHeading(bool usePin);
}; // end class DiagViewPort

#if 0
// DiagConsole controls the "immediate" or "interactive" datalog output
// (e.g. the Envision DataViewer or ASLX "DOS" window).

class DCV_DATALOG_DLL DiagConsole : public DiagViewPort
{
};
#endif

} // end namespace DCV

#endif

