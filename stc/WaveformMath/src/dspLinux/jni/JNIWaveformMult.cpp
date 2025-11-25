/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Multiply(double dConstant);
 *
 * Parameters:
 *
 * dConstant - the constant to multiply to the points data associated with the
 *             JNI waveform in whose context this method is called.
 *
 * Description:
 *
 *     Multiply the waveform in whose context the method is called by the given
 *     constant. The waveform is modified in place.
 */

void
CJNIWaveform::Multiply(double dConstant)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = wc_mult(m_pDSPWaveform, dConstant, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Multiply(double dConstant, CJNIWaveform& JNIWaveformOut);
 *
 * Parameters:
 *
 * dConstant - the constant to multiply to the points data associated with the
 *             JNI waveform in whose context this method is called.
 *
 * JNIWaveformOut - the JNI waveform that is to receive the results of the
 *                  multiplication operation.
 *
 * Description:
 *
 *     Multiply the waveform in whose context the method is called by the given
 *     constant. The results are placed in the given output waveform.
 */

void
CJNIWaveform::Multiply(double dConstant, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_mult(m_pDSPWaveform, dConstant, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Multiply(void);
 *
 * Description:
 *
 *     Multiply a waveform by itself. The waveform is the one in whose context
 *     this method is called. The waveform is modified in place.
 */

void
CJNIWaveform::Multiply(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = wf_mult(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Multiply(CJNIWaveform& JNIWaveform)
 *
 * Parameters:
 *
 * JNIWaveform - the JNI waveform that is to be used to multiply the JNI
 *               waveform in whose context this method is called by.
 *
 * Description:
 *
 *     Multiply a waveform by another waveform. The waveform in whose context
 *     the method is called is modified in place by mutiplying it by the given
 *     waveform.
 */

void
CJNIWaveform::Multiply(CJNIWaveform& JNIWaveform)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveform.SetWaveformData();

    ERRORTYPE error = wf_mult(m_pDSPWaveform, JNIWaveform.m_pDSPWaveform, m_pDSPWaveform);

    JNIWaveform.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Multiply(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 * JNIWaveformIn2 - the JNI waveform to multiplythe JNI waveform in whose context
 *                  this method is called by.
 *
 * JNIWaveformOut - the JNI waveform that receives the results of the
 *                  multiplication.
 *
 * Description:
 *
 *     Multiply a waveform by a second waveform, placing the results in a third
 *     waveform. The waveform in whose context the method is called is
 *     multiplied by a second, given waveform. The results are placed in a
 *     third, given waveform.
 */

void
CJNIWaveform::Multiply(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_mult(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform,
                              JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

