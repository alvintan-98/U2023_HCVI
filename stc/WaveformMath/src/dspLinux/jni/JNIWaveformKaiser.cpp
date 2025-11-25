/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"


//================================================================================================================================
// Function name	: CJNIWaveform::Kaiser
// Description	    : Calcuates a kaiser waveform based on the input parameters
// Return type		: void
// Argument         :  __int32 comp
// Argument         : double per
// Argument         : double att
// Argument         : CJNIWaveform & wfOut - returned waveform
void CJNIWaveform::Kaiser( __int32 comp, double per, double att, CJNIWaveform & wfOut ) {
	//	NOTE: entering the JNI critical section, do not make any JNI calls here

	// Access to this waveform's data...
	SetWaveformData();
	wfOut.SetWaveformData();

	// Do the calculation...
	ERRORTYPE error = kaiser( m_pDSPWaveform, comp, per, att, wfOut.m_pDSPWaveform );

	// Release access to this waveform's data...
	ReleaseWaveformData();
	wfOut.ReleaseWaveformData();

	//NOTE: leaving the JNI critical section, ok to make JNI calls again

	//	Throw an exception if we have an error
    CheckDSPError(error);
}