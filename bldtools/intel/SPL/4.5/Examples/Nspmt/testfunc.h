
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TestFunc.h                             $
//    $Revision:: 14                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/

#ifndef __TESTFUNC_H__
#define __TESTFUNC_H__


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




class CTestFunc : public CObject
{
private:
  LPCTSTR        m_funcName;
  AFX_THREADPROC m_threadFunc;

public:
  CTestFunc(LPCTSTR funcName,AFX_THREADPROC threadFunc);

  LPCTSTR GetFuncName(void);
  AFX_THREADPROC GetThreadFunc(void);
};


#endif // __TESTFUNC_H__
