
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: NspMt.h                                $
//    $Revision:: 19                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
//  NspMt.h : main header file for the NSPMT application
*/


#ifndef __NSPMT_H__
#define __NSPMT_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif




/////////////////////////////////////////////////////////////////////////////
// CNspMtApp:
// See NspMt.cpp for the implementation of this class
//

class CNspMtApp : public CWinApp
{
public:
  CNspMtApp();

  //{{AFX_VIRTUAL(CNspMtApp)
  public:
  virtual BOOL InitInstance();
  //}}AFX_VIRTUAL

  //{{AFX_MSG(CNspMtApp)
  //}}AFX_MSG

  DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
//{{AFX_INSERT_LOCATION}}

#endif // __NSPMT_H__
