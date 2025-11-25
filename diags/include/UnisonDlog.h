#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/
//---------------------------------------------------------------------------
// API layer for Diagnostics, similar to StiTesterApi *tester;
// Intended for Native Unison diags, such as RF32.
//
// Provides DLog() wrappers for using PinM and utl_IPinML instead of slot,channel.
//
// Revision History: (reverse order of date)
// 2010 07 04 - Lew Mullen
//        Derived from TesterApi.h
//---------------------------------------------------------------------------


#include "genericDlog.h"            // for class GenericDlog
#include "dev/PinSupport.h"         // for UTL::PinML

namespace DCV {

// class UnisonDlog
//
// Notes:
//   It provides PinM support for native Unison diags.
//
// * This class is derived from the GenericDlog class.
//   All GenericDlog methods are available as an inherited class.
//
// * As currently implemented, all of the methods on this class
//   are static, and do not require an object, however it is recommended
//   to create an object anyway, in case the implementation changes.
//   Example:
//     UnisonDlog *datalogger = new UnisonDlog();
//     datalogger->DLog(..etc..)
//
// * To datalog integers, simply pass integer values for value,
//   minVal, and maxVal, with units of U_INT, U_HEX16, or U_HEX32.
//   The compiler will silently promote them to double,
//   and the datalogger will treat them as integers (unsigned for U_HEX32).

class UnisonDlog : public DCV::GenericDlog
{

public:

	// This DLog() method provides PinM support for Unison.
	// It is otherwise identical to GenericDlog::DLog()

	static bool DLog(
		int                   testINumber,
		const UTL::PinM       &pinm,
		double                value,
		double                expected,
		double                loLimit,
		double                hiLimit,
		DCV::DLOG_SCALE_ENUM  displayScaling,
		DCV::DLOG_UNIT_ENUM   baseUnit,
		const char*           comment,
		int                   numDigits = DCV::DlogDefaultPrecision,
		DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
	);

	// This DLog() method provides PinML support for use with a pin list
	// (multiple pins).
	// Usage Notes:
	// -> The size of the SV 'value' array should match the size of the PinML,
	//    but DLog() will datalog gracefully if they do not match.  It is not
	//    treated as an error condition.
	// -> Auto-increment of testID will increment once, not once per pin.
	// -> IntS1D and UnsignedS1D are also allowed for 'value', and will be
	//    datalogged as either integer or double, according to the DLOG_UNIT_ENUM.
	// -> This is intended for use only with driver functions that return
	//    Unison structured variable results as data arrays.  When using this
	//    version of DLog, be sure that you do not alter the test setups as you
	//    iterate from one pin to the next.  You must not defeat the purpose of
	//    DCV breakpoints.  This is the responsibility of the diag developer,
	//    not the datalogger.
	// For further comments, see GenericDlog::DLog().

	static bool DLog(
		int                   testINumber,
		const utl_IPinML      &pins,
		UTL::FloatS1D         value,
		double                expected,
		double                loLimit,
		double                hiLimit,
		DCV::DLOG_SCALE_ENUM  displayScaling,
		DCV::DLOG_UNIT_ENUM   baseUnit,
		const char*           comment,
		int                   numDigits = DCV::DlogDefaultPrecision,
		DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
	);

}; // end class UnisonDlog

} // end namespace DCV

