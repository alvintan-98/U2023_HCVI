#include "StdAfx.h"
#include "dspif.h"

#ifdef WIN32	// We're on a windows platform

	HANDLE hDspJni = NULL;
	CRITICAL_SECTION csDspJni;

	BOOL APIENTRY DllMain( HANDLE hModule,
						   DWORD  ul_reason_for_call,
						   LPVOID lpReserved
						 )
	{
		switch (ul_reason_for_call) {

			case DLL_PROCESS_ATTACH: {

				// Don't need thread notifications...
				DisableThreadLibraryCalls((HMODULE) hModule);

				// Remember this module's handle in case we need it elsewhere...
				hDspJni = hModule;

				// Initialize a critical section to enforce DSP single-threading...
				InitializeCriticalSection(&csDspJni);

				break;
			}

			case DLL_PROCESS_DETACH: {

				// Delete the critical section initialized in the process attach...
				DeleteCriticalSection(&csDspJni);

				break;
			}
		}

		return TRUE;
	}

#else // We're on a Solaris platform

	pthread_mutex_t csDspJni = PTHREAD_MUTEX_INITIALIZER;

#endif	// Windows/Solaris switch