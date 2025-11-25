/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::CConv(void)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = cconv(m_pDSPWaveform, m_pDSPWaveform, m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::CConv(CJNIWaveform& JNIWaveformFilter)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformFilter.SetWaveformData();

    ERRORTYPE error = cconv(m_pDSPWaveform, JNIWaveformFilter.m_pDSPWaveform, m_pDSPWaveform);

    JNIWaveformFilter.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::CConv(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformFilter.SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = cconv(m_pDSPWaveform, JNIWaveformFilter.m_pDSPWaveform,
                            JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    JNIWaveformFilter.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

