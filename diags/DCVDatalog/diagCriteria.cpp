/*************************************************************************\
* (c) Copyright 2001-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//
// Diagnostic Criteria and other classes that support reporting from diagnostics.
// rrvt 5/9/01
//
// History:
//   Jun 24 2010 Lew Mullen
//      Rewrite with inheritance from GenericDlog

#include "diagCriteria.hxx"

#ifdef    WIN32
// #include <stdarg.h>                 // for ?
// #include <float.h>                  // for ?
#define strcasecmp  stricmp
#endif /* WIN32 */

#include <string>                       // for std::string;
#include <sstream>                      // for std::ostringstream

#include <cstdlib>
#include <cstring>
#include <cstdio>


// DIAGCRITERIA_DIGITALPIN_SUPPORT enables digital-pin API's (pin instead of slot,chan)
#undef   DIAGCRITERIA_DIGITALPIN_SUPPORT
#define   DIAGCRITERIA_DIGITALPIN_SUPPORT 1

#if     !(DIAGCRITERIA_DIGITALPIN_SUPPORT)
//#define pinToSlot(x) (1)
#define pinToChan(x) (x)
#else  /* DIAGCRITERIA_DIGITALPIN_SUPPORT */
#include "PinToSlot.h"        // for pinToSlot() and pinToChan()
#endif /* DIAGCRITERIA_DIGITALPIN_SUPPORT */

//#include <tester_struct.h>

namespace
{
// This very cryptic equation turns pin number into a slot number.
// Test head slot order is as so...
// Slot 0 - VX5 TH Digital BackPlane
// Slot 1 - Channels 0-15
// Slot 2 - Channels 512-527
// Slot 3 - Channels 256-271
// Slot 4 - Channels 768-783
// Slot 5 - Channels 16-31
// Slot 6 - Channels 528-543
// Slot 7 - Channels 272-287
// Slot 8 - Channels 784-799
// the pattern continues...
//
// For FX1, the pattern is:
// Crate 0:
// Slot 16 - Channels 0-15
// Slot 18 - Channels 16-31
// Slot 15 - Channels 32-47
// Slot 19 - Channels 48-63
// Slot 14 - Channels 64-79
// Slot 20 - Channels 80-95
// Slot 13 - Channels 96-111
// Slot 21 - Channels 112-127
// Crate 1:
// Slot 48 - Channels 128-143
// ...
// Crates 1, 2 and 3 are 32, 64 and 96 higher than
// the equivalent board slots from crate 0
inline ulong pinToSlot (ulong pin) {return PinToTestHeadSlot (pin); };

};

using namespace DCV;

////////////////////////////////////////////////////////////

#if DEBUG /* Debug build */
bool DiagCriteria::debugMode = true;
#else     /* Optimized build */
bool DiagCriteria::debugMode = false;
#endif

DiagCriteria::DiagCriteria()
{
	initialize();
}

void DiagCriteria::initialize()
{
	this->DCV::GenericDlog::initialize();

	char *dbg = getenv("DCV_DIAG_CRITERIA_DEBUG");
	debugMode = dbg ? (atoi(dbg) != 0) : false;

} // end DiagCriteria::initialize()

DiagCriteria::~DiagCriteria()
{
}


// The constructors provide for each criteria case
//  1.  A target which the datum must equal
//  2.  A set of integer bounds which the datum must be inclusively between
//      (lower <= actual <= upper), and a target to allow percent differences from target
//      computation.
//  3.  A set of floating point bounds which the datum must be inclusively between
//      (lower <= actual <= upper), and a target to allow percent differences from target
//      computation.
//  Note:  No equality criteria for floating point is supported.  All attributes that are
//         set will be output.



// initBounds()
// Clears all information related to the measurement being logged,
// initializes to integer mode, and sets the target and limits.
void DiagCriteriaInt::initBounds(signed int Target, signed int LowerBound, signed int UpperBound)
{
	meas.init();

	meas.target          = Target;
	meas.loLim           = LowerBound;
	meas.hiLim           = UpperBound;
	meas.TestID          = getEffectiveTestID();
	meas.unitEnum        = DLOG_UNIT_INT;
	meas.integerMode     = true;
	meas.disableScaling  = true;
	meas.diagState       = DiagPass;
}

DiagCriteriaInt::DiagCriteriaInt()
{
   initBounds(TR_NO_INT, TR_NO_INT, TR_NO_INT);
};

DiagCriteriaInt::DiagCriteriaInt(signed int Target)
{
   initBounds(Target, TR_NO_INT, TR_NO_INT);
}


DiagCriteriaInt::DiagCriteriaInt(signed int Target, signed int LowerBound, signed int UpperBound)
{
   initBounds(Target, LowerBound, UpperBound);
}


// The constructors provide for each criteria case
//  1.  A target which the datum must equal
//  2.  A set of floating point bounds which the datum must be inclusively between
//      (lower <= actual <= upper), and a target to allow percent differences from target
//      computation.
//  Note:  No equality criteria for floating point is supported.
//         All attributes that are not set to TR_NO_FLOAT will be output.


// initBounds()
// Clears all information related to the measurement being logged,
// initializes to floating-point mode, and sets the target and limits.
void DiagCriteriaFlt::initBounds(double Target, double LowerBound, double UpperBound)
{
	meas.init();

	meas.target          = Target;
	meas.loLim           = LowerBound;
	meas.hiLim           = UpperBound;
	meas.TestID          = getEffectiveTestID();
	meas.unitEnum        = DLOG_UNIT_NONE;
	meas.integerMode     = false;
	meas.disableScaling  = false;
	meas.diagState       = DiagPass;
}


DiagCriteriaFlt::DiagCriteriaFlt(double Target, double LowerBound, double UpperBound)
{
	initBounds(Target, LowerBound, UpperBound);
}


// Default constructor -- all attributes must be add to the object by using the set
// functions below

DiagCriteriaFlt::DiagCriteriaFlt()
{
	initBounds(TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);
}

void DiagCriteriaInt::setTarget(signed int Target)
{
   meas.target = Target;
}

void DiagCriteriaInt::setLower(signed int  LowerBound) {
	meas.loLim  = LowerBound;
}

void DiagCriteriaInt::setUpper(signed int UpperBound) {
	meas.hiLim  = UpperBound;
}

void DiagCriteriaInt::setBounds(signed int LowerBound, signed int UpperBound) {
	meas.loLim  = LowerBound;
	meas.hiLim  = UpperBound;
}

void DiagCriteriaFlt::setTarget(double Target) {
   meas.target = Target;
}

void DiagCriteriaFlt::setLower(double  LowerBound) {
	meas.loLim  = LowerBound;
}

void DiagCriteriaFlt::setUpper(double UpperBound) {
	meas.hiLim  = UpperBound;
}

void DiagCriteriaFlt::setBounds(double LowerBound, double UpperBound) {
	meas.loLim  = LowerBound;
	meas.hiLim  = UpperBound;
}

// Set number of channels per slot, the value is used in calculation of unique testids
//
void DiagCriteria::setChansPerSlot(int /*chansperslot*/)
{
}

////////////////////////////////////////////////////////////

// See comments in DiagCriteria.hxx and genericDlog.h
void DiagCriteria::displayTestTitle(const char* title)
{
	DLogTestTitle(title);
	testIDIncrement = 1;
}

////////////////////////////////////////////////////////////

//===================================================================
bool DiagCriteriaInt::pass(int pin, const char* msg) {
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return pass(slotChannel, msg);
}

bool DiagCriteriaInt::pass(SlotChannel slotChannel, const char* msg)
{

	initBounds(TR_NO_INT, TR_NO_INT, TR_NO_INT);
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	meas.attribute[0]    = '\0';

	std::ostringstream why;
	bp_breakOnThisMeasurement = DecideToBreak(meas, why);
	// pass does not generate a display or STDF
	setSummary(meas);
	if (bp_breakOnThisMeasurement)
	{
		why << meas.eolComment() << std::endl;
		Breakpoint(why.str());
	}
	return true;
}

// Merely reports failure along with any attributes of the criteria currently set in the
// object.
bool DiagCriteriaInt::fail(int pin, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return fail(slotChannel, NULL, (signed int)TR_NO_INT, msg);
}

bool DiagCriteriaInt::fail(SlotChannel slotChannel, const char* msg) { return fail (slotChannel, NULL, (signed int)TR_NO_INT, msg); }

bool DiagCriteriaInt::fail(SlotChannel slotChannel, signed int actual, const char* msg){ return fail (slotChannel, NULL, actual, msg);}
bool DiagCriteriaInt::fail(SlotChannel slotChannel, const char* attribute, signed int actual, const char* msg)
{
	initBounds(TR_NO_INT, !actual, !actual);
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));

	return displayMeasurement(meas);
}

bool DiagCriteriaFlt::pass(int pin, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return pass(slotChannel, msg);
}
bool DiagCriteriaFlt::pass(SlotChannel slotChannel, const char* msg)
{
	initBounds(TR_NO_INT, TR_NO_INT, TR_NO_INT);
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));

	std::ostringstream why;
	bp_breakOnThisMeasurement = DecideToBreak(meas,why);
	// pass does not generate a display or STDF
	setSummary(meas);
	if (bp_breakOnThisMeasurement)
	{
		why << meas.eolComment() << std::endl;
		Breakpoint(why.str());
	}
	return !meas.failed();
}

bool DiagCriteriaFlt::fail(int pin, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return fail(slotChannel, TR_NO_FLOAT, msg);
}

bool DiagCriteriaFlt::fail(SlotChannel slotChannel, const char* msg)
{
	return fail(slotChannel, TR_NO_FLOAT, msg);
}

bool DiagCriteriaFlt::fail(SlotChannel slotChannel, double actual, const char* msg)
{
	initBounds(TR_NO_INT, !actual, !actual);
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));

	return displayMeasurement(meas);
}

////////////////////////////////////////////////////////////
// DiagCriteriaInt::equal()
////////////////////////////////////////////////////////////

bool DiagCriteriaInt::equalFailed(SlotChannel slotChannel,
	unsigned int address, const char* attribute, signed int actual, double limit, const char* msg)
{
	if ( !meas.isValid(limit)) {
		return fail(slotChannel, actual, "equal(): No target for comparison");
	}
	meas.loLim           = limit;
	meas.hiLim           = limit;
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	meas.address         = address;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));
	return displayMeasurement(meas);
}

bool DiagCriteriaInt::equal(int pin, signed int actual, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return equalFailed(slotChannel, 0, "", actual, meas.target, msg);
}
bool DiagCriteriaInt::equal(SlotChannel slotChannel,
	signed int actual, const char* msg)
{
	return equalFailed(slotChannel, 0, "", actual, meas.target, msg);
}

bool DiagCriteriaInt::equal(int pin,
	const char* attribute, signed int actual, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return equalFailed(slotChannel, 0, attribute, actual, meas.target, msg);
}
bool DiagCriteriaInt::equal(SlotChannel slotChannel,
	const char* attribute, signed int actual, const char* msg)
{
	return equalFailed(slotChannel, 0, attribute, actual, meas.target, msg);
}

bool DiagCriteriaInt::equal(int pin,
	signed int actual, signed int limit, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return equalFailed(slotChannel, 0, "", actual, limit, msg);
}

bool DiagCriteriaInt::equal(int pin,
	const char* attribute, signed int actual, signed int limit, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return equalFailed(slotChannel, 0, attribute, actual, limit, msg);
}
bool DiagCriteriaInt::equal(SlotChannel slotChannel,
	const char* attribute, signed int actual, signed int limit, const char* msg)
{
	return equalFailed(slotChannel, 0, attribute, actual, limit, msg);
}

bool DiagCriteriaInt::equal(int pin,
	unsigned int& address, signed int actual, signed int limit, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return equalFailed(slotChannel, address, "", actual, limit, msg);
}
bool DiagCriteriaInt::equal(int pin,
	unsigned int& address, const char* attribute, signed int actual, signed int limit, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return equalFailed(slotChannel, address, attribute, actual, limit, msg);
}

////////////////////////////////////////////////////////////
// DiagCriteriaInt::below()
////////////////////////////////////////////////////////////

bool DiagCriteriaInt::belowFailed(SlotChannel slotChannel,
	unsigned int address, const char* attribute, signed int actual, double limit, const char* msg)
{
	if ( !meas.isValid(limit)) {
		return fail(slotChannel, actual, "below(): No upper limit for comparison");
	}
	meas.loLim           = -TR_NO_FLOAT;
	meas.hiLim           = limit;
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.address         = address;
	meas.actual          = actual;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));
	return displayMeasurement(meas);
}

bool DiagCriteriaInt::below(SlotChannel slotChannel,
	const char* attribute, signed int actual, const char* msg)
{
	return belowFailed(slotChannel, 0, "", actual, meas.target, msg);
}

////////////////////////////////////////////////////////////
// DiagCriteriaFlt::below()
////////////////////////////////////////////////////////////

bool DiagCriteriaFlt::belowFailed(SlotChannel slotChannel,
	unsigned int address, const char* attribute, double actual, double limit, const char* msg)
{
	if ( !meas.isValid(limit)) {
		return fail(slotChannel, actual, "below(): No upper limit for comparison");
	}
	meas.loLim           = -TR_NO_FLOAT;
	meas.hiLim           = limit;
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	meas.address         = address;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));
	return displayMeasurement(meas);
}

bool DiagCriteriaFlt::below(SlotChannel slotChannel,
	const char* attribute, double actual, const char* msg)
{
	return belowFailed(slotChannel, 0, attribute, actual, meas.hiLim, msg);
}


////////////////////////////////////////////////////////////
// DiagCriteriaInt::above()
////////////////////////////////////////////////////////////

bool DiagCriteriaInt::aboveFailed(SlotChannel slotChannel,
	unsigned int address, const char* attribute, signed int actual, double limit, const char* msg)
{
	if ( !meas.isValid(limit)) {
		return fail(slotChannel, actual, "above(): No lower limit for comparison");
	}
	meas.loLim           = limit;
	meas.hiLim           = TR_NO_FLOAT;
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	meas.address         = address;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));
	return displayMeasurement(meas);
}

bool DiagCriteriaInt::above(int pin, signed int actual, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return aboveFailed(slotChannel, 0, "", actual, meas.loLim, msg);
}
bool DiagCriteriaInt::above(SlotChannel slotChannel,
	const char* attribute, signed int actual, const char* msg)
{
	return aboveFailed(slotChannel, 0, attribute, actual, meas.loLim, msg);
}

////////////////////////////////////////////////////////////
// DiagCriteriaFlt::above()
////////////////////////////////////////////////////////////

bool DiagCriteriaFlt::aboveFailed(SlotChannel slotChannel,
	unsigned int address, const char* attribute, double actual, double limit, const char* msg)
{
	if ( !meas.isValid(limit)) {
		return fail(slotChannel, actual, "above(): No lower limit for comparison");
	}
	meas.loLim           = limit;
	meas.hiLim           = TR_NO_FLOAT;
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	meas.address         = address;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));
	return displayMeasurement(meas);
}

bool DiagCriteriaFlt::above(SlotChannel slotChannel,
	const char* attribute, double actual, const char* msg)
{
	return aboveFailed(slotChannel, 0, attribute, actual, meas.loLim, msg);
}

////////////////////////////////////////////////////////////
// DiagCriteriaInt::between()
////////////////////////////////////////////////////////////

bool DiagCriteriaInt::betweenFailed(SlotChannel slotChannel,
	unsigned int address, const char* attribute, signed int actual, double Target, const char* msg)
{
	if ( !meas.isValid(meas.loLim)) {
		return fail(slotChannel, actual, "between(): No lower limit for comparison");
	}
	if ( !meas.isValid(meas.hiLim)) {
		return fail(slotChannel, actual, "between(): No upper limit for comparison");
	}
	meas.target          = Target;
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	meas.address         = address;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));
	return displayMeasurement(meas);
}

bool DiagCriteriaInt::between(int pin, signed int actual, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return betweenFailed(slotChannel, 0, "", actual, meas.target, msg);
}
bool DiagCriteriaInt::between(SlotChannel slotChannel,
	signed int actual, const char* msg)
{
	return betweenFailed(slotChannel, 0, "", actual, meas.target, msg);
}

bool DiagCriteriaInt::between(SlotChannel slotChannel,
	const char* attribute, signed int actual, const char* msg)
{
	return betweenFailed(slotChannel, 0, attribute, actual, meas.target, msg);
}

////////////////////////////////////////////////////////////
// DiagCriteriaFlt::between()
////////////////////////////////////////////////////////////

bool DiagCriteriaFlt::betweenFailed(SlotChannel slotChannel,
	unsigned int address, const char* attribute, double actual, double Target, const char* msg)
{
	if ( !meas.isValid(meas.loLim)) {
		return fail(slotChannel, actual, "between(): No lower limit for comparison");
	}
	if ( !meas.isValid(meas.hiLim)) {
		return fail(slotChannel, actual, "between(): No upper limit for comparison");
	}
	meas.target          = Target;
	meas.Slot            = slotChannel.slot;
	meas.Channel         = slotChannel.channel;
	meas.actual          = actual;
	meas.address         = address;
	strncpy(meas.breakpointMsg, msg       ? msg       : "", sizeof(meas.breakpointMsg));
	strncpy(meas.attribute,     attribute ? attribute : "", sizeof(meas.attribute));
	return displayMeasurement(meas);
}

bool DiagCriteriaFlt::between(int pin, double actual, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return betweenFailed(slotChannel, 0, "", actual, meas.target, msg);
}

bool DiagCriteriaFlt::between(SlotChannel slotChannel,
	double actual, const char* msg)
{
	return betweenFailed(slotChannel, 0, "", actual, meas.target, msg);
}

bool DiagCriteriaFlt::between(int pin,
	const char* attribute, double actual, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return betweenFailed(slotChannel, 0, attribute, actual, meas.target, msg);
}

//MB Add this for compatibility with generic DLog behavior
bool DiagCriteriaFlt::between(int pin,
	const char* attribute, double actual, DCV::DLOG_SCALE_ENUM  displayScaling,
	const char* msg)
{
	setScale(displayScaling);
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return betweenFailed(slotChannel, 0, attribute, actual, meas.target, msg);
}
//DL Added back - required by diaDlogHelper - implementation was inadvertently remove previously by MB
bool DiagCriteriaFlt::between(SlotChannel slotChannel,
	const char* attribute, double actual, const char* msg)
{
	return betweenFailed(slotChannel, 0, attribute, actual, meas.target, msg);
}


bool DiagCriteriaFlt::between(int pin,
	double actual, double Target, const char* msg)
{
	SlotChannel slotChannel;
	slotChannel.slot    = pinToSlot(pin);
	slotChannel.channel = pinToChan(pin);
	return betweenFailed(slotChannel, 0, "", actual, Target, msg);
}


void DiagCriteriaFlt::setScale(DLOG_SCALE_ENUM Scale)
{
   meas.scale = Scale;
}

void DiagCriteriaFlt::setDisableScaling(bool DisableScaling)
{
   meas.disableScaling = DisableScaling;
}

////////////////////////////////////////////////////////////

void DiagCriteria::setUnit(char Unit)
{
	// Convert single-character units to DLOG_UNIT_ENUM
	DLOG_UNIT_ENUM unitEnum = DLOG_UNIT_NONE;
	switch (Unit) {
		case ' ': case '\0':     meas.unitEnum = DLOG_UNIT_NONE;    return;
		case 'A':                meas.unitEnum = DLOG_UNIT_AMP;     return;
		case 'C':                meas.unitEnum = DLOG_UNIT_DEGREE;  return;
		case 'F':                meas.unitEnum = DLOG_UNIT_FARAD;   return;
		case 'h':                meas.unitEnum = DLOG_UNIT_HENRY;   return;
		case 'H':                meas.unitEnum = DLOG_UNIT_HZ;      return;
		case 'O':                meas.unitEnum = DLOG_UNIT_OHM;     return;
		case 'S':                meas.unitEnum = DLOG_UNIT_SEC;     return;
		case 's':                meas.unitEnum = DLOG_UNIT_SIEMENS; return;
		case 'V':                meas.unitEnum = DLOG_UNIT_VOLT;    return;
		case 'W':                meas.unitEnum = DLOG_UNIT_WATT;    return;
		case '%':                meas.unitEnum = DLOG_UNIT_PERCENT; return;
		case 'G':                meas.unitEnum = DLOG_UNIT_GAIN;    return;
	}
	if (debugMode) {
		fprintf(stderr,
			"Error in DiagCriteria::setUnits: unrecognized unit character '%c'\n", Unit);
	}
	meas.unitEnum = DLOG_UNIT_NONE;

} // end setUnit(char)

// Convert string units to DLOG_UNIT_ENUM
void DiagCriteria::setUnit(const char *Unit)
{
	if (!Unit || !*Unit) {
		meas.unitEnum = DLOG_UNIT_NONE;  // NULL or ""
		return;
	}
	if (!Unit[1]) {
		setUnit(Unit[0]);                // Single-character string, e.g. "V"
		return;
	}
	if (!strcasecmp(Unit, "Hz")) {
		meas.unitEnum = DLOG_UNIT_HZ;    // "Hz"
		return;
	}
	if (!strcasecmp(Unit, "dB")) {
		meas.unitEnum = DLOG_UNIT_DB;    // "dB"
		return;
	}
	if (!strcasecmp(Unit, "dBc")) {
		meas.unitEnum = DLOG_UNIT_DBC;    // "dBc"
		return;
	}
	if (!strcasecmp(Unit, "OHM") || !strcasecmp(Unit, "Ohm")) {
		meas.unitEnum = DLOG_UNIT_OHM;    // "Ohm"
		return;
	}
	if (!strcasecmp(Unit, "Sie"))  {
		meas.unitEnum = DLOG_UNIT_SIEMENS;    // "Sie"
		return;
	}
	if (!strcasecmp(Unit, "Vp")) {
		meas.unitEnum = DLOG_UNIT_VP;     // "Vp"
		return;
	}
	if (!strcasecmp(Unit, "Vpp")) {
		meas.unitEnum = DLOG_UNIT_VPP;    // "Vpp"
		return;
	}
	if (!strcasecmp(Unit, "Vrms")) {
		meas.unitEnum = DLOG_UNIT_VRMS;   // "Vrms"
		return;
	}
	if (!strcasecmp(Unit, "V/V")) {
		meas.unitEnum = DLOG_UNIT_VPV;    // "V/V"
		return;
	}
	if (!strcasecmp(Unit, "V/us") || !strcasecmp(Unit, "V/uS"))  {
		meas.unitEnum = DLOG_UNIT_VPUS;   // "V/uS"
		return;
	}
	if (!strcasecmp(Unit, "V/r")) {
		meas.unitEnum = DLOG_UNIT_VPR;    // "V/r"
		return;
	}
	if (!strcasecmp(Unit, "V/rhz")) {
		meas.unitEnum = DLOG_UNIT_VPRHZ;  // "V/rhz"
		return;
	}
	if (!strcasecmp(Unit, "rad"))  {
		meas.unitEnum = DLOG_UNIT_RAD;    // "rad"
		return;
	}
	if (!strcasecmp(Unit, "ppm")) {
		meas.unitEnum = DLOG_UNIT_PPM; // "ppm"
		return;
	}
	if (!strcasecmp(Unit, "ppmC")) {
		meas.unitEnum = DLOG_UNIT_PPMC; // "ppmC"
		return;
	}
	if (debugMode) {
		fprintf(stderr,
			"Error in DiagCriteria::setUnits: unrecognized unit string '%s'\n", Unit);
	}
	meas.unitEnum = DLOG_UNIT_NONE;

} // end setUnit(char *)

////////////////////////////////////////////////////////////

void DiagCriteria::set(DiagValueFormat fmt)
{
	switch (fmt)
	{

	case DecimalFormat:
		meas.unitEnum = DLOG_UNIT_INT;
		return;
	case HexFormat16:
		meas.unitEnum = DLOG_UNIT_HEX16;
		return;
	case HexFormat:
		meas.unitEnum = DLOG_UNIT_HEX32;
		return;
	case EngNotFormat:
		meas.disableScaling = false;
		return;
	case FloatFormat:
	case NilValueFormat:
		meas.disableScaling = true;
		return;

	} // end switch(fmt)
} // end set(DiagValueFormat)
