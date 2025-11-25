/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "StdAfx.h"
#include <jni.h>
//#include <tekspd.h>
#include "globals.h"
#include "com_credence_dsp_DspOptions.h"

/*
 * Class:     com_credence_dsp_DspOptions
 * Method:    setFileParseOptions
 * Signature: (I)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_DspOptions_setFileParseOptions(JNIEnv* jenv, jobject jthis, jint jintOptions)
{
    ENTER_JNI(jenv);
#ifdef WIN32
    setFileParseOptions(jintOptions);
#endif
    LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_DspOptions
 * Method:    getFileParseOptions
 * Signature: ()I
 */
JNIEXPORT jint JNICALL
Java_com_credence_dsp_DspOptions_getFileParseOptions(JNIEnv* jenv, jobject jthis)
{
    jint    jintOptions;

    ENTER_JNI(jenv);
#ifdef WIN32
    jintOptions = getFileParseOptions();
#endif
    LEAVE_JNI(jenv);

    return jintOptions;
}

