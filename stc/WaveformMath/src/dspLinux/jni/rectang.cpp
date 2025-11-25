/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    polar2crect
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_polar2crect
	(JNIEnv * jenv, jclass jthis, jobject polarWaveform, jobject rectWaveform )
{
	ENTER_JNI( jenv );
	
	//	Initialize the Waveforms
	CJNIWaveform    JNIWaveformIn( jenv, polarWaveform );
    CJNIWaveform    JNIWaveformOut( jenv, rectWaveform );

	//	Execute the conversion
    JNIWaveformIn.polar2crect( JNIWaveformOut );

	LEAVE_JNI( jenv );
}