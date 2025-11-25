
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  thankdlg.cpp : implementation file
//
//  Created: 08.06.98 17:36:49 by Vladimir V. Dudnik [dudnik@rstl.vniief.ru]
//
*/

#include "stdafx.h"
#ifndef __THANKDLG_H__
#include "thankdlg.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




BEGIN_MESSAGE_MAP(CThanksDlg,CDialog)
  //{{AFX_MSG_MAP(CThanksDlg)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()


CThanksDlg::CThanksDlg() : CDialog(CThanksDlg::IDD)
{
  //{{AFX_DATA_INIT(CThanksDlg)
  //}}AFX_DATA_INIT
  return;
} // ctor


void CThanksDlg::DoDataExchange(CDataExchange* pDX)
{
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CThanksDlg)
  //}}AFX_DATA_MAP
  return;
} // CThanksDlg::DoDataExchange()


