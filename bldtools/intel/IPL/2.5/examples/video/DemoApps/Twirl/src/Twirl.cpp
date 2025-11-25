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

// Twirl.cpp : Defines the class behaviors for the application.
// Author : Belenov Roman.

#include "stdafx.h"
#include "Twirl.h"
#include "TwirlDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTwirlApp

BEGIN_MESSAGE_MAP(CTwirlApp, CWinApp)
        //{{AFX_MSG_MAP(CTwirlApp)
        //}}AFX_MSG
        ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTwirlApp construction

CTwirlApp::CTwirlApp()
{
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CTwirlApp object

CTwirlApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CTwirlApp initialization

BOOL CTwirlApp::InitInstance()
{
        AfxEnableControlContainer();

        // Standard initialization

#ifdef _AFXDLL
        Enable3dControls();                     // Call this when using MFC in a shared DLL
#else
        Enable3dControlsStatic();       // Call this when linking to MFC statically
#endif

        CTwirlDlg dlg;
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
