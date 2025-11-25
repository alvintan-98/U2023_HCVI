
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  aboutdlg.cpp : implementation file
//
//  Created: 08.06.98 17:36:49 by Vladimir V. Dudnik [dudnik@rstl.vniief.ru]
//
*/

#include "stdafx.h"
#ifndef __ABOUTDLG_H__
#include "aboutdlg.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




BEGIN_MESSAGE_MAP(CAboutDlg,CDialog)
  //{{AFX_MSG_MAP(CAboutDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
  //{{AFX_DATA_INIT(CAboutDlg)
	m_LibVer = _T("");
	//}}AFX_DATA_INIT
  return;
} // ctor


void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CAboutDlg)
  DDX_Text(pDX, IDC_LIB_VER, m_LibVer);
  //}}AFX_DATA_MAP
  return;
} // CAboutDlg::DoDataExchange()


BOOL CAboutDlg::OnInitDialog()
{
  CDialog::OnInitDialog();
	
  NSPLibVersion* libver;
  libver = (NSPLibVersion*)nspGetLibVersion();
  m_LibVer = (LPCSTR)libver->Version;
  UpdateData(FALSE);
  return TRUE;
} // CAboutDlg::OnInitDialog()
