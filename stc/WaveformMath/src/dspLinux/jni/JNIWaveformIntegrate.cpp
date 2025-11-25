/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

double
CJNIWaveform::Area(__int32 nFirst, __int32 nLast)
{
    double  dArea;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE   error = wf_area(m_pDSPWaveform, nFirst, nLast, &dArea);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return dArea;
}


void
CJNIWaveform::IntegrateSimpson(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wf_integr_s(m_pDSPWaveform, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::IntegrateSimpson(CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_integr_s(m_pDSPWaveform, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::IntegrateTrapezoidal(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = wf_integr_t(m_pDSPWaveform, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::IntegrateTrapezoidal(CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_integr_t(m_pDSPWaveform, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

