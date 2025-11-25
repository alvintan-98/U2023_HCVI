/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"


/*
 * Class:     com_credence_dsp_Waveform
 * Method:    medianMeas
 * Description: Find the median value of one component of a waveform.
 * Signature: (Lcom/credence/dsp/Waveform;I)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_medianMeas(
	JNIEnv* jenv, jclass jthis, jobject wfIn, jint component
)
{
	jdouble jdMedian;

	ENTER_JNI(jenv);

	// The input waveform is always present...
	CJNIWaveform jniWfIn(jenv,wfIn);

	// Get statistics...
	jdMedian = jniWfIn.medianMeas(component);

	LEAVE_JNI(jenv);

	return (jdMedian);
}
