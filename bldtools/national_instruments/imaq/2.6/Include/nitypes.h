/*************************************************************************
 *
 *
 *      Copyright 1996 - 1998 National Instruments Corporation
 *
 *              Platform Independent Types Header File
 *
 *
 *    One of the following constants should be defined before compiling
 *    with this header file.  Define the constant that is appropriate
 *    for your environment.
 *
 *    _NIWIN   :  Win16 or Win32
 *    _NIMAC   :  MacOS
 *    _NIUNIX  :  Solaris or HP-UX.  One of the following constants
 *                should also be defined: _NISUNOS4, _NISUNOS5, _NIHPUX
 *
 *
 *************************************************************************/


#ifndef __NITYPES_HEADER__
#define __NITYPES_HEADER__


#if defined(__cplusplus) || defined(__cplusplus__)
   extern "C" {
#endif

/*
 *    If the user didn't define _NIWIN then define it for them if the
 *    WIN32 constant is defined.
 */
#if !defined(_NIWIN)
   #if defined(WIN32)
      #define _NIWIN
   #endif
#endif


/* === Data Sizes -- machine specific ================================= */

typedef unsigned long   uInt32;
typedef unsigned short  uInt16;
typedef unsigned char   uInt8;
typedef unsigned char   uchar;

typedef long            Int32;
typedef short           Int16;
typedef char            Int8;

#if !defined (_NIMAC)
typedef char            Boolean;
#endif
typedef char*           Ptr;

#ifndef TRUE
   #define  TRUE  1
#endif

#ifndef FALSE
   #define  FALSE 0
#endif


#if defined _NIWIN                              /** START: Win16 or Win32 **/

#if (defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__))

#ifdef _MSC_VER
   #if _MSC_VER >= 1000
      #pragma once
   #endif // _MSC_VER >= 1000
#endif

typedef uInt32          GUIHNDL;

#define NI_CALLBACK     __stdcall
#define NI_FUNC         __stdcall
#define NI_FUNCC        __cdecl
#define NI_FUNCEXP      __stdcall
#define NI_FAR

#define NI_MAX_PATHNAME_LEN  260    /* includes nul byte */
#define NI_MAX_DRIVENAME_LEN   3    /* includes nul byte */
#define NI_MAX_DIRNAME_LEN   256    /* includes nul byte */
#define NI_MAX_FILENAME_LEN  256    /* includes nul byte */

#else                                           /** Win16 **/

typedef uInt16          GUIHNDL;

#define NI_CALLBACK     _far _pascal
#define NI_FUNC         _far _pascal
#define NI_FUNCC        _far _cdecl
#define NI_FUNCEXP      _far _pascal _export
#define NI_FAR          _far

#define NI_MAX_PATHNAME_LEN   80    /* includes nul byte */
#define NI_MAX_DRIVENAME_LEN   3    /* includes nul byte */
#define NI_MAX_DIRNAME_LEN    66    /* includes nul byte */
#define NI_MAX_FILENAME_LEN   13    /* includes nul byte */

#endif

#elif defined _NIUNIX                           /** START: Solaris or HP-UX **/

typedef uInt32          GUIHNDL;

#if defined (_NISUNOS4) || defined(_NISUNOS5)   /** Solaris 1 and Solaris 2 **/

#define NI_CALLBACK
#define NI_FUNC
#define NI_FUNCC
#define NI_FUNCEXP
#define NI_FAR

#elif defined _NIHPUX                           /** HP-UX **/

#define NI_CALLBACK
#define NI_FUNC
#define NI_FUNCC
#define NI_FUNCEXP
#define NI_FAR

#endif

#define NI_MAX_PATHNAME_LEN  256    /* recommended buffer size for paths */
#define NI_MAX_DRIVENAME_LEN   1    /* includes nul byte */
#define NI_MAX_DIRNAME_LEN   256    /* includes nul byte */
#define NI_MAX_FILENAME_LEN  256    /* recommended buffer size for file names */

#elif defined _NIMAC                            /** START: Macintosh **/

typedef uInt32          GUIHNDL;

#define NI_CALLBACK
#define NI_FUNC
#define NI_FUNCC
#define NI_FUNCEXP
#define NI_FAR

#define NI_MAX_PATHNAME_LEN  256    /* includes nul byte */
#define NI_MAX_DRIVENAME_LEN   1    /* includes nul byte */
#define NI_MAX_DIRNAME_LEN   256    /* includes nul byte */
#define NI_MAX_FILENAME_LEN  256    /* includes nul byte */

#else                                           /** END: Macintosh **/

#error No platform defined. See NITYPES.h

#endif

#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif

#endif /* NITYPES_HEADER */


