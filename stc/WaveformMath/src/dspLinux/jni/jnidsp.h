/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#ifndef _JNIDSP_H_77354A6F_2A7A_4C3A_BE4E_AF9ABF286C3C_INCLUDED_
#define _JNIDSP_H_77354A6F_2A7A_4C3A_BE4E_AF9ABF286C3C_INCLUDED_

// This file contains the declaration of the JNI DSP class. It's mainly a
// utility class for miscellaneous DSP operations that don't require a
// waveform object (as defined in JNIWaveform.h), but still need to access
// the DSP utility library.

#include "StdAfx.h"
//#include <tekspd.h>
#include <jni.h>
#include "globals.h"

/*
 * The JNI DSP class.
 *
 * Description:
 *
 *  An instance of this class represents a wrapper on the DSP utility library
 *  for functions that don't require a waveform but do require access to the
 *  DSP utility library. These are mostly just miscellaneous utility functions.
 *  Note that error information for the last error obtained from the DSP
 *  utility library is stored in this class for later reference by a Java
 *  client. This maintains consistency with the Java classes that are defined
 *  for use by Java clients.
 */

class CJNIDSP
{
private:
    //
    // Class member variables.
    //

    static const char LO_M;
    static const char LO_N;
    static const char HI_M;
    static const char HI_N;

    //
    // Instance member variables.
    //

    JNIEnv* m_pJNIEnv;

protected:

public:
    //
    // Class member variables.
    //

    static ERRORTYPE_t  m_DSPErrorStatus;

    static const __int32    INT_ARRAY;
    static const __int32    DOUBLE_ARRAY;

    //
    // Class methods.
    //

    static void CheckDSPError(JNIEnv* jenv, ERRORTYPE error);
    static void ClearDSPError(void);
    static jarray   CreateJavaArray(JNIEnv* jenv, __int32 nType, void* pna, __int32 size);
    static __int32  GetLastError(void);

    // Constructors and destructor.
    CJNIDSP() { }
    CJNIDSP(JNIEnv* jenv);
    ~CJNIDSP() { }

    //
    // Instance methods
    //

    void    CheckDSPError(ERRORTYPE error);
    __int32*    MeanRelativePrime(__int32 nM, __int32 nN, __int32 nCount, char cMnCalc, __int32* pnaResults);
};


#endif  // _JNIDSP_H_77354A6F_2A7A_4C3A_BE4E_AF9ABF286C3C_INCLUDED_

