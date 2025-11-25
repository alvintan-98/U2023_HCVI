// exeLdll.cpp : Defines the initialization routines for the DLL.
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

// If the dll from this program is found in the path that dyLoadExeDlg.exe
// uses, it will be automatically run.
// To see this in action:
// Run the exe from its own location and it will count down with the local
// functions.
// Then either copy the dll from this build into the exe dir and rerun
// or do the following debug steps to see it use this dll.
//
// In the "Project->Settings...->Debug" tab set the executable to
// the location of the exe program.
// In the working directory tab set it to "Debug" and run the debug version
// of the program.
// See it count up :)


#include "../common/shared_include.h" // both projects will use this file.


// Function declarations:

int local_init_func(void);
return_int local_count_func(void);

char * whatever_name_func (char *pass_parameter);

char *find_me_char(char *pass_parameter);
int find_me_int(int pass_parameter);

///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// END OF CHANGES TO WIZARD CREATED CODE ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////


static AFX_EXTENSION_MODULE ExeLdllDLL = { NULL, NULL };

HINSTANCE saveHI = NULL;

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("EXELDLL.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(ExeLdllDLL, hInstance))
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

		new CDynLinkLibrary(ExeLdllDLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("EXELDLL.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(ExeLdllDLL);
		saveHI = NULL;
	}
	return 1;   // ok
}


///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// START OF CHANGES TO WIZARD CREATED CODE /////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

// This function name is fixed by the exe, it will look for this when
// plugging in the module.

// This function MUST be declared in the "def" file as it will be found
// via GetProcAddress.

int local_init_func(void)
{

	// This function "a_simple_register_func" is declared in the lib file.
	// Compiling exe functions or dll's will both produce the lib file needed
	// Add the lib to the "Project->Settings...->Link" Tab under "Category: Input"
	// Remember there is one directory for debug builds and another for Release builds.


	if (!a_simple_register_func(whatever_name_func)) return FALSE; // lets give some status...


	return TRUE;

}

// This function name is fixed by the exe, it will look for this when
// plugging in the module.

// This function MUST be declared in the "def" file as it will be found
// via GetProcAddress.

// It is better to tell this the linkage, but not absolutly required as the last function showed.

return_int local_count_func(void) 
{
	static int cnt = 0;

	cnt++; // This one counts up.

	return cnt;
}

// This function name can be anything as it is registered to the module via
// a reg function in init.

// This function does not need to be declared in the def file as it is passed
// via a register function.


char * whatever_name_func (char *pass_parameter)
{
	// Ignore the pass parameter, it is only for an example anyway.

	return "Going Up";
}

char *find_me_char(char *pass_parameter)
{
	return "YOU FOUND ME";
}

int find_me_int(int pass_parameter)
{
	return pass_parameter +1;
}


char *local_load_dll_func(char *str)
{
	HINSTANCE loadedDLL = NULL;

	if ((loadedDLL = LoadLibrary(str)) != NULL) {

		NO_PARAM_FUNC npf = (NO_PARAM_FUNC) GetProcAddress(loadedDLL, "my_local_dll_init_func");

		if (npf) npf(); // Call it.

		// Now release it, we are done with this experiment.

		FreeLibrary(loadedDLL);
	}

	return "";
}

///////////////////////////////////////////////////////////////////////////
///// AGILLIGA ////////////////////////////////////////////////////////////
///// END OF CHANGES TO WIZARD CREATED CODE ///////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

