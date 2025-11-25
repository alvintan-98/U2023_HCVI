
# ifndef CSDECIMATE_H
# define CSDECIMATE_H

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
 | Description: This class decimates the sample rate of a waveform.
 |              Valid decimation rates are 2, 3, 4, 5, 6, 7, 8, 9, 10 and 13.
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"
#include "CSStatus.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSDecimate
{

public:

/*============================================================*
    Decimate (down sample) a signal
	Rigorous anti-aliasing is provided through an FIR filter
	Usable passband is DC up to one-fourth of the output sample rate
 *============================================================*/
	static void Decimate
	(
		CSFloat32 *pIn,				// [in] pointer to the input array
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat32*& pOut,			// [out] pointer to the output array
									//	this should be the address of a CSFloat32*
									//	on return this points to the output data
									//	the caller is responsible for cleaning up this memory
		CSUInt32& numOut,			// [out] number of points in the output array
									//	this should be the address of a CSInt32
		CSUInt32 decimationRate		// [in] decimation rate, valid values are 2-10 and 13
	);



/*============================================================*
    Decimate (down sample) a signal
	Warning: No anti-aliasing is provided
 *============================================================*/
	static void DecimateUnprotected
	(
		CSFloat32 *pIn,				// [in] pointer to the input array
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat32*& pOut,			// [out] pointer to the output array
									//	this should be the address of a CSFloat32*
									//	on return this points to the output data
									//	the caller is responsible for cleaning up this memory
		CSUInt32& numOut,			// [out] number of points in the output array
									//	this should be the address of a CSInt32
		CSUInt32 decimationRate		// [in] decimation rate, valid values are integers >0
	);



/*============================================================*
    Decimate (down sample) a signal while applying an FIR
	filter. Uses a mirrored version of the input and output
	parts of the trace when points are needed for the FIR
	filter. In general, this produces less glitching.
 *============================================================*/
	static void DecimateFIR
	(
		CSFloat32 *pIn,				// [in] pointer to the input array
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat32 *pOut,			// [in] pointer to the output array
		CSUInt32 numOut,			// [in] number of points which pOut can hold
		const CSFloat32 *taps,		// [in] pointer to the FIR tap coefficients
		CSUInt32 numTaps,			// [in] number of FIR taps (must be odd)
		CSUInt32 decRate			// [in] decimation rate
	);



/*============================================================*
    Decimate (down sample) a signal while applying an FIR
	filter. Performs a circular convolution where the end of
	the trace is wrapped with the beginning when points are
	needed for the FIR filter.
 *============================================================*/
	static void DecimateFIRAlt
	(
		CSFloat32 *pIn,				// [in] pointer to the input array
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat32 *pOut,			// [in] pointer to the output array
		CSUInt32 numOut,			// [in] number of points which pOut can hold
		const CSFloat32 *taps,		// [in] pointer to the FIR tap coefficients
		CSUInt32 numTaps,			// [in] number of FIR taps (must be odd)
		CSUInt32 decRate			// [in] decimation rate
	);

}; // class CSDecimate


# endif // CSDECIMATE_H

