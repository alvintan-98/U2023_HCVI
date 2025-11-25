#ifndef _JNISTRING_H_5F00428B_24A3_4AE4_BAA4_DD95DA5BABAF_INCLUDED_
#define _JNISTRING_H_5F00428B_24A3_4AE4_BAA4_DD95DA5BABAF_INCLUDED_

#include "StdAfx.h"
#include <assert.h>
//#include <tekspd.h>
#include <jni.h>
#include "globals.h"
#include "JNIException.h"

/*
 * The JNI string class.
 *
 *
 * Description:
 *
 *  An instance of this class represents an intermediary object between a Java
 *  string object and a JNI native string that can be used by the DSP utility
 *  library. On construction, a JNI native string will be created to hold
 *  the text from the Java string object associated with it. On destruction,
 *  the JNI native string will be released.
 */

class CJNIString
{
private:
    JNIEnv* m_pJNIEnv;          // Pointer to the JNI environment block.
    char*   m_pString;          // Pointer to the JNI native string.
    jobject m_jobjString;       // Reference to the Java string object.

protected:

public:
    CJNIString();
    CJNIString(JNIEnv* jenv, jstring jstr);
    ~CJNIString();

    // Convert to a char*
    operator char*() { return m_pString; }
};

#endif // _JNISTRING_H_5F00428B_24A3_4AE4_BAA4_DD95DA5BABAF_INCLUDED_
