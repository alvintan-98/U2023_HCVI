/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::Deinterleave(__int32 nFactor, __int32 nWfType, char* pszWfsName,
                           CJNIWaveform** ppJNIWaveformsOut)
{
    WavePtr_t*  ppWaveformsOut = new WavePtr_t[nFactor];
    if (NULL == ppWaveformsOut)
    {
        throw(new CJNIException(m_pJNIEnv, FATAL, E_InsufficientMemory));
    }
    memset(ppWaveformsOut, 0, sizeof(WavePtr_t) * nFactor);

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = deinterleave_wf_to_wf(m_pDSPWaveform, nFactor, nWfType, pszWfsName, ppWaveformsOut);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    // In case an exception is thrown, set up to catch it.
    CJNIException*  pe = NULL;

    try
    {
        CheckDSPError(error);

        // Build an array of JNI waveforms to return to the caller.
        for (int i = 0; i < nFactor; i++)
        {
            ppJNIWaveformsOut[i] = new CJNIWaveform(m_pJNIEnv);
            ppJNIWaveformsOut[i]->SetDSPWaveformPtr(ppWaveformsOut[i]);
            ppJNIWaveformsOut[i]->SetJavaWaveformData();
        }
    }
    catch (CJNIException* e)
    {
        pe = e;
    }

    // Clean up.

    // Release memory for any DSP waveforms that aren't part of a JNI waveform.
    // Others will be freed when their JNI waveform is destroyed. This might
    // happen if an exception was thrown while the JNI waveform array was
    // being built.
    if (NULL != pe)
    {
        for (int i = 0; i < nFactor; i++)
        {
            if (NULL == ppJNIWaveformsOut[i] && NULL != ppWaveformsOut[i])
            {
                free_wf(ppWaveformsOut[i]);
            }
        }
    }

    // Release the memory for the array of output DSP waveforms.
    delete [] ppWaveformsOut;

    // Rethrow any exceptions caught above.
    if (NULL != pe)
    {
        throw(pe);
    }
}


void
CJNIWaveform::Interleave(CJNIWaveform** JNIWaveformsIn, __int32 nFactor, __int32 nWfType,
                               char* pszWfName)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    //SetWaveformData();
	//	Need to call this on all incoming waveforms, and create an array of pointers which point to their dsp type waveforms

	WAVEFORM** waveforms = new WAVEFORM*[ nFactor ];
	for( int i = 0; i < nFactor; i++ ) {
		JNIWaveformsIn[i]->SetWaveformData();
		waveforms[i] = JNIWaveformsIn[i]->m_pDSPWaveform;
	}

    ERRORTYPE error = NOERROR;

//ExternF ERRORTYPE interleave_wf_to_wf P_((int interleaveFactor,
//	WAVEFORM *inWfs[], int outWfType, char *outWfName, WAVEFORM **outWf));
	
	error = interleave_wf_to_wf( nFactor, waveforms, nWfType, pszWfName, &(m_pDSPWaveform) );

	//	Need to release the waveform data for all incoming waveforms we previously set the data for.
	for( int j = 0; j < nFactor; j++ ) {
		JNIWaveformsIn[j]->ReleaseWaveformData();
	}

	//	Free up the array of pointers.
	delete[] waveforms;

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    if (WARN < error)
    {
        m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    //	Set the java waveform data to be the same as what we got back from the call.
	SetJavaWaveformData();

}

