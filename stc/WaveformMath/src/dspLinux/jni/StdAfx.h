// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__67499919_5209_4C5F_9617_04734948ABA3__INCLUDED_)
#define AFX_STDAFX_H__67499919_5209_4C5F_9617_04734948ABA3__INCLUDED_

#ifdef WIN32 // Running Win32

	#if _MSC_VER > 1000
	#pragma once
	#endif // _MSC_VER > 1000


	// Insert your headers here
	#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers

	#include <windows.h>
	#include <tekspd.h>

#else // Solaris

	//	Include the required header files for Solaris
	#include <pthread.h>
	#include <memory.h>

	//	Make sure we have the correct types defined (they aren't by default)
	#define BYTE unsigned char
	#define __int32 int
	#define __int64 long

	extern "C" {	
		#include "tekspd.h"
	}
#endif

// TODO: reference additional headers your program requires here

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__67499919_5209_4C5F_9617_04734948ABA3__INCLUDED_)
