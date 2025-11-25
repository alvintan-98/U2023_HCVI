/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    sqrt
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_sqrt
	(JNIEnv * jenv, jclass jthis, jobject wfIn, jobject wfOut )
{
	ENTER_JNI( jenv );

	CJNIWaveform wfI( jenv, wfIn );
	CJNIWaveform wfO( jenv, wfOut );

	wfI.sqrt( wfO );

	LEAVE_JNI( jenv );
}
