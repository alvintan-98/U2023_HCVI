/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::FFTFiltNew(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformFilter.SetWaveformData();

    ERRORTYPE error = fft_filt(m_pDSPWaveform, JNIWaveformFilter.m_pDSPWaveform,
                               &JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformFilter.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    JNIWaveformOut.SetJavaWaveformData();
}


void
CJNIWaveform::FreqFiltNew(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformFilter.SetWaveformData();

    ERRORTYPE error = freq_filt(m_pDSPWaveform, JNIWaveformFilter.m_pDSPWaveform,
                                &JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformFilter.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    JNIWaveformOut.SetJavaWaveformData();
}


void
CJNIWaveform::FreqNew(CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = freq(m_pDSPWaveform, &JNIWaveformOut.m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    JNIWaveformOut.SetJavaWaveformData();
}


void
CJNIWaveform::FreqMagFiltNew(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformFilter.SetWaveformData();

    ERRORTYPE error = freq_mag_filt(m_pDSPWaveform, JNIWaveformFilter.m_pDSPWaveform,
                                    &JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformFilter.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    JNIWaveformOut.SetJavaWaveformData();
}


void
CJNIWaveform::FreqMagNew(CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = freq_mag(m_pDSPWaveform, &JNIWaveformOut.m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    JNIWaveformOut.SetJavaWaveformData();
}


void
CJNIWaveform::LenFFTNew(__int32 nLen, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = len_fft(m_pDSPWaveform, nLen, &JNIWaveformOut.m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    JNIWaveformOut.SetJavaWaveformData();
}

