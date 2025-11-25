/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    mult
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;D)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_mult__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2D(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut, jdouble dConstant)
{
	ENTER_JNI(jenv);
	
    CJNIWaveform JNIWaveformIn(jenv, waveformIn);

    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        JNIWaveformIn.Multiply(dConstant);
    }
    else
    {
        CJNIWaveform JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.Multiply(dConstant, JNIWaveformOut);
    }

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    mult
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_mult__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformIn2, jobject waveformOut)
{
	ENTER_JNI(jenv);
	
	bool    bInputsSame = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformIn2));
	bool    bOutputSameAsInput = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut));

	CJNIWaveform JNIWaveformIn(jenv, waveformIn);

    if (true == bInputsSame && true == bOutputSameAsInput)
    {
        // All waveforms are the same one.

        JNIWaveformIn.Multiply();
    }
    else if (false == bInputsSame && true == bOutputSameAsInput)
    {
        // Input waveforms are different and the first one is also the
        // output waveform. NOTE: It is assumed that the second input
        // waveform is never the same as the output waveform.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);

        JNIWaveformIn.Multiply(JNIWaveformIn2);
    }
    else
    {
        // All of the waveforms are different.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.Multiply(JNIWaveformIn2, JNIWaveformOut);
    }

	LEAVE_JNI(jenv);
}

