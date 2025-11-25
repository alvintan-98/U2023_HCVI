/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    kaiser
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;IDD)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_kaiser(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut,
    jint jintComponent, jdouble jdFract, jdouble jdAppErr)
{
		//	Entering the JNI layer
	ENTER_JNI( jenv );

	//	Instantiate the objects
	CJNIWaveform wfIn( jenv, waveformIn );
	CJNIWaveform wfOut( jenv, waveformOut );

	wfIn.Kaiser( jintComponent, jdFract, jdAppErr, wfOut );

	//	Leaving the JNI layer
	LEAVE_JNI( jenv );
}