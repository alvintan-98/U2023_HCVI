/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    imdMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDD)D
 */

JNIEXPORT jdouble JNICALL
Java_com_credence_dsp_Waveform_imdMeas(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jint jintCount, jdouble jdF1, jdouble jdF2 )
{
	double retVal;
	ENTER_JNI( jenv );

	CJNIWaveform wfIn( jenv, waveformIn );

	retVal = wfIn.imdMeas( jintCount, jdF1, jdF2 );

	LEAVE_JNI( jenv );
    return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    ratiosMeas
 * Signature: (Lcom/credence/dsp/Waveform;I)[D
 */

JNIEXPORT jdoubleArray JNICALL
Java_com_credence_dsp_Waveform_ratiosMeas(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jint jintNumHarmonics )
{
	jdoubleArray retVal = NULL;

	ENTER_JNI( jenv );

	double outArray[6];

	CJNIWaveform wfIn( jenv, waveformIn );

	wfIn.ratiosMeas( jintNumHarmonics, (double*)&outArray );

	//	Array size  = 6
	if (!(retVal = jenv->NewDoubleArray( 6 ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	jenv->SetDoubleArrayRegion( retVal, 0, 6, (double*)&outArray );

	LEAVE_JNI( jenv );

    return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    ratiosMeasFilt
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II)[D
 */

JNIEXPORT jdoubleArray JNICALL
Java_com_credence_dsp_Waveform_ratiosMeasFilt(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformFilter,
    jint jintNumHarmonics, jint jintFundamentalBin )
{
	jdoubleArray retVal = NULL;

	ENTER_JNI( jenv );

	double outArray[6];

	CJNIWaveform wfIn( jenv, waveformIn );
	CJNIWaveform wfFilt( jenv, waveformFilter );

	wfIn.ratiosMeasFilt( wfFilt, jintNumHarmonics, jintFundamentalBin, (double*)&outArray );

	//	Array size  = 6
	if (!(retVal = jenv->NewDoubleArray( 6 ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	jenv->SetDoubleArrayRegion( retVal, 0, 6, (double*)&outArray );

	LEAVE_JNI( jenv );

    return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    ratiosStepMeas
 * Signature: (Lcom/credence/dsp/Waveform;[Lcom/credence/dsp/Waveform;IDDD)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_ratiosStepMeas(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobjectArray waveformsOut,
    jint jintNumHarmonics, jdouble jdStart, jdouble jdWindow, jdouble jdStep )
{
	ENTER_JNI( jenv );

	//	Array size = 6
	CJNIWaveform* outArray[6];

	CJNIException* pe = NULL;

	for( int i = 0; i < 6; i++ ) {
		jobject obj = jenv->GetObjectArrayElement( waveformsOut, i );
		outArray[i] = new CJNIWaveform( jenv, obj );
	}

	CJNIWaveform wfIn( jenv, waveformIn );

	try {
		wfIn.ratiosStepMeas( jintNumHarmonics, jdStart, jdWindow, jdStep, (CJNIWaveform**)&outArray );

		for( int j = 0; j < 6; j++ ) {
			jenv->SetObjectArrayElement( waveformsOut, j, outArray[j]->GetJavaWaveformObject() );
		}
	}
	catch( CJNIException* e ) {
		pe = e;
	}

	//	Free up our resources
	for( int k = 0; k < 6; k++ ) {
		delete outArray[k];
	}

	if( pe ) {
		throw( pe );
	}

	LEAVE_JNI( jenv );
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    ratiosStepMeasFilt
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;[Lcom/credence/dsp/Waveform;IIDDD)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_ratiosStepMeasFilt(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformFilter,
    jobjectArray waveformsOut, jint jintNumHarmonics, jint jintFundamentalBin,
    jdouble jdStart, jdouble jdWindow, jdouble jdStep )
{
		ENTER_JNI( jenv );

	//	Array size = 6
	CJNIWaveform* outArray[6];

	CJNIException* pe = NULL;

	for( int i = 0; i < 6; i++ ) {
		jobject obj = jenv->GetObjectArrayElement( waveformsOut, i );
		outArray[i] = new CJNIWaveform( jenv, obj );
	}

	CJNIWaveform wfIn( jenv, waveformIn );
	CJNIWaveform wfFilt( jenv, waveformFilter );

	try {
		wfIn.ratiosStepMeasFilt( wfFilt, jintNumHarmonics, jintFundamentalBin, jdStart, jdWindow, jdStep, 
			(CJNIWaveform**)&outArray );

		for( int j = 0; j < 6; j++ ) {
			jenv->SetObjectArrayElement( waveformsOut, j, outArray[j]->GetJavaWaveformObject() );
		}
	}
	catch( CJNIException* e ) {
		pe = e;
	}

	//	Free up our resources
	for( int k = 0; k< 6; k++ ) {
		delete outArray[k];
	}

	if( pe ) {
		throw( pe );
	}

	LEAVE_JNI( jenv );
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    weightedMax
 * Signature: (Lcom/credence/dsp/Waveform;I)[D
 */

JNIEXPORT jdoubleArray JNICALL
Java_com_credence_dsp_Waveform_weightedMax(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                           jint jintNumHarmonics )
{
	jdoubleArray retVal = NULL;

	ENTER_JNI( jenv );

	double outArray[5];

	CJNIWaveform wfIn( jenv, waveformIn );

	wfIn.weightedMax( jintNumHarmonics, (double*)&outArray );

	//	Array size  = 5
	if (!(retVal = jenv->NewDoubleArray( 5 ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	jenv->SetDoubleArrayRegion( retVal, 0, 5, (double*)&outArray );

	LEAVE_JNI( jenv );

    return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    weightedMaxFilt
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II)[D
 */

JNIEXPORT jdoubleArray JNICALL
Java_com_credence_dsp_Waveform_weightedMaxFilt(JNIEnv* jenv, jclass jthis,
                                               jobject waveformIn, jobject waveformFilter,
                                               jint jintNumHarmonics, jint jintFundamentalBin )
{
	jdoubleArray retVal = NULL;

	ENTER_JNI( jenv );

	double outArray[5];

	CJNIWaveform wfIn( jenv, waveformIn );
	CJNIWaveform wfFilt( jenv, waveformFilter );

	wfIn.weightedMaxFilt( wfFilt, jintNumHarmonics, jintFundamentalBin, (double*)&outArray );

	//	Array size  = 5
	if (!(retVal = jenv->NewDoubleArray( 5 ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	jenv->SetDoubleArrayRegion( retVal, 0, 5, (double*)&outArray );

	LEAVE_JNI( jenv );

    return retVal;
}