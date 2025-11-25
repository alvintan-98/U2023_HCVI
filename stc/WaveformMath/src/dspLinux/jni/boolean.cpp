/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    bool
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;II)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_bool__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2II(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut, jint jintOperation, jint jintMask)
{
	ENTER_JNI(jenv);
	
    CJNIWaveform JNIWaveformIn(jenv, waveformIn);
    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        JNIWaveformIn.Boolean(jintOperation, jintMask);
    }
    else
    {
        CJNIWaveform JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.Boolean(jintOperation, jintMask, JNIWaveformOut);
    }

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    bool
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_bool__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2I(
    JNIEnv* jenv , jclass jthis, jobject waveformIn, jobject waveformIn2, jobject waveformOut, jint jintOperation)
{
	ENTER_JNI(jenv);
	
	bool    bInputsSame = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformIn2));
	bool    bOutputSameAsInput = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut));

    CJNIWaveform JNIWaveformIn(jenv, waveformIn);

    if (true == bInputsSame && true == bOutputSameAsInput)
    {
        // All waveforms are the same one.

        JNIWaveformIn.Boolean(jintOperation);
    }
    else if (false == bInputsSame && true == bOutputSameAsInput)
    {
        // Input waveforms are different and the first one is also the
        // output waveform. NOTE: It is assumed that the second input
        // waveform is never the same as the output waveform.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);

        JNIWaveformIn.Boolean(jintOperation, JNIWaveformIn2);
    }
    else
    {
        // All of the waveforms are different.

        CJNIWaveform    JNIWaveformIn2(jenv, waveformIn2);
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.Boolean(jintOperation, JNIWaveformIn2, JNIWaveformOut);
    }

	LEAVE_JNI(jenv);
}

