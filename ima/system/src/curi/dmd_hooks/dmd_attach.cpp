#include "dmd_production_hooks.h"
#include <iostream>

#define UH_NAME "Diamond User Hooks"
#define UH_VERSION_STRING "1.0"
#define UH_VERSION_NUMBER 1

ISG_REGISTER_USER_HOOKS register_user_hooks(isg::platform_interface::CUserInterface& cCtrl, std::string& errStr, long& errCode)
{
	CUserModifiedHooks *theseHooks = new CUserModifiedHooks(cCtrl, errStr, errCode, UH_NAME, UH_VERSION_STRING, UH_VERSION_NUMBER);

	return theseHooks;
}

ISG_DEREGISTER_USER_HOOKS deregister_user_hooks(isg::platform_interface::CUserHooks *theseHooks)
{
    if (NULL == theseHooks) return false;
    delete (CUserModifiedHooks *) theseHooks;
    return true;
}


// The following is only to allow code development on the windows platform.
//

#if (defined(WIN32) || defined(_WINDOWS))

#ifndef CURI_PLATFORM_USE_WINDOWS_H

#include <afxdllx.h>

static AFX_EXTENSION_MODULE DMD_PRODUCTION_HOOKS_DLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("DMD_PRODUCTION_HOOKS.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(DMD_PRODUCTION_HOOKS_DLL, hInstance))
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

		new CDynLinkLibrary(DMD_PRODUCTION_HOOKS_DLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("DMD_PRODUCTION_HOOKS.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(DMD_PRODUCTION_HOOKS_DLL);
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

#endif
