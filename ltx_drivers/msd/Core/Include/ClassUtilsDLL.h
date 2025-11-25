/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __ClassUtilDLL_h__
#define __ClassUtilDLL_h__


#define ClassUtilsDllFileVersion    "2, 0, 0, 3\0"
#define ClassUtilsDllProductVersion "2, 0, 0, 3\0"
#define ClassUtilsDllCompanyName    "Ed Dean edean@fetchsoft.com\0"
#define ClassUtilsDllLegalCopyright "Copyright © 1994-2000 Ed Dean edean@fetchsoft.com\0"

#ifdef DEBUG

#define ClassUtilsDllFileDescription "General Purpose Class Library - Debug\0"
#define ClassUtilsDllComments "Licensed to StepTech Inc. of Hopkington MA\0"
#define ClassUtilsDllInternalName "ClassUtilsD32\0"
#define ClassUtilsDllOriginalFilename "ClassUtilsD32.dll\0"
#define ClassUtilsDllProductName "- ClassUtilsD32\0"

#else

#define ClassUtilsDllFileDescription "General Purpose Class Library - Release\0"
#define ClassUtilsDllComments "Licensed to StepTech Inc. of Hopkington MA\0"
#define ClassUtilsDllInternalName "ClassUtils32\0"
#define ClassUtilsDllOriginalFilename "ClassUtils32.dll\0"
#define ClassUtilsDllProductName "- ClassUtils32\0"

#endif

#ifdef WIN32
#ifdef ClassUtils_DLL
#define ClassUtilsExport __declspec( dllexport )
#else
#define ClassUtilsExport __declspec( dllimport )
#endif
#else
#define ClassUtilsExport /**/
#endif

#endif
