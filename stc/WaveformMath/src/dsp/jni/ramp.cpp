/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"


/*
 * Class:     com_credence_dsp_Waveform
 * Method:    bestFit
 * Description: Fit this ramp waveform to a straight line.
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;[D)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_bestFit(
	JNIEnv* jenv, jclass jthis, jobject wfIn, jobject wfInl, jobject wfDnl,
	jdoubleArray dblResults
)
{
	ENTER_JNI(jenv);

	// An exception which may get thrown...
	CJNIException* pe = NULL;
	
	// The input waveform is always present....
	CJNIWaveform jniWfIn(jenv,wfIn);

	// Things which may not be present...
	CJNIWaveform* pjniWfInl = NULL;
	CJNIWaveform* pjniWfDnl = NULL;
	jdouble* pjniDblResults = NULL;

	try {

		// The integral non-linearity return waveform might not be present...
		if (wfInl) {
			pjniWfInl = new CJNIWaveform(jenv,wfInl);
		}

		// The differential non-linearity return waveform might not be present...
		if (wfDnl) {
			pjniWfDnl = new CJNIWaveform(jenv,wfDnl);
		}

		// The output statistics array might not be also...
		if (dblResults) {
			if (!(pjniDblResults = jenv->GetDoubleArrayElements(dblResults,NULL))) {
				throw new CJNIException(jenv,jenv->ExceptionOccurred());
			}
		}

		// Do the best fit operation...
		jniWfIn.bestFit(pjniWfInl,pjniWfDnl,static_cast<double*>(pjniDblResults));
	}
	catch (CJNIException* e) {
		pe = e;
	}

	// Release any output statistics...
	if (pjniDblResults)	{
		jenv->ReleaseDoubleArrayElements(dblResults,pjniDblResults,0);
	}

	// Release any returned waveforms...
	delete pjniWfDnl;
	delete pjniWfInl;

	// If an exception was thrown, throw it again...
	if (pe) {
		throw pe;
	}

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    segmentedRamp
 * Description: Rebuild a segmented ramp into a single ramp.
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;IIZII)V
 */
JNIEXPORT void JNICALL Java_com_credence_dsp_Waveform_segmentedRamp(
	JNIEnv* jenv, jclass jthis, jobject wfIn, jobject wfOut, jint nSegs, jint nConst,
	jboolean bFirstConst, jint ahilo, jint segSize
)
{
	ENTER_JNI(jenv);

	// The input waveform is always present...
	CJNIWaveform jniWfIn(jenv,wfIn);

    // The output waveform is always present...
    CJNIWaveform jniWfOut(jenv,wfOut);

    // Do the segmented ramp operation...
    jniWfIn.segmentedRamp(
		jniWfOut,static_cast<__int32>(nSegs),static_cast<__int32>(nConst),
        !!bFirstConst,static_cast<__int32>(ahilo),static_cast<__int32>(segSize)
    );

	LEAVE_JNI(jenv);
}
