// Copyright (c) 2013, LTX-Credence Corporation
// 		Converted to template
// Copyright (c) 2009, LTX-Credence Corporation
// Copyright (c) 2001, 2005, Credence Systems Corporation, International Applications
// 
//   eg4090_winDLL.cpp :
// 

#include <cmos_curi_platform.h>

#ifndef CURI_PLATFORM_USE_WINDOWS_H

#include <afxdllx.h>
static AFX_EXTENSION_MODULE EG4090DLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("eg4090.dll Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(EG4090DLL, hInstance))
			return 0;

		// Insert eg4090.dll into the resource chain
		// NOTE: If this Extension DLL is being implicitly linked to by
		//  an MFC Regular DLL (such as an ActiveX Control)
		//  instead of an MFC application, then you will want to
		//  remove this line from DllMain and put it in a separate
		//  function exported from this Extension DLL.  The Regular DLL
		//  that uses this Extension DLL should then explicitly call that
		//  function to initialize this Extension DLL.  Otherwise,
		//  the CDynLinkLibrary object will not be attached to the
		//  Regular DLL's resource chain, and serious problems will
		//  result.

		new CDynLinkLibrary(EG4090DLL);

	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("eg4090.dll Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(EG4090DLL);
	}
	return 1;   // ok
}

#else

BOOL WINAPI DllMain( HINSTANCE hDllInst, 
                       DWORD ul_reason_for_call, 
                       LPVOID lpReserved )
{
	bool ok = true;
	bool isThread = true;

    switch( ul_reason_for_call ) 
	{
		case DLL_PROCESS_ATTACH:
			isThread = false;
			break;

		case DLL_THREAD_ATTACH:
			break;
		case DLL_PROCESS_DETACH:
			isThread = false;
			break;

		case DLL_THREAD_DETACH:
			break;

		default:
			break;
    }
	return (ok ? TRUE : FALSE);
}


#endif

//#endif
