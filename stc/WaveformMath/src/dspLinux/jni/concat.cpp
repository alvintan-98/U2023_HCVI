/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIString.h"
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    concat
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Ljava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_concat(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                      jobject waveformIn2, jstring jstrName)
{
    jobject jobjWaveform = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);
    CJNIWaveform    JNIWaveformOut(jenv);
    CJNIString      JNIStringName(jenv, jstrName);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveformIn.Concat(JNIWaveformIn2, JNIStringName, JNIWaveformOut);
    jobjWaveform = JNIWaveformOut;

    LEAVE_JNI(jenv);

    return jobjWaveform;
}

