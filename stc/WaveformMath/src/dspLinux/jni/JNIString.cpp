/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIString.h"

/*-----------------------------------------------------------------------------
 * CJNIString::CJNIString()
 *
 * Description:
 *
 *  This is the default constructor. It's only job is to initialize member
 *  variables to a known state.
 */

CJNIString::CJNIString() : m_pJNIEnv(NULL), m_pString(NULL), m_jobjString(NULL)
{
}

/*-----------------------------------------------------------------------------
 * CJNIString::CJNIString(JNIEnv* jenv, jstring jstr)
 *
 * Description:
 *
 *  This is the "normal" constructor, that is, the one that will normally be
 *  used to construct a CJNIString object. It receives a pointer to the JNI
 *  environment block and a pointer to a Java string object. These are used to
 *  obtain a pointer to a native string that is stored in the object.
 */

CJNIString::CJNIString(JNIEnv* jenv, jstring jstr) : m_pJNIEnv(jenv),
    m_pString(NULL), m_jobjString(jstr)
{
    if (NULL == jstr)
    {
        return;
    }

    int len = jenv->GetStringLength(jstr);
    if (m_pString = new char[len + 1])
    {
        jenv->GetStringUTFRegion(jstr, 0, len, m_pString);
        if (jthrowable je = jenv->ExceptionOccurred())
        {
            throw(new CJNIException(jenv, je));
        }
    }
    else
    {
        throw(new CJNIException(jenv, FATAL, E_InsufficientMemory));
    }
}

/*-----------------------------------------------------------------------------
 * CJNIString::~CJNIString()
 *
 * Description:
 *
 *  The CJNIString destructor. It cleans up memory allocated to the object
 *  being destroyed. The only memory that it needs to clean up is the native
 *  string memory that was allocated in the constructor.
 */

CJNIString::~CJNIString()
{
    delete [] m_pString;
}

