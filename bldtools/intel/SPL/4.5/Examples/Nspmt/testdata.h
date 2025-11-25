
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TestData.h                             $
//    $Revision:: 15                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/

#ifndef __TESTDATA_H__
#define __TESTDATA_H__


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __EXCEPT_H__
#include "Except.h"
#endif




class CTestData : public CObject
{
private:
  UINT        m_oldfp;
  UINT        m_newfp;
  CWinThread* m_threadObj;

public:
  CTestData();
  virtual ~CTestData();

  UINT GetOldControlFP(void);
  UINT GetNewControlFP(void);
  void SetOldControlFP(UINT control);
  void SetNewControlFP(UINT control);

  CWinThread* GetThreadObj(void);
  void SetThreadObj(CWinThread* threadObj);
  void SetThreadObjAutoDelete(BOOL flag);
  DWORD ResumeThread(void);
  DWORD Wait(void);
  void DeleteThreadObj(void);

  int GetRandomValue(int minVal,int maxVal);

  int GetScaleMode(void);
  int GetScaleFactor(void);

  DCplx*  CreateDCplxArray(int len);
  SCplx*  CreateSCplxArray(int len);
  WCplx*  CreateWCplxArray(int len);
  double* CreateDoubleArray(int len);
  float*  CreateFloatArray(int len);
  short*  CreateShortArray(int len);

  NSPFirState* CreateNSPFirState(void);
  NSPWtState* CreateNSPWtState(void);

  void CopyArray(DCplx* src,DCplx* dst,int len);
  void CopyArray(SCplx* src,SCplx* dst,int len);
  void CopyArray(WCplx* src,WCplx* dst,int len);
  void CopyArray(double* src,double* dst,int len);
  void CopyArray(float* src,float* dst,int len);
  void CopyArray(short* src,short* dst,int len);

  DCplx*  DuplicateArray(DCplx* src,int len);
  SCplx*  DuplicateArray(SCplx* src,int len);
  WCplx*  DuplicateArray(WCplx* src,int len);
  double* DuplicateArray(double* src,int len);
  float*  DuplicateArray(float* src,int len);
  short*  DuplicateArray(short* src,int len);

  void FillArray(DCplx* src,int len);
  void FillArray(SCplx* src,int len);
  void FillArray(WCplx* src,int len);
  void FillArray(double* src,int len);
  void FillArray(float* src,int len);
  void FillArray(short* src,int len);

  void ZeroArray(DCplx* src,int len);
  void ZeroArray(SCplx* src,int len);
  void ZeroArray(WCplx* src,int len);
  void ZeroArray(double* src,int len);
  void ZeroArray(float* src,int len);
  void ZeroArray(short* src,int len);

  double Norma(DCplx* array1,DCplx* array2,int len,int flag);
  float  Norma(SCplx* array1,SCplx* array2,int len,int flag);
  float  Norma(WCplx* array1,WCplx* array2,int len,int flag);
  double Norma(double* array1,double* array2,int len,int flag);
  float  Norma(float* array1,float* array2,int len,int flag);
  float  Norma(short* array1,short* array2,int len,int flag);

  DECLARE_DYNAMIC(CTestData)
};


#endif // __TESTDATA_H__
