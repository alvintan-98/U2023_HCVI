/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    sincInterp
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_sincInterp
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jobject wfOut, jint interpFactor, jint filterLen )
{
	//	Enter the JNI layer
	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveforms 
	CJNIWaveform wfI( jenv, wfIn );
	CJNIWaveform wfO( jenv, wfOut );

	//	Run the sincInterp function
	wfI.sincInterp( interpFactor, filterLen, wfO );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );
}
