/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    reorder
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;IID)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_reorder
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jobject wfOut, jint inCycles, jint outCycles, jdouble phase )
{
	//	Enter JNI section
	ENTER_JNI( jenv );

    CJNIWaveform wfI( jenv, wfIn );
    if (JNI_TRUE == jenv->IsSameObject(wfIn, wfOut))
    {
        wfI.reorder(inCycles, outCycles, phase);
    }
    else
    {
        CJNIWaveform wfO( jenv, wfOut );
        wfI.reorder( wfO, inCycles, outCycles, phase );
    }

	LEAVE_JNI( jenv );
}