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
// See comments in UnisonDlog.h
//---------------------------------------------------------------------------

#include "UnisonDlog.h"                    // Class definition must be the first #include

#include <math.h>
#include <limits>                       // for quiet_NaN

namespace {
#if defined(DEBUG)
	bool    debug_build(true);
#else
	bool    debug_build(false);
#endif
};

using namespace DCV;

////////////////////////////////////////////////////////////
// DLog() - Same as GenericDlog::DLog() except uses PinM instead of slot, chan.
// Converts PinM to slot, channel and calls GenericDlog::DLog().
bool UnisonDlog::DLog(
                int                   testINumber,
                const UTL::PinM      &pinm,
                double                value,
                double                expected,
                double                loLimit,
                double                hiLimit,
                DLOG_SCALE_ENUM       scale,
                DLOG_UNIT_ENUM        baseUnit,
                const char*           comment,
                int                   numDigits,
                STDF_RATIO_ENUM       stdfRatio
                )
{
	int slot = -1;
	int chan = 0;

    // determine slot and channel
    const utl_IPinML &ipins =UTL_GetInternalPinML( pinm );
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if( !ipinsIter.End() )
    {
        slot = (*ipinsIter).GetBoardSlot();
        chan = (*ipinsIter).GetBoardChannel();
    }

	bool retval = GenericDlog::DLog(
                    testINumber, 
                    slot, 
                    chan,
                    value, 
                    expected, 
                    loLimit, 
                    hiLimit,
                    scale, 
                    baseUnit, 
                    comment, 
                    numDigits, 
                    stdfRatio);

	return( retval );
}

// This version of DLog() takes a utl_IPinML plus an array of values as input, instead of a single value.
// Cpk analysis requires that all measurements were made under the same test conditions,
// because the same same limits and the same testID will be applied to all pins.
// Converts utl_PinML to slot, channel and calls GenericDlog::DLog().
//
// See the header file for detailed comments.
bool UnisonDlog::DLog(
		int                   testINumber,
		const utl_IPinML      &pins,
		UTL::FloatS1D         value,
		double                expected,
		double                loLimit,
		double                hiLimit,
		DCV::DLOG_SCALE_ENUM  displayScaling,
		DCV::DLOG_UNIT_ENUM   baseUnit,
		const char*           comment,
		int                   numDigits,
		DCV::STDF_RATIO_ENUM  stdfRatio
	)
{
	bool retval = true;
	unsigned numValues = value.GetSize();

	// Iterates through the pin list and the value array in parallel.
	// Stops at end of pin list.
	// If the value array is too short, the remaining pins fail. (No error message).
	// Note from Ben:  
	// utl_IRFloatS1DIter does not work when the sizes of the two lists are not equal.
	//
	utl_IPinMLIter pinItr = pins.Begin();
	for (unsigned n = 0; !pinItr.End(); ++n, ++pinItr) {
		int slot = (*pinItr).GetBoardSlot();
		int chan = (*pinItr).GetBoardChannel();

		double dlogValue;
		if ((n >= numValues) || (value == UTL::UTL_VOID) || (value[n] == UTL::UTL_VOID_VALUE)) {
			// NAN (not a number) forces a dlog failure
			dlogValue = std::numeric_limits<double>::quiet_NaN();
		} else {
			dlogValue = value[n];
		}

		retval &= GenericDlog::DLog(
			testINumber,
			slot,
			chan,
			dlogValue,
			expected,
			loLimit,
			hiLimit,
			displayScaling,
			baseUnit,
			comment,
			numDigits,
			stdfRatio );

		// Disable auto-increment for subsequent pins.
		// The increment (if any) has already occurred, on the first loop iteration.
		testINumber = TR_NO_INT;
	}  // for n

	return retval;
}
