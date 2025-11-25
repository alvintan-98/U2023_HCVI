/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    chebyshev
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;IDDD)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_chebyshev(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                         jobject waveformOut, jint jintComp,
                                         jdouble jdFraction, jdouble jdTWidth,
                                         jdouble jdRipple)
{
    ENTER_JNI(jenv);

    CJNIWaveform    JNIWaveformIn(jenv, waveformIn);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);

    JNIWaveformIn.Chebyshev(jintComp, jdFraction, jdTWidth, jdRipple, JNIWaveformOut);

    LEAVE_JNI(jenv);
}

