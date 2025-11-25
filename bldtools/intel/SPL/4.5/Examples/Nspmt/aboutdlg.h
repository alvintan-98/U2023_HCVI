
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: AboutDlg.h                             $
//    $Revision:: 19                                     $
//    $Modtime:: 14.06.98 15:50           $ $Nokeywords: $
//
//
*/

#ifndef __ABOUTDLG_H__
#define __ABOUTDLG_H__


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#include "Resource.h"




class CAboutDlg : public CDialog
{
public:
  CAboutDlg();

  //{{AFX_DATA(CAboutDlg)
  enum { IDD = IDD_ABOUTBOX };
  //}}AFX_DATA

  //{{AFX_VIRTUAL(CAboutDlg)
  protected:
  virtual void DoDataExchange(CDataExchange* pDX);
  //}}AFX_VIRTUAL

protected:
  //{{AFX_MSG(CAboutDlg)
  //}}AFX_MSG
  DECLARE_MESSAGE_MAP()
};


#endif // __ABOUTDLG_H__
