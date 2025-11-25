/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"


/*
 * Class:     com_credence_dsp_Waveform
 * Method:    lt
 * Description: Determine if the input waveform is everywhere less than the second waveform
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)Z
 */
JNIEXPORT jboolean JNICALL Java_com_credence_dsp_Waveform_lt(
	JNIEnv *jenv, jclass jthis, jobject wfOne, jobject wfTwo
)
{
	jboolean jboolResult;

	ENTER_JNI(jenv);
	
	// First waveform is not specifically precluded from being the same as the second
	// waveform, either in code or in the function header specification, but it makes
	// no sense for them to be the same. Thus, we will not check for the waveforms
	// being the same.

	CJNIWaveform jniWfOne(jenv,wfOne);
	CJNIWaveform jniWfTwo(jenv,wfTwo);

	jboolResult = (jniWfOne.lt(jniWfTwo)) ? JNI_TRUE : JNI_FALSE;

	LEAVE_JNI(jenv);

	// If we got an exception, the return value may be garbage, but who cares since
	// the exception takes priority...
	return (jboolResult);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    gt
 * Description: Determine if the input waveform is everywhere greater than the second waveform
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)Z
 */
JNIEXPORT jboolean JNICALL Java_com_credence_dsp_Waveform_gt(
	JNIEnv *jenv, jclass jthis, jobject wfOne, jobject wfTwo
)
{
	jboolean jboolResult;

	ENTER_JNI(jenv);
	
	// First waveform is not specifically precluded from being the same as the second
	// waveform, either in code or in the function header specification, but it makes
	// no sense for them to be the same. Thus, we will not check for the waveforms
	// being the same.

	CJNIWaveform jniWfOne(jenv,wfOne);
	CJNIWaveform jniWfTwo(jenv,wfTwo);

	jboolResult = (jniWfOne.gt(jniWfTwo)) ? JNI_TRUE : JNI_FALSE;

	LEAVE_JNI(jenv);

	// If we got an exception, the return value may be garbage, but who cares since
	// the exception takes priority...
	return (jboolResult);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    eq
 * Description: Determine if the input waveform is everywhere equal to the second waveform
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;D)Z
 */
JNIEXPORT jboolean JNICALL Java_com_credence_dsp_Waveform_eq(
	JNIEnv *jenv, jclass jthis, jobject wfOne, jobject wfTwo, jdouble delta
)
{
	jboolean jboolResult;

	ENTER_JNI(jenv);
	
	// First waveform is not specifically precluded from being the same as the second
	// waveform, either in code or in the function header specification, but it makes
	// no sense for them to be the same. Thus, we will not check for the waveforms
	// being the same.

	CJNIWaveform jniWfOne(jenv,wfOne);
	CJNIWaveform jniWfTwo(jenv,wfTwo);

	jboolResult = (
		jniWfOne.eq(jniWfTwo,static_cast<double>(delta))
	) ? JNI_TRUE : JNI_FALSE;

	LEAVE_JNI(jenv);

	// If we got an exception, the return value may be garbage, but who cares since
	// the exception takes priority...
	return (jboolResult);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    inEnvelope
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)Z
 */

JNIEXPORT jboolean JNICALL
Java_com_credence_dsp_Waveform_inEnvelope(
	JNIEnv* jenv, jclass jthis, jobject wfIn, jobject wfLower, jobject wfUpper
)
{
	jboolean jboolResult;

	ENTER_JNI(jenv);
	
	// Waveform to check is not specifically precluded from being the same as the lower
	// and upper waveforms, either in code or in the function header specification, but it makes
	// no sense for them to be the same. Thus, we will not check for the waveforms
	// being the same.

	CJNIWaveform jniWfIn(jenv,wfIn);
	CJNIWaveform jniWfLower(jenv,wfLower);
	CJNIWaveform jniWfUpper(jenv,wfUpper);

	jboolResult = (jniWfIn.inEnvelope(jniWfLower,jniWfUpper)) ? JNI_TRUE : JNI_FALSE;

	LEAVE_JNI(jenv);

    return (jboolResult);
}
