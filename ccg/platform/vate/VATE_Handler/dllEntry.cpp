#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>


#ifdef _DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "asl2curiSetup.h"








// **********************************************************************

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
			if (ok) ok = startupAsl2Curi(isThread, hDllInst);
			break;

		case DLL_THREAD_ATTACH:
			if (ok) ok = startupAsl2Curi(isThread, hDllInst);
			break;
		case DLL_PROCESS_DETACH:
			isThread = false;
			shutdownAsl2Curi(isThread, hDllInst);
			break;

		case DLL_THREAD_DETACH:
			shutdownAsl2Curi(isThread, hDllInst);
			break;

		default:
			break;
    }
	return (ok ? TRUE : FALSE);
}
