/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

double*
CJNIWaveform::Cross(__int32 nComp, __int32 nStart, __int32 nDir, double dLevel, __int32 nNumCross,
                    __int32 nNum, __int32 nEOAA)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    double* pda = new double[nNumCross];
    if (NULL == pda)
    {
        throw(new CJNIException(m_pJNIEnv, FATAL, E_InsufficientMemory));
    }

    SetWaveformData();

    ERRORTYPE error = cross(m_pDSPWaveform, nComp, nStart, nDir, dLevel, nNumCross, nNum,
                            nEOAA, pda);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    try
    {
        CheckDSPError(error);
    }
    catch(CJNIException* e)
    {
        delete [] pda;
        throw(e);
    }

    return pda;
}


void
CJNIWaveform::Cross(__int32 nComp, __int32 nStart, __int32 nDir, double dLevel,
                    __int32 nNumCross,__int32 nNum, __int32 nEOAA, char* pszName,
                    CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = cross_wf(m_pDSPWaveform, nComp, nStart, nDir, dLevel, nNumCross, nNum,
                               nEOAA, pszName, &JNIWaveformOut.m_pDSPWaveform);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    if (WARN < error)
    {
        JNIWaveformOut.m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    // The DSP utility library returned a pointer to a DSP waveform. Copy the
    // data points to the corresponding Java waveform.
    JNIWaveformOut.SetJavaWaveformData();
}

