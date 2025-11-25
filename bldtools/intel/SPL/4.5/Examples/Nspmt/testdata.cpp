
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TestData.cpp                           $
//    $Revision:: 15                                     $
//    $Modtime:: 5.05.98 20:22            $ $Nokeywords: $
//
//  Created: 19.04.98 18:17:48 by Vladimir V. Dudnik
//
*/


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __EXCEPT_H__
#include "Except.h"
#endif
#ifndef _NSP_H
#define nsp_UsesAll
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CTestData,CObject)


CTestData::CTestData()
{
  TRACE("-> ctor CTestData\n");

  m_threadObj = NULL;
  m_oldfp     = 0;
  m_newfp     = 0;

  TRACE("<- ctor CTestData\n");

  return;
} // CTestData ctor


CTestData::~CTestData()
{
  TRACE("-> dtor CTestData\n");

  TRY

  if(NULL != m_threadObj)
  {
    delete m_threadObj;
    m_threadObj = NULL;
  }

  CATCH_ALL

  THROW("Unexpected exception in destructor CTestData object");

  END_CATCH_ALL

  TRACE("<- dtor CTestData\n");

  return;
} // CTestData dtor




UINT CTestData::GetOldControlFP(void)
{
  return m_oldfp;
} // CTestData::GetOldControlFP()


UINT CTestData::GetNewControlFP(void)
{
  return m_newfp;
} // CTestData::GetNewControlFP()


void CTestData::SetOldControlFP(UINT control)
{
  m_oldfp = control;
  return;
} // CTestData::SetOldControlFP()


void CTestData::SetNewControlFP(UINT control)
{
  m_newfp = control;
  return;
} // CTestData::SetNewControlFP()


CWinThread* CTestData::GetThreadObj(void)
{
  return m_threadObj;
} // CTestData::GetThreadObj()


void CTestData::SetThreadObj(CWinThread* threadObj)
{
  ASSERT(NULL != threadObj);
  m_threadObj = threadObj;
  return;
} // CTestData::SetThreadObj()


void CTestData::SetThreadObjAutoDelete(BOOL flag)
{
  ASSERT(NULL != m_threadObj);

  TRY

  m_threadObj->m_bAutoDelete = flag;

  CATCH_ALL

  THROW("SetThreadObjAutoDelete failed!");

  END_CATCH_ALL

  return;
} // CTestData::SetThreadObjAutoDelete()


DWORD CTestData::ResumeThread(void)
{
  DWORD result = 0;
  TRY
  result = m_threadObj->ResumeThread();
  CATCH_ALL
  THROW("Unexpected exception in CTestData::ResumeThread()");
  END_CATCH_ALL
  return result;
} // CTestData::ResumeThread()


DWORD CTestData::Wait(void)
{
  DWORD result = 0;
  TRY
  result = ::WaitForSingleObject(m_threadObj->m_hThread,1000*60);
  CATCH_ALL
  THROW("Unexpected exception in CTestData::Wait()");
  END_CATCH_ALL
  return result;
} // CTestData::Wait()


void CTestData::DeleteThreadObj(void)
{
  TRY
  delete m_threadObj;
  m_threadObj = NULL;
  CATCH_ALL
  THROW("Unexpected exception in CTestData::DeleteThreadObj()");
  END_CATCH_ALL
  return;
} // CTestData::DeleteThreadObj()


int CTestData::GetRandomValue(int minVal,int maxVal)
{
  int value;

  if(maxVal <= minVal)
  {
    value = maxVal;
    goto Exit;
  }

  value = minVal - 1;

  while(value < minVal)
  {
    value = rand() % maxVal;
  }

Exit:

  return value;
} // CTestData::GetRandomValue()




int CTestData::GetScaleMode(void)
{
  int mode[] =
  {
    NSP_NO_SCALE | NSP_OVERFLOW,
    NSP_NO_SCALE | NSP_OVERFLOW,
    NSP_NO_SCALE | NSP_SATURATE,
    NSP_FIXED_SCALE | NSP_OVERFLOW,
    NSP_FIXED_SCALE | NSP_SATURATE,
    NSP_AUTO_SCALE
  };

  int index = GetRandomValue(1,5);

  return mode[index];
} // CTestData::GetScaleMode()


int CTestData::GetScaleFactor(void)
{
  int factor = GetRandomValue(1,4);
  return factor;
} // CTestData::GetScaleFactor()




DCplx* CTestData::CreateDCplxArray(int len)
{
  DCplx* ptr = NULL;

  TRY

  ptr = nspzMalloc(len);
  THROW_IF(NULL==ptr,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspzMalloc() failed!");

  END_CATCH_ALL

  return ptr;
} // CTestData::CreateDCplxArray()


SCplx* CTestData::CreateSCplxArray(int len)
{
  SCplx* ptr = NULL;

  TRY

  ptr = nspcMalloc(len);
  THROW_IF(NULL==ptr,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspcMalloc() failed!");

  END_CATCH_ALL

  return ptr;
} // CTestData::CreateSCplxArray()


WCplx* CTestData::CreateWCplxArray(int len)
{
  WCplx* ptr = NULL;

  TRY

  ptr = nspvMalloc(len);
  THROW_IF(NULL==ptr,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspvMalloc() failed!");

  END_CATCH_ALL

  return ptr;
} // CTestData::CreateWCplxArray()


double* CTestData::CreateDoubleArray(int len)
{
  double* ptr = NULL;

  TRY

  ptr = nspdMalloc(len);
  THROW_IF(NULL==ptr,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspdMalloc() failed!");

  END_CATCH_ALL

  return ptr;
} // CTestData::CreateDoubleArray()


float* CTestData::CreateFloatArray(int len)
{
  float* ptr = NULL;

  TRY

  ptr = nspsMalloc(len);
  THROW_IF(NULL==ptr,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspsMalloc() failed!");

  END_CATCH_ALL

  return ptr;
} // CTestData::CreateFloatArray()


short* CTestData::CreateShortArray(int len)
{
  short* ptr = NULL;

  TRY

  ptr = nspwMalloc(len);
  THROW_IF(NULL==ptr,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspwMalloc() failed!");

  END_CATCH_ALL

  return ptr;
} // CTestData::CreateShortArray()


NSPFirState* CTestData::CreateNSPFirState(void)
{
  NSPFirState* state = NULL;

  TRY

  state = (NSPFirState*)nspMalloc(sizeof(NSPFirState));
  THROW_IF(NULL==state,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspMalloc() failed!");

  END_CATCH_ALL

  return state;
} // CTestData::CreateNSPFirState()


NSPWtState* CTestData::CreateNSPWtState(void)
{
  NSPWtState* state = NULL;

  TRY

  state = (NSPWtState*)nspMalloc(sizeof(NSPWtState));
  THROW_IF(NULL==state,"Not enough memory");

  CATCH(CMyException,exception)

  exception->ReportError();

  AND_CATCH_ALL

  THROW("nspMalloc() failed!");

  END_CATCH_ALL

  return state;
} // CTestData::CreateNSPWtState()


void CTestData::CopyArray(DCplx* src,DCplx* dst,int len)
{
  TRY
  nspzbCopy(src,dst,len);
  CATCH_ALL
  THROW("nspzbCopy failed!");
  END_CATCH_ALL
  return;
} // CTestData::CopyArray()


void CTestData::CopyArray(SCplx* src,SCplx* dst,int len)
{
  TRY
  nspcbCopy(src,dst,len);
  CATCH_ALL
  THROW("nspcbCopy failed!");
  END_CATCH_ALL
  return;
} // CTestData::CopyArray()


void CTestData::CopyArray(WCplx* src,WCplx* dst,int len)
{
  TRY
  nspvbCopy(src,dst,len);
  CATCH_ALL
  THROW("nspvbCopy failed!");
  END_CATCH_ALL
  return;
} // CTestData::CopyArray()


void CTestData::CopyArray(double* src,double* dst,int len)
{
  ASSERT(NULL != src);
  ASSERT(NULL != dst);
  ASSERT(len > 0);

  TRY

  nspdbCopy(src,dst,len);

  CATCH_ALL

  THROW("nspdbCopy failed!");

  END_CATCH_ALL

  return;
} // CTestData::CopyArray()


void CTestData::CopyArray(float* src,float* dst,int len)
{
  TRY
  nspsbCopy(src,dst,len);
  CATCH_ALL
  THROW("nspsbCopy failed!");
  END_CATCH_ALL
  return;
} // CTestData::CopyArray()


void CTestData::CopyArray(short* src,short* dst,int len)
{
  TRY
  nspwbCopy(src,dst,len);
  CATCH_ALL
  THROW("nspwbCopy failed!");
  END_CATCH_ALL
  return;
} // CTestData::CopyArray()


DCplx* CTestData::DuplicateArray(DCplx* src,int len)
{
  DCplx* ptr = NULL;

  TRY

  ptr = CreateDCplxArray(len);
  nspzbCopy(src,ptr,len);

  CATCH(CMyException,exception)

  exception->AddString("DuplicateArray failed!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in DuplicateArray");

  END_CATCH_ALL

  return ptr;
} // CTestData::DuplicateArray()


SCplx* CTestData::DuplicateArray(SCplx* src,int len)
{
  SCplx* ptr = NULL;

  TRY

  ptr = CreateSCplxArray(len);
  nspcbCopy(src,ptr,len);

  CATCH(CMyException,exception)

  exception->AddString("DuplicateArray failed!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in DuplicateArray");

  END_CATCH_ALL

  return ptr;
} // CTestData::DuplicateArray()


WCplx* CTestData::DuplicateArray(WCplx* src,int len)
{
  WCplx* ptr = NULL;

  TRY

  ptr = CreateWCplxArray(len);
  nspvbCopy(src,ptr,len);

  CATCH(CMyException,exception)

  exception->AddString("DuplicateArray failed!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in DuplicateArray");

  END_CATCH_ALL

  return ptr;
} // CTestData::DuplicateArray()


double* CTestData::DuplicateArray(double* src,int len)
{
  double* ptr = NULL;

  ASSERT(NULL != src);
  ASSERT(len > 0);

  TRY

  ptr = CreateDoubleArray(len);
  nspdbCopy(src,ptr,len);
  CATCH(CMyException,exception)

  exception->AddString("DuplicateArray failed!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in DuplicateArray");

  END_CATCH_ALL

  return ptr;
} // CTestData::DuplicateArray()


float* CTestData::DuplicateArray(float* src,int len)
{
  float* ptr = NULL;

  TRY

  ptr = CreateFloatArray(len);
  nspsbCopy(src,ptr,len);
  CATCH(CMyException,exception)

  exception->AddString("DuplicateArray failed!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in DuplicateArray");

  END_CATCH_ALL

  return ptr;
} // CTestData::DuplicateArray()


short* CTestData::DuplicateArray(short* src,int len)
{
  short* ptr = NULL;

  TRY

  ptr = CreateShortArray(len);
  nspwbCopy(src,ptr,len);
  CATCH(CMyException,exception)

  exception->AddString("DuplicateArray failed!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in DuplicateArray");

  END_CATCH_ALL

  return ptr;
} // CTestData::DuplicateArray()


void CTestData::FillArray(DCplx* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i].re = (double)GetRandomValue(-8192,8192);
    src[i].im = (double)GetRandomValue(-8192,8192);
  }
  CATCH_ALL
  THROW("FillArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::FillArray()


void CTestData::FillArray(SCplx* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i].re = (float)GetRandomValue(-8192,8192);
    src[i].im = (float)GetRandomValue(-8192,8192);
  }
  CATCH_ALL
  THROW("FillArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::FillArray()


void CTestData::FillArray(WCplx* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i].re = (short)GetRandomValue(-8192,8192);
    src[i].im = (short)GetRandomValue(-8192,8192);
  }
  CATCH_ALL
  THROW("FillArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::FillArray()


void CTestData::FillArray(double* src,int len)
{
  ASSERT(NULL != src);
  ASSERT(len > 0);

  TRY

  for(int i = 0; i < len; i++)
  {
    src[i] = (double)GetRandomValue(-8192,8192);
  }

  CATCH_ALL

  THROW("FillArray failed!");

  END_CATCH_ALL

  return;
} // CTestData::FillArray()


void CTestData::FillArray(float* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i] = (float)GetRandomValue(-8192,8192);
  }
  CATCH_ALL
  THROW("FillArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::FillArray()


void CTestData::FillArray(short* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i] = (short)GetRandomValue(-8192,8192);
  }
  CATCH_ALL
  THROW("FillArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::FillArray()


void CTestData::ZeroArray(DCplx* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i].re = (double)0.0;
    src[i].im = (double)0.0;
  }
  CATCH_ALL
  THROW("ZeroArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::ZeroArray()


void CTestData::ZeroArray(SCplx* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i].re = (float)0.0;
    src[i].im = (float)0.0;
  }
  CATCH_ALL
  THROW("ZeroArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::ZeroArray()


void CTestData::ZeroArray(WCplx* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i].re = (short)0;
    src[i].im = (short)0;
  }
  CATCH_ALL
  THROW("ZeroArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::ZeroArray()


void CTestData::ZeroArray(double* src,int len)
{
  ASSERT(NULL != src);
  ASSERT(len > 0);

  TRY

  for(int i = 0; i < len; i++)
  {
    src[i] = (double)0.0;
  }

  CATCH_ALL

  THROW("ZeroArray failed!");

  END_CATCH_ALL

  return;
} // CTestData::ZeroArray()


void CTestData::ZeroArray(float* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i] = (float)0.0;
  }
  CATCH_ALL
  THROW("ZeroArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::ZeroArray()


void CTestData::ZeroArray(short* src,int len)
{
  TRY
  for(int i = 0; i < len; i++)
  {
    src[i] = (short)0;
  }
  CATCH_ALL
  THROW("ZeroArray failed!");
  END_CATCH_ALL
  return;
} // CTestData::ZeroArray()


double CTestData::Norma(DCplx* array1,DCplx* array2,int len,int flag)
{
  double norma = 0.0;
  TRY
  norma = nspzNorm(array1,array2,len,flag);
  CATCH_ALL
  THROW("nspzNorm failed!");
  END_CATCH_ALL
  return norma;
} // CTestData::Norma()


float CTestData::Norma(SCplx* array1,SCplx* array2,int len,int flag)
{
  float norma = 0.0;
  TRY
  norma = nspcNorm(array1,array2,len,flag);
  CATCH_ALL
  THROW("nspcNorm failed!");
  END_CATCH_ALL
  return norma;
} // CTestData::Norma()


float CTestData::Norma(WCplx* array1,WCplx* array2,int len,int flag)
{
  float norma = 0.0;
  TRY
  norma = nspvNorm(array1,array2,len,flag);
  CATCH_ALL
  THROW("nspvNorm failed!");
  END_CATCH_ALL
  return norma;
} // CTestData::Norma()


double CTestData::Norma(double* array1,double* array2,int len,int flag)
{
  ASSERT(NULL != array1);
  ASSERT(NULL != array2);
  ASSERT(len > 0);

  double norma = 0.0;

  TRY

  norma = nspdNorm(array1,array2,len,flag);

  CATCH_ALL

  THROW("nspdNorm failed!");

  END_CATCH_ALL

  return norma;
} // CTestData::Norma()


float CTestData::Norma(float* array1,float* array2,int len,int flag)
{
  float norma = 0.0;
  TRY
  norma = nspsNorm(array1,array2,len,flag);
  CATCH_ALL
  THROW("nspsNorm failed!");
  END_CATCH_ALL
  return norma;
} // CTestData::Norma()


float CTestData::Norma(short* array1,short* array2,int len,int flag)
{
  float norma = 0.0;
  TRY
  norma = nspwNorm(array1,array2,len,flag);
  CATCH_ALL
  THROW("nspwNorm failed!");
  END_CATCH_ALL
  return norma;
} // CTestData::Norma()

