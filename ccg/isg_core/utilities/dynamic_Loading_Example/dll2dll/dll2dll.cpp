// dll2dll.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// START OF CHANGES TO WIZARD CREATED CODE /////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////


#include "../common/shared_include.h" // both projects will use this file.


// Function declarations:

int my_local_dll_init_func(void);

char * check_func (char *pass_parameter);


typedef int    (*FIND_INT_FUNC)  (int);
typedef char * (*FIND_CHAR_FUNC) (void);

///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// END OF CHANGES TO WIZARD CREATED CODE ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////


static AFX_EXTENSION_MODULE Dll2dllDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("DLL2DLL.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(Dll2dllDLL, hInstance))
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

		new CDynLinkLibrary(Dll2dllDLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("DLL2DLL.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(Dll2dllDLL);
	}
	return 1;   // ok
}


int my_local_dll_init_func(void)
{
	// Look for a function in the calling dll without knowing it's instance
	// at the start.

    HMODULE hm = NULL;
#if 0
    SYSTEM_INFO sysInfo;   // address of system information 
 	GetSystemInfo(&sysInfo);
#endif

#if 0
	BOOL ret = GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, "exeLdll.dll", &hm);
#else
	hm = GetModuleHandle("exeLdll.dll");
#endif

	// Finding a function with the hm
	NO_PARAM_FUNC npf = (NO_PARAM_FUNC) GetProcAddress(hm, "find_me_int");
// Quick cheat within debugger, do not use in real code.
//	NO_PARAM_FUNC npf = (NO_PARAM_FUNC) GetProcAddress((struct HINSTANCE__ *)0x10000000, "find_me_int");

	if(npf) npf();

	return TRUE;
}

char * check_func (char *pass_parameter)
{
	return pass_parameter;
}