/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    split
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_split
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jobject wfOut1, jobject wfOut2 )
{
	ENTER_JNI( jenv );

	CJNIWaveform wfI( jenv, wfIn );
	CJNIWaveform wfO1( jenv, wfOut1 );
	CJNIWaveform wfO2( jenv, wfOut2 );

	wfI.split( wfO1, wfO2 );

	LEAVE_JNI( jenv );
}