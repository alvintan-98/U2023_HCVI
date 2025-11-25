/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    dnlRamp
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I[D[I)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_dnlRamp(
    JNIEnv* jenv, jclass jthis, jobject waveformHist, jobject waveformDnl,
    jint jintNumBits, jdoubleArray jdaDnlErr, jintArray jiaDnlLoc)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformHist(jenv, waveformHist);
    CJNIWaveform    JNIWaveformDNL(jenv, waveformDnl);

    double  daDNLErr[2] = { 0 };
    __int32 iaDNLLoc[2] = { 0 };

    JNIWaveformHist.DNLRamp(JNIWaveformDNL, jintNumBits, daDNLErr, iaDNLLoc);

    jint    jiaDNLLoc[2];
    jiaDNLLoc[0] = iaDNLLoc[0];
    jiaDNLLoc[1] = iaDNLLoc[1];

    jenv->SetDoubleArrayRegion(jdaDnlErr, 0, 2, daDNLErr);
    jenv->SetIntArrayRegion(jiaDnlLoc, 0, 2, jiaDNLLoc);

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    gainErrorRamp
 * Signature: (Lcom/credence/dsp/Waveform;IIIDD)D
 */
JNIEXPORT jdouble JNICALL
Java_com_credence_dsp_Waveform_gainErrorRamp(
    JNIEnv* jenv, jclass jthis, jobject waveformHist, jint jintNumBits, jint jintNumSamples,
    jint jintCount, jdouble jdRampMag, jdouble jdVRef)
{
    jdouble jdErrorGain = 0.0;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformHist(jenv, waveformHist);

    jdErrorGain = JNIWaveformHist.GainErrorRamp(jintNumBits, jintNumSamples, jintCount, jdRampMag,
                                                jdVRef);

    LEAVE_JNI(jenv);

    return jdErrorGain;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    inlRamp
 * Signature: (Lcom/credence/dsp/Waveform;[Lcom/credence/dsp/Waveform;[Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II[D[I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_inlRamp(
    JNIEnv* jenv, jclass jthis, jobject waveformHist, jobjectArray waveformsSeg,
    jobjectArray waveformsWeight, jobject waveformIl, jobject waveformInl,
    jint jintNumSegs, jint jintNumBits, jdoubleArray jdaInlErr, jintArray jiaInlLoc)
{
    ENTER_JNI(jenv);

    CJNIException*  pe = NULL;
    CJNIWaveform**  ppJNIWaveformsSeg = NULL;
    CJNIWaveform**  ppJNIWaveformsWeight = NULL;

    // Catch any exceptions that might be thrown, so clean up can occur.
    try
    {
        // Allocate JNI waveform arrays for the Java waveforms passed in.
        ppJNIWaveformsSeg = new CJNIWaveform*[jintNumSegs];
        ppJNIWaveformsWeight = new CJNIWaveform*[jintNumSegs];
        if (NULL == ppJNIWaveformsSeg || NULL == ppJNIWaveformsWeight)
        {
            throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
        }

        // Initialize to NULL pointers so clean up can occur if an exception
        // is thrown.
        memset(ppJNIWaveformsSeg, 0, sizeof(CJNIWaveform*) * jintNumSegs);
        memset(ppJNIWaveformsWeight, 0, sizeof(CJNIWaveform*) * jintNumSegs);

        // Build the JNI waveform array elements.
        for (int i = 0; i < jintNumSegs; i++)
        {
            ppJNIWaveformsSeg[i] = new CJNIWaveform(jenv, jenv->GetObjectArrayElement(waveformsSeg, i));
            ppJNIWaveformsWeight[i] = new CJNIWaveform(jenv, jenv->GetObjectArrayElement(waveformsWeight, i));
            if (NULL == ppJNIWaveformsSeg[i] || NULL == ppJNIWaveformsWeight[i])
            {
                throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
            }
        }

        // Initialize the remaining JNI waveforms.
        CJNIWaveform    JNIWaveformHist(jenv, waveformHist);
        CJNIWaveform    JNIWaveformIl(jenv, waveformIl);
        CJNIWaveform    JNIWaveformInl(jenv, waveformInl);

        // Create two arrays for data coming back from the INLRamp method call.
        double  daINLErr[2] = { 0 };
        __int32 naINLLoc[2] = { 0 };

        JNIWaveformHist.INLRamp(ppJNIWaveformsSeg,ppJNIWaveformsWeight ,JNIWaveformIl, JNIWaveformInl,
                                jintNumSegs, jintNumBits, daINLErr, naINLLoc);

        // Create a jint array to hold the __int32 data, so the compiler doesn't
        // complain about giving SetIntArrayRegion an array pointer that can't
        // be cast to the type it wants.
        jint    jiaINLLoc[2] = { naINLLoc[0], naINLLoc[1] };

        // Store the DSP data in the given Java arrays.
        jenv->SetDoubleArrayRegion(jdaInlErr, 0, 2, daINLErr);
        jenv->SetIntArrayRegion(jiaInlLoc, 0, 2, jiaINLLoc);
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up array memory. Check for NULL pointers just in case an exception
    // was thrown above while the arrays were being built.

    if (NULL != ppJNIWaveformsSeg)
    {
        for (int i = 0; i < jintNumSegs; i++)
        {
            delete ppJNIWaveformsSeg[i];
        }

        delete [] ppJNIWaveformsSeg;
    }

    if (NULL != ppJNIWaveformsWeight)
    {
        for (int i = 0; i < jintNumSegs; i++)
        {
            delete ppJNIWaveformsWeight[i];
        }

        delete [] ppJNIWaveformsWeight;
    }

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    inlDnlRampMeas
 * Signature: (I[Lcom/credence/dsp/Waveform;IIDDD[Lcom/credence/dsp/Waveform;[D)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_inlDnlRampMeas(
    JNIEnv* jenv, jclass jthis, jint jintNumSegs, jobjectArray waveformsSeg,
    jint jintNumBits, jint jintCount, jdouble jdRampMag, jdouble jdVRef,
    jdouble jdAWGVos, jobjectArray waveformsOut, jdoubleArray jdaError)
{
    ENTER_JNI(jenv);

    CJNIException*  pe = NULL;
    CJNIWaveform** ppJNIWaveformsSeg = NULL;
    jsize   jintNumOuts = jenv->GetArrayLength(waveformsOut);
    assert(3 == jintNumOuts);   // It has to be three waveforms.
    CJNIWaveform*   ppJNIWaveformsOut[3] = { 0 };

    // Catch any exceptions that might be thrown, so that clean can occur.
    try
    {
        // Allocate JNI waveform arrays for the Java waveforms passed in.
        ppJNIWaveformsSeg = new CJNIWaveform*[jintNumSegs];
        if (NULL == ppJNIWaveformsSeg)
        {
            throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
        }
        // Initialize to NULL pointers so clean up can occur if an exception
        // is thrown.
        memset(ppJNIWaveformsSeg, 0, sizeof(CJNIWaveform*) * jintNumSegs);

        // Build the JNI waveform array elements.
		int i;
        for (i = 0; i < jintNumSegs; i++)
        {
            ppJNIWaveformsSeg[i] = new CJNIWaveform(jenv, jenv->GetObjectArrayElement(waveformsSeg, i));
            if (NULL == ppJNIWaveformsSeg[i])
            {
                throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
            }
        }

        for (i = 0; i < jintNumOuts; i++)
        {
            ppJNIWaveformsOut[i] = new CJNIWaveform(jenv, jenv->GetObjectArrayElement(waveformsOut, i));
            if (NULL == ppJNIWaveformsOut[i])
            {
                throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
            }
        }

        // Create an array for information coming back from the INLDNLRampMeas
        // method call.
        double  dINLDNLError[2] = { 0 };

        ppJNIWaveformsSeg[0]->INLDNLRampMeas(jintNumSegs, ppJNIWaveformsSeg, jintNumBits,
                                             jintCount, jdRampMag, jdVRef, jdAWGVos, ppJNIWaveformsOut,
                                             dINLDNLError);

        // Store the DSP data in the given Java array.
        jenv->SetDoubleArrayRegion(jdaError, 0, 2, dINLDNLError);
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up array memory. Check for NULL pointers just in case an exception
    // was thrown above while the arrays were being built.

    if (NULL != ppJNIWaveformsSeg)
    {
        for (int i = 0; i < jintNumSegs; i++)
        {
            delete ppJNIWaveformsSeg[i];
        }

        delete [] ppJNIWaveformsSeg;
    }

    for (int i = 0; i < jintNumOuts; i++)
    {
        delete ppJNIWaveformsOut[i];
    }

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }


    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    offsetErrorRamp
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;IIDDD)D
 */
JNIEXPORT jdouble JNICALL
Java_com_credence_dsp_Waveform_offsetErrorRamp(
    JNIEnv* jenv, jclass jthis, jobject waveformHist, jobject waveformIl,
    jint jintNumBits, jint jintNumSamples, jdouble jdRampMag, jdouble jdVRef,
    jdouble jdAWGVos)
{
	jdouble retval = 0.f;

	ENTER_JNI( jenv );

	//	Set up the Waveforms
	CJNIWaveform JNIWaveform1( jenv, waveformHist );
	CJNIWaveform JNIWaveform2( jenv, waveformIl );

	//	Call the function to do the calculation
	retval = JNIWaveform1.offsetErrorRamp( JNIWaveform2, jintNumBits, jintNumSamples,
		jdRampMag, jdVRef, jdAWGVos );

	LEAVE_JNI( jenv );
    return retval;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    segments
 * Signature: ([Lcom/credence/dsp/Waveform;IILcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_segments(
    JNIEnv* jenv, jclass jthis, jobjectArray waveformsSeg, jint jintNumSegs, jint jintNumBits,
    jobject waveformHist)
{
    ENTER_JNI(jenv);

    CJNIException*  pe = NULL;
    CJNIWaveform**  ppJNIWaveformsSeg = NULL;

    // Catch any exceptions that might be thrown, so that clean up can occur.
    try
    {
        // Allocate a JNI waveform array for the Java waveform array passed in.
        ppJNIWaveformsSeg = new CJNIWaveform*[jintNumSegs];
        if (NULL == ppJNIWaveformsSeg)
        {
            throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
        }

        // Initialize to NULL pointers so clean up can occur if an exception
        // is thrown.
        memset(ppJNIWaveformsSeg, 0, sizeof(CJNIWaveform*) * jintNumSegs);

        // Build the JNI waveform array elements.
        for (int i = 0; i < jintNumSegs; i++)
        {
            ppJNIWaveformsSeg[i] = new CJNIWaveform(jenv, jenv->GetObjectArrayElement(waveformsSeg, i));
            if (NULL == ppJNIWaveformsSeg[i])
            {
                throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
            }
        }

        // Create a JNI waveform for the output array.
        CJNIWaveform    JNIWaveformHist(jenv, waveformHist);

        JNIWaveformHist.Segments(ppJNIWaveformsSeg, jintNumSegs, jintNumBits);
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up array memory. Check for NULL pointers just in case an exception
    // was thrown while the array was being built.

    if (NULL != ppJNIWaveformsSeg)
    {
        for (int i = 0; i < jintNumSegs; i++)
        {
            delete ppJNIWaveformsSeg[i];
        }

        delete [] ppJNIWaveformsSeg;
    }

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    LEAVE_JNI(jenv);
}

