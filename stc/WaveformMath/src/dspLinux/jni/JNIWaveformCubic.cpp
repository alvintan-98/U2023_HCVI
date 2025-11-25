/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"
#include "JNICubic.h"

void
CJNIWaveform::ClampSplineInterpolate(__int32 nComp, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

#ifdef WIN32
    ERRORTYPE error = clamp_spline_interp(m_pDSPWaveform, nComp, JNIWaveformOut.m_pDSPWaveform);
#else
    ERRORTYPE error = 0;
#endif  /* WIN32 */

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

CJNICubic*
CJNIWaveform::ClampedSpline(__int32 nComp)
{
    CJNICubic*  pJNICubic = NULL;
    CUBIC*  pDSPCubic = NULL;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

#ifdef WIN32
    ERRORTYPE error = clamped_spline(m_pDSPWaveform, nComp, &pDSPCubic);
#else
    clamped_spline(m_pDSPWaveform, nComp, &pDSPCubic);
    ERRORTYPE error = 0;
#endif
    int       count = m_pDSPWaveform->w_asize;

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    pJNICubic = new CJNICubic(m_pJNIEnv, pDSPCubic, count);
    return pJNICubic;
}

CJNICubic*
CJNIWaveform::LinearSpline(__int32 nComp)
{
    CJNICubic*  pJNICubic = NULL;
    CUBIC*  pDSPCubic = NULL;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

#ifdef WIN32
    ERRORTYPE error = linear_spline(m_pDSPWaveform, nComp, &pDSPCubic);
#else
    ERRORTYPE error = 0;
#endif
    int       count = m_pDSPWaveform->w_asize;

    // This is a kludge to overcome what appears to be a bug with an
    // apparently uninitialized variable in the dsp linear_spline code
    // on Solaris.  See bug 218 from the original bug list.
    //
    // Begin Kludge

    // if error is something whacky, it is probably an unininitialized
    // value and really means NOERROR since no actual error value was set.
    if (error > MAX_DSP_ERRORS)
        error = NOERROR;

    // End Kludge

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    pJNICubic = new CJNICubic(m_pJNIEnv, pDSPCubic, count);
    return pJNICubic;
}

CJNICubic*
CJNIWaveform::NaturalSpline(__int32 nComp)
{
    CJNICubic*  pJNICubic = NULL;
    CUBIC*  pDSPCubic = NULL;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

#ifdef WIN32
    ERRORTYPE error = natural_spline(m_pDSPWaveform, nComp, &pDSPCubic);
#else
    ERRORTYPE error = 0;
#endif

    int       count = m_pDSPWaveform->w_asize;

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    pJNICubic = new CJNICubic(m_pJNIEnv, pDSPCubic, count);
    return pJNICubic;
}

void CJNIWaveform::naturalSplineInterp( CJNIWaveform& JNIWaveformOut, __int32 comp ){
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = natl_spline_interp( m_pDSPWaveform, comp, JNIWaveformOut.m_pDSPWaveform );

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

void CJNIWaveform::xyInterp( __int32 numPoints, CJNIWaveform& wfX, CJNIWaveform& wfY, char* name ){
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    wfX.SetWaveformData();
    wfY.SetWaveformData();

    ERRORTYPE error = xy_to_wf( numPoints, wfX.m_pDSPWaveform, wfY.m_pDSPWaveform, name, &m_pDSPWaveform );

    SetJavaWaveformData();

    wfX.ReleaseWaveformData();
    wfY.ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}
