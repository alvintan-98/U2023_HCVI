/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

void CJNIWaveform::teMeas( __int32 comp, double offset, double threshold, __int32 numCycles, bool rising,
	__int32* numCyclesOut, double* outArray )
{
	//NOTE: entering JNI critical section

	SetWaveformData();

	ERRORTYPE error = te_meas_wf( m_pDSPWaveform, offset, comp, threshold, numCycles, (BOOLEAN_t)rising,
		&outArray[0], (int*)numCyclesOut, &outArray[1] );

	ReleaseWaveformData();

	//NOTE: leaving JNI critical section

    CheckDSPError(error);
}
