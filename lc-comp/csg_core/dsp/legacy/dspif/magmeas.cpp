/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"


/*
 * Class:     com_credence_dsp_Waveform
 * Method:    magMeas
 * Description:
 * Signature: (Lcom/credence/dsp/Waveform;Lcom/credence/dsp/Waveform;I[I)[[D
 */
JNIEXPORT jobjectArray JNICALL Java_com_credence_dsp_Waveform_magMeas(
	JNIEnv* jenv, jclass jthis, jobject wfIn, jobject wfFilt, jint Count, jintArray binArray
)
{
	jobjectArray jObjectArrayResult = NULL;

	ENTER_JNI(jenv);

	// An exception which may get thrown...
	CJNIException* pe = NULL;

	// The input waveform is always present...
	CJNIWaveform jniWfIn(jenv,wfIn);

	// Things which may not be present...
	CJNIWaveform* pjniWfFilt = NULL;
	__int32* pnBinArray = NULL;

	try {

		// Get the filter waveform if present...
		if (wfFilt) {
			pjniWfFilt = new CJNIWaveform(jenv,wfFilt);
		}

		// Get the bin array passed in (it's an error to not be present, but we will
		// send it along, even if null, so that the DSP layer can issue the appropriate
		// error).
		if (!(pnBinArray = (__int32*) jenv->GetIntArrayElements(binArray,NULL))) {
			throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
		}

		// Measure magnitudes...
		double* pdblResult;
		if ((pdblResult = jniWfIn.magMeas(pjniWfFilt,static_cast<__int32>(Count),pnBinArray))) {
            jthrowable je = NULL;

			jdoubleArray jda0;
            if ((jda0 = jenv->NewDoubleArray(Count))) {
                jenv->SetDoubleArrayRegion(jda0,0,Count,static_cast<jdouble*>(pdblResult));
            }
            if ((je = jenv->ExceptionOccurred())) {
                throw(new CJNIException(jenv, je));
            }

			jdoubleArray jda1;
            if ((jda1 = jenv->NewDoubleArray(Count)))
            {
                jenv->SetDoubleArrayRegion(jda1,Count,Count,static_cast<jdouble*>(&pdblResult[Count]));
            }
            if ((je = jenv->ExceptionOccurred())) {
                throw(new CJNIException(jenv, je));
            }

			if (!(jObjectArrayResult = jenv->NewObjectArray(2,jenv->GetObjectClass(jda0),NULL))) {
				throw (new CJNIException(jenv,jenv->ExceptionOccurred()));
			}
			jenv->SetObjectArrayElement(jObjectArrayResult,0,jda0);
			jenv->SetObjectArrayElement(jObjectArrayResult,1,jda1);

            // Clean up memory allocated by the magMeas method.
            delete [] pdblResult;
		}
	}
	catch (CJNIException* e) { // remember the exception...
		pe = e;
	}

	//
	// Release resources...
	//

	if (pnBinArray) {
// #ifdef _SunOS_
// 		jenv->ReleaseIntArrayElements(binArray,(long*) pnBinArray,0);
// #else
#ifdef WIN32 // Running Win32
		jenv->ReleaseIntArrayElements(binArray, (jint *)pnBinArray,0);
#else
		jenv->ReleaseIntArrayElements(binArray, pnBinArray,0);
#endif
// #endif
	}

	delete pjniWfFilt;

	// Throw any exception...
	if (pe) {
		throw pe;
	}

	LEAVE_JNI(jenv);

	return (jObjectArrayResult);
}
