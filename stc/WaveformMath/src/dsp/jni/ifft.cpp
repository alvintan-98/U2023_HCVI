/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    ifft
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_ifft(JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut)
{
	//	Enter the JNI layer
	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveforms 
	CJNIWaveform wfI( jenv, waveformIn );
	CJNIWaveform wfO( jenv, waveformOut );

	//	Run the sincInterp function
	wfI.Ifft( wfO );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );
}


