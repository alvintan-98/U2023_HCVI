/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    fftFiltNew
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_fftFiltNew(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                          jobject waveformFilter)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformFilter(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv);

    JNIWaveformIn.FFTFiltNew(JNIWaveformFilter, JNIWaveformOut);

    jobjWaveform = static_cast<jobject>(JNIWaveformOut);

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    freqFiltNew
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_freqFiltNew(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                          jobject waveformFilter)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformFilter(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv);

    JNIWaveformIn.FreqFiltNew(JNIWaveformFilter, JNIWaveformOut);

    jobjWaveform = static_cast<jobject>(JNIWaveformOut);

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    freqNew
 * Signature: (Lcom/credence/dsp/Waveform;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_freqNew(JNIEnv* jenv, jclass jthis, jobject waveformIn)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv);

    JNIWaveformIn.FreqNew(JNIWaveformOut);

    jobjWaveform = static_cast<jobject>(JNIWaveformOut);

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    freqMagFiltNew
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_freqMagFiltNew(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                          jobject waveformFilter)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformFilter(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv);

    JNIWaveformIn.FreqMagFiltNew(JNIWaveformFilter, JNIWaveformOut);

    jobjWaveform = static_cast<jobject>(JNIWaveformOut);

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    freqMagNew
 * Signature: (Lcom/credence/dsp/Waveform;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_freqMagNew(JNIEnv* jenv, jclass jthis, jobject waveformIn)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv);

    JNIWaveformIn.FreqMagNew(JNIWaveformOut);

    jobjWaveform = static_cast<jobject>(JNIWaveformOut);

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    lenFftNew
 * Signature: (Lcom/credence/dsp/Waveform;I)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_lenFftNew(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                         jint jintLen)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv);

    JNIWaveformIn.LenFFTNew(jintLen,JNIWaveformOut);

    jobjWaveform = static_cast<jobject>(JNIWaveformOut);

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

