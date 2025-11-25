/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"


/*-----------------------------------------------------------------------------
 * void meanStdMeas(double* pResults, __int32 nComponent);
 *
 * Parameters:
 *
 *	pResults:		A -> to a double[4] array that will get the results.
 *	nComponent:		The waveform component to measure.
 *
 * Description:
 *
 *		Find mean, standard deviation, variance, and rms of this waveform.
 *
 * Returns:
 *
 *		pResults[0]:	mean
 *		pResults[1]:	standard deviation
 *		pResults[2]:	variance
 *		pResults[3]:	rms
 */

void
CJNIWaveform::meanStdMeas(double* pResults, __int32 nComponent)
{
	// Access to this waveform's data...
	SetWaveformData();

	// Do the measurement...
	ERRORTYPE error = mean_std_meas(
		m_pDSPWaveform,nComponent,
		&pResults[0],&pResults[1],&pResults[2],&pResults[3]
	);

	// Release access to this waveform's data...
	ReleaseWaveformData();

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * void meanStdIdxMeas(
 *		double* pResults, __int32 nComponent, __int32 nStart, __int32 nStop
 * );
 *
 * Parameters:
 *
 *	pResults:		A -> to a double[4] array that will get the results.
 *	nComponent:		The waveform component to measure.
 *	nStart:			The index in the waveform data at which to start.
 *	nStop:			The index in the waveform data at which to stop.
 *
 * Description:
 *
 *		Find mean, standard deviation, variance, and rms of part of this waveform.
 *
 * Returns:
 *
 *		pResults[0]:	mean
 *		pResults[1]:	standard deviation
 *		pResults[2]:	variance
 *		pResults[3]:	rms
 */

void
CJNIWaveform::meanStdIdxMeas(
	double* pResults, __int32 nComponent, __int32 nStart, __int32 nStop
)
{
	// Access to this waveform's data...
	SetWaveformData();

	// Do the measurement...
	ERRORTYPE error = mean_std_idx_meas(
		m_pDSPWaveform,nComponent,nStart,nStop,
		&pResults[0],&pResults[1],&pResults[2],&pResults[3]
	);

	// Release access to this waveform's data...
	ReleaseWaveformData();

    CheckDSPError(error);
}
