/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    cross
 * Signature: (Lcom/credence/dsp/Waveform;IIIDIII)[D
 */

JNIEXPORT jdoubleArray JNICALL
Java_com_credence_dsp_Waveform_cross__Lcom_credence_dsp_Waveform_2IIIDIII(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jint jintComp, jint jintStart,
    jint jintDir, jdouble jdLevel, jint jintNCross, jint jintN, jint jintEOAA)
{
    jdoubleArray    jarrPoints = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    double* pCrossings = JNIWaveformIn.Cross(jintComp, jintStart, jintDir, jdLevel,
                                             jintNCross, jintN, jintEOAA);

    // Create a Java array of doubles and copy the points from the DSP array
    // to it.

    jarrPoints = jenv->NewDoubleArray(jintNCross);
    if (NULL != jarrPoints)
    {
        jenv->SetDoubleArrayRegion(jarrPoints, 0, jintNCross, pCrossings);
    }

    // Clean up the returned array of doubles from the DSP.
    delete [] pCrossings;

    // If something failed in copying the points, throw a JNI exception.
    if (jthrowable je = jenv->ExceptionOccurred())
    {
        throw(new CJNIException(jenv, je));
    }

    LEAVE_JNI(jenv);

    return jarrPoints;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    cross
 * Signature: (Lcom/credence/dsp/Waveform;IIIDIIILjava/lang/String;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_cross__Lcom_credence_dsp_Waveform_2IIIDIIILjava_lang_String_2(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jint jintComp, jint jintStart, jint jintDir,
    jdouble jdLevel, jint jintNCross, jint jintN, jint jintEOAA, jstring jstrWaveformName)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv);
    CJNIString      JNIStringName(jenv, jstrWaveformName);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveformIn.Cross(jintComp, jintStart, jintDir, jdLevel, jintNCross, jintN, jintEOAA,
                        JNIStringName, JNIWaveformOut);
    jobjWaveform = JNIWaveformOut;

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

