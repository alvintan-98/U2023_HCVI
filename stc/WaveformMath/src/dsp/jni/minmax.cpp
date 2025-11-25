/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIException.h"

static const int    NUM_VALUES = 2;
static const int    NUM_LOCATIONS = 2;

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    minMaxIdxMeas
 * Signature: (Lcom/credence/dsp/Waveform;III[D[I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_minMaxIdxMeas(
    JNIEnv* jenv, jclass jthis, jobject javaWaveform, jint jintComponent,
    jint jintStart, jint jintStop, jdoubleArray jdaValues,
    jintArray jiaLocations)
{
    assert(sizeof(jdouble) == sizeof(double));

    ENTER_JNI(jenv);
	
	CJNIWaveform    JNIWaveform(jenv, javaWaveform);
    double  daValues[NUM_VALUES] = { 0.0 };
    __int32 iaLocations[NUM_LOCATIONS] = { 0 };

    JNIWaveform.MinMaxIdxMeas(jintComponent, jintStart, jintStop, daValues, iaLocations);

    // Transfer the __int32 values to a jint array.
    jint    jiaTemp[NUM_LOCATIONS];
    for (int i = 0; i < NUM_LOCATIONS; i++)
    {
        jiaTemp[i] = iaLocations[i];
    }

    // Set the output arrays with their values.
    jenv->SetDoubleArrayRegion(jdaValues, 0, NUM_VALUES, daValues);
    jenv->SetIntArrayRegion(jiaLocations, 0, NUM_LOCATIONS, jiaTemp);

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    minMaxMeas
 * Signature: (Lcom/credence/dsp/Waveform;I[D[I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_minMaxMeas(
    JNIEnv* jenv, jclass jthis, jobject javaWaveform, jint jintComponent,
    jdoubleArray jdaValues, jintArray jiaLocations)
{
	ENTER_JNI(jenv);
	
	CJNIWaveform    JNIWaveform(jenv, javaWaveform);
    double  daValues[NUM_VALUES] = { 0.0 };
    __int32 iaLocations[NUM_LOCATIONS] = { 0 };

    JNIWaveform.MinMaxMeas(jintComponent, daValues, iaLocations);

    // Transfer the __int32 values to a jint array.
    jint    jiaTemp[NUM_LOCATIONS];
    for (int i = 0; i < NUM_LOCATIONS; i++)
    {
        jiaTemp[i] = iaLocations[i];
    }

    // Set the output arrays with their values.
    jenv->SetDoubleArrayRegion(jdaValues, 0, NUM_VALUES, daValues);
    jenv->SetIntArrayRegion(jiaLocations, 0, NUM_LOCATIONS, jiaTemp);

    LEAVE_JNI(jenv);
}

