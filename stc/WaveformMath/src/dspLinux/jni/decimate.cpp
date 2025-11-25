/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    decimate
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_decimate(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                        jobject waveformOut, jint jintDecFactor)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

    JNIWaveformIn.Decimate(jintDecFactor, JNIWaveformOut);

    LEAVE_JNI(jenv);
}

