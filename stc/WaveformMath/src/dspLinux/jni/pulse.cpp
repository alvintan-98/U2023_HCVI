/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include <assert.h>

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseAmplitude
 * Signature: (Lcom/credence/dsp/Waveform;IDDDI)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseAmplitude(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble lead,
	jdouble trail,
	jdouble ref,
	jint nAverage )
{
	//	Instantiate a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make 2 variables to get the results of the computation.
	double centerLevel = 0;
	double referenceLevel = 0;

	//	Performs the pulse amplitude calculation
	wf.pulseAmplitude( component, lead, trail, ref, nAverage, &centerLevel, &referenceLevel );

	if (!(retVal = jenv->NewDoubleArray( 2 ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 element array
	jenv->SetDoubleArrayRegion( retVal, 0, 1, &centerLevel );
	jenv->SetDoubleArrayRegion( retVal, 1, 1, &referenceLevel );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseAverage
 * Signature: (Lcom/credence/dsp/Waveform;IIIIII)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_pulseAverage(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jint lead,
	jint center,
	jint trail,
	jint nAverage,
	jint eoaa )
{
	//	Set up a return value.
	jdouble retVal = 0;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Perform the pulse average computation
	retVal = wf.pulseAverage( component, lead, center, trail, nAverage, eoaa );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseCalc
 * Signature: (Lcom/credence/dsp/Waveform;IDDDDI[D)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseCalc(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jdouble top,
	jdouble bottom,
	jint n,
	jdoubleArray tlevel )
{
    const int   RESULT_ARRAY_LENGTH = 11;
    const int   TLEVEL_ARRAY_LENGTH = 3;

	//	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double  params[RESULT_ARRAY_LENGTH];
	double  tLevel[TLEVEL_ARRAY_LENGTH];

	jenv->GetDoubleArrayRegion( tlevel, 0, TLEVEL_ARRAY_LENGTH, tLevel );

	//	Performs the pulse amplitude calculation
	wf.pulseCalc( component, beg, end, top, bottom, n, tLevel, params );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, params );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseDutyFactor
 * Signature: (Lcom/credence/dsp/Waveform;IDDI)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_pulseDutyFactor(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jint numSamples )
{
	//	Return value
	jdouble retVal = 0.f;

	//	Enter JNI layer
	ENTER_JNI( jenv );

	//	Create the usable waveform
	CJNIWaveform wf( jenv, wfIn );

	//	Perform the operation
	retVal = wf.pulseDutyFactor( component, beg, end, numSamples );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseEdge
 * Signature: (Lcom/credence/dsp/Waveform;IDDI)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseEdge(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jint n )
{
    const int   RESULT_ARRAY_LENGTH = 3;

	//	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double outArray[RESULT_ARRAY_LENGTH];

	//	Performs the pulse amplitude calculation
	wf.pulseEdge( component, beg, end, n, outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseFallTime
 * Signature: (Lcom/credence/dsp/Waveform;IDDDDI[D)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseFallTime(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jdouble top,
	jdouble bottom,
	jint n,
	jdoubleArray tlevel )
{
    const int   RESULT_ARRAY_LENGTH = 4;
    const int   TLEVEL_ARRAY_LENGTH = 3;

	//	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double  outArray[RESULT_ARRAY_LENGTH];
	double  tLevel[TLEVEL_ARRAY_LENGTH];

	jenv->GetDoubleArrayRegion( tlevel, 0, TLEVEL_ARRAY_LENGTH, tLevel );

	//	Performs the pulse amplitude calculation
	wf.pulseFallTime( component, beg, end, top, bottom, n, tLevel, (double*)&outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, (double*)&outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseFrequency
 * Signature: (Lcom/credence/dsp/Waveform;IDDI)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_pulseFrequency(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jint numSamples )
{
	//	Return value
	jdouble retVal = 0.f;

	//	Enter JNI layer
	ENTER_JNI( jenv );

	//	Create the usable waveform
	CJNIWaveform wf( jenv, wfIn );

	//	Perform the operation
	retVal = wf.pulseFrequency( component, beg, end, numSamples );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseHistogram
 * Signature: (Lcom/credence/dsp/Waveform;IDDII)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseHistogram(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jint hist,
	jint nBins )
{
    const int   RESULT_ARRAY_LENGTH = 2;
	//	Instantiate a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double outArray[RESULT_ARRAY_LENGTH];

	//	Performs the pulse amplitude calculation
	wf.pulseHistogram( component, beg, end, hist, nBins, outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseMeasure
 * Signature: (Lcom/credence/dsp/Waveform;IDDII[D)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseMeasure(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jint hist,
	jint n,
	jdoubleArray tlevel )
{
    const int   RESULT_ARRAY_LENGTH = 11;
    const int   TLEVEL_ARRAY_LENGTH = 3;

	//	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double  outArray[RESULT_ARRAY_LENGTH];
	double  tLevel[TLEVEL_ARRAY_LENGTH];

	jenv->GetDoubleArrayRegion( tlevel, 0, TLEVEL_ARRAY_LENGTH, tLevel );

	//	Performs the pulse amplitude calculation
	wf.pulseMeasure( component, beg, end, hist, n, tLevel, outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseNegativePeak
 * Signature: (Lcom/credence/dsp/Waveform;IDD)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseNegativePeak(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end )
{
    const int   RESULT_ARRAY_LENGTH = 2;
	//	Instantiate a new array to return.
	jdoubleArray retVal = NULL;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double outArray[RESULT_ARRAY_LENGTH];

	//	Performs the pulse amplitude calculation
	wf.pulseNegativePeak( component, beg, end, (double*)&outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, (double*)&outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulsePeakFind
 * Signature: (Lcom/credence/dsp/Waveform;IDDDD)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulsePeakFind(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jdouble relAmp,
	jdouble fract )
{
    const int   RESULT_ARRAY_LENGTH = 2;
	//	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double outArray[RESULT_ARRAY_LENGTH];

	//	Performs the pulse amplitude calculation
	wf.pulsePeakFind( component, beg, end, relAmp, fract, outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulsePeriod
 * Signature: (Lcom/credence/dsp/Waveform;IDDI)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_pulsePeriod(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jint numSamples )
{
	//	Return value
	jdouble retVal = 0.f;

	//	Enter JNI layer
	ENTER_JNI( jenv );

	//	Create the usable waveform
	CJNIWaveform wf( jenv, wfIn );

	//	Perform the operation
	retVal = wf.pulsePeriod( component, beg, end, numSamples );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulsePositivePeak
 * Signature: (Lcom/credence/dsp/Waveform;IDD)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulsePositivePeak(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end )
{
    const int   RESULT_ARRAY_LENGTH = 2;
	//	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double outArray[RESULT_ARRAY_LENGTH];

	//	Performs the pulse amplitude calculation
	wf.pulsePositivePeak( component, beg, end, outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulsePulseAmplitude
 * Signature: (Lcom/credence/dsp/Waveform;IDDII)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulsePulseAmplitude(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jint nAverage,
	jint n )
{
    const int   RESULT_ARRAY_LENGTH = 2;
    //	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double outArray[RESULT_ARRAY_LENGTH];

	//	Performs the pulse amplitude calculation
	wf.pulsePulseAmplitude( component, beg, end, nAverage, n, outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
    assert(sizeof(jdouble) == sizeof(double));
    jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, (jdouble*)&outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pulseRiseTime
 * Signature: (Lcom/credence/dsp/Waveform;IDDDDI[D)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_pulseRiseTime(
	JNIEnv * jenv,
	jclass jthis,
	jobject wfIn,
	jint component,
	jdouble beg,
	jdouble end,
	jdouble top,
	jdouble bottom,
	jint n,
	jdoubleArray tlevel )
{
    const int   TLEVEL_ARRAY_LENGTH = 3;
    const int   RESULT_ARRAY_LENGTH = 4;
	//	Instantiate a reference to a new array to return.
	jdoubleArray retVal;

	//	Enter the JNI layer.
	ENTER_JNI( jenv );

	//	Make a CJNIWaveform object to operate on.
	CJNIWaveform wf( jenv, wfIn );

	//	Make a variable to store the results of the computation.
	double  outArray[RESULT_ARRAY_LENGTH];
	double  tLevel[TLEVEL_ARRAY_LENGTH];

    assert(sizeof(jdouble) == sizeof(double));
    jenv->GetDoubleArrayRegion( tlevel, 0, TLEVEL_ARRAY_LENGTH, tLevel );

	//	Performs the pulse amplitude calculation
	wf.pulseRiseTime( component, beg, end, top, bottom, n, tLevel, outArray );

	if (!(retVal = jenv->NewDoubleArray( RESULT_ARRAY_LENGTH ))) {
		throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
	}
	//	Sets the values of the 2 arrays
	jenv->SetDoubleArrayRegion( retVal, 0, RESULT_ARRAY_LENGTH, outArray );

	//	Leave the JNI layer.
	LEAVE_JNI( jenv );

	return retVal;
}