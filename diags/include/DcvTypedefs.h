#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <exception>

namespace DCV {

//////////////////////////////////////////////////////////////////////
// DiagState
//////////////////////////////////////////////////////////////////////

// DiagState is intended for accumulating and reporting
// results from multiple test comparisons.
// It is used in diagSummary, etc

// DiagState Enum values were chosen to keep "combineDiagState()" simple
typedef enum {
  DiagNotRun   = 0,
  DiagUntested = 1,
  DiagNotApplicable  = 3,
  DiagPass     = 7,
  DiagFail     = 15,
  DiagAborted  = 31
} DiagState;

inline DiagState combineDiagState(DiagState oldState1, DiagState oldState2) {
   int newVal = (int)oldState1 | (int)oldState2;
   DiagState newState = DiagState(newVal);
   return newState;
}

//////////////////////////////////////////////////////////////////////
// The RESET Exception
//   Example: throw(DCV::DcvResetException(__FILE__));
//////////////////////////////////////////////////////////////////////

class DcvResetException: public std::exception
{
public:
	const char *m_where;
	DcvResetException(const char *from_where) throw()
	{
		m_where = from_where;
	}
	virtual const char* what() const throw()
	{
		return m_where;
	}  
};

class DcvAbortException: public std::exception
{
public:
	const char *m_where;
	DcvAbortException(const char *from_where) throw()
	{
		m_where = from_where;
	}
	virtual const char* what() const throw()
	{
		return m_where;
	}  
};

//////////////////////////////////////////////////////////////////////
// GenericDlog Parameters
//////////////////////////////////////////////////////////////////////

enum DlogLevel
{
    DLOG_OFF,           // Disable datalogging (behaves the same as DLOG_ON_FAIL)
    DLOG_ON,            // Full datalogging
    DLOG_ON_FAIL        // Only datalog failing tests
};

enum STDF_RATIO_ENUM
{
    STDF_RATIO_LINEAR,  // no ratio calculation
    STDF_RATIO_20LOG,   // voltage ratio calculation = 10^(dB/20)
    STDF_RATIO_10LOG    // power ratio calculation = 10^(dB/10)
};

enum DLOG_SCALE_ENUM    // Display Scaling enumeration
{                       // Value Multiplied for Display, Display Unit Prefix
    DLOG_SCALE_MILLI,   //  10^3, "m"
    DLOG_SCALE_MICRO,   //  10^6, "u"
    DLOG_SCALE_NANO,    //  10^9, "n"
    DLOG_SCALE_PICO,    //  10^12 "p"
    DLOG_SCALE_KILO,    //  10^-3, "K"
    DLOG_SCALE_MEGA,    //  10^-6, "M"
    DLOG_SCALE_GIGA,    //  10^-9, "G"
    DLOG_SCALE_NONE,    //  1, ""
    DLOG_SCALE_AUTO     // Auto-Select the scale based on limits
};

enum DLOG_UNIT_ENUM     // Base Unit enumeration
{
    // Float values:  Display Unit      Scaling     STDF        Example (value 0.0001)
    DLOG_UNIT_NONE,     // "",          Not Scaled, STDF,       "0.0001"
    DLOG_UNIT_AMP,      // "A",         Scaled,     STDF,       "100.0 uA"
    DLOG_UNIT_VOLT,     // "V",         Scaled,     STDF,       "100.0 uV"
    DLOG_UNIT_WATT,     // "W",         Scaled,     STDF,       "100.0 uW"
    DLOG_UNIT_SEC,      // "Sec",       Scaled,     STDF,       "100.0 uSec"
    DLOG_UNIT_SIEMENS,  // "Sie",       Scaled,     STDF,       "100.0 uSie"
    DLOG_UNIT_HZ,       // "Hz",        Scaled,     STDF,       "100.0 uHz"
    DLOG_UNIT_DBM,      // "dBm",       Scaled,     STDF,       "100.0 udBm"
    DLOG_UNIT_DB,       // "dB",        Scaled,     STDF,       "100.0 udB"
    DLOG_UNIT_DBC,      // "dBc",       Scaled,     STDF,       "100.0 udBc"
    DLOG_UNIT_DBV,      // "dBv",       Scaled,     STDF,       "100.0 udBv"
    DLOG_UNIT_OHM,      // "Ohm",       Scaled,     STDF,       "100.0 uOhm"
    DLOG_UNIT_FARAD,    // "F",         Scaled,     STDF,       "100.0 uF"
    DLOG_UNIT_HENRY,    // "H",         Scaled,     STDF,       "100.0 uH"
    DLOG_UNIT_DEGREE,   // "Deg",       Not Scaled, STDF,       "0.1 Deg"
    DLOG_UNIT_RPM,      // "rpm",       Not Scaled, STDF,       "0.1 rpm"
    DLOG_UNIT_PPM,      // "ppm",       Not Scaled, STDF,       "0.1 ppm"
    DLOG_UNIT_PERCENT,  // "%",         Not Scaled, STDF,       "0.1 %"
    // Int values:    Display Unit      Scaling     STDF        Example (value 7)
    DLOG_UNIT_HEX16,    // "",          Not Scaled, No STDF,    "0x0007"
    DLOG_UNIT_HEX32,    // "",          Not Scaled, No STDF,    "0x00000007"
    DLOG_UNIT_INT,      // "",          Not Scaled, No STDF,    "7"
    DLOG_UNIT_BOOL,     // "",          Not Scaled, No STDF,    Pass/Fail ("   " or "-F-")
    // Units required by Dctm
    DLOG_UNIT_VP,       // "Vp",        Scaled,     STDF,       "1.0 Vp"
    DLOG_UNIT_VPP,      // "Vpp",       Scaled,     STDF,       "1.0 Vpp"
    DLOG_UNIT_VRMS,     // "Vrms",      Scaled,     STDF,       "100.0 uVrms"
    DLOG_UNIT_VPV,      // "V/V",       Scaled,     STDF,       "1.0 V/V"
    DLOG_UNIT_VPUS,     // "V/uS",      Scaled,     STDF,       "1.0 V/uS"
    DLOG_UNIT_VPR,      // "V/r",       Scaled,     STDF,       "1.0 V/r"
    DLOG_UNIT_VPRHZ,    // "V/rhz",     Scaled,     STDF,       "1.0 V/rhz"
    DLOG_UNIT_RAD,      // "rad",       Scaled,     STDF,       "1.0 rad"
    DLOG_UNIT_GAIN,     // "Gain",      Not Scaled, STDF,       "Gain"
    DLOG_UNIT_PPMC      // "ppmC",      Not Scaled, STDF,       "ppmC"
};

enum DCVTASKEVENTS // passed to HandleDcvTaskEvent by DCV Infrastructure
{
    ON_SETUP_DATALOGGER,
    ON_START_TASK,
    ON_END_TASK,
    ON_START_TASKGROUP,
    ON_END_TASKGROUP,
    ON_START_FIRSTTASK,
    ON_END_LASTTASK,
    ON_START_LOOP,
    ON_END_LOOP,
    ON_START_FIRSTLOOP,
    ON_END_LASTLOOP,
    ON_JOB_LOAD,
    ON_JOB_UNLOAD
};

const int DlogDefaultPrecision =  6;        // Digits after the decimal
const int DlogDefaultWidth     = 11;        // Width of value columns

// end GenericDlog
//////////////////////////////////////////////////////////////////////

} // end namespace DCV

