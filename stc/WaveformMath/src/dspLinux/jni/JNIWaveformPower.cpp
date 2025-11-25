/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::wf_power( CJNIWaveform, double )
 *
 * Parameters:
 *
 * rectWaveform - the output waveform which stores the rect coords.
 * exponent - power to raise it to
 *
 * Description:
 *
 *  Call the DSP utility library to perform a polar to rect conversion on the
 *  waveform in whose context this method is called.
 *
 * Return value:
 *
 *  There is no return value from this method.
 *
 *  There may be a JNI exception or a DSP exception pending when this method
 *  returns.
 */
void CJNIWaveform::power( CJNIWaveform & wfOut, double exponent ) {
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    wfOut.SetWaveformData();

    ERRORTYPE error = wf_power( m_pDSPWaveform, exponent, wfOut.m_pDSPWaveform );

    wfOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}
