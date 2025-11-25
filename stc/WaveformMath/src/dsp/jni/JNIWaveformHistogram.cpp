/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"


//================================================================================================================================
// Function name	: CJNIWaveform::histogram
// Description	    : This creates a histogram from a waveform.
// Return type		: void 
// Argument         :  __int32 type - the type of histogram to perform
// Argument         : bool bZero - not sure what this does
// Argument         : CJNIWaveform & wfOut - reference to the return waveform
void CJNIWaveform::histogram( __int32 type, bool bZero, CJNIWaveform & wfOut ) {
	//	NOTE: entering the JNI critical section, do not make any JNI calls here

	// Access to this waveform's data...
	SetWaveformData();
	wfOut.SetWaveformData();

	// Do the calculation...
	ERRORTYPE error = histogram_wf_to_wf( m_pDSPWaveform, type, (BOOLEAN_t)bZero, wfOut.m_pDSPWaveform );

	// Release access to this waveform's data...
	ReleaseWaveformData();
	wfOut.ReleaseWaveformData();

	//NOTE: leaving the JNI critical section, ok to make JNI calls again

	//	Throw an exception if we have an error
    CheckDSPError(error);
}