/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void CJNIWaveform::demuxNew(
	__int32 nCount, WAVEFORM** ppWf, __int32* pMasks, __int32 nType, char* pszName
)
{
	SetWaveformData();

    ERRORTYPE error = demux_wf_to_wf(
		m_pDSPWaveform,nCount,(int*) pMasks,nType,pszName,ppWf
	);

	ReleaseWaveformData();

    CheckDSPError(error);
}

void
CJNIWaveform::muxNew(
    __int32 nBitsPerSample, __int32 nMUXFactor, bool bLSBFirst, __int32 nType, char* pszName,
    CJNIWaveform& jniWfOut
)
{
	SetWaveformData();

	ERRORTYPE error = mux_wf_to_wf(
		m_pDSPWaveform,nBitsPerSample,nMUXFactor,(BOOLEAN_t) bLSBFirst,nType,pszName,&jniWfOut.m_pDSPWaveform
	);

	ReleaseWaveformData();

    if (WARN < error)
    {
        jniWfOut.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    jniWfOut.SetJavaWaveformData();
}
