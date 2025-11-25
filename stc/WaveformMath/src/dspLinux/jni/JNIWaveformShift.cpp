/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Shift(__int32 nDirection, __int32 nNumBits)
 *
 * Parameters:
 *
 *  nDirection - the direction to shift each sample in the waveform in whose
 *                  context this method is called.
 *  nNumBits - the number of bits to shift each sample.
 *
 * Description:
 *
 *  Shift each sample of the waveform in whose context this method is called by
 *  the given number of bits in the given direction. The waveform is modified
 *  in place.
 */

void
CJNIWaveform::Shift(__int32 nDirection, __int32 nNumBits)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = wc_shift(m_pDSPWaveform, nDirection, nNumBits, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Shift(__int32 nDirection, __int32 nNumBits, CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 *  jintDirection - the direction to shift each sample of in the waveform in whose
 *                  context this method is called.
 *  jintNumBits - the number of bits to shift each sample.
 *  JNIWaveformOut - the JNI waveform that is to receive the results of the
 *                   shift operation.
 *
 * Description:
 *
 *  Shift each sample of the waveform in whose context this method is called by
 *  the given number of bits in the given direction. The results are placed in
 *  the given output waveform.
 */

void
CJNIWaveform::Shift(__int32 nDirection, __int32 nNumBits, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_shift(m_pDSPWaveform, nDirection, nNumBits,
                               JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

