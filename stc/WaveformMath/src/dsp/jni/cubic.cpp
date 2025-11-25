/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNICubic.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    clampSplineInterp
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_clampSplineInterp(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                                 jobject waveformOut, jint jintComp)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

    JNIWaveformIn.ClampSplineInterpolate(jintComp, JNIWaveformOut);

    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    clampedSpline
 * Signature: (Lcom/credence/dsp/Waveform;I)Lcom/credence/dsp/Cubic;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_clampedSpline(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                             jint jintComp)
{
    CJNICubic*  pJNICubic = NULL;
    jobject jobjCubic = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    pJNICubic = JNIWaveformIn.ClampedSpline(jintComp);

    jobjCubic = static_cast<jobject>(*pJNICubic);

    delete pJNICubic;

    LEAVE_JNI(jenv);

    return jobjCubic;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    linearSpline
 * Signature: (Lcom/credence/dsp/Waveform;I)Lcom/credence/dsp/Cubic;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_linearSpline(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                            jint jintComp)
{
    jobject jobjCubic = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    CJNICubic* pJNICubic = JNIWaveformIn.LinearSpline(jintComp);

    jobjCubic = static_cast<jobject>(*pJNICubic);

    delete pJNICubic;

    LEAVE_JNI(jenv);

    return jobjCubic;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    naturalSpline
 * Signature: (Lcom/credence/dsp/Waveform;I)Lcom/credence/dsp/Cubic;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_naturalSpline(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                             jint jintComp)
{
    jobject jobjCubic = NULL;

    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);

    CJNICubic* pJNICubic = JNIWaveformIn.NaturalSpline(jintComp);

    jobjCubic = static_cast<jobject>(*pJNICubic);

    delete pJNICubic;

    LEAVE_JNI(jenv);

    return jobjCubic;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    naturalSplineInterp
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_naturalSplineInterp(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                                   jobject waveformOut, jint jintComp)
{
	ENTER_JNI( jenv );

	//	Set up the waveforms
	CJNIWaveform JNIWaveformIn( jenv, waveformIn );
	CJNIWaveform JNIWaveformOut( jenv, waveformOut );

	//	Do the interpolations
	JNIWaveformIn.naturalSplineInterp( JNIWaveformOut, jintComp );

	LEAVE_JNI( jenv );
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    xyInterp
 * Signature: (ILcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Ljava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL Java_com_credence_dsp_Waveform_xyInterp
	( JNIEnv * jenv, jclass jthis, jint nPoints, jobject wfX, jobject wfY, jstring wfName )
{
	//	Return object
	jobject retVal;

	//	Enter the JNI layer
	ENTER_JNI( jenv );

	CJNIWaveform wfx( jenv, wfX );
	CJNIWaveform wfy( jenv, wfY );
	CJNIWaveform wfOut( jenv );
    CJNIString   name(jenv, wfName);

	BYTE isCopy = false;

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    wfOut.xyInterp( nPoints, wfx, wfy, name );
    retVal = wfOut.GetJavaWaveformObject();

	//	Leave the JNI layer
	LEAVE_JNI( jenv );
	
	return retVal;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    setFP
 * Signature: (DD)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_setFP(JNIEnv*  jenv, jclass jthis, jdouble jdFP0, jdouble jdFPN)
{
    ENTER_JNI(jenv);

    setFP(jdFP0, jdFPN);

    LEAVE_JNI(jenv);
}

