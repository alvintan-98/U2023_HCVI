/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Clip(double dConstant, __int32 nComponent);
 *
 * Parameters:
 *
 *  dConstant - the constant to use in clipping the points data associated with
 *              the JNI waveform in whose context this method is called.
 *  nComponent - the waveform component to process
 *
 * Description:
 *
 *  Clip the waveform in whose context the method is called by the given
 *  constant. The waveform is modified in place.
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns an error, a DSPException is thrown.
 */

void
CJNIWaveform::Clip(double dConstant, __int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wc_clip(m_pDSPWaveform, dConstant, nComponent, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Clip(double dConstant, CJNIWaveform& JNIWaveformOut, __int32 nComponent);
 *
 * Parameters:
 *
 *  dConstant - the constant to use in clipping the points data associated with the
 *              JNI waveform in whose context this method is called.
 *  JNIWaveformOut - the JNI waveform that is to receive the results of the
 *                   clipping operation.
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Clip the waveform in whose context the method is called by the given
 *  constant. The results are placed in the given output waveform.
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns an error, a DSPException is thrown.
 */

void
CJNIWaveform::Clip(double dConstant, CJNIWaveform& JNIWaveformOut, __int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_clip(m_pDSPWaveform, dConstant, nComponent,
                              JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Clip(__int32 nComponent);
 *
 * Parameters:
 *
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Clip a waveform by itself. The waveform is the one in whose context this
 *  method is called. The waveform is modified in place. (NOTE: This seems to
 *  be an utterly useless method, but the DSP utility library indicates that
 *  the input waveform(s) can be the same as the output.)
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns an error, a DSPException is thrown.
 */

void
CJNIWaveform::Clip(__int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wf_clip(m_pDSPWaveform, m_pDSPWaveform, nComponent, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Clip(CJNIWaveform& JNIWaveform, __int32 nComponent)
 *
 * Parameters:
 *
 *  JNIWaveform - the JNI waveform that is to be used to clip the JNI waveform in
 *                whose context this method is called.
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Clip a waveform by another waveform. The waveform in whose context the
 *  method is called is modified in place by clipping it by the given waveform.
 */

void
CJNIWaveform::Clip(CJNIWaveform& JNIWaveform, __int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveform.SetWaveformData();

    ERRORTYPE error = wf_clip(m_pDSPWaveform, JNIWaveform.m_pDSPWaveform,
                              nComponent, m_pDSPWaveform);

    JNIWaveform.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Clip(CJNIWaveform& JNIWaveformClip, CJNIWaveform& JNIWaveformOut,
 *                    __int32 nComponent)
 *
 * Parameters:
 *
 *  JNIWaveformClip - the JNI waveform to use to clip the JNI waveform in whose
 *                    context this method is called.
 *  JNIWaveformOut - the JNI waveform that receives the results of the clip.
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Clip a waveform by a second waveform, placing the results in a third
 *  waveform. The waveform in whose context the method is called is clipped by
 *  a second, given waveform. The results are placed in a third, given
 *  waveform.
 */

void
CJNIWaveform::Clip(CJNIWaveform& JNIWaveformClip, CJNIWaveform& JNIWaveformOut, __int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformClip.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_clip(m_pDSPWaveform, JNIWaveformClip.m_pDSPWaveform,
                              nComponent, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformClip.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::BiClip(double dLower, double dUpper, __int32 nComponent)
 *
 * Parameters:
 *
 *  dLower - the lower clipping constant.
 *  dUpper - the upper clipping constant.
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Call the DSP utility library to clip the nComponent of the context waveform
 *  by the lower and upper constants. The waveform is clipped in place.
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns an error, a DSPException is thrown.
 */

void
CJNIWaveform::BiClip(double dLower, double dUpper, __int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wc_bi_clip(m_pDSPWaveform, dLower, dUpper, nComponent,
                                 m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::BiClip(double dLower, double dUpper, CJNIWaveform& JNIWaveformOut,
 *                      __int32 nComponent)
 *
 * Parameters:
 *
 *  dLower - the lower clipping constant.
 *  dUpper - the upper clipping constant.
 *  JNIWaveformOut - the waveform to receive the results of the clipping operation.
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Call the DSP utility library to clip the nComponent of the context waveform
 *  by the lower and upper constants. The results are placed in the output
 *  waveform given.
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns error, a DSPException is thrown.
 *
 */

void
CJNIWaveform::BiClip(double dLower, double dUpper, CJNIWaveform& JNIWaveformOut, __int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wc_bi_clip(m_pDSPWaveform, dLower, dUpper, nComponent,
                                 JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::BiClip(__int32 nComponent)
 *
 * Parameters:
 *
 * nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Call the DSP utility library to clip the nComponent of the context
 *  waveform, using itself as the waveform for upper and lower bounds. The
 *  operation is performed in place. NOTE: This appears to be an utterly
 *  useless method, because it doesn't change the waveform at all; however, the
 *  DSP utility library doesn't preclude this situation so it's handled here in
 *  the JNI layer.
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns an error, a DSPException is thrown.
 *
 */

void
CJNIWaveform::BiClip(__int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wf_bi_clip(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform,
                                 nComponent, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::BiClip(CJNIWaveform& JNIWaveformOut, __int32 nComponent)
 *
 * Parameters:
 *
 *  JNIWaveformOut - the waveform to receive the results of the clipping operation.
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Call the DSP utility library to clip the nComponent of the context
 *  waveform, using itself as the waveform for both upper and lower bounds. The
 *  results of the operation are stored in the given output waveform. NOTE:
 *  This seems almost as useless as the previous method, because all it does is
 *  copy the context waveform to the output waveform. However, the DSP utility
 *  library doesn't preclude this situation, so it's handled here in the JNI
 *  layer.
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns an error, a DSPException is thrown.
 *
 */

void
CJNIWaveform::BiClip(CJNIWaveform& JNIWaveformOut, __int32 nComponent)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_bi_clip(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform,
                                 nComponent, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::BiClip(CJNIWaveform& JNIWaveformLower, CJNIWaveform& JNIWaveformUpper,
 *                      CJNIWaveform& JNIWaveformOut, __int32 nComponent)
 *
 * Parameters:
 *
 *  JNIWaveformLower - the waveform used as the lower bound of the clipping operation.
 *  JNIWaveformUpper - the waveform used as the upper bound of the clipping operation.
 *  JNIWaveformOut - the waveform to receive the results of the clipping operation.
 *  nComponent - the waveform component to process.
 *
 * Description:
 *
 *  Call the DSP utility library to clip the nCompoment of the context
 *  waveform, using the given waveforms for the lower and upper bounds. The
 *  results of the operation are stored in the given output waveform. The DSP
 *  utility library allows the input waveform(s) to be the same as the output
 *  waveform. It also allows the context waveform to be the same as either the
 *  lower or upper waveform or both. It even allows the lower waveform to be
 *  the same as the upper. These latter two cases seem to be utterly useless,
 *  but because they are not precluded by the DSP utility library, they are
 *  accounted for here.
 *
 * Return value:
 *
 *  There is no return value from this method. If the DSP utility library
 *  returns an error, a DSPException is thrown.
 */

void
CJNIWaveform::BiClip(CJNIWaveform& JNIWaveformLower, CJNIWaveform& JNIWaveformUpper,
                     CJNIWaveform& JNIWaveformOut, __int32 nComponent)
{
    ERRORTYPE error = NOERROR;

    // Establish whether any of the input waveforms equals one another.
    bool    bInputSameAsLower =
        (JNI_TRUE == m_pJNIEnv->IsSameObject(m_javaWaveform,
                                             JNIWaveformLower.m_javaWaveform));
    bool    bInputSameAsUpper =
        (JNI_TRUE == m_pJNIEnv->IsSameObject(m_javaWaveform,
                                             JNIWaveformUpper.m_javaWaveform));
    bool    bLowerSameAsUpper =
        (JNI_TRUE == m_pJNIEnv->IsSameObject(JNIWaveformLower.m_javaWaveform,
                                             JNIWaveformUpper.m_javaWaveform));

    // Establish whether any of the input waveforms is the same as the output.
    bool    bInputSameAsOutput =
        (JNI_TRUE == m_pJNIEnv->IsSameObject(m_javaWaveform,
                                             JNIWaveformOut.m_javaWaveform));
    bool    bLowerSameAsOutput =
        (JNI_TRUE == m_pJNIEnv->IsSameObject(JNIWaveformLower.m_javaWaveform,
                                             JNIWaveformOut.m_javaWaveform));
    bool    bUpperSameAsOutput =
        (JNI_TRUE == m_pJNIEnv->IsSameObject(JNIWaveformUpper.m_javaWaveform,
                                             JNIWaveformOut.m_javaWaveform));

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    //
    // Establish the lower waveform.
    //

    WavePtr_t   pWaveformLower = NULL;

    if (bInputSameAsLower)
    {
        pWaveformLower = m_pDSPWaveform;
    } else
    {
        JNIWaveformLower.SetWaveformData();
        pWaveformLower = JNIWaveformLower.m_pDSPWaveform;
    }

    //
    // Establish the upper waveform.
    //

    WavePtr_t   pWaveformUpper = NULL;

    if (bInputSameAsUpper)
    {
        pWaveformUpper = m_pDSPWaveform;
    } else if (bLowerSameAsUpper)
    {
        pWaveformUpper = pWaveformLower;
    } else
    {
        JNIWaveformUpper.SetWaveformData();
        pWaveformUpper = JNIWaveformUpper.m_pDSPWaveform;
    }

    //
    // Establish the output waveform.
    //

    WavePtr_t   pWaveformOut = NULL;

    if (bInputSameAsOutput)
    {
        pWaveformOut = m_pDSPWaveform;
    } else if (bLowerSameAsOutput)
    {
        pWaveformOut = JNIWaveformLower.m_pDSPWaveform;
    } else if (bUpperSameAsOutput)
    {
        pWaveformOut = JNIWaveformUpper.m_pDSPWaveform;
    } else
    {
        JNIWaveformOut.SetWaveformData();
        pWaveformOut = JNIWaveformOut.m_pDSPWaveform;
    }

    // Call to the DSP utility library to clip the waveform.
    error = wf_bi_clip(m_pDSPWaveform, pWaveformLower, pWaveformUpper,
                       nComponent, pWaveformOut);

    // Clean up DSP waveform pointers on the way out, if necessary.

    if (pWaveformOut == JNIWaveformOut.m_pDSPWaveform)
    {
        JNIWaveformOut.ReleaseWaveformData();
    }

    if (pWaveformUpper == JNIWaveformUpper.m_pDSPWaveform)
    {
        JNIWaveformUpper.ReleaseWaveformData();
    }

    if (pWaveformLower == JNIWaveformLower.m_pDSPWaveform)
    {
        JNIWaveformLower.ReleaseWaveformData();
    }

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

