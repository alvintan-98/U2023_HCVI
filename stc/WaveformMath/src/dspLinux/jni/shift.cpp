/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    shift
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_shift(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut, jint jintDirection,
    jint jintNumBits)
{
	ENTER_JNI(jenv);
	
	CJNIWaveform JNIWaveformIn(jenv, waveformIn);

    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        JNIWaveformIn.Shift(jintDirection, jintNumBits);
    }
    else
    {
        CJNIWaveform JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.Shift(jintDirection, jintNumBits, JNIWaveformOut);
    }

	LEAVE_JNI(jenv);
}

