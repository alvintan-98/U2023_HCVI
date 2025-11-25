/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    enobMeas
 * Signature: (Lcom/credence/dsp/Waveform;DDD)D
 */
JNIEXPORT jdouble JNICALL
Java_com_credence_dsp_Waveform_enobMeas(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jdouble jdFullScale,
    jdouble jdEPSW, jdouble jdEPSPh)
{
    jdouble jdBits = 0.0;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    jdBits = JNIWaveformIn.EnobMeas(jdFullScale, jdEPSW, jdEPSPh);

    LEAVE_JNI(jenv);

    return jdBits;
}

