/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#ifndef _JNIEXCEPTION_H_8907EF27_E301_4d4f_833A_AF59DDD54E00_INCLUDED_
#define _JNIEXCEPTION_H_8907EF27_E301_4d4f_833A_AF59DDD54E00_INCLUDED_

/*
 * This file contains the declaration of the JNI exception class. This class
 * contains all of the exception handling methods and data for the DSP JNI
 * layer.
 */

#include "StdAfx.h"

#ifdef __cplusplus
extern "C" {
#endif

//#include <tekspd.h>

#ifdef __cplusplus
}
#endif

#include <jni.h>
#include "globals.h"

class CJNIException
{
private:
	JNIEnv* m_pJNIEnv;
    ERRORTYPE   m_DSPErrorType;
    unsigned    m_ErrorMsg;
    jthrowable  m_JavaException;

public:
    //
    // Class members.
    //

    //
    // Constructors/destructor
    //
    CJNIException(JNIEnv* jenv, jthrowable je);
    CJNIException(JNIEnv* jenv, ERRORTYPE error);
    CJNIException(JNIEnv* jenv, ERRORTYPE error, unsigned uMsg);
    ~CJNIException();

    //
    // Instance methods
    //
    void			CheckExceptions(void);

    //
    // Class methods
    //
    static void CheckJavaException(JNIEnv* jenv, jthrowable je);
    static void ThrowException(JNIEnv* jenv, unsigned int nError);
    static void ThrowException(JNIEnv* jenv, jstring jstrError);
};


#endif // _JNIEXCEPTION_H_8907EF27_E301_4d4f_833A_AF59DDD54E00_INCLUDED_
