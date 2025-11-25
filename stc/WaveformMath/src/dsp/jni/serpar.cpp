/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    paralleltoSerial
 * Signature: ([Lcom/credence/dsp/Waveform;IIZIILjava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL Java_com_credence_dsp_Waveform_paralleltoSerial
  (JNIEnv * jenv, jclass jthis, jobjectArray parallelWaveforms, jint wfCount,
  jint frame, jboolean lsbFirst, jint position, jint waveformType, jstring wfName )
{
	//	Return object
	jobject serialWaveform;
	
	//	ENTER THE JNI LAYER.
	ENTER_JNI(jenv);

	//	Set the wfCount to the size of the array
	wfCount = jenv->GetArrayLength( parallelWaveforms );

	//	Array of waveforms to pass down the chain
	CJNIWaveform** parallel = new CJNIWaveform*[ wfCount ];
	CJNIWaveform serial( jenv );

	//	Exception pointer because we need to catch an exception which gets thrown inside the JNIWaveform method
	//	and clean up after we catch it.
	CJNIException* ex = NULL;

	//	Fill an array with CJNIWaveforms to pass to the dsp eventually
	for( int i = 0; i < wfCount; i++ ) {
		jobject tmp = jenv->GetObjectArrayElement( parallelWaveforms, i );
        parallel[i] = new CJNIWaveform( jenv, tmp );
	}

	//	Get the name in a DSP usable format
    CJNIString  name(jenv, wfName);

	//	Do the calculation of multiple parallel waveforms to one serial waveform
	try {
		serial.paralleltoSerial( wfCount, parallel, frame, (bool)(lsbFirst != 0), position, waveformType, name );
		serialWaveform = serial.GetJavaWaveformObject();
	}
	catch( CJNIException* e ) {
		ex = e;
	}

	//	Clean up memory we've allocated
	for( int j = 0; j < wfCount; j++ ) {
		delete parallel[j];
	}
	delete[] parallel;
	
	//	If we got an exception in the dsp call, throw it again.
	if( ex ) {
		throw( ex );
	}

	//	LEAVE THE JNI LAYER
	LEAVE_JNI(jenv);

	//	Return our serial waveform.
	return serialWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    serialToParallelNew
 * Signature: (Lcom/credence/dsp/Waveform;IIZIIILjava/lang/String;)[Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobjectArray JNICALL Java_com_credence_dsp_Waveform_serialToParallelNew
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jint numSamples, jint frame, jboolean lsbfirst,
	jint position, jint wfCount, jint wfType, jstring wfName )
{
	//	Return object
	jobjectArray parallelWaveforms;
	
	//	ENTER THE JNI LAYER.
	ENTER_JNI(jenv);

	//	Array of waveforms to pass down the chain
	CJNIWaveform serial( jenv, wfIn );
	CJNIWaveform** parallelOut = new CJNIWaveform*[ wfCount ];

	for( int i = 0; i < wfCount; i++ ){
        // !!! This is probably safe, but could be perilous if the definition
        // !!! the CJNIWaveform constructor changes such that something is
        // !!! allocated. Right now, it's not, but it could be in the future, and
        // !!! then this wouldn't work (see paralleltoSerial above).
        // !!! -- Mitch 25-Jun-2001
		parallelOut[i] = new CJNIWaveform( jenv );
	}

	//	Exception pointer because we need to catch an exception which gets thrown inside the JNIWaveform method
	//	and clean up after we catch it.
	CJNIException* ex = NULL;

	//	Get the name in a DSP usable format
    CJNIString  name(jenv, wfName);

	//	Do the calculation of multiple serial waveforms to one parallelOut waveform
	try {
		serial.serialToParallelNew( numSamples, frame, (bool)(lsbfirst != 0), position, wfCount,
			wfType, name, parallelOut );

		//	Instantiate the java object array.
		if( !(parallelWaveforms = jenv->NewObjectArray( wfCount, jenv->GetObjectClass( wfIn ), NULL ))) {
			throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
		}

		//	Fill an array with jobjects of waveforms to pass to the JVM
		for( int j = 0; j < wfCount; j++ ) {
			jenv->SetObjectArrayElement( parallelWaveforms, j, parallelOut[j]->GetJavaWaveformObject() );
		}
	}
	catch( CJNIException* e ) {
		ex = e;
	}

	//	Clean up our memory allocations
	for( int j = 0; j < wfCount; j++ ) {
		delete parallelOut[j];
	}
	delete[] parallelOut;

	//	If we got an exception in the dsp call, throw it again.
	if( ex ) {
		throw( ex );
	}

	//	LEAVE THE JNI LAYER
	LEAVE_JNI(jenv);

	//	Return our parallelOut waveform.
	return parallelWaveforms;
}