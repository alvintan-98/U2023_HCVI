/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Divide(double dConstant);
 *
 * Parameters:
 *
 * dConstant - the constant to divide into the points data associated with the
 *             JNI waveform in whose context this method is called.
 *
 * Description:
 *
 *     Divide the waveform in whose context the method is called by the given
 *     constant. The waveform is modified in place.
 */

void
CJNIWaveform::Divide(double dConstant)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wc_div(m_pDSPWaveform, dConstant, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Divide(double dConstant, CJNIWaveform& JNIWaveformOut);
 *
 * Parameters:
 *
 * dConstant - the constant to divide into the points data associated with the
 *             JNI waveform in whose context this method is called.
 *
 * JNIWaveformOut - the JNI waveform that is to receive the results of the
 *                  division operation.
 *
 * Description:
 *
 *     Divide the waveform in whose context the method is called by the given
 *     constant. The results are placed in the given output waveform.
 */

void
CJNIWaveform::Divide(double dConstant, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_div(m_pDSPWaveform, dConstant, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Divide(void);
 *
 * Description:
 *
 *     Divide a waveform by itself. The waveform is the one in whose context
 *     this method is called. The waveform is modified in place.
 */

void
CJNIWaveform::Divide(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wf_div(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Divide(CJNIWaveform& JNIWaveform)
 *
 * Parameters:
 *
 * JNIWaveform - the JNI waveform that is to be divided into the JNI
 *               waveform in whose context this method is called.
 *
 * Description:
 *
 *     Divide a waveform by another waveform. The waveform in whose context
 *     the method is called is modified in place by dividing it by the given
 *     waveform.
 */

void
CJNIWaveform::Divide(CJNIWaveform& JNIWaveform)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveform.SetWaveformData();

    ERRORTYPE error = wf_div(m_pDSPWaveform, JNIWaveform.m_pDSPWaveform, m_pDSPWaveform);

    JNIWaveform.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Divide(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 * JNIWaveformIn2 - the JNI waveform to divide into the JNI waveform in whose
 *                  context this method is called.
 *
 * JNIWaveformOut - the JNI waveform that receives the results of the
 *                  division.
 *
 * Description:
 *
 *     Divide a waveform by a second waveform, placing the results in a third
 *     waveform. The waveform in whose context the method is called is
 *     divided by a second, given waveform. The results are placed in a
 *     third, given waveform.
 */

void
CJNIWaveform::Divide(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_div(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform,
                             JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

