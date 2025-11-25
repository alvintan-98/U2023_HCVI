/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    decode
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_decode(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                      jobject waveformOut, jint jintConv, jint jintOptArg)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

    JNIWaveformIn.Decode(jintConv, jintOptArg, JNIWaveformOut);

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    encode
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_encode(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                      jobject waveformOut, jint jintConv, jint jintOptArg)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

    JNIWaveformIn.Encode(jintConv, jintOptArg, JNIWaveformOut);

    LEAVE_JNI(jenv);
}

