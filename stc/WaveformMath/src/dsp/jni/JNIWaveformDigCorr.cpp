/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::DigitalCorrelation(CJNIWaveform& JNIWaveformCorr, __int32 nBitMask, double dOffset,
                                 double* pdCorrIDX, __int32* pnStatus)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformCorr.SetWaveformData();

    int nStatus;
    ERRORTYPE error = dig_corr(m_pDSPWaveform, JNIWaveformCorr.m_pDSPWaveform, nBitMask, dOffset,
                               pdCorrIDX, &nStatus);
    *pnStatus = nStatus;

    JNIWaveformCorr.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

