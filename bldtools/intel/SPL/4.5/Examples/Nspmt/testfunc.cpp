
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TestFunc.cpp                           $
//    $Revision:: 14                                     $
//    $Modtime:: 29.04.98 17:14           $ $Nokeywords: $
//
//  Created: 20.04.98 14:13:35 by Vladimir V. Dudnik
//
*/


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __TESTFUNC_H__
#include "TestFunc.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif




//static const int MAX_THREAD = 100;


CTestFunc::CTestFunc(LPCTSTR funcName,AFX_THREADPROC threadFunc)
{
  m_funcName   = funcName;
  m_threadFunc = threadFunc;
  return;
} // CTestFunc ctor




LPCTSTR CTestFunc::GetFuncName(void)
{
  return m_funcName;
} // CTestFunc::GetFuncName()


AFX_THREADPROC CTestFunc::GetThreadFunc(void)
{
  return m_threadFunc;
} // CTestFunc::GetThreadFunc()


