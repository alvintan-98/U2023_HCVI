/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"


//================================================================================================================================
// Function name	: CJNIWaveform::Ifft
// Description	    : calculates the inverse Discrete Fourier Transform
// Return type		: void
// Argument         : CJNIWaveform & wfOut - returned waveform
void CJNIWaveform::Ifft( CJNIWaveform & wfOut )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
	wfOut.SetWaveformData();
    ERRORTYPE error = ifft( m_pDSPWaveform, wfOut.m_pDSPWaveform );
    ReleaseWaveformData();
	wfOut.ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}
