
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TestObj.cpp                            $
//    $Revision:: 17                                     $
//    $Modtime:: 6.05.98 17:52            $ $Nokeywords: $
//
//  Created: 16.04.98 13:34:48 by Vladimir V. Dudnik
//
*/


#include "StdAfx.h"
#ifndef _INC_FLOAT
#include <float.h>
#endif
#ifndef __NSPMTDLG_H__
#include "NspMtDlg.h"
#endif
#ifndef __TESTOBJ_H__
#include "TestObj.h"
#endif
#ifndef __GLOBALS_H__
#include "Globals.h"
#endif
#ifndef __EXCEPT_H__
#include "Except.h"
#endif
#ifndef __DFTDATA_H__
#include "DftData.h"
#endif
#ifndef __ADD3DATA_H__
#include "Add3Data.h"
#endif
#ifndef __FFTDATA_H__
#include "FftData.h"
#endif
#ifndef __DCTDATA_H__
#include "DctData.h"
#endif
#ifndef __FIRDATA_H__
#include "FirData.h"
#endif
#ifndef __WLTDATA_H__
#include "WltData.h"
#endif
#ifndef __CONVDATA_H__
#include "ConvData.h"
#endif
#ifndef __FILTDATA_H__
#include "FiltData.h"
#endif
#ifndef __TSTFNDATA_H__
#include "TstFnData.h"
#endif
#include "Resource.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion



IMPLEMENT_SERIAL(CTestObj,CObject,1)


// initialize counter of created threads
int CTestObj::ms_created_threads = 0;


CTestObj::CTestObj()
{
  m_cw87       = _control87(0,0);
  m_funcID     = 0;
  m_numThread  = 0;
  m_numErrors  = 0;
  m_numSucces  = 0;
  m_numExcept  = 0;
  m_testMode   = 0;
  m_norma      = 0.0;
  m_TestThread = NULL;
  m_Parent     = NULL;

  m_threadsFunc.SetSize(0);
  srand((UINT)time(NULL));

  return;
} // CTestObj ctor


CTestObj::~CTestObj()
{
  int num = m_threadsFunc.GetSize();

  for(int i = 0; i < num; i++)
  {
    delete m_threadsFunc[i];
  }

  m_threadsFunc.RemoveAll();

  delete m_TestThread;
  m_TestThread = NULL;

  return;
} // CTestObj dtor




void CTestObj::InitTestObj(CDialog* dlg)
{
  TRY

  m_Parent = dlg;

  CTestFunc* zDftFunc   = new CTestFunc("nspzDft",zDftThreadFunc);
  THROW_IF(NULL == zDftFunc,"Not enough memory");
  CTestFunc* cDftFunc   = new CTestFunc("nspcDft",cDftThreadFunc);
  THROW_IF(NULL == cDftFunc,"Not enough memory");
  CTestFunc* vDftFunc   = new CTestFunc("nspvDft",vDftThreadFunc);
  THROW_IF(NULL == vDftFunc,"Not enough memory");

  CTestFunc* sbAdd3Func = new CTestFunc("nspsbAdd3",sbAdd3ThreadFunc);
  THROW_IF(NULL == sbAdd3Func,"Not enough memory");
  CTestFunc* cbAdd3Func = new CTestFunc("nspcbAdd3",cbAdd3ThreadFunc);
  THROW_IF(NULL == cbAdd3Func,"Not enough memory");
  CTestFunc* dbAdd3Func = new CTestFunc("nspdbAdd3",dbAdd3ThreadFunc);
  THROW_IF(NULL == dbAdd3Func,"Not enough memory");
  CTestFunc* zbAdd3Func = new CTestFunc("nspzbAdd3",zbAdd3ThreadFunc);
  THROW_IF(NULL == zbAdd3Func,"Not enough memory");

  CTestFunc* zFftFunc   = new CTestFunc("nspzFft",zFftThreadFunc);
  THROW_IF(NULL == zFftFunc,"Not enough memory");
  CTestFunc* cFftFunc   = new CTestFunc("nspcFft",cFftThreadFunc);
  THROW_IF(NULL == cFftFunc,"Not enough memory");
  CTestFunc* vFftFunc   = new CTestFunc("nspvFft",vFftThreadFunc);
  THROW_IF(NULL == vFftFunc,"Not enough memory");

  CTestFunc* zrFftFunc  = new CTestFunc("nspzrFft",zrFftThreadFunc);
  THROW_IF(NULL == zrFftFunc,"Not enough memory");
  CTestFunc* crFftFunc  = new CTestFunc("nspcrFft",crFftThreadFunc);
  THROW_IF(NULL == crFftFunc,"Not enough memory");
  CTestFunc* vrFftFunc  = new CTestFunc("nspvrFft",vrFftThreadFunc);
  THROW_IF(NULL == vrFftFunc,"Not enough memory");

  CTestFunc* zFftNipFunc  = new CTestFunc("nspzFftNip",zFftNipThreadFunc);
  THROW_IF(NULL == zFftNipFunc,"Not enough memory");
  CTestFunc* cFftNipFunc  = new CTestFunc("nspcFftNip",cFftNipThreadFunc);
  THROW_IF(NULL == cFftNipFunc,"Not enough memory");
  CTestFunc* vFftNipFunc  = new CTestFunc("nspvFftNip",vFftNipThreadFunc);
  THROW_IF(NULL == vFftNipFunc,"Not enough memory");

  CTestFunc* zrFftNipFunc  = new CTestFunc("nspzrFftNip",zrFftNipThreadFunc);
  THROW_IF(NULL == zrFftNipFunc,"Not enough memory");
  CTestFunc* crFftNipFunc  = new CTestFunc("nspcrFftNip",crFftNipThreadFunc);
  THROW_IF(NULL == crFftNipFunc,"Not enough memory");
  CTestFunc* vrFftNipFunc  = new CTestFunc("nspvrFftNip",vrFftNipThreadFunc);
  THROW_IF(NULL == vrFftNipFunc,"Not enough memory");

  CTestFunc* dRealFftlFunc = new CTestFunc("nspdRealFftl",dRealFftlThreadFunc);
  THROW_IF(NULL == dRealFftlFunc,"Not enough memory");
  CTestFunc* sRealFftlFunc = new CTestFunc("nspsRealFftl",sRealFftlThreadFunc);
  THROW_IF(NULL == sRealFftlFunc,"Not enough memory");
  CTestFunc* wRealFftlFunc = new CTestFunc("nspwRealFftl",wRealFftlThreadFunc);
  THROW_IF(NULL == wRealFftlFunc,"Not enough memory");

  CTestFunc* dRealFftlNipFunc = new CTestFunc("nspdRealFftlNip",dRealFftlNipThreadFunc);
  THROW_IF(NULL == dRealFftlNipFunc,"Not enough memory");
  CTestFunc* sRealFftlNipFunc = new CTestFunc("nspsRealFftlNip",sRealFftlNipThreadFunc);
  THROW_IF(NULL == sRealFftlNipFunc,"Not enough memory");
  CTestFunc* wRealFftlNipFunc = new CTestFunc("nspwRealFftlNip",wRealFftlNipThreadFunc);
  THROW_IF(NULL == wRealFftlNipFunc,"Not enough memory");

  CTestFunc* dCcsFftlFunc = new CTestFunc("nspdCcsFftl",dCcsFftlThreadFunc);
  THROW_IF(NULL == dCcsFftlFunc,"Not enough memory");
  CTestFunc* sCcsFftlFunc = new CTestFunc("nspsCcsFftl",sCcsFftlThreadFunc);
  THROW_IF(NULL == sCcsFftlFunc,"Not enough memory");
  CTestFunc* wCcsFftlFunc = new CTestFunc("nspwCcsFftl",wCcsFftlThreadFunc);
  THROW_IF(NULL == wCcsFftlFunc,"Not enough memory");

  CTestFunc* dCcsFftlNipFunc = new CTestFunc("nspdCcsFftlNip",dCcsFftlNipThreadFunc);
  THROW_IF(NULL == dCcsFftlNipFunc,"Not enough memory");
  CTestFunc* sCcsFftlNipFunc = new CTestFunc("nspsCcsFftlNip",sCcsFftlNipThreadFunc);
  THROW_IF(NULL == sCcsFftlNipFunc,"Not enough memory");
  CTestFunc* wCcsFftlNipFunc = new CTestFunc("nspwCcsFftlNip",wCcsFftlNipThreadFunc);
  THROW_IF(NULL == wCcsFftlNipFunc,"Not enough memory");

  CTestFunc* dRealFftFunc = new CTestFunc("nspdRealFft",dRealFftThreadFunc);
  THROW_IF(NULL == dRealFftFunc,"Not enough memory");
  CTestFunc* sRealFftFunc = new CTestFunc("nspsRealFft",sRealFftThreadFunc);
  THROW_IF(NULL == sRealFftFunc,"Not enough memory");
  CTestFunc* wRealFftFunc = new CTestFunc("nspwRealFft",wRealFftThreadFunc);
  THROW_IF(NULL == wRealFftFunc,"Not enough memory");

  CTestFunc* dRealFftNipFunc = new CTestFunc("nspdRealFftNip",dRealFftNipThreadFunc);
  THROW_IF(NULL == dRealFftNipFunc,"Not enough memory");
  CTestFunc* sRealFftNipFunc = new CTestFunc("nspsRealFftNip",sRealFftNipThreadFunc);
  THROW_IF(NULL == sRealFftNipFunc,"Not enough memory");
  CTestFunc* wRealFftNipFunc = new CTestFunc("nspwRealFftNip",wRealFftNipThreadFunc);
  THROW_IF(NULL == wRealFftNipFunc,"Not enough memory");

  CTestFunc* dCcsFftFunc = new CTestFunc("nspdCcsFft",dCcsFftThreadFunc);
  THROW_IF(NULL == dCcsFftFunc,"Not enough memory");
  CTestFunc* sCcsFftFunc = new CTestFunc("nspsCcsFft",sCcsFftThreadFunc);
  THROW_IF(NULL == sCcsFftFunc,"Not enough memory");
  CTestFunc* wCcsFftFunc = new CTestFunc("nspwCcsFft",wCcsFftThreadFunc);
  THROW_IF(NULL == wCcsFftFunc,"Not enough memory");

  CTestFunc* dCcsFftNipFunc = new CTestFunc("nspdCcsFftNip",dCcsFftNipThreadFunc);
  THROW_IF(NULL == dCcsFftNipFunc,"Not enough memory");
  CTestFunc* sCcsFftNipFunc = new CTestFunc("nspsCcsFftNip",sCcsFftNipThreadFunc);
  THROW_IF(NULL == sCcsFftNipFunc,"Not enough memory");
  CTestFunc* wCcsFftNipFunc = new CTestFunc("nspwCcsFftNip",wCcsFftNipThreadFunc);
  THROW_IF(NULL == wCcsFftNipFunc,"Not enough memory");

  CTestFunc* dReal2FftFunc = new CTestFunc("nspdReal2Fft",dReal2FftThreadFunc);
  THROW_IF(NULL == dReal2FftFunc,"Not enough memory");
  CTestFunc* sReal2FftFunc = new CTestFunc("nspsReal2Fft",sReal2FftThreadFunc);
  THROW_IF(NULL == sReal2FftFunc,"Not enough memory");
  CTestFunc* wReal2FftFunc = new CTestFunc("nspwReal2Fft",wReal2FftThreadFunc);
  THROW_IF(NULL == wReal2FftFunc,"Not enough memory");

  CTestFunc* dReal2FftNipFunc = new CTestFunc("nspdReal2FftNip",dReal2FftNipThreadFunc);
  THROW_IF(NULL == dReal2FftNipFunc,"Not enough memory");
  CTestFunc* sReal2FftNipFunc = new CTestFunc("nspsReal2FftNip",sReal2FftNipThreadFunc);
  THROW_IF(NULL == sReal2FftNipFunc,"Not enough memory");
  CTestFunc* wReal2FftNipFunc = new CTestFunc("nspwReal2FftNip",wReal2FftNipThreadFunc);
  THROW_IF(NULL == wReal2FftNipFunc,"Not enough memory");

  CTestFunc* dCcs2FftFunc = new CTestFunc("nspdCcs2Fft",dCcs2FftThreadFunc);
  THROW_IF(NULL == dCcs2FftFunc,"Not enough memory");
  CTestFunc* sCcs2FftFunc = new CTestFunc("nspsCcs2Fft",sCcs2FftThreadFunc);
  THROW_IF(NULL == sCcs2FftFunc,"Not enough memory");
  CTestFunc* wCcs2FftFunc = new CTestFunc("nspwCcs2Fft",wCcs2FftThreadFunc);
  THROW_IF(NULL == wCcs2FftFunc,"Not enough memory");

  CTestFunc* dCcs2FftNipFunc = new CTestFunc("nspdCcs2FftNip",dCcs2FftNipThreadFunc);
  THROW_IF(NULL == dCcs2FftNipFunc,"Not enough memory");
  CTestFunc* sCcs2FftNipFunc = new CTestFunc("nspsCcs2FftNip",sCcs2FftNipThreadFunc);
  THROW_IF(NULL == sCcs2FftNipFunc,"Not enough memory");
  CTestFunc* wCcs2FftNipFunc = new CTestFunc("nspwCcs2FftNip",wCcs2FftNipThreadFunc);
  THROW_IF(NULL == wCcs2FftNipFunc,"Not enough memory");

  CTestFunc* dDctFunc = new CTestFunc("nspdDct",dDctThreadFunc);
  THROW_IF(NULL == dDctFunc,"Not enough memory");
  CTestFunc* sDctFunc = new CTestFunc("nspsDct",sDctThreadFunc);
  THROW_IF(NULL == sDctFunc,"Not enough memory");
  CTestFunc* wDctFunc = new CTestFunc("nspwDct",wDctThreadFunc);
  THROW_IF(NULL == wDctFunc,"Not enough memory");

  CTestFunc* dFirFunc = new CTestFunc("nspdbFir",dFirThreadFunc);
  THROW_IF(NULL == dFirFunc,"Not enough memory");
  CTestFunc* sFirFunc = new CTestFunc("nspsbFir",sFirThreadFunc);
  THROW_IF(NULL == sFirFunc,"Not enough memory");
  CTestFunc* wFirFunc = new CTestFunc("nspwbFir",wFirThreadFunc);
  THROW_IF(NULL == wFirFunc,"Not enough memory");

  CTestFunc* dWtDecomposeFunc = new CTestFunc("nspdWtDecompose",dWtDecomposeThreadFunc);
  THROW_IF(NULL == dWtDecomposeFunc,"Not enough memory");
  CTestFunc* sWtDecomposeFunc = new CTestFunc("nspsWtDecompose",sWtDecomposeThreadFunc);
  THROW_IF(NULL == sWtDecomposeFunc,"Not enough memory");
  CTestFunc* wWtDecomposeFunc = new CTestFunc("nspwWtDecompose",wWtDecomposeThreadFunc);
  THROW_IF(NULL == wWtDecomposeFunc,"Not enough memory");

  CTestFunc* dWtReconstructFunc = new CTestFunc("nspdWtReconstruct",dWtReconstructThreadFunc);
  THROW_IF(NULL == dWtReconstructFunc,"Not enough memory");
  CTestFunc* sWtReconstructFunc = new CTestFunc("nspsWtReconstruct",sWtReconstructThreadFunc);
  THROW_IF(NULL == sWtReconstructFunc,"Not enough memory");
  CTestFunc* wWtReconstructFunc = new CTestFunc("nspwWtReconstruct",wWtReconstructThreadFunc);
  THROW_IF(NULL == wWtReconstructFunc,"Not enough memory");

  CTestFunc* zConvFunc = new CTestFunc("nspzConv",zConvThreadFunc);
  THROW_IF(NULL == zConvFunc,"Not enough memory");
  CTestFunc* cConvFunc = new CTestFunc("nspcConv",cConvThreadFunc);
  THROW_IF(NULL == cConvFunc,"Not enough memory");
  CTestFunc* dConvFunc = new CTestFunc("nspdConv",dConvThreadFunc);
  THROW_IF(NULL == dConvFunc,"Not enough memory");
  CTestFunc* sConvFunc = new CTestFunc("nspsConv",sConvThreadFunc);
  THROW_IF(NULL == sConvFunc,"Not enough memory");
  CTestFunc* wConvFunc = new CTestFunc("nspwConv",wConvThreadFunc);
  THROW_IF(NULL == wConvFunc,"Not enough memory");
  CTestFunc* zdConvFunc = new CTestFunc("nspzdConv",zdConvThreadFunc);
  THROW_IF(NULL == zdConvFunc,"Not enough memory");
  CTestFunc* dzConvFunc = new CTestFunc("nspdzConv",dzConvThreadFunc);
  THROW_IF(NULL == dzConvFunc,"Not enough memory");
  CTestFunc* csConvFunc = new CTestFunc("nspcsConv",csConvThreadFunc);
  THROW_IF(NULL == csConvFunc,"Not enough memory");
  CTestFunc* scConvFunc = new CTestFunc("nspscConv",zConvThreadFunc);
  THROW_IF(NULL == scConvFunc,"Not enough memory");

  CTestFunc* dConv2DFunc = new CTestFunc("nspdConv2D",dConv2DThreadFunc);
  THROW_IF(NULL == dConv2DFunc,"Not enough memory");
  CTestFunc* sConv2DFunc = new CTestFunc("nspsConv2D",sConv2DThreadFunc);
  THROW_IF(NULL == sConv2DFunc,"Not enough memory");
  CTestFunc* wConv2DFunc = new CTestFunc("nspwConv2D",wConv2DThreadFunc);
  THROW_IF(NULL == wConv2DFunc,"Not enough memory");

  CTestFunc* dFilter2DFunc = new CTestFunc("nspdFilter2D",dFilter2DThreadFunc);
  THROW_IF(NULL == dFilter2DFunc,"Not enough memory");
  CTestFunc* sFilter2DFunc = new CTestFunc("nspsFilter2D",sFilter2DThreadFunc);
  THROW_IF(NULL == sFilter2DFunc,"Not enough memory");
  CTestFunc* wFilter2DFunc = new CTestFunc("nspwFilter2D",wFilter2DThreadFunc);
  THROW_IF(NULL == wFilter2DFunc,"Not enough memory");

  CTestFunc* tstFunc = new CTestFunc("test function",tstThreadFunc);
  THROW_IF(NULL == tstFunc,"Not enough memory");


  m_threadsFunc.Add(zDftFunc);
  m_threadsFunc.Add(cDftFunc);
  m_threadsFunc.Add(vDftFunc);

  m_threadsFunc.Add(sbAdd3Func);
  m_threadsFunc.Add(cbAdd3Func);
  m_threadsFunc.Add(dbAdd3Func);
  m_threadsFunc.Add(zbAdd3Func);

  m_threadsFunc.Add(zFftFunc);
  m_threadsFunc.Add(cFftFunc);
  m_threadsFunc.Add(vFftFunc);

  m_threadsFunc.Add(zrFftFunc);
  m_threadsFunc.Add(crFftFunc);
  m_threadsFunc.Add(vrFftFunc);

  m_threadsFunc.Add(zFftNipFunc);
  m_threadsFunc.Add(cFftNipFunc);
  m_threadsFunc.Add(vFftNipFunc);

  m_threadsFunc.Add(zrFftNipFunc);
  m_threadsFunc.Add(crFftNipFunc);
  m_threadsFunc.Add(vrFftNipFunc);

  m_threadsFunc.Add(dRealFftlFunc);
  m_threadsFunc.Add(sRealFftlFunc);
  m_threadsFunc.Add(wRealFftlFunc);

  m_threadsFunc.Add(dRealFftlNipFunc);
  m_threadsFunc.Add(sRealFftlNipFunc);
  m_threadsFunc.Add(wRealFftlNipFunc);

  m_threadsFunc.Add(dCcsFftlFunc);
  m_threadsFunc.Add(sCcsFftlFunc);
  m_threadsFunc.Add(wCcsFftlFunc);

  m_threadsFunc.Add(dCcsFftlNipFunc);
  m_threadsFunc.Add(sCcsFftlNipFunc);
  m_threadsFunc.Add(wCcsFftlNipFunc);

  m_threadsFunc.Add(dRealFftFunc);
  m_threadsFunc.Add(sRealFftFunc);
  m_threadsFunc.Add(wRealFftFunc);

  m_threadsFunc.Add(dRealFftNipFunc);
  m_threadsFunc.Add(sRealFftNipFunc);
  m_threadsFunc.Add(wRealFftNipFunc);

  m_threadsFunc.Add(dCcsFftFunc);
  m_threadsFunc.Add(sCcsFftFunc);
  m_threadsFunc.Add(wCcsFftFunc);

  m_threadsFunc.Add(dCcsFftNipFunc);
  m_threadsFunc.Add(sCcsFftNipFunc);
  m_threadsFunc.Add(wCcsFftNipFunc);

  m_threadsFunc.Add(dReal2FftFunc);
  m_threadsFunc.Add(sReal2FftFunc);
  m_threadsFunc.Add(wReal2FftFunc);

  m_threadsFunc.Add(dReal2FftNipFunc);
  m_threadsFunc.Add(sReal2FftNipFunc);
  m_threadsFunc.Add(wReal2FftNipFunc);

  m_threadsFunc.Add(dCcs2FftFunc);
  m_threadsFunc.Add(sCcs2FftFunc);
  m_threadsFunc.Add(wCcs2FftFunc);

  m_threadsFunc.Add(dCcs2FftNipFunc);
  m_threadsFunc.Add(sCcs2FftNipFunc);
  m_threadsFunc.Add(wCcs2FftNipFunc);

  m_threadsFunc.Add(dDctFunc);
  m_threadsFunc.Add(sDctFunc);
  m_threadsFunc.Add(wDctFunc);

  m_threadsFunc.Add(dFirFunc);
  m_threadsFunc.Add(sFirFunc);
  m_threadsFunc.Add(wFirFunc);

  m_threadsFunc.Add(dWtDecomposeFunc);
  m_threadsFunc.Add(sWtDecomposeFunc);
  m_threadsFunc.Add(wWtDecomposeFunc);

  m_threadsFunc.Add(dWtReconstructFunc);
  m_threadsFunc.Add(sWtReconstructFunc);
  m_threadsFunc.Add(wWtReconstructFunc);

  m_threadsFunc.Add(zConvFunc);
  m_threadsFunc.Add(cConvFunc);
  m_threadsFunc.Add(dConvFunc);
  m_threadsFunc.Add(sConvFunc);
  m_threadsFunc.Add(wConvFunc);
  m_threadsFunc.Add(zdConvFunc);
  m_threadsFunc.Add(dzConvFunc);
  m_threadsFunc.Add(csConvFunc);
  m_threadsFunc.Add(scConvFunc);

  m_threadsFunc.Add(dConv2DFunc);
  m_threadsFunc.Add(sConv2DFunc);
  m_threadsFunc.Add(wConv2DFunc);

  m_threadsFunc.Add(dFilter2DFunc);
  m_threadsFunc.Add(sFilter2DFunc);
  m_threadsFunc.Add(wFilter2DFunc);

  m_threadsFunc.Add(tstFunc);

  CATCH(CMyException,exception)
  exception->ReportError();
  AND_CATCH_ALL
  THROW("Unable initialize test!");
  END_CATCH_ALL

  return;
} // CTestObj::InitTest()


LPCTSTR CTestObj::GetFuncName(int index)
{
  return m_threadsFunc[index]->GetFuncName();
} // CTestObj::GetFuncName()


int CTestObj::GetNumberOfFunc()
{
  return m_threadsFunc.GetSize();
} // CTestObj::GetNumberOfFunc()


UINT CTestObj::GetControlFP(void)
{
  return m_cw87;
} // CTestObj::GetControlFP()


void CTestObj::SetControlFP(UINT cw87)
{
  m_cw87 = cw87;
  return;
} // CTestObj::SetControlFP()


void CTestObj::SetFuncID(int funcID)
{
  m_funcID = funcID;
  return;
} // CTestObj::SetFuncID()


void CTestObj::SetNumThreads(int numThreads)
{
  m_numThread = numThreads;
  return;
} // CTestObj::SetNumThreads()


void CTestObj::SetTestMode(int testMode)
{
  m_testMode = testMode;
  return;
} // CTestObj::SetTestMode()


void CTestObj::StartWorkThread()
{
  TRY

  m_TestThread = CreateThread(WorkThread,this);

  THROW_IF(m_TestThread==NULL,"Can't create thread");
  THROW_IF(m_TestThread->m_hThread==NULL,"Can't create thread");

  DWORD res = m_TestThread->ResumeThread();
  THROW_IF(res==0xFFFFFFFF,"Can't resume thread");

  CATCH(CMyException,exception)

  exception->ReportError();

  END_CATCH

  return;
} // CTestObj::StartWorkThread()


CWinThread* CTestObj::CreateThread(AFX_THREADPROC pfnThreadFunc,LPVOID param)
{
  CWinThread* threadObj = NULL;

  threadObj = AfxBeginThread(
    pfnThreadFunc,
    param,
    THREAD_PRIORITY_NORMAL,
    0,
    CREATE_SUSPENDED);

  if(NULL == threadObj)
  {
    CString str;
    str.Format("System can't create more threads, now is %d threads",ms_created_threads);
    THROW((LPCTSTR)str);
  }

  // increase counter of created threads
  ms_created_threads ++;

  threadObj->m_bAutoDelete = FALSE;

  return threadObj;
} // CTestObj::CreateThread()


void CTestObj::ReportErrorInAutoMode(void)
{
  char str[128];

  if(m_numErrors != 0 && m_testMode == 0)
  {
    sprintf(str,"Error detected in function %s !",GetFuncName(m_funcID));
    AfxMessageBox(str);
  }

  return;
} // ReportErrorInAutoMode(void)


void CTestObj::DoTest(void)
{
  TRY

  // reinitialize thread counter
  ms_created_threads = 0;

  if(m_testMode == 0)
  {
    m_funcID = 0;
    DozDft(m_funcID);
    DocDft(++m_funcID);
    DovDft(++m_funcID);
    DosbAdd3(++m_funcID);
    DocbAdd3(++m_funcID);
    DodbAdd3(++m_funcID);
    DozbAdd3(++m_funcID);
    DozFft(++m_funcID);
    DocFft(++m_funcID);
    DovFft(++m_funcID);
    DozrFft(++m_funcID);
    DocrFft(++m_funcID);
    DovrFft(++m_funcID);
    DozFftNip(++m_funcID);
    DocFftNip(++m_funcID);
    DovFftNip(++m_funcID);
    DozrFftNip(++m_funcID);
    DocrFftNip(++m_funcID);
    DovrFftNip(++m_funcID);
    DodRealFftl(++m_funcID);
    DosRealFftl(++m_funcID);
    DowRealFftl(++m_funcID);
    DodRealFftlNip(++m_funcID);
    DosRealFftlNip(++m_funcID);
    DowRealFftlNip(++m_funcID);
    DodCcsFftl(++m_funcID);
    DosCcsFftl(++m_funcID);
    DowCcsFftl(++m_funcID);
    DodCcsFftlNip(++m_funcID);
    DosCcsFftlNip(++m_funcID);
    DowCcsFftlNip(++m_funcID);
    DodRealFft(++m_funcID);
    DosRealFft(++m_funcID);
    DowRealFft(++m_funcID);
    DodRealFftNip(++m_funcID);
    DosRealFftNip(++m_funcID);
    DowRealFftNip(++m_funcID);
    DodCcsFft(++m_funcID);
    DosCcsFft(++m_funcID);
    DowCcsFft(++m_funcID);
    DodCcsFftNip(++m_funcID);
    DosCcsFftNip(++m_funcID);
    DowCcsFftNip(++m_funcID);
    DodReal2Fft(++m_funcID);
    DosReal2Fft(++m_funcID);
    DowReal2Fft(++m_funcID);
    DodReal2FftNip(++m_funcID);
    DosReal2FftNip(++m_funcID);
    DowReal2FftNip(++m_funcID);
    DodCcs2Fft(++m_funcID);
    DosCcs2Fft(++m_funcID);
    DowCcs2Fft(++m_funcID);
    DodCcs2FftNip(++m_funcID);
    DosCcs2FftNip(++m_funcID);
    DowCcs2FftNip(++m_funcID);
    DodDct(++m_funcID);
    DosDct(++m_funcID);
    DowDct(++m_funcID);
    DodbFir(++m_funcID);
    DosbFir(++m_funcID);
    DowbFir(++m_funcID);
    DodWtDecompose(++m_funcID);
    DosWtDecompose(++m_funcID);
    DowWtDecompose(++m_funcID);
    DodWtReconstruct(++m_funcID);
    DosWtReconstruct(++m_funcID);
    DowWtReconstruct(++m_funcID);
    DozConv(++m_funcID);
    DocConv(++m_funcID);
    DodConv(++m_funcID);
    DosConv(++m_funcID);
    DowConv(++m_funcID);
    DozdConv(++m_funcID);
    DodzConv(++m_funcID);
    DocsConv(++m_funcID);
    DoscConv(++m_funcID);
    DodConv2D(++m_funcID);
    DosConv2D(++m_funcID);
    DowConv2D(++m_funcID);
    DodFilter2D(++m_funcID);
    DosFilter2D(++m_funcID);
    DowFilter2D(++m_funcID);
  }
  else
  {
    switch(m_funcID)
    {
    case 0:
      DozDft(m_funcID);
      break;
    case 1:
      DocDft(m_funcID);
      break;
    case 2:
      DovDft(m_funcID);
      break;
    case 3:
      DosbAdd3(m_funcID);
      break;
    case 4:
      DocbAdd3(m_funcID);
      break;
    case 5:
      DodbAdd3(m_funcID);
      break;
    case 6:
      DozbAdd3(m_funcID);
      break;
    case 7:
      DozFft(m_funcID);
      break;
    case 8:
      DocFft(m_funcID);
      break;
    case 9:
      DovFft(m_funcID);
      break;
    case 10:
      DozrFft(m_funcID);
      break;
    case 11:
      DocrFft(m_funcID);
      break;
    case 12:
      DovrFft(m_funcID);
      break;
    case 13:
      DozFftNip(m_funcID);
      break;
    case 14:
      DocFftNip(m_funcID);
      break;
    case 15:
      DovFftNip(m_funcID);
      break;
    case 16:
      DozrFftNip(m_funcID);
      break;
    case 17:
      DocrFftNip(m_funcID);
      break;
    case 18:
      DovrFftNip(m_funcID);
      break;
    case 19:
      DodRealFftl(m_funcID);
      break;
    case 20:
      DosRealFftl(m_funcID);
      break;
    case 21:
      DowRealFftl(m_funcID);
      break;
    case 22:
      DodRealFftlNip(m_funcID);
      break;
    case 23:
      DosRealFftlNip(m_funcID);
      break;
    case 24:
      DowRealFftlNip(m_funcID);
      break;
    case 25:
      DodCcsFftl(m_funcID);
      break;
    case 26:
      DosCcsFftl(m_funcID);
      break;
    case 27:
      DowCcsFftl(m_funcID);
      break;
    case 28:
      DodCcsFftlNip(m_funcID);
      break;
    case 29:
      DosCcsFftlNip(m_funcID);
      break;
    case 30:
      DowCcsFftlNip(m_funcID);
      break;
    case 31:
      DodRealFft(m_funcID);
      break;
    case 32:
      DosRealFft(m_funcID);
      break;
    case 33:
      DowRealFft(m_funcID);
      break;
    case 34:
      DodRealFftNip(m_funcID);
      break;
    case 35:
      DosRealFftNip(m_funcID);
      break;
    case 36:
      DowRealFftNip(m_funcID);
      break;
    case 37:
      DodCcsFft(m_funcID);
      break;
    case 38:
      DosCcsFft(m_funcID);
      break;
    case 39:
      DowCcsFft(m_funcID);
      break;
    case 40:
      DodCcsFftNip(m_funcID);
      break;
    case 41:
      DosCcsFftNip(m_funcID);
      break;
    case 42:
      DowCcsFftNip(m_funcID);
      break;
    case 43:
      DodReal2Fft(m_funcID);
      break;
    case 44:
      DosReal2Fft(m_funcID);
      break;
    case 45:
      DowReal2Fft(m_funcID);
      break;
    case 46:
      DodReal2FftNip(m_funcID);
      break;
    case 47:
      DosReal2FftNip(m_funcID);
      break;
    case 48:
      DowReal2FftNip(m_funcID);
      break;
    case 49:
      DodCcs2Fft(m_funcID);
      break;
    case 50:
      DosCcs2Fft(m_funcID);
      break;
    case 51:
      DowCcs2Fft(m_funcID);
      break;
    case 52:
      DodCcs2FftNip(m_funcID);
      break;
    case 53:
      DosCcs2FftNip(m_funcID);
      break;
    case 54:
      DowCcs2FftNip(m_funcID);
      break;
    case 55:
      DodDct(m_funcID);
      break;
    case 56:
      DosDct(m_funcID);
      break;
    case 57:
      DowDct(m_funcID);
      break;
    case 58:
      DodbFir(m_funcID);
      break;
    case 59:
      DosbFir(m_funcID);
      break;
    case 60:
      DowbFir(m_funcID);
      break;
    case 61:
      DodWtDecompose(m_funcID);
      break;
    case 62:
      DosWtDecompose(m_funcID);
      break;
    case 63:
      DowWtDecompose(m_funcID);
      break;
    case 64:
      DodWtReconstruct(m_funcID);
      break;
    case 65:
      DosWtReconstruct(m_funcID);
      break;
    case 66:
      DowWtReconstruct(m_funcID);
      break;
    case 67:
      DozConv(m_funcID);
      break;
    case 68:
      DocConv(m_funcID);
      break;
    case 69:
      DodConv(m_funcID);
      break;
    case 70:
      DosConv(m_funcID);
      break;
    case 71:
      DowConv(m_funcID);
      break;
    case 72:
      DozdConv(m_funcID);
      break;
    case 73:
      DodzConv(m_funcID);
      break;
    case 74:
      DocsConv(m_funcID);
      break;
    case 75:
      DoscConv(m_funcID);
      break;
    case 76:
      DodConv2D(m_funcID);
      break;
    case 77:
      DosConv2D(m_funcID);
      break;
    case 78:
      DowConv2D(m_funcID);
      break;
    case 79:
      DodFilter2D(m_funcID);
      break;
    case 80:
      DosFilter2D(m_funcID);
      break;
    case 81:
      DowFilter2D(m_funcID);
      break;
    case 82:
      DoTestFunc(m_funcID);
      break;
    }
  } // automode

  if(GetControlFP() != _control87(0,0))
  {
    AfxMessageBox("Warning: math coprocessor control word is changed");
  }

  CATCH(CMyException,exception)
  exception->ReportError();
  AND_CATCH_ALL
  THROW("Unexpected exception in DoTest()");
  END_CATCH_ALL
  return;
} // CTestObj::DoTest()


void CTestObj::DozDft(int index)
{
  TRACE("-> CTestObj::DozDft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzDftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CzDftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzDftData(TRUE);
    dataTst[i] = new CzDftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zDftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zDftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DozDft\n");

  return;
} // CTestObj::DozDft()


void CTestObj::DocDft(int index)
{
  TRACE("-> CTestObj::DocDft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcDftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CcDftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcDftData(TRUE);
    dataTst[i] = new CcDftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(cDftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(cDftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DocDft\n");

  return;
} // CTestObj::DocDft()


void CTestObj::DovDft(int index)
{
  TRACE("-> CTestObj::DovDft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CvDftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CvDftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CvDftData(TRUE);
    dataTst[i] = new CvDftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(vDftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(vDftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DovDft\n");

  return;
} // CTestObj::DovDft()


void CTestObj::DosbAdd3(int index)
{
  TRACE("-> CTestObj::DosbAdd3\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsbAdd3Data*> dataOrg;
  CTypedPtrArray<CPtrArray,CsbAdd3Data*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsbAdd3Data(TRUE);
    dataTst[i] = new CsbAdd3Data(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sbAdd3ThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sbAdd3ThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosbAdd3\n");

  return;
} // CTestObj::DosbAdd3()


void CTestObj::DocbAdd3(int index)
{
  TRACE("-> CTestObj::DocbAdd3\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcbAdd3Data*> dataOrg;
  CTypedPtrArray<CPtrArray,CcbAdd3Data*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcbAdd3Data(TRUE);
    dataTst[i] = new CcbAdd3Data(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(cbAdd3ThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(cbAdd3ThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DocbAdd3\n");

  return;
} // CTestObj::DocbAdd3()


void CTestObj::DodbAdd3(int index)
{
  TRACE("-> CTestObj::DodbAdd3\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdbAdd3Data*> dataOrg;
  CTypedPtrArray<CPtrArray,CdbAdd3Data*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdbAdd3Data(TRUE);
    dataTst[i] = new CdbAdd3Data(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dbAdd3ThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dbAdd3ThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodbAdd3\n");

  return;
} // CTestObj::DodbAdd3()


void CTestObj::DozbAdd3(int index)
{
  TRACE("-> CTestObj::DozbAdd3\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzbAdd3Data*> dataOrg;
  CTypedPtrArray<CPtrArray,CzbAdd3Data*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzbAdd3Data(TRUE);
    dataTst[i] = new CzbAdd3Data(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zbAdd3ThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zbAdd3ThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DozbAdd3\n");

  return;
} // CTestObj::DozbAdd3()


void CTestObj::DozFft(int index)
{
  TRACE("-> CTestObj::DozFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CzFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzFftData(TRUE);
    dataTst[i] = new CzFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DozFft\n");

  return;
} // CTestObj::DozFft()


void CTestObj::DocFft(int index)
{
  TRACE("-> CTestObj::DocFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CcFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcFftData(TRUE);
    dataTst[i] = new CcFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(cFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(cFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);
    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DocFft\n");

  return;
} // CTestObj::DocFft()


void CTestObj::DovFft(int index)
{
  TRACE("-> CTestObj::DovFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CvFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CvFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CvFftData(TRUE);
    dataTst[i] = new CvFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(vFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(vFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);
    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DovFft\n");

  return;
} // CTestObj::DovFft()


void CTestObj::DozrFft(int index)
{
  TRACE("-> CTestObj::DozrFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzrFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CzrFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzrFftData(TRUE);
    dataTst[i] = new CzrFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zrFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zrFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetReDstArray(),
      dataTst[i]->GetReDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetImDstArray(),
      dataTst[i]->GetImDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DozrFft\n");

  return;
} // CTestObj::DozrFft()


void CTestObj::DocrFft(int index)
{
  TRACE("-> CTestObj::DocrFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcrFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CcrFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcrFftData(TRUE);
    dataTst[i] = new CcrFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(crFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(crFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetReDstArray(),
      dataTst[i]->GetReDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetImDstArray(),
      dataTst[i]->GetImDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("-> CTestObj::DocrFft\n");

  return;
} // CTestObj::DocrFft()


void CTestObj::DovrFft(int index)
{
  TRACE("-> CTestObj::DovrFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CvrFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CvrFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CvrFftData(TRUE);
    dataTst[i] = new CvrFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(vrFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(vrFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetReDstArray(),
      dataTst[i]->GetReDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetImDstArray(),
      dataTst[i]->GetImDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DovrFft\n");

  return;
} // CTestObj::DovrFft()


void CTestObj::DozFftNip(int index)
{
  TRACE("-> CTestObj::DozFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CzFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzFftNipData(TRUE);
    dataTst[i] = new CzFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DozFftNip\n");

  return;
} // CTestObj::DozFftNip()


void CTestObj::DocFftNip(int index)
{
  TRACE("-> CTestObj::DocFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CcFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcFftNipData(TRUE);
    dataTst[i] = new CcFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(cFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(cFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DocFftNip\n");

  return;
} // CTestObj::DocFftNip()


void CTestObj::DovFftNip(int index)
{
  TRACE("-> CTestObj::DovFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CvFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CvFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CvFftNipData(TRUE);
    dataTst[i] = new CvFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(vFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(vFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DovFftNip\n");

  return;
} // CTestObj::DovFftNip()


void CTestObj::DozrFftNip(int index)
{
  TRACE("-> CTestObj::DozrFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzrFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CzrFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzrFftNipData(TRUE);
    dataTst[i] = new CzrFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zrFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zrFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetReDstArray(),
      dataTst[i]->GetReDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetImDstArray(),
      dataTst[i]->GetImDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("-> CTestObj::DozrFftNip\n");

  return;
} // CTestObj::DozrFftNip()


void CTestObj::DocrFftNip(int index)
{
  TRACE("-> CTestObj::DocrFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcrFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CcrFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcrFftNipData(TRUE);
    dataTst[i] = new CcrFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(crFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(crFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetReDstArray(),
      dataTst[i]->GetReDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetImDstArray(),
      dataTst[i]->GetImDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("-> CTestObj::DocrFftNip\n");

  return;
} // CTestObj::DocrFftNip()


void CTestObj::DovrFftNip(int index)
{
  TRACE("-> CTestObj::DovrFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CvrFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CvrFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CvrFftNipData(TRUE);
    dataTst[i] = new CvrFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(vrFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(vrFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetReDstArray(),
      dataTst[i]->GetReDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetImDstArray(),
      dataTst[i]->GetImDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DovrFftNip\n");

  return;
} // CTestObj::DovrFftNip()


void CTestObj::DodRealFftl(int index)
{
  TRACE("-> CTestObj::DodRealFftl\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdRealFftlData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdRealFftlData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdRealFftlData(TRUE);
    dataTst[i] = new CdRealFftlData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dRealFftlThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dRealFftlThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodRealFftl\n");

  return;
} // CTestObj::DodRealFftl()


void CTestObj::DosRealFftl(int index)
{
  TRACE("-> CTestObj::DosRealFftl\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsRealFftlData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsRealFftlData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsRealFftlData(TRUE);
    dataTst[i] = new CsRealFftlData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sRealFftlThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sRealFftlThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosRealFftl\n");

  return;
} // CTestObj::DosRealFftl()


void CTestObj::DowRealFftl(int index)
{
  TRACE("-> CTestObj::DowRealFftl\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwRealFftlData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwRealFftlData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwRealFftlData(TRUE);
    dataTst[i] = new CwRealFftlData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wRealFftlThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wRealFftlThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowRealFftl\n");

  return;
} // CTestObj::DowRealFftl()


void CTestObj::DodRealFftlNip(int index)
{
  TRACE("-> CTestObj::DodRealFftlNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdRealFftlNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdRealFftlNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdRealFftlNipData(TRUE);
    dataTst[i] = new CdRealFftlNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dRealFftlNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dRealFftlNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodRealFftlNip\n");

  return;
} // CTestObj::DodRealFftlNip()


void CTestObj::DosRealFftlNip(int index)
{
  TRACE("-> CTestObj::DosRealFftlNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsRealFftlNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsRealFftlNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsRealFftlNipData(TRUE);
    dataTst[i] = new CsRealFftlNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sRealFftlNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sRealFftlNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosRealFftlNip\n");

  return;
} // CTestObj::DosRealFftlNip()


void CTestObj::DowRealFftlNip(int index)
{
  TRACE("-> CTestObj::DowRealFftlNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwRealFftlNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwRealFftlNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwRealFftlNipData(TRUE);
    dataTst[i] = new CwRealFftlNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wRealFftlNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wRealFftlNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowRealFftlNip\n");

  return;
} // CTestObj::DowRealFftlNip()


void CTestObj::DodCcsFftl(int index)
{
  TRACE("-> CTestObj::DodCcsFftl\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdCcsFftlData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdCcsFftlData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdCcsFftlData(TRUE);
    dataTst[i] = new CdCcsFftlData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dCcsFftlThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dCcsFftlThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodCcsFftl\n");

  return;
} // CTestObj::DodCcsFftl()


void CTestObj::DosCcsFftl(int index)
{
  TRACE("-> CTestObj::DosCcsFftl\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsCcsFftlData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsCcsFftlData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsCcsFftlData(TRUE);
    dataTst[i] = new CsCcsFftlData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sCcsFftlThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sCcsFftlThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosCcsFftl\n");

  return;
} // CTestObj::DosccsFftl()


void CTestObj::DowCcsFftl(int index)
{
  TRACE("-> CTestObj::DowCcsFftl\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwCcsFftlData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwCcsFftlData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwCcsFftlData(TRUE);
    dataTst[i] = new CwCcsFftlData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wCcsFftlThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wCcsFftlThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowCcsFftl\n");

  return;
} // CTestObj::DowCcsFftl()


void CTestObj::DodCcsFftlNip(int index)
{
  TRACE("-> CTestObj::DodCcsFftlNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdCcsFftlNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdCcsFftlNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdCcsFftlNipData(TRUE);
    dataTst[i] = new CdCcsFftlNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dCcsFftlNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dCcsFftlNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodCcsFftlNip\n");

  return;
} // CTestObj::DodCcsFftlNip()


void CTestObj::DosCcsFftlNip(int index)
{
  TRACE("-> CTestObj::DosCcsFftlNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsCcsFftlNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsCcsFftlNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsCcsFftlNipData(TRUE);
    dataTst[i] = new CsCcsFftlNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sCcsFftlNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sCcsFftlNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosCcsFftlNip\n");

  return;
} // CTestObj::DosCcsFftlNip()


void CTestObj::DowCcsFftlNip(int index)
{
  TRACE("-> CTestObj::DowCcsFftlNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwCcsFftlNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwCcsFftlNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwCcsFftlNipData(TRUE);
    dataTst[i] = new CwCcsFftlNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wCcsFftlNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wCcsFftlNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowCcsFftlNip\n");

  return;
} // CTestObj::DowCcsFftlNip()


void CTestObj::DodRealFft(int index)
{
  TRACE("-> CTestObj::DodRealFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdRealFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdRealFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdRealFftData(TRUE);
    dataTst[i] = new CdRealFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dRealFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dRealFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    CdRealFftData* ptr1 = dataOrg[i];
    CdRealFftData* ptr2 = dataTst[i];
    delete ptr1;
    delete ptr2;
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodRealFft\n");

  return;
} // CTestObj::DodRealFft()


void CTestObj::DosRealFft(int index)
{
  TRACE("-> CTestObj::DosRealFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsRealFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsRealFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsRealFftData(TRUE);
    dataTst[i] = new CsRealFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sRealFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sRealFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosRealFft\n");

  return;
} // CTestObj::DosRealFft()


void CTestObj::DowRealFft(int index)
{
  TRACE("-> CTestObj::DowRealFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwRealFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwRealFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwRealFftData(TRUE);
    dataTst[i] = new CwRealFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wRealFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wRealFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowRealFft\n");

  return;
} // CTestObj::DowRealFft()


void CTestObj::DodRealFftNip(int index)
{
  TRACE("-> CTestObj::DodRealFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdRealFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdRealFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdRealFftNipData(TRUE);
    dataTst[i] = new CdRealFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dRealFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dRealFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodRealFftNip\n");

  return;
} // CTestObj::DodRealFftNip()


void CTestObj::DosRealFftNip(int index)
{
  TRACE("-> CTestObj::DosRealFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsRealFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsRealFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsRealFftNipData(TRUE);
    dataTst[i] = new CsRealFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sRealFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sRealFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosRealFftNip\n");

  return;
} // CTestObj::DosRealFftNip()


void CTestObj::DowRealFftNip(int index)
{
  TRACE("-> CTestObj::DowRealFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwRealFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwRealFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwRealFftNipData(TRUE);
    dataTst[i] = new CwRealFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wRealFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wRealFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowRealFftNip\n");

  return;
} // CTestObj::DowRealFftNip()


void CTestObj::DodCcsFft(int index)
{
  TRACE("-> CTestObj::DodCcsFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdCcsFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdCcsFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdCcsFftData(TRUE);
    dataTst[i] = new CdCcsFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dCcsFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dCcsFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodCcsFft\n");

  return;
} // CTestObj::DodCcsFft()


void CTestObj::DosCcsFft(int index)
{
  TRACE("-> CTestObj::DosCcsFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsCcsFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsCcsFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsCcsFftData(TRUE);
    dataTst[i] = new CsCcsFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sCcsFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sCcsFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosCcsFft\n");

  return;
} // CTestObj::DosccsFft()


void CTestObj::DowCcsFft(int index)
{
  TRACE("-> CTestObj::DowCcsFft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwCcsFftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwCcsFftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwCcsFftData(TRUE);
    dataTst[i] = new CwCcsFftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wCcsFftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wCcsFftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowCcsFft\n");

  return;
} // CTestObj::DowCcsFft()


void CTestObj::DodCcsFftNip(int index)
{
  TRACE("-> CTestObj::DodCcsFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdCcsFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdCcsFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdCcsFftNipData(TRUE);
    dataTst[i] = new CdCcsFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dCcsFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dCcsFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodCcsFftNip\n");

  return;
} // CTestObj::DodCcsFftNip()


void CTestObj::DosCcsFftNip(int index)
{
  TRACE("-> CTestObj::DosCcsFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsCcsFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsCcsFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsCcsFftNipData(TRUE);
    dataTst[i] = new CsCcsFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sCcsFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sCcsFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosCcsFftNip\n");

  return;
} // CTestObj::DosCcsFftNip()


void CTestObj::DowCcsFftNip(int index)
{
  TRACE("-> CTestObj::DowCcsFftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwCcsFftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwCcsFftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwCcsFftNipData(TRUE);
    dataTst[i] = new CwCcsFftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wCcsFftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wCcsFftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowCcsFftNip\n");

  return;
} // CTestObj::DowCcsFftNip()


void CTestObj::DodReal2Fft(int index)
{
  TRACE("-> CTestObj::DodReal2Fft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdReal2FftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdReal2FftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdReal2FftData(TRUE);
    dataTst[i] = new CdReal2FftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dReal2FftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dReal2FftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodReal2Fft\n");

  return;
} // CTestObj::DodReal2Fft()


void CTestObj::DosReal2Fft(int index)
{
  TRACE("-> CTestObj::DosReal2Fft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsReal2FftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsReal2FftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsReal2FftData(TRUE);
    dataTst[i] = new CsReal2FftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sReal2FftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sReal2FftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosReal2Fft\n");

  return;
} // CTestObj::DosReal2Fft()


void CTestObj::DowReal2Fft(int index)
{
  TRACE("-> CTestObj::DowReal2Fft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwReal2FftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwReal2FftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwReal2FftData(TRUE);
    dataTst[i] = new CwReal2FftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wReal2FftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wReal2FftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowReal2Fft\n");

  return;
} // CTestObj::DowReal2Fft()


void CTestObj::DodReal2FftNip(int index)
{
  TRACE("-> CTestObj::DodReal2FftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdReal2FftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdReal2FftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdReal2FftNipData(TRUE);
    dataTst[i] = new CdReal2FftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dReal2FftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dReal2FftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodReal2FftNip\n");

  return;
} // CTestObj::DodReal2FftNip()


void CTestObj::DosReal2FftNip(int index)
{
  TRACE("-> CTestObj::DosReal2FftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsReal2FftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsReal2FftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsReal2FftNipData(TRUE);
    dataTst[i] = new CsReal2FftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sReal2FftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sReal2FftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosReal2FftNip\n");

  return;
} // CTestObj::DosReal2FftNip()


void CTestObj::DowReal2FftNip(int index)
{
  TRACE("-> CTestObj::DowReal2FftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwReal2FftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwReal2FftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwReal2FftNipData(TRUE);
    dataTst[i] = new CwReal2FftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wReal2FftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wReal2FftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowReal2FftNip\n");

  return;
} // CTestObj::DowReal2FftNip()


void CTestObj::DodCcs2Fft(int index)
{
  TRACE("-> CTestObj::DodCcs2Fft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdCcs2FftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdCcs2FftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdCcs2FftData(TRUE);
    dataTst[i] = new CdCcs2FftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dCcs2FftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dCcs2FftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodCcs2Fft\n");

  return;
} // CTestObj::DodCcs2Fft()


void CTestObj::DosCcs2Fft(int index)
{
  TRACE("-> CTestObj::DosCcs2Fft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsCcs2FftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsCcs2FftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsCcs2FftData(TRUE);
    dataTst[i] = new CsCcs2FftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sCcs2FftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sCcs2FftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosCcs2Fft\n");

  return;
} // CTestObj::DosCcs2Fft()


void CTestObj::DowCcs2Fft(int index)
{
  TRACE("-> CTestObj::DowCcs2Fft\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwCcs2FftData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwCcs2FftData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwCcs2FftData(TRUE);
    dataTst[i] = new CwCcs2FftData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wCcs2FftThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wCcs2FftThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowCcs2Fft\n");

  return;
} // CTestObj::DowCcs2Fft()


void CTestObj::DodCcs2FftNip(int index)
{
  TRACE("-> CTestObj::DodCcs2FftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdCcs2FftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdCcs2FftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdCcs2FftNipData(TRUE);
    dataTst[i] = new CdCcs2FftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dCcs2FftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dCcs2FftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodCcs2FftNip\n");

  return;
} // CTestObj::DodCcs2FftNip()


void CTestObj::DosCcs2FftNip(int index)
{
  TRACE("-> CTestObj::DosCcs2FftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsCcs2FftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsCcs2FftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsCcs2FftNipData(TRUE);
    dataTst[i] = new CsCcs2FftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sCcs2FftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sCcs2FftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosCcs2FftNip\n");

  return;
} // CTestObj::DosCcs2FftNip()


void CTestObj::DowCcs2FftNip(int index)
{
  TRACE("-> CTestObj::DowCcs2FftNip\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwCcs2FftNipData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwCcs2FftNipData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwCcs2FftNipData(TRUE);
    dataTst[i] = new CwCcs2FftNipData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wCcs2FftNipThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wCcs2FftNipThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetxDstArray(),
      dataTst[i]->GetxDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    double norma = dataOrg[i]->Norma(
      dataOrg[i]->GetyDstArray(),
      dataTst[i]->GetyDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1 || norma > 0.1)
    {
      m_numErrors++;
    } else {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowCcs2FftNip\n");

  return;
} // CTestObj::DowCcs2FftNip()


void CTestObj::DodDct(int index)
{
  TRACE("-> CTestObj::DodDct\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdDctData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdDctData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdDctData(TRUE);
    dataTst[i] = new CdDctData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dDctThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dDctThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodDct\n");

  return;
} // CTestObj::DodDct()


void CTestObj::DosDct(int index)
{
  TRACE("-> CTestObj::DosDct\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsDctData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsDctData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsDctData(TRUE);
    dataTst[i] = new CsDctData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sDctThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sDctThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosDct\n");

  return;
} // CTestObj::DosDct()


void CTestObj::DowDct(int index)
{
  TRACE("-> CTestObj::DowDct\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwDctData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwDctData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwDctData(TRUE);
    dataTst[i] = new CwDctData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wDctThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wDctThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowDct\n");

  return;
} // CTestObj::DowDct()


void CTestObj::DodbFir(int index)
{
  TRACE("-> CTestObj::DodbFir\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdFirData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdFirData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdFirData(TRUE);
    dataTst[i] = new CdFirData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dFirThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dFirThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodbFir\n");

  return;
} // CTestObj::DodbFir()


void CTestObj::DosbFir(int index)
{
  TRACE("-> CTestObj::DosbFir\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsFirData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsFirData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsFirData(TRUE);
    dataTst[i] = new CsFirData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sFirThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sFirThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosbFir\n");

  return;
} // CTestObj::DosbFir()


void CTestObj::DowbFir(int index)
{
  TRACE("-> CTestObj::DowbFir\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwFirData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwFirData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwFirData(TRUE);
    dataTst[i] = new CwFirData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wFirThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wFirThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowbFir\n");

  return;
} // CTestObj::DowbFir()


void CTestObj::DodWtDecompose(int index)
{
  TRACE("-> CTestObj::DodWtDecompose\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdWltData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdWltData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdWltData(TRUE);
    dataTst[i] = new CdWltData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dWtDecomposeThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dWtDecomposeThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    int len = 1 << dataOrg[i]->GetDataOrder();
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      len,
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodWtDecompose\n");

  return;
} // CTestObj::DodWtDecompose()


void CTestObj::DosWtDecompose(int index)
{
  TRACE("-> CTestObj::DosWtDecompose\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsWltData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsWltData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsWltData(TRUE);
    dataTst[i] = new CsWltData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sWtDecomposeThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sWtDecomposeThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    int len = 1 << dataOrg[i]->GetDataOrder();
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      len,
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    } else {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosWtDecompose\n");

  return;
} // CTestObj::DosWtDecompose()


void CTestObj::DowWtDecompose(int index)
{
  TRACE("-> CTestObj::DowWtDecompose\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwWltData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwWltData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwWltData(TRUE);
    dataTst[i] = new CwWltData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wWtDecomposeThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wWtDecomposeThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    int len = 1 << dataOrg[i]->GetDataOrder();
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      len,
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowWtDecompose\n");

  return;
} // CTestObj::DowWtDecompose()


void CTestObj::DodWtReconstruct(int index)
{
  TRACE("-> CTestObj::DodWtReconstruct\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdWltData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdWltData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdWltData(TRUE);
    dataTst[i] = new CdWltData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dWtReconstructThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dWtReconstructThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    int len = 1 << dataOrg[i]->GetDataOrder();
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      len,
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodWtReconstruct\n");

  return;
} // CTestObj::DodWtReconstruct()


void CTestObj::DosWtReconstruct(int index)
{
  TRACE("-> CTestObj::DosWtReconstruct\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsWltData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsWltData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsWltData(TRUE);
    dataTst[i] = new CsWltData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sWtReconstructThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sWtReconstructThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    int len = 1 << dataOrg[i]->GetDataOrder();
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      len,
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosWtReconstruct\n");

  return;
} // CTestObj::DosWtReconstruct()


void CTestObj::DowWtReconstruct(int index)
{
  TRACE("-> CTestObj::DowWtReconstruct\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwWltData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwWltData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwWltData(TRUE);
    dataTst[i] = new CwWltData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wWtReconstructThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wWtReconstructThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    int len = 1 << dataOrg[i]->GetDataOrder();
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      len,
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowWtReconstruct\n");

  return;
} // CTestObj::DowWtReconstruct()


void CTestObj::DozConv(int index)
{
  TRACE("-> CTestObj::DozConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CzConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzConvData(TRUE);
    dataTst[i] = new CzConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DozConv\n");

  return;
} // CTestObj::DozConv()


void CTestObj::DocConv(int index)
{
  TRACE("-> CTestObj::DocConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CcConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcConvData(TRUE);
    dataTst[i] = new CcConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(cConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(cConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DocConv\n");

  return;
} // CTestObj::DocConv()


void CTestObj::DodConv(int index)
{
  TRACE("-> CTestObj::DodConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdConvData(TRUE);
    dataTst[i] = new CdConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodConv\n");

  return;
} // CTestObj::DodConv()


void CTestObj::DosConv(int index)
{
  TRACE("-> CTestObj::DosConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsConvData(TRUE);
    dataTst[i] = new CsConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosConv\n");

  return;
} // CTestObj::DosConv()


void CTestObj::DowConv(int index)
{
  TRACE("-> CTestObj::DowConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CwConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwConvData(TRUE);
    dataTst[i] = new CwConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowConv\n");

  return;
} // CTestObj::DowConv()


void CTestObj::DozdConv(int index)
{
  TRACE("-> CTestObj::DozdConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CzdConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CzdConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CzdConvData(TRUE);
    dataTst[i] = new CzdConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(zdConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(zdConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DozdConv\n");

  return;
} // CTestObj::DozdConv()


void CTestObj::DodzConv(int index)
{
  TRACE("-> CTestObj::DodzConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdzConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdzConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdzConvData(TRUE);
    dataTst[i] = new CdzConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dzConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dzConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodzConv\n");

  return;
} // CTestObj::DodzConv()


void CTestObj::DocsConv(int index)
{
  TRACE("-> CTestObj::DocsConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CcsConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CcsConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CcsConvData(TRUE);
    dataTst[i] = new CcsConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(csConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(csConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DocsConv\n");

  return;
} // CTestObj::DocsConv()


void CTestObj::DoscConv(int index)
{
  TRACE("-> CTestObj::DoscConv\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CscConvData*> dataOrg;
  CTypedPtrArray<CPtrArray,CscConvData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CscConvData(TRUE);
    dataTst[i] = new CscConvData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(scConvThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(scConvThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DoscConv\n");

  return;
} // CTestObj::DoscConv()


void CTestObj::DodConv2D(int index)
{
  TRACE("-> CTestObj::DodConv2D\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdConv2DData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdConv2DData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdConv2DData(TRUE);
    dataTst[i] = new CdConv2DData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dConv2DThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dConv2DThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodConv2D\n");

  return;
} // CTestObj::DodConv2D()


void CTestObj::DosConv2D(int index)
{
  TRACE("-> CTestObj::DosConv2D\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsConv2DData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsConv2DData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsConv2DData(TRUE);
    dataTst[i] = new CsConv2DData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sConv2DThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sConv2DThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosConv2D\n");

  return;
} // CTestObj::DosConv2D()


void CTestObj::DowConv2D(int index)
{
  TRACE("-> CTestObj::DowConv2D\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  TRY

  CTypedPtrArray<CPtrArray,CwConv2DData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwConv2DData*> dataTst;

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma         = 0.0;
  m_numErrors     = 0;
  m_numSucces     = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwConv2DData(TRUE);
    dataTst[i] = new CwConv2DData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wConv2DThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wConv2DThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  CATCH(CMyException,exception)

  InterlockedIncrement(&g_numExceptions);
  exception->ReportError();

  AND_CATCH_ALL

  InterlockedIncrement(&g_numExceptions);
  THROW("Unexpected exception in DowConv2D()");

  END_CATCH_ALL

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowConv2D\n");

  return;
} // CTestObj::DowConv2D()


void CTestObj::DodFilter2D(int index)
{
  TRACE("-> CTestObj::DodFilter2D\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CdFilter2DData*> dataOrg;
  CTypedPtrArray<CPtrArray,CdFilter2DData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CdFilter2DData(TRUE);
    dataTst[i] = new CdFilter2DData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(dFilter2DThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(dFilter2DThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    double* dst1 = dataOrg[i]->GetDstArray();
    double* dst2 = dataTst[i]->GetDstArray();
    int     len  = dataOrg[i]->GetDstArrayLength();

    m_norma = dataOrg[i]->Norma(dst1,dst2,len,NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DodFilter2D\n");

  return;
} // CTestObj::DodFilter2D()


void CTestObj::DosFilter2D(int index)
{
  TRACE("-> CTestObj::DosFilter2D\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CsFilter2DData*> dataOrg;
  CTypedPtrArray<CPtrArray,CsFilter2DData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CsFilter2DData(TRUE);
    dataTst[i] = new CsFilter2DData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(sFilter2DThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(sFilter2DThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DosFilter2D\n");

  return;
} // CTestObj::DosFilter2D()


void CTestObj::DowFilter2D(int index)
{
  TRACE("-> CTestObj::DowFilter2D\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  TRY

  CTypedPtrArray<CPtrArray,CwFilter2DData*> dataOrg;
  CTypedPtrArray<CPtrArray,CwFilter2DData*> dataTst;

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma         = 0.0;
  m_numErrors     = 0;
  m_numSucces     = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CwFilter2DData(TRUE);
    dataTst[i] = new CwFilter2DData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(wFilter2DThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(wFilter2DThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetDstArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  CATCH(CMyException,exception)

  exception->ReportError();
  InterlockedIncrement(&g_numExceptions);

  AND_CATCH_ALL

  InterlockedIncrement(&g_numExceptions);
  THROW("Unexpected exception in DowFilter2D()");

  END_CATCH_ALL

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DowFilter2D\n");

  return;
} // CTestObj::DowFilter2D()


void CTestObj::DoTestFunc(int index)
{
  TRACE("-> CTestObj::DoTestFunc\n");

  TRACE("m_numThreads : %d\n",m_numThread);
  TRACE("m_funcID     : %d\n",m_funcID);
  TRACE("m_testMode   : %d\n",m_testMode);

  int    i      = 0;
  DWORD  result = 0;

  CTypedPtrArray<CPtrArray,CTstFnData*> dataOrg;
  CTypedPtrArray<CPtrArray,CTstFnData*> dataTst;

  CNspMtDlg* ptr = reinterpret_cast<CNspMtDlg*>(m_Parent);

  TRY

  dataOrg.SetSize(m_numThread);
  dataTst.SetSize(m_numThread);

  ptr->SetSelected(index);
  ptr->ProgressSetRange(0,m_numThread*8);
  ptr->ProgressSetStep(1);
  ptr->ProgressSetPos(0);

  ptr->SetStrFunc(GetFuncName(m_funcID));

  m_norma     = 0.0;
  m_numErrors = 0;
  m_numSucces = 0;
  g_numExceptions = 0;

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i] = new CTstFnData(TRUE);
    dataTst[i] = new CTstFnData(FALSE);
    *dataTst[i] = *dataOrg[i];
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataOrg[i]->SetThreadObj(CreateThread(tstThreadFunc,dataOrg[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataOrg[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    result = dataOrg[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    dataTst[i]->SetThreadObj(CreateThread(tstThreadFunc,dataTst[i]));
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->ResumeThread();
    THROW_IF(0xFFFFFFFF==result,"ResumeThread failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    result = dataTst[i]->Wait();
    THROW_IF(WAIT_FAILED==result,"WaitForSingleObject failed!");
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    m_norma = dataOrg[i]->Norma(
      dataOrg[i]->GetDstArray(),
      dataTst[i]->GetDstArray(),
      dataOrg[i]->GetArrayLength(),
      NSP_C);

    if(m_norma > 0.1)
    {
      m_numErrors++;
    }
    else
    {
      m_numSucces++;
    }
    ptr->ProgressStepIt();
  }

  for(i = 0; i < m_numThread; i++)
  {
    if(dataOrg[i]->GetOldControlFP() != dataOrg[i]->GetNewControlFP())
    {
      AfxMessageBox("Warning: math coprocessor control word is changed by original thread");
    }
    if(dataTst[i]->GetOldControlFP() != dataTst[i]->GetNewControlFP())
    {
      AfxMessageBox("Warning: math coprocessor control word is changed by test thread");
    }
  }

  if(GetControlFP() != _control87(0,0))
  {
    AfxMessageBox("Warning: math coprocessor control word is changed");
  }

  for(i = 0; i < m_numThread; i++)
  {
    delete dataOrg[i];
    delete dataTst[i];
    ptr->ProgressStepIt();
  }

  dataOrg.RemoveAll();
  dataTst.RemoveAll();

  CATCH(CMyException,exception)

  exception->ReportError();
  InterlockedIncrement(&g_numExceptions);

  AND_CATCH_ALL

  InterlockedIncrement(&g_numExceptions);
  THROW("Unexpected exception in DoTestFunc()");

  END_CATCH_ALL

  ptr->SetNumSucces(m_numSucces);
  ptr->SetNumErrors(m_numErrors);
  ptr->SetNumThread(m_numThread);
  ptr->SetNumExcept(g_numExceptions);

  ptr->ProgressSetPos(0);

  ptr->SetRunStatus(FALSE);

  ReportErrorInAutoMode();

  TRACE("<- CTestObj::DoTestFunc\n");

  return;
} // CTestObj::DoTestFunc()


