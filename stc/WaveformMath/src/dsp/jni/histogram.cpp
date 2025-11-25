/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    histogram
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;IZ)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_histogram(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut,
    jint jintHistType, jboolean jbZero)
{
	//	Enter the JNI layer
	ENTER_JNI( jenv );

	CJNIWaveform wfIn( jenv, waveformIn );
	CJNIWaveform wfOut( jenv, waveformOut );

	wfIn.histogram( jintHistType, jbZero != 0, wfOut );

	LEAVE_JNI( jenv );
}

