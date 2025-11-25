/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    log
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;D)V
 */

JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_log(JNIEnv* jenv, jclass jthis,
                                   jobject waveformIn, jobject waveformOut,
                                   jdouble jdBase)
{
	//	Entering the JNI layer
	ENTER_JNI( jenv );

	//	Instantiate the objects as needed.
	CJNIWaveform wfIn( jenv, waveformIn );
    if (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut))
    {
        wfIn.log(jdBase);
    }
    else
    {
        CJNIWaveform wfOut( jenv, waveformOut );
        wfIn.log(jdBase, wfOut);
    }

	//	Leaving the JNI layer
	LEAVE_JNI( jenv );
}

