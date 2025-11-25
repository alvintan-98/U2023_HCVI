/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    teMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDDIZ[I)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_teMeas
	( JNIEnv * jenv, jclass jthis, jobject wfIn, jint comp, jdouble offset, jdouble threshold,
	jint numCycles, jboolean rising, jintArray numCyclesOut )
{
	jdoubleArray retVal;

	//	Enter the JNI layer
	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveform
	CJNIWaveform wfI( jenv, wfIn );

	//	Return values from the teMeas function
	double outArray[2] = { 0.f, 0.f };
	__int32 cycles = 0;

	//	Run the sincInterp function
	wfI.teMeas( comp, offset, threshold, numCycles, (rising != 0), &cycles, (double*)&outArray );

	// 2 element double array to return
	if (!(retVal = jenv->NewDoubleArray( 2 ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	jenv->SetDoubleArrayRegion( retVal, 0, 2, (double*)&outArray );
#ifdef WIN32 // Running Win32
	jenv->SetIntArrayRegion( numCyclesOut, 0, 1, (jint *)&cycles );
#else
	jenv->SetIntArrayRegion( numCyclesOut, 0, 1, &cycles );
#endif

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}
