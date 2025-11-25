/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    deinterleave
 * Signature: (Lcom/credence/dsp/Waveform;IILjava/lang/String;)[Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobjectArray
JNICALL Java_com_credence_dsp_Waveform_deinterleave(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jint jintFactor, jint jintWfType,
    jstring jstrWfsName)
{
    jobjectArray    joaWaveformsOut = NULL;

    ENTER_JNI(jenv);

    CJNIException*  pe = NULL;
    char*   pszWfsName = NULL;

    CJNIWaveform** ppJNIWaveformsOut = new CJNIWaveform* [jintFactor];
    if (NULL == ppJNIWaveformsOut)
    {
        throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
    }
    // Initialize to NULL pointers so that clean up works.
    memset(ppJNIWaveformsOut, 0, sizeof(CJNIWaveform*) * jintFactor);

    // Any exceptions thrown while the array of output waveforms is created
    // must be caught so that clean up can occur.
    try
    {
        CJNIString  wfsName(jenv, jstrWfsName);
        CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

        // NOTE: The CJNIString class has a char* conversion operator, so the
        // compiler converts CJNIString to char*, making for more readable (but
        // subtle) code.

        JNIWaveformIn.Deinterleave(jintFactor, jintWfType, wfsName, ppJNIWaveformsOut);
        joaWaveformsOut = CJNIWaveform::NewJavaWaveformArray(jenv, ppJNIWaveformsOut, jintFactor);
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    //
    // Clean up.
    //

    // Release memory allocated to the JNI output waveforms array.
    if (NULL != ppJNIWaveformsOut)
    {
        for (int i = 0; i < jintFactor; i++)
        {
            delete ppJNIWaveformsOut[i];
        }

        delete [] ppJNIWaveformsOut;
    }

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    LEAVE_JNI(jenv);

    return joaWaveformsOut;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    interleaveNew
 * Signature: ([Lcom/credence/dsp/Waveform;IILjava/lang/String;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_interleaveNew(
    JNIEnv* jenv, jclass jthis, jobjectArray waveformsIn, jint jintFactor, jint jintWfType,
    jstring jstrWfName)
{
    jobject jobjWaveformOut = NULL;

    ENTER_JNI(jenv);

    CJNIException*  pe = NULL;
    char*   pszWfName = NULL;
    CJNIWaveform    JNIWaveformOut(jenv);
    CJNIWaveform**  ppJNIWaveformsIn = new CJNIWaveform* [jintFactor];
    if (NULL == ppJNIWaveformsIn)
    {
        throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
    }
    // Initialize to NULL pointers so that clean up works.
    memset(ppJNIWaveformsIn, 0, sizeof(CJNIWaveform*) * jintFactor);

    try
    {
        for (int i = 0; i < jintFactor; i++)
        {
            jobject jobjWaveformIn = jenv->GetObjectArrayElement(waveformsIn, i);
            if (jthrowable je = jenv->ExceptionOccurred())
            {
                throw(new CJNIException(jenv, je));
            }

            ppJNIWaveformsIn[i] = new CJNIWaveform(jenv, jobjWaveformIn);
            if (NULL == ppJNIWaveformsIn[i])
            {
                throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
            }
        }

        CJNIString  wfName(jenv, jstrWfName);

        // NOTE: The CJNIString class has a char* conversion operator, and the
        // CJNIWaveform class has a jobject conversion operator, so the compiler
        // converts CJNIString to char* and CJNIWaveform to jobject, making for
        // more readable (but subtle) code.

        JNIWaveformOut.Interleave(ppJNIWaveformsIn, jintFactor, jintWfType, wfName);
        jobjWaveformOut = JNIWaveformOut;
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up.

    // Release the memory for the JNI waveform array and each of the waveforms
    // in it.
    if (NULL != ppJNIWaveformsIn)
    {
        for (int i = 0; i < jintFactor; i++)
        {
            delete ppJNIWaveformsIn[i];
        }

        delete [] ppJNIWaveformsIn;
    }

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    LEAVE_JNI(jenv);

    return jobjWaveformOut;
}

