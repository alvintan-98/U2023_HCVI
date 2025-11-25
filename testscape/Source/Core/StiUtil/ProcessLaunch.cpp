// ========================================================================= 
// Launch a separate process.
//
// Fully qualified string to process.
// The wait parameter will optionally hang this thread until the process terminates.
// Optional command line for process to start.
// ========================================================================= 

#include "stdafx.h"
#include "StiException.h"
#include "ProcessLaunch.h"
#include "CAccount.h"
#include "AccountRegistry.h"

static struct _STARTUPINFOA pstartup = 
{                                   // CreateProcess startup info.
    sizeof (_STARTUPINFOA),         // cb
    NULL,                           // lpReserved
    NULL,                           // lpDesktop
    NULL,                           // lpTitle
    0,                              // dwX
    0,                              // dwY
    0,                              // dwXSize
    0,                              // dwYSize
    0,                              // dwXCountChars
    0,                              // dwYCountChars
    0,                              // dwFillAttribute
    STARTF_USESHOWWINDOW,           // dwFlags
    SW_SHOWNORMAL,                  // wShowWindow
    0,                              // cbReserved2
    NULL,                           // lpReserved2
};

void VerifySystemFile (const CString& fileName) 
{
// ========================================================================= 
// Find the file with the given name.  Look first in the given path, then the
// current directory.
// ========================================================================= 
    if (GetFileAttributes (fileName) == 0xFFFFFFFF)
    {
        CString errorMessage;
        errorMessage.Format ("File %s does not exist.", fileName);
        throw StiException (errorMessage);
    }
}

DWORD LaunchStandardProcess (const CString& processExe,
                             BOOL  wait,
                             const CString& commandLineParameters)
{
// ========================================================================= 
// Fully qualified string to process.
// The wait parameter will optionally hang this thread until the process terminates.
// Optional command line for process to start.
// ========================================================================= 
    struct _PROCESS_INFORMATION processInfo;
    char commandLine [MAX_PATH];
    DWORD processExitCode = 0;

    CString comtradeName = commandLineParameters;
    strncpy (commandLine, comtradeName, MAX_PATH);  // Not const parameter.

    if (! CreateProcess (processExe, commandLine, NULL, NULL, FALSE,
    					 0, NULL, NULL, &pstartup, &processInfo))
    {
        int errorCode = GetLastError ();
        CString errorMessage;
        errorMessage.Format ("Error creating child process '%s', error code = %d.", processExe, errorCode);
        throw StiException (errorMessage);
    }
    if (wait)
    {
        WaitForSingleObject (processInfo.hProcess, INFINITE);
        GetExitCodeProcess  (processInfo.hProcess, &processExitCode);
    }
    if (! CloseHandle (processInfo.hThread))        // Release thread object.
    {
        int errorCode = GetLastError ();
        CString errorMessage;
        errorMessage.Format ("Error closing child process's main thread handle, error code = %d.", errorCode);
        throw StiException (errorMessage);
    }
    if (! CloseHandle (processInfo.hProcess))       // Release process object.
    {
        int errorCode = GetLastError ();
        CString errorMessage;
        errorMessage.Format ("Error closing child process handle, error code = %d.", errorCode);
        throw StiException (errorMessage);
    }
    return processExitCode;
}


DWORD LaunchSecureProcess (const CString& processExe,
                           BOOL  wait,
                           const CString& commandLineParameters)
{
// ========================================================================= 
// Fully qualified string to process.
// The wait parameter will optionally hang this thread until the process terminates.
// Optional command line for process to start.
// ========================================================================= 
#if _MSC_VER >= 1300
	static struct _STARTUPINFOW pstartupw = 
	{                                   // CreateProcess startup info.
		sizeof (_STARTUPINFOW),         // cb
		NULL,                           // lpReserved
		NULL,                           // lpDesktop
		NULL,                           // lpTitle
		0,                              // dwX
		0,                              // dwY
		0,                              // dwXSize
		0,                              // dwYSize
		0,                              // dwXCountChars
		0,                              // dwYCountChars
		0,                              // dwFillAttribute
		STARTF_USESHOWWINDOW,           // dwFlags
		SW_SHOWNORMAL,                  // wShowWindow
		0,                              // cbReserved2
		NULL,                           // lpReserved2
	};

	struct _PROCESS_INFORMATION processInfo;
    DWORD processExitCode = 0;

	StiAccount secure;

	StiAccountsRegistry AccReg;

	AccReg.SetupFromRegistry ();

	if (!secure.LoadAccounts (AccReg.GetAccountsFileName (), AccReg.GetLocalAccountsKey ()))
	{
		// We don't have account file???
		// Well, if we are here this means that this is ok.
#endif		
		return LaunchStandardProcess (processExe, wait, commandLineParameters);
#if _MSC_VER >= 1300
	}
	else
	{
		USES_CONVERSION;
		LPCWSTR sname = A2W(secure.SProcessName ());
		LPCWSTR spass = A2W(secure.SProcessPass ());
		LPCWSTR sproc = A2W(processExe);

		if ( sname == NULL || spass == NULL )
		{
			// No secure account was specified. Proceed as normal.	
			return LaunchStandardProcess (processExe, wait, commandLineParameters);
		}

		// Proceed with secure run...

		LPWSTR scomm = A2W(commandLineParameters);

		if (! CreateProcessWithLogonW (sname, NULL, spass, LOGON_NETCREDENTIALS_ONLY,
									   sproc, scomm,
    								   0, NULL, NULL, &pstartupw, &processInfo))
		{
			int errorCode = GetLastError ();
			CString errorMessage;
			errorMessage.Format ("Error creating child process '%s', error code = %d.", processExe, errorCode);
			throw StiException (errorMessage);
		}
		if (wait)
		{
			WaitForSingleObject (processInfo.hProcess, INFINITE);
			GetExitCodeProcess  (processInfo.hProcess, &processExitCode);
		}
		if (! CloseHandle (processInfo.hThread))        // Release thread object.
		{
			int errorCode = GetLastError ();
			CString errorMessage;
			errorMessage.Format ("Error closing child process's main thread handle, error code = %d.", errorCode);
			throw StiException (errorMessage);
		}
		if (! CloseHandle (processInfo.hProcess))       // Release process object.
		{
			int errorCode = GetLastError ();
			CString errorMessage;
			errorMessage.Format ("Error closing child process handle, error code = %d.", errorCode);
			throw StiException (errorMessage);
		}
		return processExitCode;
	}
#endif
}
