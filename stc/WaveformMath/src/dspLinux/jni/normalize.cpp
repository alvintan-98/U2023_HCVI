/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    norm
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_norm(JNIEnv* jenv, jclass jthis, jobject javaWaveformIn,
                                    jobject javaWaveformOut)
{
	ENTER_JNI(jenv);
	
	CJNIWaveform    JNIWaveformIn(jenv, javaWaveformIn);

    if (JNI_TRUE == jenv->IsSameObject(javaWaveformIn, javaWaveformOut))
    {
        JNIWaveformIn.Normalize();
    }
    else
    {
        CJNIWaveform    JNIWaveformOut(jenv, javaWaveformOut);
        JNIWaveformIn.Normalize(JNIWaveformOut);
    }

	LEAVE_JNI(jenv);
}


