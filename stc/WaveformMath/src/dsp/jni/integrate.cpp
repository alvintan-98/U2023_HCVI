/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    area
 * Signature: (Lcom/credence/dsp/Waveform;II)D
 */

JNIEXPORT jdouble JNICALL
Java_com_credence_dsp_Waveform_area(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                    jint jintFirst, jint jintLast)
{
    double  dArea;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    dArea = JNIWaveformIn.Area(jintFirst, jintLast);

    LEAVE_JNI(jenv);

    return dArea;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    integrateSimpson
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_integrateSimpson(JNIEnv* jenv, jclass jthis,
                                                jobject waveformIn, jobject waveformOut)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        JNIWaveformIn.IntegrateSimpson();
    }
    else
    {
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.IntegrateSimpson(JNIWaveformOut);
    }

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    integrateTrapezoidal
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_integrateTrapezoidal(JNIEnv* jenv, jclass jthis,
                                                    jobject waveformIn, jobject waveformOut)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        JNIWaveformIn.IntegrateTrapezoidal();
    }
    else
    {
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.IntegrateTrapezoidal(JNIWaveformOut);
    }

    LEAVE_JNI(jenv);
}

