/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    osMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDDZ[I)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_osMeas
	(JNIEnv * jenv, jclass jthis, jobject waveformIn, jint comp, jdouble deltat, 
	jdouble zone, jboolean rising, jintArray location) 
{
	jdouble retval = 0.f;

	ENTER_JNI( jenv );
	
	CJNIException* pe = NULL;

	//	Initialize the Waveform
	CJNIWaveform    JNIWaveformIn( jenv, waveformIn );

	//	Get the double data into usable array form
	__int32* pLocation = NULL;

	try {
		if ( !(pLocation = (__int32*)jenv->GetIntArrayElements( location, NULL ) )) {
			throw new CJNIException(jenv,jenv->ExceptionOccurred());
		}

		//	Execute the operation
		retval = JNIWaveformIn.osMeas( comp, deltat, zone, (BOOLEAN_t)(rising != 0), pLocation );
	}
	catch( CJNIException* e ){
		pe = e;
	}

	// Release any output statistics...
	if( pLocation ){
#ifdef WIN32 // Running Win32
		jenv->ReleaseIntArrayElements( location, (jint *)pLocation, 0 );
#else
		jenv->ReleaseIntArrayElements( location, pLocation, 0 );
#endif
	}

	// If an exception was thrown, throw it again...
	if( pe ){
		throw pe;
	}

	LEAVE_JNI( jenv );

	return retval;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    usMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDDZ[I)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_usMeas
	(JNIEnv * jenv, jclass jthis, jobject waveformIn, jint comp, jdouble deltat, 
	jdouble zone, jboolean rising, jintArray location ) 
{
	jdouble retval = 0.f;

	ENTER_JNI( jenv );
	
	CJNIException* pe = NULL;

	//	Initialize the Waveform
	CJNIWaveform    JNIWaveformIn( jenv, waveformIn );

	//	Get the double data into usable array form
	__int32* pLocation = NULL;

	try {
		if ( !(pLocation = (__int32*)jenv->GetIntArrayElements( location, NULL ) )) {
			throw new CJNIException(jenv,jenv->ExceptionOccurred());
		}

		//	Execute the operation
		retval = JNIWaveformIn.osMeas( comp, deltat, zone, (BOOLEAN_t)(rising != 0), pLocation );
	}
	catch( CJNIException* e ){
		pe = e;
	}

	// Release any output statistics...
	if( pLocation ){
#ifdef WIN32 // Running Win32
		jenv->ReleaseIntArrayElements( location, (jint *)pLocation, 0 );
#else
		jenv->ReleaseIntArrayElements( location, pLocation, 0 );
#endif
	}

	// If an exception was thrown, throw it again...
	if( pe ){
		throw pe;
	}

	LEAVE_JNI( jenv );

	return retval;
}

