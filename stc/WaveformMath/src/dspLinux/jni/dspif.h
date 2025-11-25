#ifndef _DSPIF_H_406192B4_E9D9_4a72_8469_4DCDB1301F10_INCLUDED_
#define _DSPIF_H_406192B4_E9D9_4a72_8469_4DCDB1301F10_INCLUDED_

#ifdef WIN32 //	We're on a Windows platform

	// Handle to this JNI DLL's instance
	extern HANDLE hDspJni;

	// Critical section to enforce DSP single-threading...
	extern CRITICAL_SECTION csDspJni;
	#define	EnterDspCriticalSection()	EnterCriticalSection(&csDspJni);
	#define	LeaveDspCriticalSection()	LeaveCriticalSection(&csDspJni);	

#else	// We're on Solaris (Insert code to check for the pre-defined UNIX variable)

	#include <pthread.h>	//	We need this for the mutex locks

	extern pthread_mutex_t csDspJni;

	#define EnterDspCriticalSection()       pthread_mutex_lock( &csDspJni );
	#define LeaveDspCriticalSection()       pthread_mutex_unlock( &csDspJni );

#endif // Windows/Solaris switch

#endif // _DSPIF_H_406192B4_E9D9_4a72_8469_4DCDB1301F10_INCLUDED_
