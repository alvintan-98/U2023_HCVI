/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    cconv
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_cconv(JNIEnv* jenv, jclass jthis, jobject waveformIn,
                                     jobject waveformOut, jobject waveformFilter)
{
    ENTER_JNI(jenv);

    bool    bInputsSame = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformFilter));
    bool    bOutputSameAsInput = (JNI_TRUE == jenv->IsSameObject(waveformIn, waveformOut));

	CJNIWaveform wfIn( jenv, waveformIn );

    if (bInputsSame && bOutputSameAsInput)
    {
        // All waveforms are the same one.
		wfIn.CConv();
    }
    else if (!bInputsSame && bOutputSameAsInput)
    {
        // Input waveforms are different and the first one is also the
        // output waveform. NOTE: It is assumed that the other input
        // waveform is not the same as the output waveform.
        CJNIWaveform    wfFilter( jenv, waveformFilter );

		wfIn.CConv( wfFilter );
    }
    else
    {
        // All of the waveforms are different.
        CJNIWaveform    wfOut( jenv, waveformOut );
        CJNIWaveform    wfFilter( jenv, waveformFilter );

		wfIn.CConv( wfFilter, wfOut );
    }

    LEAVE_JNI(jenv);
}

