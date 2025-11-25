// Copyright (c) 2006, Credence Systems Corporation
//
//   aesco_ttl_winDLL.cpp :
//

//#if (defined(WIN32) || defined(_WINDOWS))

#include "stdafx.h"
#include <afxdllx.h>

#ifdef KALOS_KPH_MODE
#include <kph.h>
#else
#include <kph2curi_helper.h>
#endif

static AFX_EXTENSION_MODULE AESCO_TTLDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
    // Remove this if you use lpReserved
    UNREFERENCED_PARAMETER(lpReserved);

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        TRACE0("AESCO_TTL.DLL Initializing!\n");

        // Extension DLL one-time initialization
        if (!AfxInitExtensionModule(AESCO_TTLDLL, hInstance))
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

        new CDynLinkLibrary(AESCO_TTLDLL);

        kph_set_handle(hInstance);

    }
    else if (dwReason == DLL_PROCESS_DETACH)
    {
        TRACE0("AESCO_TTL.DLL Terminating!\n");
        // Terminate the library before destructors are called
        AfxTermExtensionModule(AESCO_TTLDLL);
    }
    return 1;   // ok
}

//#endif
