/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIException.h"


/*-----------------------------------------------------------------------------
 * CJNIException::CJNIException(JNIEnv* jenv)
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block
 *
 * Description:
 *
 *  Construct a CJNIException object. This constructor is called only when
 *  there's a pending Java exception that needs to be converted to a
 *  DSPException object in the JVM. Just remember the reference to the Java
 *  exception and clear it. The DSPException for it will be thrown when this
 *  exception is caught.
 */

CJNIException::CJNIException(JNIEnv* jenv, jthrowable je) : m_pJNIEnv(jenv),
    m_DSPErrorType(NOERROR), m_ErrorMsg(0), m_JavaException(je)
{
    // Clear the Java exception so that subsequent JNI calls can be made.
    jenv->ExceptionClear();
}

/*-----------------------------------------------------------------------------
 * CJNIException::CJNIException(JNIEnv* jenv, ERRORTYPE error)
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block
 *  error - type of DSP error pending
 *
 * Description
 *
 *  Construct a CJNIException object. This constructor is called only when
 *  there is a pending DSP error that needs to be converted to a DSPException
 *  object and thrown in the JVM. The DSPException will be thrown when this
 *  exception is caught.
 */

CJNIException::CJNIException(JNIEnv* jenv, ERRORTYPE error) : m_pJNIEnv(jenv),
    m_DSPErrorType(error), m_JavaException(NULL)
{
    // Call the DSP library to get the error message number.
    m_ErrorMsg = get_error_status()->et_msg_number;
}

/*-----------------------------------------------------------------------------
 * CJNIException::CJNIException(JNIEnv* jenv, ERRORTYPE error, unsigned uMsg)
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block
 *  error - type of DSP error pending
 *  uMsg - DSP error message number
 *
 * Description
 *
 *  Construct a CJNIException object. This constructor is used only when a
 *  known DSP exception error number needs to be converted to a DSPException
 *  and thrown in the JVM. The DSPException will be thrown when this exception
 *  is caught.
 */
CJNIException::CJNIException(JNIEnv* jenv, ERRORTYPE error, unsigned uMsg) : m_pJNIEnv(jenv),
    m_DSPErrorType(error), m_ErrorMsg(uMsg), m_JavaException(NULL)
{
}

/*-----------------------------------------------------------------------------
 * CJNIException::~CJNIException(void)
 *
 * Description:
 *
 *  The JNIException object destructor. It doesn't do anything right now.
 */

CJNIException::~CJNIException(void)
{
}

/*-----------------------------------------------------------------------------
 * CJNIException::ThrowException(JNIEnv* jenv, unsigned int nError)
 *
 * Description:
 *
 *  Throw a DSPException object, constructing it with the given error code.
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block
 *  nError - the DSP error code to use in creating the DSPException to be
 *           thrown
 *
 * Return values:
 *
 *  There are no return values from this method.
 */

void
CJNIException::ThrowException(JNIEnv* jenv, unsigned int nError)
{
    jclass  jcls = jenv->FindClass(DSPEXCEPTION_CLASS_NAME);
    if (NULL != jcls)
    {
        jmethodID   midConstructor = jenv->GetMethodID(jcls, CONSTRUCTOR_METHOD,
                                                       "(I)V");
        if (NULL != midConstructor)
        {
            jobject jobjDSPException = jenv->NewObject(jcls, midConstructor,
                                                       nError);
            if (NULL != jobjDSPException)
            {
                jenv->Throw(static_cast<jthrowable>(jobjDSPException));
            }
        }
    }
}

/*-----------------------------------------------------------------------------
 * CJNIException::ThrowException(JNIEnv* jenv, jstring jstrError)
 *
 * Description:
 *
 *  Throw a DSPException object, constructing it with the given error string.
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block
 *  jstrError - reference to a Java String object containing the error message
 *              to use in creating the DSPException to be thrown
 *
 * Return values:
 *
 *  There are no return values from this method.
 */

void
CJNIException::ThrowException(JNIEnv* jenv, jstring jstrError)
{
    jclass  jcls = jenv->FindClass(DSPEXCEPTION_CLASS_NAME);
    if (NULL != jcls)
    {
        jmethodID   midConstructor = jenv->GetMethodID(jcls, CONSTRUCTOR_METHOD,
                                                       "(Ljava/lang/String)V");
        if (NULL != midConstructor)
        {
            jobject jobjDSPException = jenv->NewObject(jcls, midConstructor,
                                                       jstrError);
            if (NULL != jobjDSPException)
            {
                jenv->Throw(static_cast<jthrowable>(jobjDSPException));
            }
        }
    }
}

/*-----------------------------------------------------------------------------
 * CJNIException::CheckExceptions(JNIEnv* jenv)
 *
 * Description:
 *
 *  Check for pending exceptions. Check for DSP errors first, because they're
 *  more likely to occur, and they're cheaper to check for. If there is one,
 *  and it's of greater severity than a warning, turn it into a DSPException
 *  object and throw it back to the JVM. If there is already an exception
 *  pending in the JVM convert it to a DSPException.
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block
 *
 * Return values:
 *
 *  There are no return values from this method.
 */

void
CJNIException::CheckExceptions(void)
{
    // Check for a pending DSP error.
    if (NOERROR != m_DSPErrorType)
    {
        // Must already have the error number, so just use it.
        ThrowException(m_pJNIEnv, m_ErrorMsg);
    }
    else        // Otherwise, it's a Java exception.
    {
        CheckJavaException(m_pJNIEnv, m_JavaException);
    }
}


/*-----------------------------------------------------------------------------
 * CJNIException::CheckJavaException(JNIEnv* jenv, jthrowable je)
 *
 * Description:
 *
 *  Check for pending exceptions in the JVM. If there is one, convert it to a
 *  DSPException object and throw that instead, because the clients of this JNI
 *  layer only look for DSPExceptions.
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block
 *
 * Return values:
 *
 *  There are no return values from this method.
 */

void
CJNIException::CheckJavaException(JNIEnv* jenv, jthrowable je)
{
    jclass  jclsDSPException = jenv->FindClass(DSPEXCEPTION_CLASS_NAME);
    if (NULL != jclsDSPException)
    {
        jenv->ThrowNew(jclsDSPException,
                       "unhandled exception from DSP JNI layer (DSPIF)");
    }
    // NOTE: If FindClass failed, it's probably the deathknell for the JVM,
    // so just let the pending exception through and let the JVM handle it.
}

