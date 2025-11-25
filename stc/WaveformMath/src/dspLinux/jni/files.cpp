/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "com_credence_dsp_Waveform.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    readAdifFile
 * Description: Read an ADIF file into a waveform structure.
 * Signature: (Ljava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_readAdifFile(
    JNIEnv* jenv, jclass jthis, jstring jstrFilename)
{
    jobject javaWaveform = NULL;

	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveform.ReadWaveformFile(JNIStringFilename, ADIF);
    javaWaveform = JNIWaveform;

    LEAVE_JNI(jenv);

    return javaWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    readAwavFile
 * Signature: (Ljava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_readAwavFile(
    JNIEnv* jenv, jclass jthis, jstring jstrFilename)
{
    jobject javaWaveform = NULL;

	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveform.ReadWaveformFile(JNIStringFilename, AWAV);
    javaWaveform = JNIWaveform;

    LEAVE_JNI(jenv);

    return javaWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    readAwgFile
 * Signature: (Ljava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_readAwgFile(
    JNIEnv* jenv, jclass jthis, jstring jstrFilename)
{
    jobject javaWaveform = NULL;

	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveform.ReadWaveformFile(JNIStringFilename, AWG);
    javaWaveform = JNIWaveform;

    LEAVE_JNI(jenv);

    return javaWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    readCpFile
 * Signature: (Ljava/lang/String;)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_readCpFile(
    JNIEnv* jenv, jclass jthis, jstring jstrFilename)
{
    jobject javaWaveform = NULL;

	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveform.ReadWaveformFile(JNIStringFilename, CP);
    javaWaveform = JNIWaveform;

    LEAVE_JNI(jenv);

    return javaWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    readDataFile
 * Signature: (Ljava/lang/String;III)Lcom/credence/dsp/Waveform;
 */
JNIEXPORT jobject JNICALL
Java_com_credence_dsp_Waveform_readDataFile(
    JNIEnv* jenv, jclass jthis, jstring jstrFilename, jint jintInType, jint jintSoOften,
    jint jintFirst)
{
    jobject javaWaveform = NULL;

	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv);

    // NOTE: The CJNIString class has a char* conversion operator, and the
    // CJNIWaveform class has a jobject conversion operator, so the compiler
    // converts CJNIString to char* and CJNIWaveform to jobject, making for
    // more readable (but subtle) code.

    JNIWaveform.ReadWaveformFile(JNIStringFilename, RAW, jintInType, jintSoOften, jintFirst);
    javaWaveform = JNIWaveform;

    LEAVE_JNI(jenv);

    return javaWaveform;
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    writeAdifFile
 * Signature: (Lcom/credence/dsp/Waveform;Ljava/lang/String;Z)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_writeAdifFile(
    JNIEnv* jenv, jclass jthis, jobject javaWaveform, jstring jstrFilename,
    jboolean jboolAscii)
{
	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv, javaWaveform);

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveform.WriteWaveformToFile(JNIStringFilename, (JNI_TRUE == jboolAscii), ADIF);

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    writeAwavFile
 * Signature: (Lcom/credence/dsp/Waveform;Ljava/lang/String;Z)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_writeAwavFile(
    JNIEnv* jenv, jclass jthis, jobject javaWaveform, jstring jstrFilename,
    jboolean jboolAscii)
{
	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv, javaWaveform);

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveform.WriteWaveformToFile(JNIStringFilename, (JNI_TRUE == jboolAscii), AWAV);

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    writeAwgFile
 * Signature: (Lcom/credence/dsp/Waveform;Ljava/lang/String;IDDJJ)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_writeAwgFile(
    JNIEnv* jenv, jclass jthis, jobject javaWaveform, jstring jstrFilename,
    jint jintVersion, jdouble jdblMinVal, jdouble jdblMaxVal, jlong jlMinCode,
    jlong jlMaxCode)
{
	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv, javaWaveform);

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveform.WriteAWGWaveformToFile(JNIStringFilename, jintVersion, jdblMinVal,
                                       jdblMaxVal, jlMinCode, jlMaxCode);

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    writeSwavFile
 * Signature: (Lcom/credence/dsp/Waveform;Ljava/lang/String;ZIDDII)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_writeSwavFile(
    JNIEnv* jenv, jclass jthis, jobject javaWaveform, jstring jstrFilename,
    jboolean jboolParallelOutput, jint jintNumBits, jdouble jdblScale, jdouble jdblOffset,
    jint jintInterleaveBitOrder, jint jintEncodeType)
{
	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv, javaWaveform);

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveform.WriteSWAVWaveformToFile(JNIStringFilename, (JNI_TRUE == jboolParallelOutput),
                                        jintNumBits, jdblScale, jdblOffset,
                                        jintInterleaveBitOrder, jintEncodeType);	

	LEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_Waveform
 * Method:    writeSwavFile
 * Signature: (Lcom/credence/dsp/Waveform;Ljava/lang/String;ZIDDID)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_Waveform_writeStilFile(
    JNIEnv* jenv, jclass jthis, jobject javaWaveform, jstring jstrFilename,
    jboolean jboolParallelOutput, jint jintNumBits, jdouble jdblScale, jdouble jdblOffset,
    jint jintInterleaveBitOrder, jint jintEncodeType)
{
	ENTER_JNI(jenv);
	
    CJNIString      JNIStringFilename(jenv, jstrFilename);
    CJNIWaveform    JNIWaveform(jenv, javaWaveform);

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    JNIWaveform.WriteSTILWaveformToFile(JNIStringFilename, (JNI_TRUE == jboolParallelOutput),
                                        jintNumBits, jdblScale, jdblOffset,
                                        jintInterleaveBitOrder, jintEncodeType);

	LEAVE_JNI(jenv);
}

