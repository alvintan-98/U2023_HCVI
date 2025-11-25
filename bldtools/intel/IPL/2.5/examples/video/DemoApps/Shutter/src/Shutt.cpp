/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

// Shutt.cpp : Defines the class behaviors for the application.

#include "stdafx.h"
#include "Shutt.h"
#include "ShuttDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CShuttApp

BEGIN_MESSAGE_MAP(CShuttApp, CWinApp)
        //{{AFX_MSG_MAP(CShuttApp)
        //}}AFX_MSG
        ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CShuttApp construction

CShuttApp::CShuttApp()
{
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CShuttApp object

CShuttApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CShuttApp initialization

BOOL CShuttApp::InitInstance()
{
        AfxEnableControlContainer();

        // Standard initialization

#ifdef _AFXDLL
        Enable3dControls();                     // Call this when using MFC in a shared DLL
#else
        Enable3dControlsStatic();       // Call this when linking to MFC statically
#endif

        CShuttDlg dlg;
        m_pMainWnd = &dlg;
        int nResponse = dlg.DoModal();
        if (nResponse == IDOK)
        {
        }
        else if (nResponse == IDCANCEL)
        {
        }
        return FALSE;
}
