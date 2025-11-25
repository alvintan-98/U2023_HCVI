/*
 * @(#)jni_md.h	1.12 01/12/03
 *
 * Copyright 2002 Sun Microsystems, Inc. All rights reserved.
 * SUN PROPRIETARY/CONFIDENTIAL. Use is subject to license terms.
 */

#ifndef _JAVASOFT_JNI_MD_H_
#define _JAVASOFT_JNI_MD_H_

#ifdef _WIN32
	#define JNIEXPORT __declspec(dllexport)
	#define JNIIMPORT __declspec(dllimport)
	#define JNICALL __stdcall
#else
	#define JNIEXPORT 
	#define JNIIMPORT
	#define JNICALL
#endif

typedef long jint;

#ifdef _WIN32
	typedef __int64 jlong;
#elif _LP64 /* 64-bit Solaris */
  typedef long jlong;
#else
  typedef long long jlong;
#endif

typedef signed char jbyte;

#endif /* !_JAVASOFT_JNI_MD_H_ */
