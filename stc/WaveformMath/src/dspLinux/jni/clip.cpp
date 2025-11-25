/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    clip
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;DI)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_clip__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2DI(
    JNIEnv *jenv, jclass jthis, jobject waveformIn, jobject waveformOut, jdouble dConstant,
    jint jintComponent)
{
	ENTER_JNI(jenv);
	
	CJNIWaveform JNIWaveformIn(jenv, waveformIn);
	if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
	{
		JNIWaveformIn.Clip(dConstant, jintComponent);
	}
	else
	{
		CJNIWaveform JNIWaveformOut(jenv, waveformOut);

		JNIWaveformIn.Clip(dConstant, JNIWaveformOut, jintComponent);
	}

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    clip
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_clip__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2I(
    JNIEnv *jenv, jclass jthis, jobject waveformIn, jobject waveformClip, jobject waveformOut,
    jint jintComponent)

{
	ENTER_JNI(jenv);
	
	bool    bInputsSame = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformClip));
	bool    bOutputSameAsInput = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut));

	CJNIWaveform JNIWaveformIn(jenv, waveformIn);

    if (true == bInputsSame && true == bOutputSameAsInput)
    {
        // All waveforms are the same one.

        JNIWaveformIn.Clip(jintComponent);
    }
    else if (false == bInputsSame && true == bOutputSameAsInput)
    {
        // Input waveforms are different and the first one is also the
        // output waveform. NOTE: It is assumed that the clip waveform is
        // not the same as the output waveform.

        CJNIWaveform    JNIWaveformClip(jenv, waveformClip);

        JNIWaveformIn.Clip(JNIWaveformClip, jintComponent);
    }
    else
    {
        // All of the waveforms are different.

        CJNIWaveform    JNIWaveformClip(jenv, waveformClip);
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.Clip(JNIWaveformClip, JNIWaveformOut, jintComponent);
    }

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    biClip
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;DDI)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_biClip__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2DDI(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut, jdouble jdblLower,
    jdouble jdblUpper, jint jintComponent)
{
	ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        JNIWaveformIn.BiClip(jdblLower, jdblUpper, jintComponent);
    }
    else
    {
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);
        JNIWaveformIn.BiClip(jdblLower, jdblUpper, JNIWaveformOut, jintComponent);
    }
	
	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    biClip
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_biClip__Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2Lcom_credence_dsp_Waveform_2I(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jobject waveformOut, jobject waveformLower,
    jobject waveformUpper, jint jintComponent)
{
	ENTER_JNI(jenv);
	
	bool    bInputsSame = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformLower)) &&
		(JNI_TRUE == jenv->IsSameObject(waveformIn, waveformUpper));
	bool    bOutputSameAsInput = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut));

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    if (bInputsSame && bOutputSameAsInput)
    {
        // All waveforms are the same one.
        JNIWaveformIn.BiClip(jintComponent);
    }
    else if (!bInputsSame && bOutputSameAsInput)
    {
        // Input waveforms are different and the first one is also the
        // output waveform. NOTE: It is assumed that none of the other
        // input waveforms is the same as the output waveform.

        CJNIWaveform    JNIWaveformLower(jenv, waveformLower);
        CJNIWaveform    JNIWaveformUpper(jenv, waveformUpper);

        JNIWaveformIn.BiClip(JNIWaveformLower, JNIWaveformUpper, JNIWaveformIn,
                             static_cast<int>(jintComponent));
    }
    else
    {
        // All of the waveforms are different.
        CJNIWaveform    JNIWaveformLower(jenv, waveformLower);
        CJNIWaveform    JNIWaveformUpper(jenv, waveformUpper);
        CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

        JNIWaveformIn.BiClip(JNIWaveformLower, JNIWaveformUpper, JNIWaveformOut, jintComponent);
    }

	LEAVE_JNI(jenv);
}

