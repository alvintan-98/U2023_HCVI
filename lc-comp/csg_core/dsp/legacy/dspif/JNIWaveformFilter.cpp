/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::BandPassNew(double dSampleFreq, double dLowFreq, double dHighFreq, __int32 nLen,
                          char* pszHName, char* pszExtName, CJNIWaveform& JNIWaveformExt,
                          double* pdDev)
{

    ERRORTYPE error = band_pass(dSampleFreq, dLowFreq, dHighFreq, nLen, pszHName, pszExtName,
                                &m_pDSPWaveform, &JNIWaveformExt.m_pDSPWaveform, pdDev);
    if (WARN < error)
    {
        free(m_pDSPWaveform);
	free(JNIWaveformExt.m_pDSPWaveform);
	m_pDSPWaveform = NULL;
        JNIWaveformExt.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // Copy the DSP waveform data to the Java waveforms.
    SetJavaWaveformData();
    JNIWaveformExt.SetJavaWaveformData();
}

void
CJNIWaveform::BandStopNew(double dSampleFreq, double dLowFreq, double dHighFreq, __int32 nLen,
                          char* pszHName, char* pszExtName, CJNIWaveform& JNIWaveformExt,
                          double* pdDev)
{
    ERRORTYPE error = band_stop(dSampleFreq, dLowFreq, dHighFreq, nLen, pszHName, pszExtName,
                                &m_pDSPWaveform, &JNIWaveformExt.m_pDSPWaveform, pdDev);
    if (WARN < error)
    {
    	free(m_pDSPWaveform);
        free(JNIWaveformExt.m_pDSPWaveform);
        m_pDSPWaveform = NULL;
        JNIWaveformExt.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // Copy the DSP waveform data to the Java waveforms.
    SetJavaWaveformData();
    JNIWaveformExt.SetJavaWaveformData();
}


void
CJNIWaveform::HighPassNew(double dSampleFreq, double dPassFreq, __int32 nLength, char* pszHName,
                          char* pszExtName, CJNIWaveform& JNIWaveformExt, double* pdDev)
{
    ERRORTYPE error = high_pass(dSampleFreq, dPassFreq, nLength, pszHName, pszExtName,
                                &m_pDSPWaveform, &JNIWaveformExt.m_pDSPWaveform, pdDev);
    if (WARN < error)
    {
    	free(m_pDSPWaveform);
    	free(JNIWaveformExt.m_pDSPWaveform);
        m_pDSPWaveform = NULL;
        JNIWaveformExt.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // Copy the DSP waveform data to the Java waveforms.
    SetJavaWaveformData();
    JNIWaveformExt.SetJavaWaveformData();
}


void
CJNIWaveform::LowPassNew(double dSampleFreq, double dPassFreq, __int32 nLength, char* pszHName,
                         char* pszExtName, CJNIWaveform& JNIWaveformExt, double* pdDev)
{
    ERRORTYPE error = low_pass(dSampleFreq, dPassFreq, nLength, pszHName, pszExtName,
                               &m_pDSPWaveform, &JNIWaveformExt.m_pDSPWaveform, pdDev);
    if (WARN < error)
    {
    	free(m_pDSPWaveform);
	free(JNIWaveformExt.m_pDSPWaveform);
        m_pDSPWaveform = NULL;
        JNIWaveformExt.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // Copy the DSP waveform data to the Java waveforms.
    SetJavaWaveformData();
    JNIWaveformExt.SetJavaWaveformData();
}


void
CJNIWaveform::CWeightNew(double dSampleInterval, __int32 nLen, char* pszName)
{
    ERRORTYPE error = c_weight(dSampleInterval, nLen, pszName, &m_pDSPWaveform);
    if (WARN < error)
    {
    	free(m_pDSPWaveform);
        m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // Copy the DSP waveform data to the Java waveform.
    SetJavaWaveformData();
}


void
CJNIWaveform::PWeightNew(double dSampleInterval, __int32 nLen, char* pszName)
{
    ERRORTYPE error = p_weight(dSampleInterval, nLen, pszName, &m_pDSPWaveform);
    if (WARN < error)
    {
        m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // Copy the DSP waveform data to the Java waveform.
    SetJavaWaveformData();
}

