
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TestObj.h                              $
//    $Revision:: 17                                     $
//    $Modtime:: 14.06.98 15:52           $ $Nokeywords: $
//
//
*/


#ifndef __TESTOBJ_H__
#define __TESTOBJ_H__


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __TESTFUNC_H__
#include "TestFunc.h"
#endif




class CTestObj : public CObject
{
private:
  int         m_numThread;
  int         m_numExcept;
  int         m_numErrors;
  int         m_numSucces;
  int         m_testMode;
  int         m_funcID;
  UINT        m_cw87;
  double      m_norma;
  CDialog*    m_Parent;
  CWinThread* m_TestThread;

  CTypedPtrArray<CPtrArray,CTestFunc*>  m_threadsFunc;

public:
  CTestObj();
  virtual ~CTestObj();

  void InitTestObj(CDialog* dlg);

  LPCTSTR GetFuncName(int index);
  int GetNumberOfFunc(void);

  UINT GetControlFP(void);
  void SetControlFP(UINT cw87);

  void SetFuncID(int funcID);
  void SetNumThreads(int numTreads);
  void SetTestMode(int testMode);

  void StartWorkThread(void);
  CWinThread* CreateThread(AFX_THREADPROC pfnThreadFunc,LPVOID param);

  void ReportErrorInAutoMode(void);

  void DoTest(void);

  void DoTestFunc(int index);

  void DozDft(int index);
  void DocDft(int index);
  void DovDft(int index);

  void DosbAdd3(int index);
  void DocbAdd3(int index);
  void DodbAdd3(int index);
  void DozbAdd3(int index);

  void DozFft(int index);
  void DocFft(int index);
  void DovFft(int index);

  void DozrFft(int index);
  void DocrFft(int index);
  void DovrFft(int index);

  void DozFftNip(int index);
  void DocFftNip(int index);
  void DovFftNip(int index);

  void DozrFftNip(int index);
  void DocrFftNip(int index);
  void DovrFftNip(int index);

  void DodRealFftl(int index);
  void DosRealFftl(int index);
  void DowRealFftl(int index);

  void DodRealFftlNip(int index);
  void DosRealFftlNip(int index);
  void DowRealFftlNip(int index);

  void DodCcsFftl(int index);
  void DosCcsFftl(int index);
  void DowCcsFftl(int index);

  void DodCcsFftlNip(int index);
  void DosCcsFftlNip(int index);
  void DowCcsFftlNip(int index);

  void DodRealFft(int index);
  void DosRealFft(int index);
  void DowRealFft(int index);

  void DodRealFftNip(int index);
  void DosRealFftNip(int index);
  void DowRealFftNip(int index);

  void DodCcsFft(int index);
  void DosCcsFft(int index);
  void DowCcsFft(int index);

  void DodCcsFftNip(int index);
  void DosCcsFftNip(int index);
  void DowCcsFftNip(int index);

  void DodReal2Fft(int index);
  void DosReal2Fft(int index);
  void DowReal2Fft(int index);

  void DodReal2FftNip(int index);
  void DosReal2FftNip(int index);
  void DowReal2FftNip(int index);

  void DodCcs2Fft(int index);
  void DosCcs2Fft(int index);
  void DowCcs2Fft(int index);

  void DodCcs2FftNip(int index);
  void DosCcs2FftNip(int index);
  void DowCcs2FftNip(int index);

  void DodDct(int index);
  void DosDct(int index);
  void DowDct(int index);

  void DodbFir(int index);
  void DosbFir(int index);
  void DowbFir(int index);

  void DodWtDecompose(int index);
  void DosWtDecompose(int index);
  void DowWtDecompose(int index);

  void DodWtReconstruct(int index);
  void DosWtReconstruct(int index);
  void DowWtReconstruct(int index);

  void DozConv(int index);
  void DocConv(int index);
  void DodConv(int index);
  void DosConv(int index);
  void DowConv(int index);
  void DozdConv(int index);
  void DodzConv(int index);
  void DocsConv(int index);
  void DoscConv(int index);

  void DodConv2D(int index);
  void DosConv2D(int index);
  void DowConv2D(int index);

  void DodFilter2D(int index);
  void DosFilter2D(int index);
  void DowFilter2D(int index);

  static int ms_created_threads;

  DECLARE_SERIAL(CTestObj)
};


#endif // __TESTOBJ_H__
