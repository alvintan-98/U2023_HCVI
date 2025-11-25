/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    stepPad
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;DDD)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_stepPad
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jobject wfOut, jdouble start, jdouble window, jdouble step )
{
	ENTER_JNI( jenv );

	//	Instantiate our waveforms
	CJNIWaveform wfI( jenv, wfIn );
	CJNIWaveform wfO( jenv, wfOut );

	//	Do the step_pad calculation
	wfI.stepPad( start, window, step, wfO );

	LEAVE_JNI( jenv );
}