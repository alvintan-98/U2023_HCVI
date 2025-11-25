
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: NspMt.cpp                              $
//    $Revision:: 19                                     $
//    $Modtime:: 16.04.98 12:05           $ $Nokeywords: $
//
//  Created: 09.04.98 16:11:52 by Vladimir V. Dudnik
//
//  NspMt.cpp : Defines the class behaviors for the application.
*/


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __NSPMT_H__
#include "NspMt.h"
#endif
#ifndef __NSPMTDLG_H__
#include "NspMtDlg.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




/////////////////////////////////////////////////////////////////////////////
// CNspMtApp

BEGIN_MESSAGE_MAP(CNspMtApp,CWinApp)
  //{{AFX_MSG_MAP(CNspMtApp)
  //}}AFX_MSG
  ON_COMMAND(ID_HELP,CWinApp::OnHelp)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CNspMtApp construction

CNspMtApp::CNspMtApp()
{
  return;
} // CNspMtApp::CNspMtApp()


/////////////////////////////////////////////////////////////////////////////
// CNspMtApp initialization

BOOL CNspMtApp::InitInstance()
{

#ifdef _AFXDLL
  Enable3dControls();
#else
  Enable3dControlsStatic();
#endif

  CNspMtDlg dlg;

  m_pMainWnd = &dlg;

  dlg.DoModal();

  return FALSE;
} // CNspMtApp::InitInstance()


/////////////////////////////////////////////////////////////////////////////
// The one and only CNspMtApp object

CNspMtApp theApp;
