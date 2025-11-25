
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  app.h : main header file for the nspfan application
//
//
*/

#ifndef __APP_H__
#define __APP_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  app.h")
#endif


#ifndef __STDAFX_H__
#include "stdafx.h"
#endif
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif
#ifndef __MAINDLG_H__
#include "maindlg.h"
#endif
#include "resource.h"




/////////////////////////////////////////////////////////////////////////////
// CApp:
// See App.cpp for the implementation of this class
//

class CApp : public CWinApp
{
public:
  CApp();

  //{{AFX_VIRTUAL(CApp)
  public:
  virtual BOOL InitInstance();
  //}}AFX_VIRTUAL

  //{{AFX_MSG(CApp)
  //}}AFX_MSG

  DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
//{{AFX_INSERT_LOCATION}}


#endif // __APP_H__
