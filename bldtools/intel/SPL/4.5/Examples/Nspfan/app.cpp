
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  app.cpp : Defines the class behaviors for the application.
//
//  Created: 08.06.98 17:34:49 by Vladimir V. Dudnik [dudnik@rstl.vniief.ru]
//
*/

#include "stdafx.h"
#ifndef __APP_H__
#include "app.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




/////////////////////////////////////////////////////////////////////////////
// CApp

BEGIN_MESSAGE_MAP(CApp,CWinApp)
  //{{AFX_MSG_MAP(CApp)
  //}}AFX_MSG
  ON_COMMAND(ID_HELP,CWinApp::OnHelp)
END_MESSAGE_MAP()




/////////////////////////////////////////////////////////////////////////////
// CApp construction

CApp::CApp()
{
  return;
} // ctor


/////////////////////////////////////////////////////////////////////////////
// CApp initialization

BOOL CApp::InitInstance()
{
  try
  {
    
#ifdef _AFXDLL
    Enable3dControls();       // Call this when using MFC in a shared DLL
#else
    Enable3dControlsStatic(); // Call this when linking to MFC statically
#endif
    
    CMainDlg dlg;
    
    m_pMainWnd = &dlg;
    
    int nResponse = dlg.DoModal();
    
    if(nResponse == IDOK)
    {
      // do nothing
    }
    else if(nResponse == IDCANCEL)
    {
      // do nothing
    }
    
  }

  catch(...)
  {
    AfxMessageBox("internal error in nspfan");
  }

  return FALSE;
} // CApp::InitInstance()


/////////////////////////////////////////////////////////////////////////////
// The one and only CApp object

CApp theApp;

