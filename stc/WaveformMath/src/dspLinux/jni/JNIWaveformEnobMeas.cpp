/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

double
CJNIWaveform::EnobMeas(double dFullScale, double dEPSW, double dEPSPh)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    double  bits;
    ERRORTYPE error = enob_meas(m_pDSPWaveform, dFullScale, dEPSW, dEPSPh, &bits);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return bits;
}

