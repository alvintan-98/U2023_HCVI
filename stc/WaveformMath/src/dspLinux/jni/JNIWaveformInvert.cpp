/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Invert(double dConstant);
 *
 * Parameters:
 *
 * dConstant - the constant to be divided by the points data associated with the
 *             JNI waveform in whose context this method is called.
 *
 * Description:
 *
 *     Divide the given constant by the waveform in whose context the method is
 *     called. The waveform is modified in place.
 */

void
CJNIWaveform::Invert(double dConstant)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = wc_invert(m_pDSPWaveform, dConstant, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Invert(double dConstant, CJNIWaveform& JNIWaveformOut);
 *
 * Parameters:
 *
 * dConstant - the constant to be divided by the points data associated with the
 *             JNI waveform in whose context this method is called.
 *
 * JNIWaveformOut - the JNI waveform that is to receive the results of the
 *                  inversion operation.
 *
 * Description:
 *
 *    Divide the given constant by the waveform in whose context the method is
 *    called. The results are placed in the given output waveform.
 */

void
CJNIWaveform::Invert(double dConstant, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_invert(m_pDSPWaveform, dConstant, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

