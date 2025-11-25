// Copyright (c) 2000, Credence Systems Corporation, International Applications
//
//  Mirae MR5500.cpp :
//  Supports Kalos Device Interface Library
//
// MR5500.cpp : Defines the initialization routines for the DLL.
//

#include <cmos_curi_platform.h>

#ifdef KALOS_KPH_MODE
#include <kph.h>
#else
#include <kph2curi_helper.h>
#endif

#ifndef CURI_PLATFORM_USE_WINDOWS_H

#include <afxdllx.h>

static AFX_EXTENSION_MODULE MR5500DLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
    // Remove this if you use lpReserved
    UNREFERENCED_PARAMETER(lpReserved);

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        TRACE0("MR5500.DLL Initializing!\n");

        // Extension DLL one-time initialization
        if (!AfxInitExtensionModule(MR5500DLL, hInstance))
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

        new CDynLinkLibrary(MR5500DLL);

        kph_set_handle(hInstance);
    }
    else if (dwReason == DLL_PROCESS_DETACH)
    {
        TRACE0("MR5500.DLL Terminating!\n");
        // Terminate the library before destructors are called
        AfxTermExtensionModule(MR5500DLL);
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
			kph_set_handle(hDllInst);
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

