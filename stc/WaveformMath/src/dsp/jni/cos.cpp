/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    cos
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_cos(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                   jobject waveformOut)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        JNIWaveformIn.Cos();
    }
    else
    {
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);
        JNIWaveformIn.Cos(JNIWaveformOut);
    }

    LEAVE_JNI(jenv);
}

