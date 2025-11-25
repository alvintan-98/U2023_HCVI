/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    inlDnlSineMeasNew
 * Signature: (Lcom/credence/dsp/Waveform;DDI[D[I)[Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobjectArray JNICALL
Java_com_credence_dsp_Waveform_inlDnlSineMeasNew(
    JNIEnv* jenv, jclass jthis, jobject waveformHist, jdouble jdFullScale,
    jdouble jdActualAmp, jint jintMissingCodeThreshold, jdoubleArray jdaErr,
    jintArray jiaMissingCodes )
{
	jobjectArray retArray = NULL;

	//	Enter the JNI layer
	ENTER_JNI( jenv );

	CJNIWaveform wfHist( jenv, waveformHist );

	CJNIException* pe = NULL;

	//	Set up the return values from the function call
	CJNIWaveform* wfArray[2] = { new CJNIWaveform( jenv ), new CJNIWaveform( jenv ) };
	double err[2] = { 0.f, 0.f };
	__int32 missingCodes = 0;

	try {
		wfHist.inlDnlSineMeasNew( jdFullScale, jdActualAmp, jintMissingCodeThreshold, 
			(double*)&err, (__int32*)&missingCodes, (CJNIWaveform**)&wfArray );

		if( !(retArray = jenv->NewObjectArray( 2, jenv->GetObjectClass( waveformHist ), NULL ))){
			throw( new CJNIException( jenv, jenv->ExceptionOccurred()));
		}

		jenv->SetObjectArrayElement( retArray, 0, wfArray[0]->GetJavaWaveformObject());
		jenv->SetObjectArrayElement( retArray, 1, wfArray[1]->GetJavaWaveformObject());

		jenv->SetDoubleArrayRegion( jdaErr, 0, 2, (double*)&err );

#ifdef WIN32 // Running Win32
		jenv->SetIntArrayRegion( jiaMissingCodes, 0, 1, (jint *)&missingCodes );
#else
		jenv->SetIntArrayRegion( jiaMissingCodes, 0, 1, &missingCodes );
#endif
	} 
	catch( CJNIException* e ){
		pe = e;
	}

	delete wfArray[0];
	delete wfArray[1];

	if( pe ) {
		throw( pe );
	}

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

    return retArray;
}

