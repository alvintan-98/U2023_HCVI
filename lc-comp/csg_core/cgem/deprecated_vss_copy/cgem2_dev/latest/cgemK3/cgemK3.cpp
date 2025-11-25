//-----------------------------------------------------------------------------
//
//  Workfile:       cgemK3.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemK3 application class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
/*
#ifdef DEBUG
#define new DEBUG_NEW
#endif
*/

BEGIN_MESSAGE_MAP(cgemK3App, CWinApp)
END_MESSAGE_MAP()

cgemK3App theApp;

cgemK3App::cgemK3App()
{
}

BOOL cgemK3App::InitInstance()
{
	//_CrtSetBreakAlloc(1603);
	//_crtBreakAlloc = 1600;

    //Assuring single instance app
    HANDLE hMutex = CreateMutex(NULL,TRUE,_T("cgemK3 Application Run")); 
    if(GetLastError() == ERROR_ALREADY_EXISTS) 
    {
        AfxMessageBox("Only one instance of cgemK3.exe allowed!", MB_ICONERROR);
        return FALSE; 
    }

	// InitCommonControls() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	InitCommonControls();

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("cgemK3"));

    m_haccel=LoadAccelerators(AfxGetInstanceHandle(), 
        MAKEINTRESOURCE(IDR_ACCELERATOR_MAIN));

	cgemK3Dlg dlg;
	m_pMainWnd = &dlg;
	dlg.DoModal();
	
	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

BOOL cgemK3App::ProcessMessageFilter(int code, LPMSG lpMsg) 
{
    if(m_haccel)
    {
        if (::TranslateAccelerator(m_pMainWnd->m_hWnd, m_haccel, lpMsg)) 
        {
            return(TRUE);
        }
    }
    return CWinApp::ProcessMessageFilter(code, lpMsg);
}