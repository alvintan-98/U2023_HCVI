/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    scfMeas
 * Signature: (Lcom/credence/dsp/Waveform;DDD)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_scfMeas
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jdouble eps_w, jdouble eps_ph, jdouble startFreq )
{
	jdoubleArray retVal;

	ENTER_JNI( jenv );

	CJNIWaveform wf( jenv, wfIn );

	double outArray[4];

	wf.scfMeas( eps_w, eps_ph, startFreq, (double*)&outArray );

	if( !(retVal = jenv->NewDoubleArray( 4 ))) {
		throw( new CJNIException( jenv, jenv->ExceptionOccurred()));
	}
	jenv->SetDoubleArrayRegion( retVal, 0, 4, (double*)&outArray );

	LEAVE_JNI( jenv );

	return retVal;
}
