
#pragma once
//#ifdef _CONSOLE
#include <crtdbg.h>
#include <stdio.h>

#ifdef TEST_EXE
#define INC_REQDEF_PROCEED
#endif

#ifdef HANDLER_MGR_EXE
#define INC_REQDEF_PROCEED
#endif

#ifdef _DLL
#define INC_REQDEF_PROCEED
#endif 

#ifdef INC_REQDEF_PROCEED
#undef INC_REQDEF_PROCEED

#ifndef INC_REQDEF
#define INC_REQDEF

/////////////////////////////////////////
// Required definitions
//
#ifndef BOOL
	typedef int BOOL;
#endif

#ifndef WORD
	typedef unsigned short WORD;
#endif

#ifndef DWORD
	typedef unsigned long DWORD;
#endif

#ifndef BYTE
	typedef unsigned char BYTE;
#endif

#ifndef UINT
	typedef unsigned int UINT;
#endif

#ifndef TRUE
	#define TRUE  1
#endif

#ifndef FALSE
	#define FALSE 0
#endif

//#ifndef CARM
	inline void CARM_ (void) { return; }
//#endif

#ifdef DEVELOP_DLL
#define DEVELOP_API		__declspec(dllexport)
#define DEVELOP_DATA	extern __declspec(dllexport)
#define DEVELOP_CLASS	__declspec(dllexport)
#else
#define DEVELOP_API		__declspec(dllimport)
#define DEVELOP_DATA	extern __declspec(dllimport)
#define DEVELOP_CLASS	__declspec(dllimport)
#endif

#ifdef UTILITIES_DLL
#define UTILITIES_API		__declspec(dllexport)
#define UTILITIES_DATA	extern __declspec(dllexport)
#define UTILITIES_CLASS	__declspec(dllexport)
#else
#define UTILITIES_API		__declspec(dllimport)
#define UTILITIES_DATA	extern __declspec(dllimport)
#define UTILITIES_CLASS	__declspec(dllimport)
#endif

UTILITIES_API void TrimLogFile(const char *filename,FILE *stream);
UTILITIES_API BOOL AppendHWControlErrorLogFile (const char *file, long line);

#ifndef ASSERT

// FREmn 8798 - Kle
#define ASSERT(x)\
{\
	if ((x) == 0)\
	{\
		int line = (long) __LINE__;\
		const char* fileName = (const char*) __FILE__;\
		printf ("ASSERT failed in file \"%s\" at line \"%d\".\n", fileName, line); \
	}\
}
#endif
// End

#ifndef min
	#define min(a, b)  (((a) < (b)) ? (a) : (b)) 
#endif

#ifndef max
	#define max(a, b)  (((a) > (b)) ? (a) : (b)) 
#endif
 
////////////////////////////////

#endif
#endif