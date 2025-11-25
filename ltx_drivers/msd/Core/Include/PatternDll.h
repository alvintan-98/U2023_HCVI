#ifndef __PatternDLL_h__
#define __PatternDLL_h__


#define PatternDllFileVersion    "1, 0, 1, 8\0"
#define PatternDllProductVersion "1, 0, 1, 8\0"

#define PatternDllCompanyName    "StepTech Inc. - http://www.steptechinc.com\0"
#define PatternDllLegalCopyright "Copyright © 1999,2000 StepTech Inc.\0"

#ifdef DEBUG

#define PatternDllFileDescription  "Dynamic Digital Pattern Library - Debug\0"
#define PatternDllComments         "Debug Version\0"
#define PatternDllInternalName     "PatternD32\0"
#define PatternDllOriginalFilename "PatternD32.dll\0"
#define PatternDllProductName      "PatternD32\0"

#else

#define PatternDllFileDescription  "Dynamic Digital Pattern Library - Release\0"
#define PatternDllComments         "Release Version\0"
#define PatternDllInternalName     "Pattern32\0"
#define PatternDllOriginalFilename "Pattern32.dll\0"
#define PatternDllProductName      "Pattern32\0"

#endif

#ifdef WIN32
#if defined(Pattern_DLL) || defined(PatternDLL)
#define PatternExport __declspec( dllexport )
#else
#define PatternExport __declspec( dllimport )
#endif
#else
#define PatternExport /**/
#endif

#endif
