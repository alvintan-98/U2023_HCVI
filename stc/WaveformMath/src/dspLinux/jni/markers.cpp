/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <malloc.h>
#include "com_credence_dsp_MarkerList.h"   // Java-to-JNI layer header file.
#include "JNIWaveform.h"
#include "JNIDSP.h"
#include "JNIString.h"

/*
 * Class:     com_credence_dsp_MarkerList
 * Method:    JNICreateMarkerList
 * Signature: (Ljava/lang/Object;)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_MarkerList_JNICreateMarkerList(
    JNIEnv* jenv, jclass jthis, jobject jobjJNIWaveform)
{
    REENTER_JNI(jenv);

    CJNIWaveform*   pJNIWaveform = reinterpret_cast<CJNIWaveform*>(jobjJNIWaveform);
    mk_list*    pMarkerList;

    ERRORTYPE   error = Mk_createMarkerList(&pMarkerList);

    CJNIDSP::CheckDSPError(jenv, error);

    pJNIWaveform->SetMarkerList(pMarkerList);

	RELEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_MarkerList
 * Method:    JNICreateMarker
 * Signature: (Ljava/lang/Object;Ljava/lang/String;Ljava/lang/String;DD)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_MarkerList_JNICreateMarker(
    JNIEnv* jenv, jclass jthis, jobject jobjJNIWaveform, jstring jstrLabel, jstring jstrType,
    jdouble x, jdouble y)
{
	REENTER_JNI(jenv);
	
    CJNIString  JNIStringLabel(jenv, jstrLabel);
    CJNIString  JNIStringType(jenv, jstrType);
    CJNIWaveform*   pJNIWaveform = reinterpret_cast<CJNIWaveform*>(jobjJNIWaveform);
	mk_list*    pMarkerList = pJNIWaveform->GetMarkerList();

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

    ERRORTYPE   error = Mk_addMarker(pMarkerList, x, y, JNIStringType, JNIStringLabel);

    CJNIDSP::CheckDSPError(jenv, error);

    RELEAVE_JNI(jenv);
}

/*
 * Class:     com_credence_dsp_MarkerList
 * Method:    JNIAddMarkerData
 * Signature: (Ljava/lang/Object;Ljava/lang/String;ILjava/lang/Object;)V
 */
JNIEXPORT void JNICALL
Java_com_credence_dsp_MarkerList_JNIAddMarkerData(
    JNIEnv* jenv, jclass jthis, jobject jobjJNIWaveform, jstring jstrLabel, jint jintType,
    jobject jobjData)
{
	REENTER_JNI(jenv);
	
    CJNIString  JNIStringLabel(jenv, jstrLabel);
    CJNIWaveform*   pJNIWaveform = reinterpret_cast<CJNIWaveform*>(jobjJNIWaveform);
    ERRORTYPE   error = NOERROR;
    jclass  cls = NULL;
    jfieldID    jfid = NULL;
    mk_list*    pMarkerList = pJNIWaveform->GetMarkerList();

    // NOTE: The CJNIString class has a char* conversion operator, so the
    // compiler converts CJNIString to char*, making for more readable (but
    // subtle) code.

	switch (static_cast<int>(jintType))
	{
	case MK_DBL_DATA:
		{
            if (!(cls = jenv->FindClass(DOUBLE_CLASS_NAME)) ||
                !(jfid = jenv->GetFieldID(cls, "value", DOUBLE_FIELD_DESCRIPTOR)))
            {
                throw(new CJNIException(jenv, jenv->ExceptionOccurred()));
            }

            double  dbl = jenv->GetDoubleField(jobjData, jfid);
            error = Mk_addDblData(pMarkerList, JNIStringLabel, dbl);

            jenv->DeleteLocalRef(cls);
		}
		break;
	case MK_INT_DATA:
        {
            if (!(cls = jenv->FindClass(INTEGER_CLASS_NAME)) ||
                !(jfid = jenv->GetFieldID(cls, "value", INT_FIELD_DESCRIPTOR)))
            {
                throw(new CJNIException(jenv, jenv->ExceptionOccurred()));
            }

            int n = jenv->GetIntField(jobjData, jfid);
            error = Mk_addIntData(pMarkerList, JNIStringLabel, n);

            jenv->DeleteLocalRef(cls);
        }
		break;
	case MK_TEXT_DATA:
        {
            CJNIString  JNIStringData(jenv, static_cast<jstring>(jobjData));
            error = Mk_addTextData(pMarkerList, JNIStringLabel, JNIStringData);
        }
		break;
	}

    CJNIDSP::CheckDSPError(jenv, error);

	RELEAVE_JNI(jenv);
}

