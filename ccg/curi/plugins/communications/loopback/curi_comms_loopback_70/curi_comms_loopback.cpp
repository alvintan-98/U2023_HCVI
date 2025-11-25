// curi_comms_loopback.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "curi_comms_loopback.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//
//	Note!
//
//		If this DLL is dynamically linked against the MFC
//		DLLs, any functions exported from this DLL which
//		call into MFC must have the AFX_MANAGE_STATE macro
//		added at the very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//		}
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//

// Ccuri_comms_loopbackApp

BEGIN_MESSAGE_MAP(Ccuri_comms_loopbackApp, CWinApp)
END_MESSAGE_MAP()


// Ccuri_comms_loopbackApp construction

Ccuri_comms_loopbackApp::Ccuri_comms_loopbackApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only Ccuri_comms_loopbackApp object

Ccuri_comms_loopbackApp theApp;


// Ccuri_comms_loopbackApp initialization

BOOL Ccuri_comms_loopbackApp::InitInstance()
{
	CWinApp::InitInstance();

	return TRUE;
}
