
# ifndef CSRESAMPLE_H
# define CSRESAMPLE_H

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
 | Description: This class resamples time domain traces to any sample rate
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSResample
{

public:

/*============================================================*
    Resample a TD signal, apply an optional time delay.
 *============================================================*/
	static void ResampleTD
    (
		CSFloat64 sampleRateIn,     // [in] sample rate of input data
		CSFloat32 *pIn,				// [in] pointer to real-valued input array
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat64 sampleRateOut,	// [in] desired sample rate
		CSFloat32*& pOut,			// [out] pointer to the output array
									//	this should be the address of a CSFloat32*
									//	on return this points to the output data
									//	the caller is responsible for cleaning up this memory
		CSUInt32& numOut,			// [out] number of points in the output array
									//	this should be the address of a CSInt32
		CSFloat32 timeDelay=0.0f	// [in] optional parameter specifying time delay to be
									//	applied to the output data (the output will be delayed
									//	from the input by this amount)
    );

/*============================================================*
    Resample a TD signal, apply an optional time delay.
	Uses a mirroring of the waveform to reduce glitching
	at the expense of processing time. This method takes about
	twice as long as ResampleTD.
 *============================================================*/
	static void ResampleTDAlt
    (
		CSFloat64 sampleRateIn,     // [in] sample rate of input data
		CSFloat32 *pIn,				// [in] pointer to real-valued input array
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat64 sampleRateOut,	// [in] desired sample rate
		CSFloat32*& pOut,			// [out] pointer to the output array
									//	this should be the address of a CSFloat32*
									//	on return this points to the output data
									//	the caller is responsible for cleaning up this memory
		CSUInt32& numOut,			// [out] number of points in the output array
									//	this should be the address of a CSInt32
		CSFloat32 timeDelay=0.0f	// [in] optional parameter specifying time delay to be
									//	applied to the output data (the output will be delayed
									//	from the input by this amount)
    );

/*============================================================*
    Recommend usage parameters for Decimate() and ResampleTD()
	This will specify the decimation rates for up to two calls
	to Decimate() and determine whether ResampleTD() needs to
	be called. Note that it works to the nearest 
	EQUAL_SAMPLE_RATE_TOLERANCE in sample rate. 
	Returns the values below. Note 
	that the return values are >0 if a recommendation is found,
	<0 if not found or an error occurred.
 *============================================================*/
	static CSInt32 RecommendResampler
	(
		CSFloat64 sampleRateIn,		// [in] input sample rate
		CSFloat64 sampleRateOut,	// [in] desired output sample rate
		CSUInt32 &decimationRate1,	// [out] first decimation rate for Decimate()
		CSUInt32 &decimationRate2,	// [out] second decimation rate for Decimate()
		CSUInt32 &decimationRate3,	// [out] third decimation rate for Decimate()
		CSFloat64 maxOutputFreq_Hz=0.0	// [in] optional maximum usable frequency of the 
									//	output data, if specified, the anti-alias filtering
									//	in Decimate() is set to make sure that frequencies
									//	from DC up to this frequency are alias protected
	);

// sample rates differing by less than this tolerance (in Hz) will be called equal
#define RR_EQUAL_SAMPLE_RATE_TOLERANCE 0.1


// return values for RecommendResampler
#define RRDec1					1	//	use 1 stage of decimation
#define RRDec1Dec2				2	//	use 2 stages of decimation
#define RRDec1Dec2Dec3			3	//	use 3 stages of decimation
#define RRDec1Resamp			4	//	use 1 stage of decimation followed by the resampler
#define RRDec1Dec2Resamp		5	//	use 2 stages of decimation followed by the resampler
#define RRDec1Dec2Dec3Resamp	6	//	use 3 stages of decimation followed by the resampler
#define RRResamp				7	//	use the resampler
#define RRNoneNeeded			8	//	no decimation or resampling needed
#define RRNotFound				-1	//	a recommended resampling scheme was not found
#define RRInvalidSampleRate		-2	//	an invalid sample rate was specified

/*============================================================*
    Apply recommended resampling scheme to an array of data
 *============================================================*/
	static void DoRecommendedResampler
	(
		CSFloat64 sampleRateIn,		// [in] input sample rate
		CSFloat64 sampleRateOut,	// [in] desired output sample rate
		CSInt32 recommendedScheme,	// [in] the result of the call to RecommendResampler()
		CSUInt32 decimationRate1,	// [in] resulting first decimation from RecommendResampler()
		CSUInt32 decimationRate2,	// [in] resulting second decimation from RecommendResampler()
		CSUInt32 decimationRate3,	// [in] resulting third decimation from RecommendResampler()
		CSFloat32 *pIn,				// [in] input array of values to be resampled
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat32 *&pOut,			// [out] pointer to array of resampled values
		CSUInt32 &numOut			// [out] the number of points in the array pOut
	);

};	// class CSResample


# endif // CSRESAMPLE_H

