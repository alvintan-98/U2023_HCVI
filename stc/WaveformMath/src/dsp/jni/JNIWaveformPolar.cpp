/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::crect2polar( CJNIWaveform )
 *
 * Parameters:
 *
 * polarWaveform - the output waveform which stores the rect coords.
 *
 * Description:
 *
 *  Call the DSP utility library to perform a rect to polar conversion on the
 *  waveform in whose context this method is called.
 *
 * Return value:
 *
 *  There is no return value from this method.
 *
 *  There may be a JNI exception or a DSP exception pending when this method
 *  returns.
 */
void CJNIWaveform::crect2polar( CJNIWaveform & polarWaveform ) {
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    polarWaveform.SetWaveformData();

    ERRORTYPE error = polar( m_pDSPWaveform, polarWaveform.m_pDSPWaveform );

    polarWaveform.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}
