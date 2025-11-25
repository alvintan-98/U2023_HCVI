/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


/////////////////////////////////////////////////////////////////////////////////////
/// \file     DcvApiGenericDlog.h
/// \brief    Datalog interface
/// 
/// This file contains necessary interface to provide datalogging needs by 
/// diagnostic tasks in Unison environment.
/////////////////////////////////////////////////////////////////////////////////////
/// @{
/// @ingroup Diags
 


/// \cond DoNotProcess

namespace LTXC
{

namespace DCVAPI
{

namespace DLOG
{
/// \endcond


/// \brief Display Scaling enumeration (Value Multiplied for Dispaly, Display Unit Prefix.
enum DLOG_SCALE_ENUM
{
	DLOG_SCALE_MILLI,   ///<  10^3, "m"
	DLOG_SCALE_MICRO,   ///<  10^6, "u"
	DLOG_SCALE_NANO,    ///<  10^9, "n"
	DLOG_SCALE_PICO,    ///<  10^12 "p"
	DLOG_SCALE_KILO,    ///<  10^-3, "K"
	DLOG_SCALE_MEGA,    ///<  10^-6, "M"
	DLOG_SCALE_GIGA,    ///<  10^-9, "G"
	DLOG_SCALE_NONE,    ///<  1, ""
	DLOG_SCALE_AUTO     ///<  Auto-Select the scale based on limits
};


/// \brief Base Unit enumeration: (Display Unit,  Scaling, If goes to STDF, Example)
enum DLOG_UNIT_ENUM
{
	// Float values: (Display Unit,  Scaling, STDF, Example) 
	DLOG_UNIT_NONE,     ///< "",      Not Scaled,   STDF,    "0.0001"
	DLOG_UNIT_AMP,      ///< "A",     Scaled,       STDF,    "100.0 uA"
	DLOG_UNIT_VOLT,     ///< "V",     Scaled,       STDF,    "100.0 uV"
	DLOG_UNIT_WATT,     ///< "W",     Scaled,       STDF,    "100.0 uW"
	DLOG_UNIT_SEC,      ///< "Sec",   Scaled,       STDF,    "100.0 uSec"
	DLOG_UNIT_SIEMENS,  ///< "Sie",   Scaled,       STDF,    "100.0 uSie"
	DLOG_UNIT_HZ,       ///< "Hz",    Scaled,       STDF,    "100.0 uHz"
	DLOG_UNIT_DBM,      ///< "dBm",   Scaled,       STDF,    "100.0 udBm"
	DLOG_UNIT_DB,       ///< "dB",    Scaled,       STDF,    "100.0 udB"
	DLOG_UNIT_DBC,      ///< "dBc",   Scaled,       STDF,    "100.0 udBc"
	DLOG_UNIT_DBV,      ///< "dBv",   Scaled,       STDF,    "100.0 udBv"
	DLOG_UNIT_OHM,      ///< "Ohm",   Scaled,       STDF,    "100.0 uOhm"
	DLOG_UNIT_FARAD,    ///< "F",     Scaled,       STDF,    "100.0 uF"
	DLOG_UNIT_HENRY,    ///< "H",     Scaled,       STDF,    "100.0 uH"
	DLOG_UNIT_DEGREE,   ///< "Deg",   Not Scaled,   STDF,    "0.1 Deg"
	DLOG_UNIT_RPM,      ///< "rpm",   Not Scaled,   STDF,    "0.1 rpm"
	DLOG_UNIT_PPM,      ///< "ppm",   Not Scaled,   STDF,    "0.1 ppm"
	DLOG_UNIT_PERCENT,  ///< "%",     Not Scaled,   STDF,    "0.1 %"
	
	// Int values: (Display Unit,  Scaling, STDF, Example) 
	DLOG_UNIT_HEX16,    ///< "",       Not Scaled,* No STDF, "0x0007"
	DLOG_UNIT_HEX32,    ///< "",       Not Scaled,  No STDF, "0x00000007"
	DLOG_UNIT_INT,      ///< "",       Not Scaled,  No STDF, "7"
	DLOG_UNIT_BOOL,     ///< "",       Not Scaled,  No STDF, Pass/Fail ("   " or "-F-")
	
	// Units requied by Dctm
	DLOG_UNIT_VP,       ///< "Vp",     Scaled,      STDF,    "1.0 Vp"
	DLOG_UNIT_VPP,      ///< "Vpp",    Scaled,      STDF,    "1.0 Vpp"
	DLOG_UNIT_VRMS,     ///< "Vrms",   Scaled,      STDF,    "100.0 uVrms"
	DLOG_UNIT_VPV,      ///< "V/V",    Scaled,      STDF,    "1.0 V/V"
	DLOG_UNIT_VPUS,     ///< "V/uS",   Scaled,      STDF,    "1.0 V/uS"
	DLOG_UNIT_VPR,      ///< "V/r",    Scaled,      STDF,    "1.0 V/r"
	DLOG_UNIT_VPRHZ,    ///< "V/rhz",  Scaled,      STDF,    "1.0 V/rhz"
	DLOG_UNIT_RAD,      ///< "rad",    Scaled,      STDF,    "1.0 rad"
	DLOG_UNIT_GAIN,     ///< "G",      Not Scaled,  STDF,    "Gain"
	DLOG_UNIT_PPMC      ///< "ppmC",   Not Scaled,  STDF,    "ppmC"
};


/// \brief Ratio calculation way (the form the value is saved)
enum STDF_RATIO_ENUM
{
	STDF_RATIO_LINEAR,  ///< no ratio calculation
	STDF_RATIO_20LOG,   ///< voltage ratio calculation = 10^(dB/20)
	STDF_RATIO_10LOG    ///< power ratio calculation = 10^(dB/10)
};


/// \brief Display title
///
/// Use once per test, saved for use in summary.
void  DLogTestTitle(const char* title, unsigned int testIdBase, unsigned int testIdEnd);


/// \brief Datalogs one measurement value
///
/// Datalogs one measurement value, compares vs limits. 
/// If the measurement value exceeds either limits then this is indicated with "-F-"
/// at the beginning of the log string and the function returns false. 
/// Otherwise (passed) returns true.
/// 
/// \param testINumber    - test identification number, a unique 32 bit integer that distinguishes
///                         this test data from all others.
/// \param slot           - identifies the slot (board) being tested.  Corresponds to "site" in STDF.
/// \param channel        - identifies the channel (slot-relative) being tested.  Channel number should
///                         be one-based, with zero reserved for non-channel-specific data.  Corresponds
///                         to 'pin' in the STDF.
/// \param value          - measured value
/// \param expected       - expected value    
/// \param loLimit        - acceptable difference if value is higher than expected
/// \param hiLimit        - acceptable difference if value is lower than expected
/// \param displayScaling - display scaling (units used for) 
/// \param baseUnit       - base unit of value
/// \param comment        - value description. (can be NULL)
/// \param numDigits      - precision. If -1, than internal default value is used (6) 
/// \param stdfRatio      - value conversion (ratio calculation) method
/// 
/// \return  \a true if measured value does not go beyound limits set. \a false overwise
bool DLog ( int                   testINumber,
			int                   slot,
			int                   channel,
			double                value,
			double                expected,
			double                loLimit,
			double                hiLimit,
			DLOG_SCALE_ENUM       displayScaling,
			DLOG_UNIT_ENUM        baseUnit,
			const char*           comment,
			int                   numDigits = -1,
			STDF_RATIO_ENUM       stdfRatio = STDF_RATIO_LINEAR
			);

/// \brief print a formatted message using printf() format to the Dataviewer.
///
/// It does not affect pass/fail status. \n
/// \param verbose set to 0 to print only when Dataviewer is set to "All". 
/// 1 to print unconditionally, in all Dataviewer settings: (All, FailsOnly and Off)
/// \param fmt printf-like format. 
void  DLogTestMessage(const int verbose, const char* fmt, ... );


/// \brief Log fail message 
///
/// Call these to set the pass/fail status for both the program and 
/// the specified slot (if positive) and channel (if positive).
/// If the message strings are both empty, the fail status will be set
/// but nothing will be printed to the dataviewer.\n
/// \param slot     - slot id
/// \param channel  - chanel id
/// \param testId   - test id
/// \param msg1     - see msg2 description 
/// \param msg2     - if both msg1 and msg2 are both present (i.e. non-null values, non-empty strings) the strings
/// will be concatenated in the output and separated by a ":". Otherwise just the msg which is non-empty will be deisplayed with no ":".
/// 
/// \return         always \a false (or \a true for \ref DLogPassMessage)
/// \note The behavior is similar to calling \ref DLog with \a baseUnit = \a DLOG_UNIT_BOOL, and \a value = \a false (or \a true for \ref DLogPassMessage) as a value. 
/// Does not go to STDF.
bool DLogFailMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);

/// \brief Log pass message
/// 
/// See \ref DLogFailMessage for parameters and description
/// \return  always \a true
bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);

/// \cond DoNotProcess

} // end of namespace DLOG2

} // end of namespace DCVAPI

} // end of namespace LTXC

/// \endcond


/// @}


