/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    power
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;D)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_power
  (JNIEnv * jenv, jclass jthis, jobject wfIn, jobject wfOut, jdouble exp)
{
	ENTER_JNI( jenv );
	
	//	Instantiate the waveform objects.
	CJNIWaveform    JNIWaveformIn( jenv, wfIn );
    CJNIWaveform    JNIWaveformOut( jenv, wfOut );

	//	Perform the operation.
	JNIWaveformIn.power( JNIWaveformOut, exp );

	LEAVE_JNI( jenv );
}
