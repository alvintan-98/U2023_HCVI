/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    tdMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDZLcom/credence/dsp/Waveform;IDZ)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_tdMeas
	( JNIEnv * jenv, jclass jthis, jobject wfIn1, jint comp1, jdouble trigger1, jboolean rising1, 
	jobject wfIn2, jint comp2, jdouble trigger2, jboolean rising2 )
{
	double retVal = 0.f;

	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveform
	CJNIWaveform wfI1( jenv, wfIn1 );
	CJNIWaveform wfI2( jenv, wfIn2 );

	//	Run the sincInterp function
	wfI1.tdMeas( comp1, trigger1, rising1 != 0, wfI2, comp2, trigger2, rising2 != 0, &retVal );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    tiMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDDZ)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_tiMeas
	( JNIEnv * jenv, jclass jthis, jobject wfIn, jint comp, jdouble offset, jdouble trigger, 
	jboolean rising )
{
	double retVal = 0.f;

	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveform
	CJNIWaveform wfI( jenv, wfIn );

	//	Run the sincInterp function
	wfI.tiMeas( comp, offset, trigger, rising != 0, &retVal );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    trtfMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDDZ)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_trtfMeas
	( JNIEnv * jenv, jclass jthis, jobject wfIn, jint comp, jdouble highTrigger, 
	jdouble lowTrigger, jboolean rising )
{
	double retVal = 0.f;

	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveform
	CJNIWaveform wfI( jenv, wfIn );

	//	Run the sincInterp function
	wfI.trtfMeas( comp, highTrigger, lowTrigger, rising != 0, &retVal );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    tsMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDDZDDDD)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_tsMeas
	( JNIEnv * jenv, jclass jthis, jobject wfIn, jint comp, jdouble trigger, jdouble offset, 
	jboolean rising, jdouble settleTime, jdouble deltaT, jdouble zone, jdouble delta )
{
	double retVal = 0.f;

	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveform
	CJNIWaveform wfI( jenv, wfIn );

	//	Run the sincInterp function
	wfI.tsMeas( comp, trigger, offset, rising != 0, settleTime, deltaT, zone, delta, &retVal );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    twMeas
 * Signature: (Lcom/credence/dsp/Waveform;IDZDZ)D
 */
JNIEXPORT jdouble JNICALL Java_com_credence_dsp_Waveform_twMeas
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jint comp, jdouble trigger1, jboolean rising1, 
	jdouble trigger2, jboolean rising2 )
{
	double retVal = 0.f;

	ENTER_JNI( jenv );

	//	Instantiate CJNIWaveform
	CJNIWaveform wfI( jenv, wfIn );

	//	Run the sincInterp function
	wfI.twMeas( comp, trigger1, rising1 != 0, trigger2, rising2 != 0, &retVal );

	//	Leave the JNI layer
	LEAVE_JNI( jenv );

	return retVal;
}

