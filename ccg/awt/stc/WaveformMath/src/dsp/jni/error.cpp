/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Dsp.h"   // Java-to-JNI layer header file.
#include "JNIDSP.h"

/*
 * Class:     com_credence_dsp_Dsp
 * Method:    GetLastError
 * Signature: ()I
 */
JNIEXPORT jint JNICALL
Java_com_credence_dsp_Dsp_GetLastError(JNIEnv* jenv, jclass jthis)
{
    EnterDspCriticalSection();

    // NOTE: There is no thread local storage to allow each thread to have its
    // own copy of the last error message. I'm not sure what to do about this...
    __int32 nMsg = CJNIDSP::GetLastError();

    LeaveDspCriticalSection();

    return static_cast<jint>(nMsg);
}


/*
 * Class:     com_credence_dsp_Dsp
 * Method:    ClearDSPError
 * Signature: ()V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Dsp_ClearDSPError
  (JNIEnv *, jclass)
{
    EnterDspCriticalSection();

    // NOTE: There is no thread local storage to allow each thread to have its
    // own copy of the last error message. I'm not sure what to do about this...
    CJNIDSP::ClearDSPError();

    LeaveDspCriticalSection();
}
