// Copyright (c) 2005, Credence Systems Corporation, Integration Software Group Applications
// 
//  Simulator.cpp : Simulator for CURI interface

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdllx.h>

#ifdef KALOS_KPH_MODE
#include <kph.h>
#else
#include <kph2curi_helper.h>
#endif

static AFX_EXTENSION_MODULE SIMULATOR_DLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("SIMULATOR.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(SIMULATOR_DLL, hInstance))
			return 0;

		// Insert this DLL into the resource chain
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

		new CDynLinkLibrary(SIMULATOR_DLL);

		kph_set_handle(hInstance);

	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("SIMULATOR.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(SIMULATOR_DLL);
	}
	return 1;   // ok
}

//#endif
