/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    srMeas
 * Signature: (Lcom/credence/dsp/Waveform;I)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_srMeas
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jint component )
{
	double retVal = 0.f;

	ENTER_JNI( jenv );

	CJNIWaveform wf( jenv, wfIn );
	retVal = wf.srMeas( component );

	LEAVE_JNI( jenv );

	return retVal;
}
