
#ifndef CSTimeToFreqMath_H
#define CSTimeToFreqMath_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2001, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/


/*============================================================================*
 | Description: This class calculates joint time-frequency transforms for
 |				time to frequency measurements.
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSTimeToFreqMath
{

public:


/*============================================================*
    Calculate TimeToFreq with RBW specified
 *============================================================*/
	static void ComputeForGivenRBW
	(
		CSFloat32* pTDData,			// [in] pointer to the time domain data array
		CSUInt32 numTDPoints,		// [in] number of elements in the ppTDData array
		CSFloat64 requestedRBW_Hz,	// [in] the requested RBW in Hz
		CSFloat64 maxTime_Sec,		// [in] the maximum time at which the spectrum
									//		will be computed
		CSFloat64& actualRBW_Hz,	// [out] the actual RBW in Hz
		CSFloat64& actualRTW_Sec,	// [out] the actual RTW in seconds
		CSUInt32& numPoints,		// [out] number of points in the time and freq arrays
		CSFloat64*& pTime,			// [out] pointer to the output Time array
		CSFloat64*& pFreq,			// [out] pointer to the output Freq array
									//		these should be the addresses of CSFloat64*'s
									//		on return this points to the output data
									//		the caller is responsible for cleaning up 
									//		this memory
		CSFloat64 sampleRate_Hz = 65e6,		// [in] optional sample rate of the pTDData
		CSFloat64 finalIF_Hz = 13e6,		// [in] optional final IF
		CSFloat64 scanStartFreq_Hz = 3e6,	// [in] optional start frequency
		CSFloat64 scanStopFreq_Hz = 23e6	// [in] optional stop frequency for searching
											//		for the maximum in the frequency spectrum
	);


/*============================================================*
    Calculate TimeToFreq with RTW specified
 *============================================================*/
	static void ComputeForGivenRTW
	(
		CSFloat32* pTDData,			// [in] pointer to the time domain data array
		CSUInt32 numTDPoints,		// [in] number of elements in the ppTDData array
		CSFloat64 requestedRTW_Sec,	// [in] the requested RTW in seconds
		CSFloat64 maxTime_Sec,		// [in] the maximum time at which the spectrum
									//		will be computed
		CSFloat64& actualRBW_Hz,	// [out] the actual RBW in Hz
		CSFloat64& actualRTW_Sec,	// [out] the actual RTW in seconds
		CSUInt32& numPoints,		// [out] number of points in the time and freq arrays
		CSFloat64*& pTime,			// [out] pointer to the output Time array
		CSFloat64*& pFreq,			// [out] pointer to the output Freq array
									//		these should be the addresses of CSFloat64*'s
									//		on return this points to the output data
									//		the caller is responsible for cleaning up 
									//		this memory
		CSFloat64 sampleRate_Hz = 65e6,		// [in] optional sample rate of the pTDData
		CSFloat64 finalIF_Hz = 13e6,		// [in] optional final IF
		CSFloat64 scanStartFreq_Hz = 3e6,	// [in] optional start frequency
		CSFloat64 scanStopFreq_Hz = 23e6	// [in] optional stop frequency for searching
											//		for the maximum in the frequency spectrum
	);


/*============================================================*
    Calculate the RBW for the measurement (which is performed
	with a rectangular window) from the specified RTW for the
	measurement (which involves the use of a Hamming window). 
	Returns RBW in Hz
 *============================================================*/
	static CSFloat64 CalcMeasRBWFromRTW
	(
		CSFloat64 RTW_Sec,			// [in] RTW in seconds
		CSFloat64 maxTime_Sec,		// [in] maximum time at which the spectrum
									//		will be computed in seconds
		CSFloat64 sampleRate_Hz = 65e6	// [in] optional sample rate
	);


/*============================================================*
    Calculate the RBW for the measurement (which is performed
	with a rectangular window) from the specified RBW for the
	measurement (which involves the use of a Hamming window). 
	Returns RBW in Hz
 *============================================================*/
	static CSFloat64 CalcMeasRBWFromRBW
	(
		CSFloat64 RBW_Hz,			// [in] RBW in Hz
		CSFloat64 maxTime_Sec,		// [in] maximum time at which the spectrum
									//		will be computed in seconds
		CSFloat64 sampleRate_Hz = 65e6	// [in] optional sample rate
	);


};	// class CSTimeToFreqMath

#endif

