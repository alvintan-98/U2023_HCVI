/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    bandPassNew
 * Signature: (DDDILjava/lang/String;Ljava/lang/String;[D)[Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobjectArray JNICALL
Java_com_credence_dsp_Waveform_bandPassNew(JNIEnv* jenv, jclass jthis, jdouble jdSampleFreq,
                                           jdouble jdLowFreq, jdouble jdHighFreq, jint jintLen,
                                           jstring jstrHName, jstring jstrExtName,
                                           jdoubleArray jdaDeviation)
{
    jobjectArray    joaWaveforms = NULL;

    ENTER_JNI(jenv);

    CJNIString  JNIStringHName(jenv, jstrHName);
    CJNIString  JNIStringExtName(jenv, jstrExtName);

    // Create temporary JNI waveforms, each with an associated Java waveform
    // but no DSP waveform yet. Those will be created when
    // CJNIWaveform::BandPassNew is called.
    CJNIWaveform    JNIWaveformH(jenv);
    CJNIWaveform    JNIWaveformExt(jenv);
    double  dDev;

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveformH.BandPassNew(jdSampleFreq, jdLowFreq, jdHighFreq, jintLen,
                             JNIStringHName, JNIStringExtName, JNIWaveformExt,
                             &dDev);

    // Create a two-element Java waveform object array to pass back to the
    // calling Java client.
    CJNIWaveform*   ppJNIWaveforms[2] = { &JNIWaveformH, &JNIWaveformExt};
    joaWaveforms = CJNIWaveform::NewJavaWaveformArray(jenv, ppJNIWaveforms, 2);

    // Store the deviation value in the return array.
    jenv->SetDoubleArrayRegion(jdaDeviation, 0, 1, &dDev);
    if (jthrowable je = jenv->ExceptionOccurred())
    {
        throw(new CJNIException(jenv, je));
    }

    LEAVE_JNI(jenv);

    return joaWaveforms;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    bandStopNew
 * Signature: (DDDILjava/lang/String;Ljava/lang/String;[D)[Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobjectArray JNICALL
Java_com_credence_dsp_Waveform_bandStopNew(JNIEnv* jenv, jclass jthis, jdouble jdSampleFreq,
                                           jdouble jdLowFreq, jdouble jdHighFreq, jint jintLen,
                                           jstring jstrHName, jstring jstrExtName,
                                           jdoubleArray jdaDeviation)
{
    jobjectArray    joaWaveforms = NULL;

    ENTER_JNI(jenv);

    CJNIString  JNIStringHName(jenv, jstrHName);
    CJNIString  JNIStringExtName(jenv, jstrExtName);

    // Create temporary JNI waveforms, each with an associated Java waveform
    // but no DSP waveform yet. Those will be created when
    // CJNIWaveform::BandPassNew is called.
    CJNIWaveform    JNIWaveformH(jenv);
    CJNIWaveform    JNIWaveformExt(jenv);
    double  dDev;

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveformH.BandStopNew(jdSampleFreq, jdLowFreq, jdHighFreq, jintLen,
                             JNIStringHName, JNIStringExtName, JNIWaveformExt,
                             &dDev);

    // Create a two-element Java waveform object array to pass back to the
    // calling Java client.
    CJNIWaveform*   ppJNIWaveforms[2] = { &JNIWaveformH, &JNIWaveformExt};
    joaWaveforms = CJNIWaveform::NewJavaWaveformArray(jenv, ppJNIWaveforms, 2);

    LEAVE_JNI(jenv);

    return joaWaveforms;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    highPassNew
 * Signature: (DDILjava/lang/String;Ljava/lang/String;[D)[Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobjectArray JNICALL
Java_com_credence_dsp_Waveform_highPassNew(JNIEnv* jenv, jclass jthis, jdouble jdSampleFreq,
                                           jdouble jdPassFreq, jint jintLen, jstring jstrHName,
                                           jstring jstrExtName, jdoubleArray jdaDeviation)
{
    jobjectArray    joaWaveforms = NULL;

    ENTER_JNI(jenv);

    CJNIString  JNIStringHName(jenv, jstrHName);
    CJNIString  JNIStringExtName(jenv, jstrExtName);

    // Create temporary JNI waveforms, each with an associated Java waveform
    // but no DSP waveform yet. Those will be created when
    // CJNIWaveform::BandPassNew is called.
    CJNIWaveform    JNIWaveformH(jenv);
    CJNIWaveform    JNIWaveformExt(jenv);
    double  dDev;

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveformH.HighPassNew(jdSampleFreq, jdPassFreq, jintLen, JNIStringHName,
                             JNIStringExtName, JNIWaveformExt, &dDev);

    // Create a two-element Java waveform object array to pass back to the
    // calling Java client.
    CJNIWaveform*   ppJNIWaveforms[2] = { &JNIWaveformH, &JNIWaveformExt};
    joaWaveforms = CJNIWaveform::NewJavaWaveformArray(jenv, ppJNIWaveforms, 2);

    LEAVE_JNI(jenv);

    return joaWaveforms;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    lowPassNew
 * Signature: (DDILjava/lang/String;Ljava/lang/String;[D)[Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobjectArray JNICALL
Java_com_credence_dsp_Waveform_lowPassNew(JNIEnv* jenv, jclass jthis, jdouble jdSampleFreq,
                                          jdouble jdPassFreq, jint jintLen, jstring jstrHName,
                                          jstring jstrExtName, jdoubleArray jdaDeviation)
{
    jobjectArray    joaWaveforms = NULL;

    ENTER_JNI(jenv);

    CJNIString  JNIStringHName(jenv, jstrHName);
    CJNIString  JNIStringExtName(jenv, jstrExtName);

    // Create temporary JNI waveforms, each with an associated Java waveform
    // but no DSP waveform yet. Those will be created when
    // CJNIWaveform::BandPassNew is called.
    CJNIWaveform    JNIWaveformH(jenv);
    CJNIWaveform    JNIWaveformExt(jenv);
    double  dDev;

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveformH.LowPassNew(jdSampleFreq, jdPassFreq, jintLen, JNIStringHName,
                            JNIStringExtName, JNIWaveformExt, &dDev);

    // Create a two-element Java waveform object array to pass back to the
    // calling Java client.
    CJNIWaveform*   ppJNIWaveforms[2] = { &JNIWaveformH, &JNIWaveformExt};
    joaWaveforms = CJNIWaveform::NewJavaWaveformArray(jenv, ppJNIWaveforms, 2);

    LEAVE_JNI(jenv);

    return joaWaveforms;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    cWeightNew
 * Signature: (DILjava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_cWeightNew(JNIEnv* jenv, jclass jthis, jdouble jdSampleInterval,
                                          jint jintLen, jstring jstrName)
{
    jobject waveformOut = NULL;

    ENTER_JNI(jenv);

    CJNIString      JNIStringName(jenv, jstrName);
    CJNIWaveform    JNIWaveformOut(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveformOut.CWeightNew(jdSampleInterval, jintLen, JNIStringName);
    waveformOut = JNIWaveformOut;

    LEAVE_JNI(jenv);

    return waveformOut;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    pWeightNew
 * Signature: (DILjava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_pWeightNew(JNIEnv* jenv, jclass jthis, jdouble jdSampleInterval,
                                          jint jintLen, jstring jstrName)
{
    jobject waveformOut = NULL;

    ENTER_JNI(jenv);

    CJNIString      JNIStringName(jenv, jstrName);
    CJNIWaveform    JNIWaveformOut(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveformOut.PWeightNew(jdSampleInterval, jintLen, JNIStringName);
    waveformOut = JNIWaveformOut;

    LEAVE_JNI(jenv);

    return waveformOut;
}

