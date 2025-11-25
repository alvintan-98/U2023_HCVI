/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    fconv
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_fconv(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                     jobject waveformIn2, jobject waveformOut)
{
    ENTER_JNI(jenv);

    bool    bInputsSame = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformIn2));
    bool    bOutputSameAsInput = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut));

    CJNIWaveform JNIWaveformIn(jenv, waveformIn);
    if (true == bInputsSame && true == bOutputSameAsInput)
    {
        // All waveforms are the same one.

        JNIWaveformIn.FConvolution();
    } else if (false == bInputsSame && true == bOutputSameAsInput)
    {
        // Input waveforms are different and the first input waveform is the
        // same as the output waveform. NOTE: It is assumed that the second
        // input waveform is never the same as the output waveform.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);
        JNIWaveformIn.FConvolution(JNIWaveformIn2);
    } else
    {
        // All of the waveforms are different.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);
        JNIWaveformIn.FConvolution(JNIWaveformIn2, JNIWaveformOut);
    }

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    fcorr
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_fcorr(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                     jobject waveformIn2, jobject waveformOut)
{
    ENTER_JNI(jenv);

    bool    bInputsSame = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformIn2));
    bool    bOutputSameAsInput = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut));

    CJNIWaveform JNIWaveformIn(jenv, waveformIn);
    if (true == bInputsSame && true == bOutputSameAsInput)
    {
        // All waveforms are the same one.

        JNIWaveformIn.FCorrelation();
    } else if (false == bInputsSame && true == bOutputSameAsInput)
    {
        // Input waveforms are different and the first input waveform is the
        // same as the output waveform. NOTE: It is assumed that the second
        // input waveform is never the same as the output waveform.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);
        JNIWaveformIn.FCorrelation(JNIWaveformIn2);
    } else
    {
        // All of the waveforms are different.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);
        JNIWaveformIn.FCorrelation(JNIWaveformIn2, JNIWaveformOut);
    }

    LEAVE_JNI(jenv);
}

