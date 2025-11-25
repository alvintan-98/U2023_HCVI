/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::FConvolution(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = fconv(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::FConvolution(CJNIWaveform& JNIWaveform)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveform.SetWaveformData();

    ERRORTYPE error = fconv(m_pDSPWaveform, JNIWaveform.m_pDSPWaveform, m_pDSPWaveform);

    JNIWaveform.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::FConvolution(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = fconv(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform,
                            JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::FCorrelation(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = fcorr(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::FCorrelation(CJNIWaveform& JNIWaveform)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveform.SetWaveformData();

    ERRORTYPE error = fcorr(m_pDSPWaveform, JNIWaveform.m_pDSPWaveform, m_pDSPWaveform);

    JNIWaveform.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::FCorrelation(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = fcorr(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform,
                            JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

