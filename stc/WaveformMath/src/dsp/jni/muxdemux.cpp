/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    demuxNew
 * Signature: (Lcom/credence/dsp/Waveform;I[IILjava/lang/String;)[Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobjectArray JNICALL
Java_com_credence_dsp_Waveform_demuxNew(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jint jintCount,
    jintArray jiaMask, jint jintType, jstring jstrName
)
{
	jobjectArray joaWfOut = NULL;

	ENTER_JNI(jenv);

	// Things we allocate locally...
	jint* pMasks = NULL;				// -> mask array
	WAVEFORM** ppWfOut = NULL;			// -> array of WAVEFORM*
	CJNIWaveform** ppjniWfOut = NULL;	// -> array of CJNIWaveform*

	// A local holder of any exceptions thrown during processing...
	CJNIException* pe = NULL;

	// The rest must be wrapped in a local try-catch so that we can reclaim
	// any resources allocated locally if we get an exception further down...
	try {

		// Allocate a local array to hold the array of WAVEFORM ->s returned. We
		// initialize the array to NULLs so that we can detect which waveforms
		// must be freed on exit...
		if (!(ppWfOut = new WAVEFORM* [jintCount])) {
			throw(new CJNIException(jenv,FATAL,E_InsufficientMemory));
		}
		memset(ppWfOut,0,(sizeof(WAVEFORM*) * jintCount));

		// Now resolve access to input mask array...
		if (!(pMasks = jenv->GetIntArrayElements(jiaMask,NULL))) {
			throw(new CJNIException(jenv,jenv->ExceptionOccurred()));
		}

		// Finally, get access to output waveform(s) basename (if any)...
        CJNIString  name(jenv, jstrName);

		// Local access to our input waveform...
		CJNIWaveform jniWfIn(jenv,waveformIn);

		// Do the demux operation...
		jniWfIn.demuxNew(jintCount,ppWfOut,(__int32*) pMasks,jintType,name);

		// Now, create a java object array in which to return the waveforms returned
		// by the DSP...
		if (!(ppjniWfOut = new CJNIWaveform* [jintCount])) {
			throw(new CJNIException(jenv,FATAL,E_InsufficientMemory));
		}
		memset(ppjniWfOut,0,(sizeof(CJNIWaveform*) * jintCount));

		// Instance a CJNIWaveform for each DSP waveform returned...
		for (int i = 0; i < jintCount; i++) {
			ppjniWfOut[i] = new CJNIWaveform(jenv);
			ppjniWfOut[i]->SetDSPWaveformPtr(ppWfOut[i]);
			ppjniWfOut[i]->SetJavaWaveformData();
		}

		// Finally, create the output Java object array...
		joaWfOut = CJNIWaveform::NewJavaWaveformArray(jenv,ppjniWfOut,jintCount);
	}
	catch (CJNIException* e) {
		pe = e;
	}

	// Reclaim array of CJNIWaveform*...
	if (ppjniWfOut) {
		for (int i = 0; i < jintCount; i++) {
			if (ppjniWfOut[i]) {
				try {
					delete ppjniWfOut[i];
				}
				catch (CJNIException* e) {
					delete e;
				}
			}
		}
	}
	delete [] ppjniWfOut;

	// Release hold on mask array...
	if (pMasks) {
		jenv->ReleaseIntArrayElements(jiaMask,pMasks,0);
	}

	// No longer need output waveform array...
	if (ppWfOut) {
        // NOTE: The WAVEFORM structures were freed when the CJNIWaveform object
        // they belonged to was destroyed, so it's invalid to free them again
        // here. Therefore, just free the array itself.
		delete [] ppWfOut;
	}

	// If an exception was thrown, rethrow it...
	if (pe) {
		throw(pe);
	}

	LEAVE_JNI(jenv);

    return (joaWfOut);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    muxNew
 * Signature: (Lcom/credence/dsp/Waveform;IIZILjava/lang/String;)Lcom/credence/dsp/Waveform;
 */

JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_muxNew(
    JNIEnv* jenv, jclass jthis, jobject waveformIn, jint jintBitsPerSample,
    jint jintMUXFactor, jboolean jbLSBFirst, jint jintType, jstring jstrName
)
{
	jobject joWfOut = NULL;

	ENTER_JNI(jenv);

	CJNIWaveform    jniWfIn(jenv,waveformIn);
    CJNIWaveform    jniWfOut(jenv);

    // Get access to output waveform name (if any)...
    CJNIString  name(jenv, jstrName);

    // Let the DSP multiplex the waveform to a new output waveform...
    jniWfIn.muxNew(jintBitsPerSample,jintMUXFactor,((jbLSBFirst) ? true : false),
                   jintType,name, jniWfOut);

    // Remember the java waveform object for return...
    joWfOut = static_cast<jobject>(jniWfOut);

    LEAVE_JNI(jenv);

    return (joWfOut);
}

