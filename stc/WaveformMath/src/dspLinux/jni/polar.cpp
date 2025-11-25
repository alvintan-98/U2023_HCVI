/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    crect2polar
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_crect2polar
	(JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut)
{
	ENTER_JNI( jenv );
	
	//	Initialize the Waveforms
	CJNIWaveform    JNIWaveformIn( jenv, waveformIn );
    CJNIWaveform    JNIWaveformOut( jenv, waveformOut );

	//	Execute the conversion
    JNIWaveformIn.crect2polar( JNIWaveformOut );

	LEAVE_JNI( jenv );
}

