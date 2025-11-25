/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    groupDelayNew
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;DLjava/lang/String;Ljava/lang/String;)[Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobjectArray JNICALL
Java_com_credence_dsp_Waveform_groupDelayNew(
    JNIEnv* jenv, jclass jthis, jobject waveformOut, jobject waveformRef,
    jdouble jdBWLimit, jstring jstrGdWfName, jstring jstrFrWfName)
{
    jobjectArray    joaWaveformsOut = NULL;

    ENTER_JNI(jenv);

    CJNIString      JNIStringGdWfName(jenv, jstrGdWfName);
    CJNIString      JNIStringFrWfName(jenv, jstrFrWfName);
    CJNIWaveform    JNIWaveformOut(jenv, waveformOut);
    CJNIWaveform    JNIWaveformRef(jenv, waveformRef);
    CJNIWaveform    JNIWaveformGroupDelay(jenv);
    CJNIWaveform    JNIWaveformFreqResp(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveformOut.GroupDelayNew(JNIWaveformRef, jdBWLimit, JNIStringGdWfName,
                                 JNIWaveformGroupDelay, JNIStringFrWfName,
                                 JNIWaveformFreqResp);

    // Create a two-element JNI waveform object array to pass back to the
    // calling Java client.
    CJNIWaveform*   ppJNIWaveforms[2] = { &JNIWaveformGroupDelay, &JNIWaveformFreqResp};
    joaWaveformsOut = CJNIWaveform::NewJavaWaveformArray(jenv, ppJNIWaveforms, 2);

    LEAVE_JNI(jenv);

    return joaWaveformsOut;
}

