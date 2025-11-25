/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::DNLRamp(CJNIWaveform& JNIWaveformDNL, __int32 nNumBits, double* pdDNLErr,
                      __int32* pnDNLLoc)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    JNIWaveformDNL.SetWaveformData();

    unsigned int    nMinLoc, nMaxLoc;
    ERRORTYPE error = dnl_ramp(m_pDSPWaveform, nNumBits, JNIWaveformDNL.m_pDSPWaveform, &pdDNLErr[0],
                               &pdDNLErr[1], &nMinLoc, &nMaxLoc);
    pnDNLLoc[0] = nMinLoc;
    pnDNLLoc[1] = nMaxLoc;

    JNIWaveformDNL.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


double
CJNIWaveform::GainErrorRamp(__int32 nNumBits, __int32 nNumSamples, __int32 nCount,
                            double dRampMag, double dVRef)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    double  dGainError;
    ERRORTYPE error = gain_error_ramp(m_pDSPWaveform, nNumBits, nNumSamples, nCount, dRampMag,
                                      dVRef, &dGainError);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return dGainError;
}

void
CJNIWaveform::INLRamp(CJNIWaveform** ppJNIWaveformsSeg, CJNIWaveform** ppJNIWaveformsWeight,
                      CJNIWaveform& JNIWaveformIl, CJNIWaveform& JNIWaveformINL, __int32 nNumSegs,
                      __int32 nNumBits, double* pdINLErr, __int32* pnINLLoc)
{
    CJNIException*  pe = NULL;
    ERRORTYPE   error = NOERROR;
    WavePtr_t*  ppWaveformsSeg = NULL;
    WavePtr_t*  ppWaveformsWeight = NULL;

    // Catch any exceptions that might be thrown, so that clean up can occur.
    try
    {
        ppWaveformsSeg = new WavePtr_t[nNumSegs];
        ppWaveformsWeight = new WavePtr_t[nNumSegs];
        if (NULL == ppWaveformsSeg || NULL == ppWaveformsWeight)
        {
            throw(new CJNIException(m_pJNIEnv, FATAL, E_InsufficientMemory));
        }

        // NOTE: Entering JNI critical section! Make no JNI calls within it!

        SetWaveformData();

        // Build arrays of DSP waveforms for the DSP utility library call.
		int i;
        for (i = 0; i < nNumSegs; i++)
        {
            ppJNIWaveformsSeg[i]->SetWaveformData();
            ppWaveformsSeg[i] = ppJNIWaveformsSeg[i]->GetDSPWaveformPtr();

            ppJNIWaveformsWeight[i]->SetWaveformData();
            ppWaveformsWeight[i] = ppJNIWaveformsWeight[i]->GetDSPWaveformPtr();
        }

        // Point the DSP waveform at the Java data points.
        JNIWaveformIl.SetWaveformData();
        JNIWaveformINL.SetWaveformData();

        unsigned int    nMinLoc, nMaxLoc;
        error = inl_ramp(m_pDSPWaveform, ppWaveformsSeg, ppWaveformsWeight, nNumSegs, nNumBits,
                         JNIWaveformIl.m_pDSPWaveform, JNIWaveformINL.m_pDSPWaveform,
                         &pdINLErr[0], &pdINLErr[1], &nMinLoc, &nMaxLoc);
        pnINLLoc[0] = nMinLoc;
        pnINLLoc[1] = nMaxLoc;

        // Release the pointers to the Java data points.
        JNIWaveformINL.ReleaseWaveformData();
        JNIWaveformIl.ReleaseWaveformData();

        for (i = nNumSegs - 1; i >= 0; i--)
        {
            ppJNIWaveformsWeight[i]->ReleaseWaveformData();
            ppJNIWaveformsSeg[i]->ReleaseWaveformData();
        }

        ReleaseWaveformData();

        // NOTE: Exiting JNI critical section. Now OK to make JNI calls.
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up.

    // Release the memory allocated above. There's no need to check for NULL
    // pointers (which might have occurred if an exception was thrown while
    // the arrays were being built), because delete handles them.
    delete [] ppWaveformsWeight;
    delete [] ppWaveformsSeg;

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    CheckDSPError(error);
}

void
CJNIWaveform::INLDNLRampMeas(__int32 nNumSegs, CJNIWaveform** ppJNIWaveformsSeg, __int32 nNumBits,
                             __int32 nCount, double dRampMag, double dVRef, double dAWGVos,
                             CJNIWaveform** ppJNIWaveformsOut, double* pdError)
{
    CJNIException*  pe = NULL;
    ERRORTYPE   error = NOERROR;
    WavePtr_t*  ppWaveformsSeg = NULL;

    // Catch any exceptions that might be thrown, so that clean up can occur.
    try
    {
        ppWaveformsSeg = new WavePtr_t[nNumSegs];
        if (NULL == ppWaveformsSeg)
        {
            throw(new CJNIException(m_pJNIEnv, FATAL, E_InsufficientMemory));
        }

        // NOTE: Entering JNI critical section! Make no JNI calls within it!

        // Build an array of DSP waveforms for the DSP utility library call.
		int i;
        for (i = 0; i < nNumSegs; i++)
        {
            ppJNIWaveformsSeg[i]->SetWaveformData();
            ppWaveformsSeg[i] = ppJNIWaveformsSeg[i]->GetDSPWaveformPtr();
        }

        // Point the output DSP waveforms at their Java waveform's data.
        for (i = 0; i < 3; i++)
        {
            ppJNIWaveformsOut[i]->SetWaveformData();
        }

        error = inl_dnl_ramp_meas(nNumSegs, ppWaveformsSeg, nNumBits, nCount,
                                  dRampMag, dVRef, dAWGVos,
                                  ppJNIWaveformsOut[0]->GetDSPWaveformPtr(),
                                  ppJNIWaveformsOut[1]->GetDSPWaveformPtr(),
                                  ppJNIWaveformsOut[2]->GetDSPWaveformPtr(),
                                  &pdError[0], &pdError[1]);

        // Release the pointers to the Java data points.

        for (i = 3 - 1; i >= 0; i--)
        {
            ppJNIWaveformsOut[i]->ReleaseWaveformData();
        }

        for (i = nNumSegs - 1; i >= 0; i--)
        {
            ppJNIWaveformsSeg[i]->ReleaseWaveformData();
        }

        // NOTE: Exiting JNI critical section. Now OK to make JNI calls.
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up.

    // Release the memory allocated above. There's no need to check for NULL
    // pointers (which might have occurred if an exception was thrown while
    // the arrays were being built), because delete handles them.
    delete [] ppWaveformsSeg;

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::offsetErrorRamp(
 *		CJNIWaveform& il_wf, unsigned __int32 numBits, unsigned __int32 numSamples,
 *								   double rampMag, double vref, double awg_vos )
 *
 *  RETURN VALUE
 *    retOffsetError -- The offset error (returned).
 *
 *  ARGUMENTS
 *    il_wf -- The integral linearity transfer function.
 *    nbr_bits -- The number of bits of the ADC that produced hist_wf.
 *    nbr_samples -- The number of samples in hist_wf.
 *    ramp_mag -- The magnitude of the ramp segments used to stimulate
 *                the ADC.
 *    vref -- The reference voltage of the ADC (+ref to -ref).
 *    awg_vos -- The starting voltage of the AWG ramp.
 *
 *  DESCRIPTION
 *    This routine computes the offset (i.e. "zero scale") error using
 *    the linear histogram, hist_wf.
 *
 *  DIAGNOSTICS
 *    A FATAL error is reported and returned if:
 *        - the waveforms are not valid.
 *        - the waveforms are not RRECT.
 *        - the waveforms are not all of the same length.
 *    NOERROR is returned if:
 *        - No problems are encountered.
 */

double CJNIWaveform::offsetErrorRamp( CJNIWaveform& il_wf, unsigned __int32 numBits, unsigned __int32 numSamples,
								   double rampMag, double vref, double awg_vos )
{
	double retOffsetError = 0.f;

	SetWaveformData();
	il_wf.SetWaveformData();

	ERRORTYPE error = offset_error_ramp( m_pDSPWaveform, il_wf.m_pDSPWaveform, numBits, numSamples, rampMag,
		vref, awg_vos, &retOffsetError );

	il_wf.ReleaseWaveformData();
	ReleaseWaveformData();

    CheckDSPError(error);

    return retOffsetError;
}

void
CJNIWaveform::Segments(CJNIWaveform** ppJNIWaveformsSeg, __int32 nNumSegs, __int32 nNumBits)
{
    CJNIException*  pe = NULL;
    ERRORTYPE   error = NOERROR;
    WavePtr_t*  ppWaveformsSeg;

    // Catch any exceptions that might be thrown, so that clean up can occur.
    try
    {
        ppWaveformsSeg = new WavePtr_t[nNumSegs];
        if (NULL == ppWaveformsSeg)
        {
            throw(new CJNIException(m_pJNIEnv, FATAL, E_InsufficientMemory));
        }

        // NOTE: Entering JNI critical section! Make no JNI calls within it!

        SetWaveformData();

        // Build an array of DSP waveforms for the DSP utility library call.
		int i;
        for (i = 0; i < nNumSegs; i++)
        {
            ppJNIWaveformsSeg[i]->SetWaveformData();
            ppWaveformsSeg[i] = ppJNIWaveformsSeg[i]->GetDSPWaveformPtr();
        }

        error = segments_to_wf(ppWaveformsSeg, nNumSegs, nNumBits, m_pDSPWaveform);

        // Release pointers to the Java data points.

        for (i = nNumSegs - 1; i >= 0; i--)
        {
            ppJNIWaveformsSeg[i]->ReleaseWaveformData();
        }

        ReleaseWaveformData();

        // NOTE: Exiting JNI critical section. Now OK to make JNI calls.
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up.

    // Release the memory allocated above. There's no need to check for NULL
    // pointers (which might have occurred if an exception was thrown while
    // the arrays were being built), because delete handles them.
    delete [] ppWaveformsSeg;

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    CheckDSPError(error);
}

