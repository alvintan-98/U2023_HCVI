/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::Concat(CJNIWaveform& JNIWaveformIn2, char* pszName, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformIn2.SetWaveformData();

    ERRORTYPE error = wf_concat(m_pDSPWaveform, JNIWaveformIn2.m_pDSPWaveform, pszName,
                                &JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformIn2.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    if (WARN < error)
    {
	free(JNIWaveformOut.m_pDSPWaveform);	
       	JNIWaveformOut.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // The DSP utility library returned a pointer to a DSP waveform. Copy the
    // data points to the corresponding Java waveform.
    JNIWaveformOut.SetJavaWaveformData();
}

