#ifndef _JNICUBIC_H_45A5CBEC_C309_436A_A459_9EE5DCDD6282_INCLUDED_
#define _JNICUBIC_H_45A5CBEC_C309_436A_A459_9EE5DCDD6282_INCLUDED_

/*
 * This file contains the declaration of the JNI CUBIC class.
 */

#include "StdAfx.h"
//#include <tekspd.h>
#include <jni.h>
#include "globals.h"
#include "JNIException.h"

/*
 * The JNI CUBIC class.
 *
 * Description:
 *
 *  An instance of this class represents ....
 */

class CJNICubic
{
private:

    //
    // Instance member variables..
    //

    CUBIC*  m_pCubic;
    JNIEnv* m_pJNIEnv;
    jclass  m_jclsCubic;
    jmethodID   m_jmidSet;
    jobject m_javaCubic;
	int     m_quadCount;

    //
    // Instance methods.
    //

protected:

    //
    // Instance member variables..
    //

    //
    // Instance methods.
    //

public:

    //
    // Class member variables.
    //

    //
    // Class methods.
    //

    //
    // Instance member variables.
    //

    //
    // Instance methods.
    //

    // The default constructor.
    CJNICubic();
    // Other constructors
    CJNICubic(JNIEnv* jenv);
    CJNICubic(JNIEnv* jenv, CUBIC* pCubic, int quadCount);
    // Destructor
    ~CJNICubic(void);

    // Convert to a jobject reference.
    operator jobject();

    void    InitCubicObject(int quadCount);
    jobject GetJavaCubicObject(void);
    CUBIC*  GetDSPCubicPtr(void);
};

#endif // _JNICUBIC_H_45A5CBEC_C309_436A_A459_9EE5DCDD6282_INCLUDED_
