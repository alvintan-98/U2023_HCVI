/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::GroupDelayNew(CJNIWaveform& JNIWaveformRef, double dBWLimit, char* pszGdWfName,
                            CJNIWaveform& JNIWaveformGroupDelay, char* pszFrWfName,
                            CJNIWaveform& JNIWaveformFreqResp)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformRef.SetWaveformData();

    ERRORTYPE error = group_delay(m_pDSPWaveform, JNIWaveformRef.m_pDSPWaveform, dBWLimit,
                                  pszGdWfName, &JNIWaveformGroupDelay.m_pDSPWaveform, pszFrWfName,
                                  &JNIWaveformFreqResp.m_pDSPWaveform);

    JNIWaveformRef.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    if (WARN < error)
    {
    	free(JNIWaveformGroupDelay.m_pDSPWaveform);
	free(JNIWaveformFreqResp.m_pDSPWaveform);
        JNIWaveformGroupDelay.m_pDSPWaveform = NULL;
        JNIWaveformFreqResp.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // Copy the DSP waveform data to the Java waveforms.
    JNIWaveformGroupDelay.SetJavaWaveformData();
    JNIWaveformFreqResp.SetJavaWaveformData();
}
