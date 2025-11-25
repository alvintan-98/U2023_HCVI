/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    splice
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_splice
	(JNIEnv * jenv, jclass jthis, jobject wfIn1, jobject wfIn2, jobject wfOut )
{
	ENTER_JNI( jenv );

	CJNIWaveform wfI1( jenv, wfIn1 );
	CJNIWaveform wfI2( jenv, wfIn2 );
	CJNIWaveform wfO( jenv, wfOut );

	wfI1.splice( wfI2, wfO );

	LEAVE_JNI( jenv );
}