/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    digCorr
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;ID[I)D
 */

JNIEXPORT jdouble JNICALL
Java_com_credence_dsp_Waveform_digCorr(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformCorr,
    jint jintBitMask, jdouble jdOffset, jintArray jiaStatus)
{
    jdouble jdCorrIDX = -1.0;   // Assume an error.

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformCorr(jenv, waveformCorr);
    __int32 nStatus = 0;

    JNIWaveformIn.DigitalCorrelation(JNIWaveformCorr, jintBitMask, jdOffset, &jdCorrIDX, &nStatus);

    jint    jintStatus = nStatus;
    jenv->SetIntArrayRegion(jiaStatus, 0, 1, &jintStatus);

    LEAVE_JNI(jenv);

    return jdCorrIDX;
}

