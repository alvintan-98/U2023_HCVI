/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "com_credence_dsp_Dsp.h"
#include "JNIWaveform.h"
#include "JNIDSP.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    meanStdMeas
 * Description: Find mean, standard deviation, variance, rms of a waveform.
 * Signature: (Lcom/credence/dsp/Waveform;I)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_meanStdMeas(
	JNIEnv* jenv, jclass jthis, jobject wfIn, jint component
)
{
	jdoubleArray jDblArrayResult = NULL;

	ENTER_JNI(jenv);

	// The input waveform is always present...
	CJNIWaveform jniWfIn(jenv,wfIn);

	// An array of doubles to hold results...
	double dblResult[4];

	// Get statistics...
	jniWfIn.meanStdMeas(dblResult,component);

	// Create a java array to return the results in and store the results.
    if (jDblArrayResult = jenv->NewDoubleArray(_countof(dblResult)))
    {
        jenv->SetDoubleArrayRegion(
            jDblArrayResult,0,_countof(dblResult),static_cast<jdouble*>(dblResult)
        );
    }
    if (jthrowable je = jenv->ExceptionOccurred())
    {
        throw (new CJNIException(jenv, je));
    }

	LEAVE_JNI(jenv);

	return (jDblArrayResult);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    meanStdIdxMeas
 * Description: Find mean, standard deviation, variance, rms of part of a waveform.
 * Signature: (Lcom/credence/dsp/Waveform;III)[D
 */
JNIEXPORT jdoubleArray JNICALL Java_com_credence_dsp_Waveform_meanStdIdxMeas(
	JNIEnv* jenv, jclass jthis, jobject wfIn, jint component, jint start, jint stop
)
{
	jdoubleArray jDblArrayResult = NULL;

	ENTER_JNI(jenv);

	// The input waveform is always present...
	CJNIWaveform jniWfIn(jenv,wfIn);

	// An array of doubles to hold results...
	double dblResult[4];

	// Get statistics...
	jniWfIn.meanStdIdxMeas(dblResult,component,start,stop);

	// Create a java array to return the results in and store the results.
    if (jDblArrayResult = jenv->NewDoubleArray(_countof(dblResult)))
    {
        jenv->SetDoubleArrayRegion(
            jDblArrayResult,0,_countof(dblResult),static_cast<jdouble*>(dblResult)
        );
    }
    if (jthrowable je = jenv->ExceptionOccurred())
    {
        throw (new CJNIException(jenv, je));
    }

	LEAVE_JNI(jenv);

	return (jDblArrayResult);
}

/*
 * Class:     com_credence_dsp_Dsp
 * Method:    mnRelativePrime
 * Signature: (IIIB)[I
 */
JNIEXPORT jintArray JNICALL
Java_com_credence_dsp_Dsp_mnRelativePrime(JNIEnv* jenv, jclass jthis, jint jintM,
                                          jint jintN, jint jintCount, jbyte jbyteMnCalc)
{
    // Number of values to return in the results array.
    static const __int32    MEAN_RESULTS = 5;

    jarray  jarrResults = NULL;

    ENTER_JNI(jenv);

    CJNIDSP JNIDSPMisc(jenv);

    __int32*    pnaResults = new __int32[MEAN_RESULTS];
    if (NULL == pnaResults)
    {
        throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
    }

    CJNIException*  pe = NULL;

    try
    {
        // Call the DSP to perform the calculation.
        JNIDSPMisc.MeanRelativePrime(jintM, jintN, jintCount, jbyteMnCalc, pnaResults);

        // Copy the results of the calculation to a new Java int array.
        jarrResults = JNIDSPMisc.CreateJavaArray(jenv, CJNIDSP::INT_ARRAY, pnaResults, MEAN_RESULTS);
    }
    catch(CJNIException* e)
    {
        pe = e;
    }

    // Clean up the allocated array of __int32 values.
    delete [] pnaResults;

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }

    LEAVE_JNI(jenv);

    // Return the reference to the Java int array created above.
    return static_cast<jintArray>(jarrResults);
}

