/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"


/*-----------------------------------------------------------------------------
 * double medianMeas(__int32 nComponent);
 *
 * Parameters:
 *
 *	nComponent:		The waveform component to measure.
 *
 * Description:
 *
 *		Find median of the specified component of this waveform.
 *
 * Returns:
 *
 *		double:		The measured median.
 */

double
CJNIWaveform::medianMeas(__int32 nComponent)
{
	double dMedian;

	// Access to this waveform's data...
	SetWaveformData();

	// Do the measurement...
	ERRORTYPE error = median_meas(m_pDSPWaveform,nComponent,&dMedian);

	// Release access to this waveform's data...
	ReleaseWaveformData();

	// Fatal error?
    CheckDSPError(error);

	return (dMedian);
}
