/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Subtract(double dConstant);
 *
 * Parameters:
 *
 * dConstant - the constant to subtract from the points data associated with the JNI
 *             waveform in whose context this method is called.
 *
 * Description:
 *
 *     Subtract the given constant from the waveform in whose context the method
 *     is called. The waveform is modified in place.
 */

void
CJNIWaveform::Subtract(double dConstant)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = wc_sub(m_pDSPWaveform, dConstant, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Subtract(double dConstant, CJNIWaveform& JNIWaveformOut);
 *
 * Parameters:
 *
 * dConstant - the constant to subtract from the points data associated with the
 *             JNI waveform in whose context this method is called.
 *
 * JNIWaveformOut - the JNI waveform that is to receive the results of the
 *                  subtraction operation.
 *
 * Description:
 *
 *     Subtract a the given constant from the waveform in whose context the
 *     method is called. The results are placed in the given output waveform.
 */

void
CJNIWaveform::Subtract(double dConstant, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_sub(m_pDSPWaveform, dConstant, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Subtract(void);
 *
 * Description:
 *
 *     Subtract a waveform from itself. The waveform is the one in whose context
 *     this method is called. The waveform is modified in place.
 */

void
CJNIWaveform::Subtract(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = wf_sub(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Subtract(CJNIWaveform& JNIWaveform)
 *
 * Parameters:
 *
 * JNIWaveform - the JNI waveform that is to be subtracted from the JNI waveform
 *               in whose context this method is called.
 *
 * Description:
 *
 *     Subtract a waveform from another waveform. The waveform in whose context
 *     the method is called is modified in place by adding the given waveform to
 *     it.
 */

void
CJNIWaveform::Subtract(CJNIWaveform& JNIWaveform)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveform.SetWaveformData();

    ERRORTYPE error = wf_sub(m_pDSPWaveform, JNIWaveform.m_pDSPWaveform, m_pDSPWaveform);

    JNIWaveform.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Subtract(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 * JNIWaveformIn2 - the JNI waveform to subtract from the JNI waveform in whose
 *                  context this method is called.
 *
 * JNIWaveformOut - the JNI waveform that receives the results of the
 *                  subtraction.
 *
 * Description:
 *
 *     Subtract a waveform from a second waveform, placing the results in a
 *     third waveform. The waveform in whose context the method is called is
 *     added to a second, given waveform. The results are placed in a third,
 *     given waveform.
 */

void
CJNIWaveform::Subtract(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_sub(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform,
                             JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

