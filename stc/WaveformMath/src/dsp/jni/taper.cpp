/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    taper
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;ID)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_taper
	( JNIEnv * jenv, jclass jthis, jobject wfIn, jobject wfOut, jint wd, jdouble fract )
{
	//	Enter the JNI layer
	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveforms 
	CJNIWaveform wfI( jenv, wfIn );
	CJNIWaveform wfO( jenv, wfOut );

	//	Run the sincInterp function
	wfI.Taper( wd, fract, wfO );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );
}