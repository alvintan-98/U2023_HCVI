/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::Average(__int32 nNumAverages, CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 *  nNumAverages - the number of segments in the input waveform to average.
 *  JNIWaveformOut - the output waveform to hold the result.
 *
 * Description:
 *
 *  Call the DSP utility library to average nNumAverages segments of the
 *  waveform in whose context this method is called. The DSP library places the
 *  result the given output waveform.
 */

void
CJNIWaveform::Average(__int32 nNumAverages, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = average_wf(m_pDSPWaveform, nNumAverages, JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


/*-----------------------------------------------------------------------------
 * CJNIWaveform::StepAverage(double dStart, double dWindow, double dStep,
 *                           CJNIWaveform& JNIWaveformOut)
 *
 * Parameters:
 *
 *  dStart - the time offset to begin averaging.
 *  dWindow - the time window over which to average.
 *  dStep - the time distance between the start of one average and the next.
 *  JNIWaveformOut - the waveform to receive the results.
 *
 * Description:
 *
 *  Call the DSP utility library to average consecutive samples of the waveform
 *  in whose context this method is called. The results are stored in the given
 *  output waveform.
 */

void
CJNIWaveform::StepAverage(double dStart, double dWindow, double dStep, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = step_average_wf(m_pDSPWaveform, dStart, dWindow, dStep,
                                      JNIWaveformOut.m_pDSPWaveform);

    JNIWaveformOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::StepAverageDeinterleave(double dStart, double dWindow, double dStep,
 *                                       __int32 nInterleaveFactor,
 *                                      CJNIWaveform** JNIWaveformsOut)
 *
 * Parameters:
 *
 *  dStart - the time offset to begin deinterleaving/averaging.
 *  dWindow - the time window over which to deinterleave/average.
 *  dStep - the time distance between the one average and the next.
 *  InterleaveFactor - the number of output waveforms.
 *  JNIWaveformsOut - an array of output waveforms.
 *
 * Description:
 *
 *  Call the DSP utility library's step_average_deinterleave_wf function with
 *  the given parameters. The CJNIWaveform object in whose context this method
 *  is called contains the input DSP waveform for the call. An array of
 *  waveform pointers suitable to the DSP library function will be made out of
 *  the incoming array of CJNIWaveform object pointers.
 *
 * Return values:
 *
 *  There are no return values from this method. There may be an exception
 *  pending if the DSP utility library returns an error, or there was a
 *  problem allocating memory for the DSP waveform array.
 */

void
CJNIWaveform::StepAverageDeinterleave(double dStart, double dWindow, double dStep,
                                      __int32 nInterleaveFactor, CJNIWaveform** JNIWaveformsOut)
{
    WavePtr_t*  DSPWaveformsOut = new WavePtr_t[nInterleaveFactor];
    if (NULL == DSPWaveformsOut)
    {
        throw(new CJNIException(m_pJNIEnv, FATAL, E_InsufficientMemory));
    }

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    // Build an array of pointers to DSP waveform structures and point them
    // at the real data in the JVM.
	int i;
    for (i = 0; i < nInterleaveFactor; i++)
    {
        JNIWaveformsOut[i]->SetWaveformData();
        DSPWaveformsOut[i] = JNIWaveformsOut[i]->m_pDSPWaveform;
    }

    ERRORTYPE error = step_average_deinterleave_wf(m_pDSPWaveform, dStart, dWindow, dStep, nInterleaveFactor,
                                                   DSPWaveformsOut);

    // Clean up the pointers to data in the JVM.
    for (i = 0; i < nInterleaveFactor; i++)
    {
        JNIWaveformsOut[i]->ReleaseWaveformData();
    }

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    // Clean up allocated memory.
    delete [] DSPWaveformsOut;

    CheckDSPError(error);
}

