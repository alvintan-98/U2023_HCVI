/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Normalize(void)
 *
 * Parameters:
 *
 * There are no parameters to this method.
 *
 * Description:
 *
 *  Call the DSP utility library to normalize (scale) the waveform in whose
 *  context this method is called. The waveform is modified in place.
 *
 * Return value:
 *
 *  There is no return value from this method.
 *
 *  There may be a JNI exception or a DSP exception pending when this method
 *  returns.
 */

void
CJNIWaveform::Normalize(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = wf_norm(m_pDSPWaveform, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Normalize(CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 * JNIWaveformOut - the JNI waveform that is to receive the results of
 *                  normalizing the context waveform.
 *
 * Description:
 *
 * Call the DSP utility library to normalize the waveform in whose context this
 * method is called. The results are placed in the given output waveform.
 *
 * Return value:
 *
 * There is no return value from this method.
 *
 *  There may be a JNI exception or a DSP exception pending when this method
 *  returns.
 */

void
CJNIWaveform::Normalize(CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_norm(m_pDSPWaveform, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

