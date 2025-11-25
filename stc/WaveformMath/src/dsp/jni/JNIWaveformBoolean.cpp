/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Boolean(__int32 nOperation, __int32 nMask)
 *
 * Parameters:
 *
 *  nOperation - the boolean operation to perform on each waveform sample.
 *  nMask - the data to be applied to the waveform.
 *
 * Description:
 *
 *  Perform the given boolean operation on each sample of the waveform in whose
 *  context this method is called, using the given mask. The waveform is
 *  modified in place.
 */

void
CJNIWaveform::Boolean(__int32 nOperation, __int32 nMask)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wc_boolean(m_pDSPWaveform, nOperation, nMask, m_pDSPWaveform);
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Boolean(jint jintOperation, jint jintMask, CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 *  nOperation - the boolean operation to perform on each waveform sample.
 *  nMask - the data to be applied to the waveform.
 *  JNIWaveformOut - the JNI waveform that is to receive the results of the
 *                   boolean operation.
 *
 * Description:
 *
 *  Perform the given boolean operation on each sample of the waveform in whose
 *  context this method is called, using the given mask. The results are placed
 *  in the given output waveform.
 */

void
CJNIWaveform::Boolean(__int32 nOperation, __int32 nMask, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_boolean(m_pDSPWaveform, nOperation, nMask,
                                 JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Boolean(__int32 nOperation)
 *
 * Parameters:
 *
 *  nOperation - the boolean operation to perform on each waveform sample.
 *
 * Description:
 *
 *  Perform the given boolean operation on the waveform in whose context this
 *  method is called. The waveform is modified in place.
 */

void
CJNIWaveform::Boolean(__int32 nOperation)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wf_boolean(m_pDSPWaveform, m_pDSPWaveform, nOperation, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Boolean(__int32 nOperation, CJNIWaveform& JNIWaveformIn2)
 *
 * Parameters:
 *
 *  nOperation - the boolean operation to perform on each waveform sample.
 *  JNIWaveformIn2 - the JNI waveform to use in the boolean operation.
 *
 * Description:
 *
 *  Perform the given boolean operation on each sample of the the waveform in
 *  whose context this method is called, using the given waveform as data. The
 *  context waveform receives the output of the operation.
 */

void
CJNIWaveform::Boolean(__int32 nOperation, CJNIWaveform& JNIWaveformIn2)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();

    ERRORTYPE error = wf_boolean(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform, nOperation,
                                 m_pDSPWaveform);

    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Boolean(__int32 nOperation, CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 *  nOperation - the boolean operation to perform on each waveform sample.
 *  JNIWaveformIn2 - the JNI waveform to use in the boolean operation.
 *  JNIWaveformOut - the JNI waveform that receives the results of the
 *                   boolean operation.
 *
 * Description:
 *
 *  Perform the given boolean operation on each sample of the the waveform in
 *  whose context this method is called, using the second waveform given as
 *  data. The given output waveform receives the output of the operation.
 */

void
CJNIWaveform::Boolean(__int32 nOperation, CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_boolean(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform, nOperation,
                                 JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

