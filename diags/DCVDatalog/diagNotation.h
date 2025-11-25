#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <stddef.h>             // for size_t
#include "DCVDatalog.h"         // for DCV_DATALOG_DLL
#include "DcvTypedefs.h"        // for DLOG_SCALE_ENUM, etc
#include "StiUnits.h"           // for STI_UNITS

namespace DCV {

class DCV_DATALOG_DLL DiagNotation
{
	// This class has no stored state, and no private members
public:

	// Using the default constructor

	// concatenateStrings()
	// Concatenates strings, where one or both may be NULL or empty("").
	// Returns "s1" and "s2", separated by the delimiter.
	// Never returns NULL.
	//
	// NULL input parameters are treated as the empty string "".
	// The delimiter is omitted if either s1 or s2 is empty.
	static const char *concatenateStrings(char *buf, size_t bufLen,
		const char *s1, const char *s2, const char *delimiter);

	// Rounds the doubles used in the datalogger, to long long.
	// This is used for UNITS_INT, for the actual value
	static long long               roundDoubleToLL(double val, DLOG_UNIT_ENUM unitEnum);

	// Rounds the doubles used in the datalogger, to unsigned long long.
	// This is used by genericDlog, prior to comparison and printing,
	// for UNITS_HEX16, and UNITS_HEX32
	static unsigned long long      roundDoubleToULL(double val, DLOG_UNIT_ENUM unitEnum);

	// Rounds the doubles used in the datalogger, to 32-bit integers.
	// This is used by genericDlog, prior to comparison and printing,
	// This is used for UNITS_INT, for the target and limits
	static long long               roundDoubleToInt(double val, DLOG_UNIT_ENUM unitEnum);

	// Lookup the multiplier (1e3, 1e-6, 1e-9, etc) for this scale
	static double                  getMultiplier (DLOG_SCALE_ENUM scal);

	// What scale (m,u,n,p) should be used to print this value?
	static DCV::DLOG_SCALE_ENUM    Autoscale(double val);

	// Compose the numeric String (no scale or units) to represent a double value
	// e.g. "  -1.000000"
	static const char             *formatDouble (char *buf, size_t bufLen, double val, int width, int precision);


	// Compose the numeric String (no scale or units) to represent an integer, as
	// DLOG_UNIT_INT  ="-2147483647"
	// DLOG_UNIT_HEX16="     0x1234"
	// DLOG_UNIT_HEX32=" 0x12345678"
	static const char             *formatInteger(char *buf, size_t bufLen, double val, DLOG_UNIT_ENUM unitEnum, int width);

	// Combine the scale and units into a String (e.g. "uSec", "Sec", "V", "mV")
	static const char             *getScaledUnits(DLOG_SCALE_ENUM scal, DLOG_UNIT_ENUM unitEnum);

	// Convert the DLOG_UNIT_ENUM to a String
	static const char             *getDlogUnitString(DLOG_UNIT_ENUM unitEnum);

	// Convert STI_UNITS to DLOG_UNIT_ENUM
	static DLOG_UNIT_ENUM StiUnit_to_DlogUnit(STI_UNITS u);

};// end class DiagNotation

////////////////////////////////////////////////////////////

} // end namespace DCV

namespace DCV {

	const size_t MAX_DLOG_COMMENT_LEN = 1024;

	class GenericDlog;
	class DiagCriteria;
	class DiagCriteriaFlt;
	class DiagCriteriaInt;

////////////////////////////////////////////////////////////
// The DCV::GenericMeasurement class stores the properties of a single measurement
// (1 measurement = 1 DLog() statement)
// There is no long-lived information in this structure;
// all fields are completely re-generated on every DLog() statement.

class DCV_DATALOG_DLL GenericMeasurement {
private:

	char          _endLineComment[DCV::MAX_DLOG_COMMENT_LEN];
public:
	// Constructor - calls init()
	GenericMeasurement();

	// init() - (Re-)initializes all fields to invalid
	void          init();

	const char   *eolComment();

	// Inputs:
	// The first 2 sections these can be set by DiagCriteria "between()":
	// i.e. Slot,Chan,attribute, breakpointMsg,actual,address,target,loLim,hiLim
	int           Slot;
	int           Channel;
	char          attribute[DCV::MAX_DLOG_COMMENT_LEN];
	char          breakpointMsg[DCV::MAX_DLOG_COMMENT_LEN];

	double        actual;                    // These are the "fields" mentioned below
	double        address;
	double        target;
	double        loLim;
	double        hiLim;

	// Computed in GenericDlog
	unsigned int  TestID;                    // Final value (title start + offset)
	DiagState     diagState;                 // Was criteria met? (P, F, or U)

	// Formatting information (passed in from GenericDlog)
	bool             integerMode;            // Log as an integer (not double)
	bool             disableScaling;         // disabled for int, hex, rpm, percent, ppm, deg, none
	DLOG_SCALE_ENUM  scale;                  // (m,u,n,p) for printing scaled double's
	DLOG_UNIT_ENUM   unitEnum;               // Codes for "V", "rpm", etc
    STDF_RATIO_ENUM  stdfRatio;              // enums for sending ratios to the STDF file instead of log values

	bool    failed() const;                  // True if the measurement failed.
	bool    isValid(double value) const;     // True if value is finite and not TR_NO_FLOAT
};

} // end namespace DCV

////////////////////////////////////////////////////////////
