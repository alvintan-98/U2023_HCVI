//-----------------------------------------------------------------------------
//
//  Workfile:       cgemkalos.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           15/8/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Defines the class behaviors for the application.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           15/8/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdafx.h"

#include "cgemkalos.h"
#include "cgemkalosDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cgemkalosApp

BEGIN_MESSAGE_MAP(cgemkalosApp, CWinApp)
	//{{AFX_MSG_MAP(cgemkalosApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	//ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cgemkalosApp construction

cgemkalosApp::cgemkalosApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only cgemkalosApp object

cgemkalosApp theApp;

/////////////////////////////////////////////////////////////////////////////
// cgemkalosApp initialization

BOOL cgemkalosApp::InitInstance()
{

    //Assuring single instance app
	HANDLE hMutex = CreateMutex(NULL,TRUE,_T("CGEM Application Run")); 
	if(GetLastError() == ERROR_ALREADY_EXISTS) 
	{
		AfxMessageBox("Only one instance of cgemkalos.exe allowed!");
		return FALSE; 
	}

	// Initialize OLE libraries
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}

	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Parse the command line to see if launched as OLE server
	if (RunEmbedded() || RunAutomated())
	{
		// Register all OLE server (factories) as running.  This enables the
		//  OLE libraries to create objects from other applications.
		COleTemplateServer::RegisterAll();
	}
	else
	{
		// When a server application is launched stand-alone, it is a good idea
		//  to update the system registry in case it has been damaged.
		COleObjectFactory::UpdateRegistryAll();
	}

    m_haccel=LoadAccelerators(AfxGetInstanceHandle(), 
        MAKEINTRESOURCE(IDR_ACCELERATOR_MAIN));

	cgemkalosDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

    CloseHandle(hMutex);


	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

BOOL cgemkalosApp::ProcessMessageFilter(int code, LPMSG lpMsg) 
{
	if(m_haccel)
    {
        if (::TranslateAccelerator(m_pMainWnd->m_hWnd, m_haccel, lpMsg)) 
            return(TRUE);
    }
	
	return CWinApp::ProcessMessageFilter(code, lpMsg);
}
