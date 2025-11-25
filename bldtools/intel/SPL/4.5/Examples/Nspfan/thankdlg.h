
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  thankdlg.h : header file
//
//
*/

#ifndef __THANKDLG_H__
#define __THANKDLG_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  thankdlg.h")
#endif


#ifndef __STDAFX_H__
#include "stdafx.h"
#endif
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif
#include "resource.h"




/////////////////////////////////////////////////////////////////////////////
// Thanks dialog

class CThanksDlg : public CDialog
{
public:
  CThanksDlg();

  //{{AFX_DATA(CThanksDlg)
  enum { IDD = IDD_THANKDLG };
  //}}AFX_DATA

  //{{AFX_VIRTUAL(CThanksDlg)
  protected:
  virtual void DoDataExchange(CDataExchange* pDX);
  //}}AFX_VIRTUAL

protected:
  //{{AFX_MSG(CThanksDlg)
  //}}AFX_MSG
  DECLARE_MESSAGE_MAP()
};


//{{AFX_INSERT_LOCATION}}

#endif // __THANKDLG_H__
