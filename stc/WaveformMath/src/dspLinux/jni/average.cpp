/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <assert.h>
#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    average
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_average(JNIEnv* jenv, jclass jthis,
                                       jobject waveformIn, jobject waveformOut,
                                       jint nNumAverages)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

    JNIWaveformIn.Average(nNumAverages, JNIWaveformOut);

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    stepAverage
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;DDD)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_stepAverage(JNIEnv* jenv, jclass jthis,
                                           jobject waveformIn, jobject waveformOut,
                                           jdouble dStart, jdouble dWindow, jdouble dStep)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

    JNIWaveformIn.StepAverage(dStart, dWindow, dStep, JNIWaveformOut);

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    stepAverageDeinterleave
 * Signature: (Lcom/credence/dsp/Waveform;[Lcom/credence/dsp/Waveform;DDDI)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_stepAverageDeinterleave(JNIEnv* jenv, jclass jthis,
                                                       jobject waveformIn, jobjectArray waveformsOut,
                                                       jdouble dStart, jdouble dWindow, jdouble dStep,
                                                       jint nInterleaveFactor)
{
    ENTER_JNI(jenv);

    assert(nInterleaveFactor == jenv->GetArrayLength(waveformsOut));

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIException*  pe = NULL;

    // Create an array of pointers to CJNIWaveform objects.
    CJNIWaveform**  ppJNIWaveformsOut = new CJNIWaveform* [nInterleaveFactor];
    if (NULL == ppJNIWaveformsOut)
    {
        throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
    }

    // Initialize to NULL pointers so that clean up works.
    memset(ppJNIWaveformsOut, 0, sizeof(CJNIWaveform*) * nInterleaveFactor);

    // Catch any exceptions that might be thrown, so that clean up can occur.
    try
    {
        // Build an array of pointers to JNI waveforms, one for each Java waveform
        // passed in via waveformsOut.
        for (int i = 0; i < nInterleaveFactor; i++)
        {
            jobject waveformOut = jenv->GetObjectArrayElement(waveformsOut, i);
            ppJNIWaveformsOut[i] = new CJNIWaveform(jenv, waveformOut);
        }

        JNIWaveformIn.StepAverageDeinterleave(dStart,dWindow, dStep, nInterleaveFactor, ppJNIWaveformsOut);
    }
    catch (CJNIException* e)
    {
        pe = e;
    }

    // Clean up the CJNIWaveform objects created above.
    for (int i = 0; i < nInterleaveFactor; i++)
    {
        delete ppJNIWaveformsOut[i];
    }

    // Clean up the array of pointers to CJNIWaveform objects.
    delete [] ppJNIWaveformsOut;

    // Rethrow any CJNIException caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    LEAVE_JNI(jenv);
}

