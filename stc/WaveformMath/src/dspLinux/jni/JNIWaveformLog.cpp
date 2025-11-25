/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"


/*-----------------------------------------------------------------------------
 * CJNIWaveform::log(double base)
 *
 * Parameters:
 *
 *  dBase - the logarithmic base to apply to the waveform.
 *
 * Description:
 *
 *  Calculate the log of the current waveform with the given base.
 *
 */

void
CJNIWaveform::log(double dBase)
{
    //	NOTE: entering the JNI critical section, do not make any JNI calls here

    SetWaveformData();

    ERRORTYPE error = wf_log(m_pDSPWaveform, dBase, m_pDSPWaveform);

    ReleaseWaveformData();

    //NOTE: leaving the JNI critical section, ok to make JNI calls again

    CheckDSPError(error);
}


//================================================================================================================================
// Function name	: CJNIWaveform::log
// Description	    : This calculates the log of a waveform, producing another waveform
// Return type		: void
// Argument         :  double base
// Argument         : CJNIWaveform & wfOut - the reference to a waveform which gets returned
void CJNIWaveform::log( double base, CJNIWaveform & wfOut ) {
    //	NOTE: entering the JNI critical section, do not make any JNI calls here

    // Access to this waveform's data...
    SetWaveformData();
    wfOut.SetWaveformData();

    // Do the calculation...
    ERRORTYPE error = wf_log( m_pDSPWaveform, base, wfOut.m_pDSPWaveform );

    // Release access to this waveform's data...
    ReleaseWaveformData();
    wfOut.ReleaseWaveformData();

    //NOTE: leaving the JNI critical section, ok to make JNI calls again

    //	Throw an exception if we have an error
    CheckDSPError(error);
}