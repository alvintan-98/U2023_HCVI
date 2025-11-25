// dll_class.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "resource.h"		// main symbols

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


class Cdll_classApp : public CWinApp
{
public:
	Cdll_classApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};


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

// Cdll_classApp

BEGIN_MESSAGE_MAP(Cdll_classApp, CWinApp)
END_MESSAGE_MAP()


// Cdll_classApp construction

Cdll_classApp::Cdll_classApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only Cdll_classApp object

Cdll_classApp theApp;


// Cdll_classApp initialization

BOOL Cdll_classApp::InitInstance()
{
	CWinApp::InitInstance();

	return TRUE;
}
