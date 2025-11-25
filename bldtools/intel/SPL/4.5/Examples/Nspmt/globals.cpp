
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: Globals.cpp                            $
//    $Revision:: 17                                     $
//    $Modtime:: 6.05.98 18:26            $ $Nokeywords: $
//
//  Created: 17.04.98 17:57:59 by Vladimir V. Dudnik
//
*/


#include <float.h>
#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __TESTOBJ_H__
#include "TestObj.h"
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


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




int g_test_length = 0;
long int g_numExceptions = 0;


#define CHECK_NSP_STATUS_BEFORE(status,func) \
  status = nspGetErrStatus(); \
\
  THROW_IF(NSP_StsOk != status,"Bad NSP status before " #func " call")


#define CHECK_NSP_STATUS_AFTER(status,func) \
  status = nspGetErrStatus(); \
\
  THROW_IF(NSP_StsOk != status,"Bad NSP status after " #func " call")


UINT WorkThread(LPVOID param)
{
  UINT result = 0;

  TRACE("-> WorkThread()\n");

  TRY

  CTestObj* testObj = reinterpret_cast<CTestObj*>(param);

  testObj->DoTest();

  result = 0;

  CATCH(CMyException,exception)

  exception->ReportError();

  result = 1;

  CATCH_ALL

  result = 1;

  END_CATCH_ALL

  TRACE("<- WorkThread()\n");

  return result;
} // TestThread()



//////////////////////////////////////////////////////////////////////////////
//
// TestFunc()
//
//   This is special test function. This function always will
//   generate an error in a multithreading mode because
//   it uses global variable <g_test_length>
//
//

void TestFunc(float* src,float* dst,int len)
{
  g_test_length = len;

  TRACE("-> TestFunc()\n");

  for(int i = 0; i < len; i++)
  {
    int dummy = 0;
    int delay = 10000;

    for(int k = 0; k < delay; k ++)
    {
      dummy++;
    }

    dst[i] = src[g_test_length - i - 1];
  }

  TRACE("<- TestFunc()\n");

  return;
} // TestFunc()


UINT tstThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> tstThreadFunc()\n");

  TRY

  CTstFnData* data = reinterpret_cast<CTstFnData*>(param);

  TRACE("src : 0x%08X\n",data->GetSrcArray());
  TRACE("dst : 0x%08X\n",data->GetDstArray());
  TRACE("len : %d\n",data->GetArrayLength());

  float* src = data->GetSrcArray();
  float* dst = data->GetDstArray();
  int    len = data->GetArrayLength();

  TestFunc(src,dst,len);

  result = 0;

  CATCH_ALL

  InterlockedIncrement(&g_numExceptions);
  result = 3;

  END_CATCH_ALL

  TRACE("<- tstThreadFunc()\n");

  return result;
} // tstThreadFunc()


UINT zDftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> zDftThreadFunc()\n");
  
  try
  {
    CzDftData* data = reinterpret_cast<CzDftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    TRACE("flags  : 0x%08X\n",data->GetzDftFlags());
    
    DCplx* src = data->GetSrcArray();
    DCplx* dst = data->GetDstArray();
    int    flg = data->GetzDftFlags();
    int    len = data->GetArrayLength();
    
    nspzDft(src,dst,len,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }
  
  TRACE("<- zDftThreadFunc()\n");
  
  return result;
} // zDftThreadFunc()


UINT cDftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> cDftThreadFunc()\n");
  
  try
  {
    CcDftData* data = reinterpret_cast<CcDftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    TRACE("flags  : 0x%08X\n",data->GetcDftFlags());
    
    SCplx* src = data->GetSrcArray();
    SCplx* dst = data->GetDstArray();
    int    len = data->GetArrayLength();
    int    flg = data->GetcDftFlags();
    
    nspcDft(src,dst,len,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }
  
  TRACE("<- cDftThreadFunc()\n");
  
  return result;
} // cDftThreadFunc()


UINT vDftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> vDftThreadFunc()\n");
  
  try
  {
    CvDftData* data = reinterpret_cast<CvDftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    TRACE("flags  : 0x%08X\n",data->GetvDftFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    WCplx* src    = data->GetSrcArray();
    WCplx* dst    = data->GetDstArray();
    int    len    = data->GetArrayLength();
    int    flg    = data->GetvDftFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspvDft(src,dst,len,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }
  
  TRACE("<- vDftThreadFunc()\n");
  
  return result;
} // vDftThreadFunc()




UINT sbAdd3ThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sbAdd3ThreadFunc()\n");

  try
  {
    CsbAdd3Data* data = reinterpret_cast<CsbAdd3Data*>(param);
    
    TRACE("srcA   : 0x%08X\n",data->GetSrcAArray());
    TRACE("srcB   : 0x%08X\n",data->GetSrcBArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    
    nspsbAdd3(
      data->GetSrcAArray(),
      data->GetSrcBArray(),
      data->GetDstArray(),
      data->GetArrayLength());

    result = 0;  
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sbAdd3ThreadFunc()\n");

  return result;
} // sbAdd3ThreadFunc()




UINT cbAdd3ThreadFunc(LPVOID param)
{
  UINT      result = 0;
  NSPStatus status = NSP_StsOk;

  TRACE("-> cbAdd3ThreadFunc()\n");

  TRY
    
  CcbAdd3Data* data = reinterpret_cast<CcbAdd3Data*>(param);
    
  TRACE("srcA   : 0x%08X\n",data->GetSrcAArray());
  TRACE("srcB   : 0x%08X\n",data->GetSrcBArray());
  TRACE("dst    : 0x%08X\n",data->GetDstArray());
  TRACE("len    : %d\n",data->GetArrayLength());

  CHECK_NSP_STATUS_BEFORE(status,nspcbAdd3);

  nspcbAdd3(
    data->GetSrcAArray(),
    data->GetSrcBArray(),
    data->GetDstArray(),
    data->GetArrayLength());

  CHECK_NSP_STATUS_AFTER(status,nspcbAdd3);

  result = 0;  

  CATCH(CMyException,exception)

  exception->ReportError();
  result = 3;

  AND_CATCH_ALL

  InterlockedIncrement(&g_numExceptions);
  result = 3;

  END_CATCH

  TRACE("<- cbAdd3ThreadFunc()\n");

  return result;
} // cbAdd3ThreadFunc()




UINT dbAdd3ThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dbAdd3ThreadFunc()\n");

  try
  {
    CdbAdd3Data* data = reinterpret_cast<CdbAdd3Data*>(param);
    
    TRACE("srcA   : 0x%08X\n",data->GetSrcAArray());
    TRACE("srcB   : 0x%08X\n",data->GetSrcBArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    
    nspdbAdd3(
      data->GetSrcAArray(),
      data->GetSrcBArray(),
      data->GetDstArray(),
      data->GetArrayLength());

    result = 0;  
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dbAdd3ThreadFunc()\n");

  return result;
} // dbAdd3ThreadFunc()




UINT zbAdd3ThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> zbAdd3ThreadFunc()\n");

  try
  {
    CzbAdd3Data* data = reinterpret_cast<CzbAdd3Data*>(param);
    
    TRACE("srcA   : 0x%08X\n",data->GetSrcAArray());
    TRACE("srcB   : 0x%08X\n",data->GetSrcBArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    
    nspzbAdd3(
      data->GetSrcAArray(),
      data->GetSrcBArray(),
      data->GetDstArray(),
      data->GetArrayLength());

    result = 0;  
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- zbAdd3ThreadFunc()\n");

  return result;
} // zbAdd3ThreadFunc()




UINT zFftThreadFunc(LPVOID param)
{
  UINT      result = 0;
  NSPStatus status = NSP_StsOk;

  TRACE("-> zFftThreadFunc()\n");

  TRY

  CzFftData* data = reinterpret_cast<CzFftData*>(param);
    
  TRACE("src    : 0x%08X\n",data->GetSrcArray());
  TRACE("order  : %d\n",data->GetOrder());
  TRACE("flags  : 0x%08X\n",data->GetzFftFlags());
    
  DCplx* src   = data->GetSrcArray();
  int    flg   = data->GetzFftFlags();
  int    order = data->GetOrder();

  CHECK_NSP_STATUS_BEFORE(status,nspzFft);

  nspzFft(src,order,flg);

  CHECK_NSP_STATUS_AFTER(status,nspzFft);

  result = 0; 

  CATCH(CMyException,exception)

  exception->ReportError();
  result = 3;

  AND_CATCH_ALL

  InterlockedIncrement(&g_numExceptions);

  result = 3;

  END_CATCH

  TRACE("<- zFftThreadFunc()\n");

  return result;
} // zFftThreadFunc()


UINT cFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> cFftThreadFunc()\n");

  try
  {
    CcFftData* data = reinterpret_cast<CcFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetcFftFlags());
    
    SCplx* src   = data->GetSrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetcFftFlags();
    
    nspcFft(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- cFftThreadFunc()\n");

  return result;
} // cFftThreadFunc()


UINT vFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> vFftThreadFunc()\n");

  try
  {
    CvFftData* data = reinterpret_cast<CvFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetvFftFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    WCplx* src    = data->GetSrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetvFftFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspvFft(src,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- vFftThreadFunc()\n");

  return result;
} // vFftThreadFunc()




UINT zrFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> zrFftThreadFunc()\n");

  try
  {
    CzrFftData* data = reinterpret_cast<CzrFftData*>(param);
    
    TRACE("reSrc  : 0x%08X\n",data->GetReSrcArray());
    TRACE("imSrc  : 0x%08X\n",data->GetImSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetzrFftFlags());
    
    double* reSrc = data->GetReSrcArray();
    double* imSrc = data->GetImSrcArray();
    int     flg   = data->GetzrFftFlags();
    int     order = data->GetOrder();
    
    nspzrFft(reSrc,imSrc,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- zrFftThreadFunc()\n");

  return result;
} // zrFftThreadFunc()


UINT crFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> crFftThreadFunc()\n");

  try
  {
    CcrFftData* data = reinterpret_cast<CcrFftData*>(param);
    
    TRACE("reSrc  : 0x%08X\n",data->GetReSrcArray());
    TRACE("imSrc  : 0x%08X\n",data->GetImSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetcrFftFlags());
    
    float* reSrc = data->GetReSrcArray();
    float* imSrc = data->GetImSrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetcrFftFlags();
    
    nspcrFft(reSrc,imSrc,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- crFftThreadFunc()\n");

  return result;
} // crFftThreadFunc()


UINT vrFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> vrFftThreadFunc()\n");

  try
  {
    CvrFftData* data = reinterpret_cast<CvrFftData*>(param);
    
    TRACE("reSrc  : 0x%08X\n",data->GetReSrcArray());
    TRACE("imSrc  : 0x%08X\n",data->GetImSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetvrFftFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* reSrc  = data->GetReSrcArray();
    short* imSrc  = data->GetImSrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetvrFftFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspvrFft(reSrc,imSrc,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- vrFftThreadFunc()\n");

  return result;
} // vrFftThreadFunc()




UINT zFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> zFftNipThreadFunc()\n");

  try
  {
    CzFftNipData* data = reinterpret_cast<CzFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetzFftNipFlags());
    
    DCplx* src   = data->GetSrcArray();
    DCplx* dst   = data->GetDstArray();
    int    flg   = data->GetzFftNipFlags();
    int    order = data->GetOrder();
    
    nspzFftNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- zFftNipThreadFunc()\n");

  return result;
} // zFftNipThreadFunc()


UINT cFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> cFftNipThreadFunc()\n");

  try
  {
    CcFftNipData* data = reinterpret_cast<CcFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetcFftNipFlags());
    
    SCplx* src   = data->GetSrcArray();
    SCplx* dst   = data->GetDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetcFftNipFlags();
    
    nspcFftNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- cFftNipThreadFunc()\n");

  return result;
} // cFftNipThreadFunc()


UINT vFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> vFftNipThreadFunc()\n");

  try
  {
    CvFftNipData* data = reinterpret_cast<CvFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetvFftNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    WCplx* src    = data->GetSrcArray();
    WCplx* dst    = data->GetDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetvFftNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspvFftNip(src,dst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- vFftNipThreadFunc()\n");

  return result;
} // vFftNipThreadFunc()




UINT zrFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> zrFftNipThreadFunc()\n");

  try
  {
    CzrFftNipData* data = reinterpret_cast<CzrFftNipData*>(param);
    
    TRACE("reSrc  : 0x%08X\n",data->GetReSrcArray());
    TRACE("imSrc  : 0x%08X\n",data->GetImSrcArray());
    TRACE("reDst  : 0x%08X\n",data->GetReDstArray());
    TRACE("imDst  : 0x%08X\n",data->GetImDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetzrFftNipFlags());
    
    double* reSrc = data->GetReSrcArray();
    double* imSrc = data->GetImSrcArray();
    double* reDst = data->GetReDstArray();
    double* imDst = data->GetImDstArray();
    int     flg   = data->GetzrFftNipFlags();
    int     order = data->GetOrder();
    
    nspzrFftNip(reSrc,imSrc,reDst,imDst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- zrFftNipThreadFunc()\n");

  return result;
} // zrFftNipThreadFunc()


UINT crFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> crFftNipThreadFunc()\n");

  try
  {
    CcrFftNipData* data = reinterpret_cast<CcrFftNipData*>(param);
    
    TRACE("reSrc  : 0x%08X\n",data->GetReSrcArray());
    TRACE("imSrc  : 0x%08X\n",data->GetImSrcArray());
    TRACE("reDst  : 0x%08X\n",data->GetReDstArray());
    TRACE("imDst  : 0x%08X\n",data->GetImDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetcrFftNipFlags());
    
    float* reSrc = data->GetReSrcArray();
    float* imSrc = data->GetImSrcArray();
    float* reDst = data->GetReDstArray();
    float* imDst = data->GetImDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetcrFftNipFlags();
    
    nspcrFftNip(reSrc,imSrc,reDst,imDst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- crFftNipThreadFunc()\n");

  return result;
} // crFftNipThreadFunc()


UINT vrFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> vrFftNipThreadFunc()\n");

  try
  {
    CvrFftNipData* data = reinterpret_cast<CvrFftNipData*>(param);
    
    TRACE("reSrc  : 0x%08X\n",data->GetReSrcArray());
    TRACE("imSrc  : 0x%08X\n",data->GetImSrcArray());
    TRACE("reDst  : 0x%08X\n",data->GetReDstArray());
    TRACE("imDst  : 0x%08X\n",data->GetImDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetvrFftNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* reSrc  = data->GetReSrcArray();
    short* imSrc  = data->GetImSrcArray();
    short* reDst  = data->GetReDstArray();
    short* imDst  = data->GetImDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetvrFftNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspvrFftNip(reSrc,imSrc,reDst,imDst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- vrFftNipThreadFunc()\n");

  return result;
} // vrFftNipThreadFunc()


UINT dRealFftlThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dRealFftlThreadFunc()\n");

  try
  {
    CdRealFftlData* data = reinterpret_cast<CdRealFftlData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdRealFftlFlags());
    
    double* src   = data->GetSrcArray();
    int     flg   = data->GetdRealFftlFlags();
    int     order = data->GetOrder();
    
    nspdRealFftl(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dRealFftlThreadFunc()\n");

  return result;
} // dRealFftlThreadFunc()


UINT sRealFftlThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sRealFftlThreadFunc()\n");

  try
  {
    CsRealFftlData* data = reinterpret_cast<CsRealFftlData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsRealFftlFlags());
    
    float* src   = data->GetSrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsRealFftlFlags();
    
    nspsRealFftl(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sRealFftlThreadFunc()\n");

  return result;
} // sRealFftlThreadFunc()


UINT wRealFftlThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wRealFftlThreadFunc()\n");

  try
  {
    CwRealFftlData* data = reinterpret_cast<CwRealFftlData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwRealFftlFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* src    = data->GetSrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwRealFftlFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwRealFftl(src,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wRealFftlThreadFunc()\n");

  return result;
} // wRealFftlThreadFunc()


UINT dRealFftlNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dRealFftlNipThreadFunc()\n");

  try
  {
    CdRealFftlNipData* data = reinterpret_cast<CdRealFftlNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdRealFftlNipFlags());
    
    double* src   = data->GetSrcArray();
    double* dst   = data->GetDstArray();
    int     flg   = data->GetdRealFftlNipFlags();
    int     order = data->GetOrder();
    
    nspdRealFftlNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dRealFftlNipThreadFunc()\n");

  return result;
} // dRealFftlNipThreadFunc()


UINT sRealFftlNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sRealFftlNipThreadFunc()\n");

  try
  {
    CsRealFftlNipData* data = reinterpret_cast<CsRealFftlNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsRealFftlNipFlags());
    
    float* src   = data->GetSrcArray();
    float* dst   = data->GetDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsRealFftlNipFlags();
    
    nspsRealFftlNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sRealFftlNipThreadFunc()\n");

  return result;
} // sRealFftlNipThreadFunc()


UINT wRealFftlNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wRealFftlNipThreadFunc()\n");

  try
  {
    CwRealFftlNipData* data = reinterpret_cast<CwRealFftlNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwRealFftlNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* src    = data->GetSrcArray();
    short* dst    = data->GetDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwRealFftlNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwRealFftlNip(src,dst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wRealFftlNipThreadFunc()\n");

  return result;
} // wRealFftlNipThreadFunc()


UINT dCcsFftlThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dCcsFftlThreadFunc()\n");

  try
  {
    CdCcsFftlData* data = reinterpret_cast<CdCcsFftlData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdCcsFftlFlags());
    
    double* src   = data->GetSrcArray();
    int     flg   = data->GetdCcsFftlFlags();
    int     order = data->GetOrder();
    
    nspdCcsFftl(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dCcsFftlThreadFunc()\n");

  return result;
} // dCcsFftlThreadFunc()


UINT sCcsFftlThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sCcsFftlThreadFunc()\n");

  try
  {
    CsCcsFftlData* data = reinterpret_cast<CsCcsFftlData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsCcsFftlFlags());
    
    float* src   = data->GetSrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsCcsFftlFlags();
    
    nspsCcsFftl(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sCcsFftlThreadFunc()\n");

  return result;
} // sCcsFftlThreadFunc()


UINT wCcsFftlThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wCcsFftlThreadFunc()\n");

  try
  {
    CwCcsFftlData* data = reinterpret_cast<CwCcsFftlData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwCcsFftlFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* src    = data->GetSrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwCcsFftlFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwCcsFftl(src,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wCcsFftlThreadFunc()\n");

  return result;
} // wCcsFftlThreadFunc()


UINT dCcsFftlNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dCcsFftlNipThreadFunc()\n");

  try
  {
    CdCcsFftlNipData* data = reinterpret_cast<CdCcsFftlNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdCcsFftlNipFlags());
    
    double* src   = data->GetSrcArray();
    double* dst   = data->GetDstArray();
    int     flg   = data->GetdCcsFftlNipFlags();
    int     order = data->GetOrder();
    
    nspdCcsFftlNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dCcsFftlNipThreadFunc()\n");

  return result;
} // dCcsFftlNipThreadFunc()


UINT sCcsFftlNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sCcsFftlNipThreadFunc()\n");

  try
  {
    CsCcsFftlNipData* data = reinterpret_cast<CsCcsFftlNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsCcsFftlNipFlags());
    
    float* src   = data->GetSrcArray();
    float* dst   = data->GetDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsCcsFftlNipFlags();
    
    nspsCcsFftlNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sCcsFftlNipThreadFunc()\n");

  return result;
} // sCcsFftlNipThreadFunc()


UINT wCcsFftlNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wCcsFftlNipThreadFunc()\n");

  try
  {
    CwCcsFftlNipData* data = reinterpret_cast<CwCcsFftlNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwCcsFftlNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* src    = data->GetSrcArray();
    short* dst    = data->GetDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwCcsFftlNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwCcsFftlNip(src,dst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wCcsFftlNipThreadFunc()\n");

  return result;
} // wCcsFftlNipThreadFunc()


UINT dRealFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dRealFftThreadFunc()\n");

  try
  {
    CdRealFftData* data = reinterpret_cast<CdRealFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdRealFftFlags());
    
    double* src   = data->GetSrcArray();
    int     flg   = data->GetdRealFftFlags();
    int     order = data->GetOrder();
    
    nspdRealFft(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dRealFftThreadFunc()\n");

  return result;
} // dRealFftThreadFunc()


UINT sRealFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sRealFftThreadFunc()\n");

  try
  {
    CsRealFftData* data = reinterpret_cast<CsRealFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsRealFftFlags());
    
    float* src   = data->GetSrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsRealFftFlags();
    
    nspsRealFft(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sRealFftThreadFunc()\n");

  return result;
} // sRealFftThreadFunc()


UINT wRealFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wRealFftThreadFunc()\n");

  try
  {
    CwRealFftData* data = reinterpret_cast<CwRealFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwRealFftFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* src    = data->GetSrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwRealFftFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwRealFft(src,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wRealFftThreadFunc()\n");

  return result;
} // wRealFftThreadFunc()


UINT dRealFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dRealFftNipThreadFunc()\n");

  try
  {
    CdRealFftNipData* data = reinterpret_cast<CdRealFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdRealFftNipFlags());
    
    double* src   = data->GetSrcArray();
    DCplx*  dst   = data->GetDstArray();
    int     flg   = data->GetdRealFftNipFlags();
    int     order = data->GetOrder();
    
    nspdRealFftNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dRealFftNipThreadFunc()\n");

  return result;
} // dRealFftNipThreadFunc()


UINT sRealFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sRealFftNipThreadFunc()\n");

  try
  {
    CsRealFftNipData* data = reinterpret_cast<CsRealFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsRealFftNipFlags());
    
    float* src   = data->GetSrcArray();
    SCplx* dst   = data->GetDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsRealFftNipFlags();
    
    nspsRealFftNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sRealFftNipThreadFunc()\n");

  return result;
} // sRealFftNipThreadFunc()


UINT wRealFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wRealFftNipThreadFunc()\n");

  try
  {
    CwRealFftNipData* data = reinterpret_cast<CwRealFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwRealFftNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* src    = data->GetSrcArray();
    WCplx* dst    = data->GetDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwRealFftNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwRealFftNip(src,dst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wRealFftNipThreadFunc()\n");

  return result;
} // wRealFftNipThreadFunc()


UINT dCcsFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dCcsFftThreadFunc()\n");

  try
  {
    CdCcsFftData* data = reinterpret_cast<CdCcsFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdCcsFftFlags());
    
    double* src   = data->GetSrcArray();
    int     flg   = data->GetdCcsFftFlags();
    int     order = data->GetOrder();
    
    nspdCcsFft(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dCcsFftThreadFunc()\n");

  return result;
} // dCcsFftThreadFunc()


UINT sCcsFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sCcsFftThreadFunc()\n");

  try
  {
    CsCcsFftData* data = reinterpret_cast<CsCcsFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsCcsFftFlags());
    
    float* src   = data->GetSrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsCcsFftFlags();
    
    nspsCcsFft(src,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sCcsFftThreadFunc()\n");

  return result;
} // sCcsFftThreadFunc()


UINT wCcsFftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wCcsFftThreadFunc()\n");

  try
  {
    CwCcsFftData* data = reinterpret_cast<CwCcsFftData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwCcsFftFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* src    = data->GetSrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwCcsFftFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwCcsFft(src,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wCcsFftThreadFunc()\n");

  return result;
} // wCcsFftThreadFunc()


UINT dCcsFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dCcsFftNipThreadFunc()\n");

  try
  {
    CdCcsFftNipData* data = reinterpret_cast<CdCcsFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdCcsFftNipFlags());
    
    DCplx*  src   = data->GetSrcArray();
    double* dst   = data->GetDstArray();
    int     flg   = data->GetdCcsFftNipFlags();
    int     order = data->GetOrder();
    
    nspdCcsFftNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dCcsFftNipThreadFunc()\n");

  return result;
} // dCcsFftNipThreadFunc()


UINT sCcsFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sCcsFftNipThreadFunc()\n");

  try
  {
    CsCcsFftNipData* data = reinterpret_cast<CsCcsFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsCcsFftNipFlags());
    
    SCplx* src   = data->GetSrcArray();
    float* dst   = data->GetDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsCcsFftNipFlags();
    
    nspsCcsFftNip(src,dst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sCcsFftNipThreadFunc()\n");

  return result;
} // sCcsFftNipThreadFunc()


UINT wCcsFftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wCcsFftNipThreadFunc()\n");

  try
  {
    CwCcsFftNipData* data = reinterpret_cast<CwCcsFftNipData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwCcsFftNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    WCplx* src    = data->GetSrcArray();
    short* dst    = data->GetDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwCcsFftNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwCcsFftNip(src,dst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wCcsFftNipThreadFunc()\n");

  return result;
} // wCcsFftNipThreadFunc()


UINT dReal2FftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dReal2FftThreadFunc()\n");

  try
  {
    CdReal2FftData* data = reinterpret_cast<CdReal2FftData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdReal2FftFlags());
    
    double* xSrc  = data->GetxSrcArray();
    double* ySrc  = data->GetySrcArray();
    int     flg   = data->GetdReal2FftFlags();
    int     order = data->GetOrder();
    
    nspdReal2Fft(xSrc,ySrc,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dReal2FftThreadFunc()\n");

  return result;
} // dReal2FftThreadFunc()


UINT sReal2FftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sReal2FftThreadFunc()\n");

  try
  {
    CsReal2FftData* data = reinterpret_cast<CsReal2FftData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsReal2FftFlags());
    
    float* xSrc  = data->GetxSrcArray();
    float* ySrc  = data->GetySrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsReal2FftFlags();
    
    nspsReal2Fft(xSrc,ySrc,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sReal2FftThreadFunc()\n");

  return result;
} // sReal2FftThreadFunc()


UINT wReal2FftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wReal2FftThreadFunc()\n");

  try
  {
    CwReal2FftData* data = reinterpret_cast<CwReal2FftData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwReal2FftFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* xSrc   = data->GetxSrcArray();
    short* ySrc   = data->GetySrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwReal2FftFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwReal2Fft(xSrc,ySrc,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wReal2FftThreadFunc()\n");

  return result;
} // wReal2FftThreadFunc()


UINT dReal2FftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dReal2FftNipThreadFunc()\n");

  try
  {
    CdReal2FftNipData* data = reinterpret_cast<CdReal2FftNipData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("xDst   : 0x%08X\n",data->GetxDstArray());
    TRACE("yDst   : 0x%08X\n",data->GetyDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdReal2FftNipFlags());
    
    double* xSrc = data->GetxSrcArray();
    double* ySrc = data->GetySrcArray();
    DCplx*  xDst = data->GetxDstArray();
    DCplx*  yDst = data->GetyDstArray();
    int     flg   = data->GetdReal2FftNipFlags();
    int     order = data->GetOrder();
    
    nspdReal2FftNip(xSrc,xDst,ySrc,yDst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dReal2FftNipThreadFunc()\n");

  return result;
} // dReal2FftNipThreadFunc()


UINT sReal2FftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sReal2FftNipThreadFunc()\n");

  try
  {
    CsReal2FftNipData* data = reinterpret_cast<CsReal2FftNipData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("xDst   : 0x%08X\n",data->GetxDstArray());
    TRACE("yDst   : 0x%08X\n",data->GetyDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsReal2FftNipFlags());
    
    float* xSrc  = data->GetxSrcArray();
    float* ySrc  = data->GetySrcArray();
    SCplx* xDst  = data->GetxDstArray();
    SCplx* yDst  = data->GetyDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsReal2FftNipFlags();
    
    nspsReal2FftNip(xSrc,xDst,ySrc,yDst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sReal2FftNipThreadFunc()\n");

  return result;
} // sReal2FftNipThreadFunc()


UINT wReal2FftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wReal2FftNipThreadFunc()\n");

  try
  {
    CwReal2FftNipData* data = reinterpret_cast<CwReal2FftNipData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("xDst   : 0x%08X\n",data->GetxDstArray());
    TRACE("yDst   : 0x%08X\n",data->GetyDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwReal2FftNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* xSrc   = data->GetxSrcArray();
    short* ySrc   = data->GetySrcArray();
    WCplx* xDst   = data->GetxDstArray();
    WCplx* yDst   = data->GetyDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwReal2FftNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwReal2FftNip(xSrc,xDst,ySrc,yDst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wReal2FftNipThreadFunc()\n");

  return result;
} // wReal2FftNipThreadFunc()


UINT dCcs2FftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dCcs2FftThreadFunc()\n");

  try
  {
    CdCcs2FftData* data = reinterpret_cast<CdCcs2FftData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdCcs2FftFlags());
    
    double* xSrc  = data->GetxSrcArray();
    double* ySrc  = data->GetySrcArray();
    int     flg   = data->GetdCcs2FftFlags();
    int     order = data->GetOrder();
    
    nspdCcs2Fft(xSrc,ySrc,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dCcs2FftThreadFunc()\n");

  return result;
} // dCcs2FftThreadFunc()


UINT sCcs2FftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sCcs2FftThreadFunc()\n");

  try
  {
    CsCcs2FftData* data = reinterpret_cast<CsCcs2FftData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsCcs2FftFlags());
    
    float* xSrc  = data->GetxSrcArray();
    float* ySrc  = data->GetySrcArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsCcs2FftFlags();
    
    nspsCcs2Fft(xSrc,ySrc,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sCcs2FftThreadFunc()\n");

  return result;
} // sCcs2FftThreadFunc()


UINT wCcs2FftThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wCcs2FftThreadFunc()\n");

  try
  {
    CwCcs2FftData* data = reinterpret_cast<CwCcs2FftData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwCcs2FftFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    short* xSrc   = data->GetxSrcArray();
    short* ySrc   = data->GetySrcArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwCcs2FftFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwCcs2Fft(xSrc,ySrc,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wCcs2FftThreadFunc()\n");

  return result;
} // wCcs2FftThreadFunc()


UINT dCcs2FftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dCcs2FftNipThreadFunc()\n");

  try
  {
    CdCcs2FftNipData* data = reinterpret_cast<CdCcs2FftNipData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("xDst   : 0x%08X\n",data->GetxDstArray());
    TRACE("yDst   : 0x%08X\n",data->GetyDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetdCcs2FftNipFlags());
    
    DCplx*  xSrc = data->GetxSrcArray();
    DCplx*  ySrc = data->GetySrcArray();
    double* xDst = data->GetxDstArray();
    double* yDst = data->GetyDstArray();
    int     flg   = data->GetdCcs2FftNipFlags();
    int     order = data->GetOrder();
    
    nspdCcs2FftNip(xSrc,xDst,ySrc,yDst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dCcs2FftNipThreadFunc()\n");

  return result;
} // dCcs2FftNipThreadFunc()


UINT sCcs2FftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sCcs2FftNipThreadFunc()\n");

  try
  {
    CsCcs2FftNipData* data = reinterpret_cast<CsCcs2FftNipData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("xDst   : 0x%08X\n",data->GetxDstArray());
    TRACE("yDst   : 0x%08X\n",data->GetyDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetsCcs2FftNipFlags());
    
    SCplx* xSrc  = data->GetxSrcArray();
    SCplx* ySrc  = data->GetySrcArray();
    float* xDst  = data->GetxDstArray();
    float* yDst  = data->GetyDstArray();
    int    order = data->GetOrder();
    int    flg   = data->GetsCcs2FftNipFlags();
    
    nspsCcs2FftNip(xSrc,xDst,ySrc,yDst,order,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sCcs2FftNipThreadFunc()\n");

  return result;
} // sCcs2FftNipThreadFunc()


UINT wCcs2FftNipThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wCcs2FftNipThreadFunc()\n");

  try
  {
    CwCcs2FftNipData* data = reinterpret_cast<CwCcs2FftNipData*>(param);
    
    TRACE("xSrc   : 0x%08X\n",data->GetxSrcArray());
    TRACE("ySrc   : 0x%08X\n",data->GetySrcArray());
    TRACE("xDst   : 0x%08X\n",data->GetxDstArray());
    TRACE("yDst   : 0x%08X\n",data->GetyDstArray());
    TRACE("order  : %d\n",data->GetOrder());
    TRACE("flags  : 0x%08X\n",data->GetwCcs2FftNipFlags());
    TRACE("mode   : 0x%08X\n",data->GetScaleMode());
    TRACE("factor : 0x%08X\n",data->GetScaleFactor());
    
    WCplx* xSrc   = data->GetxSrcArray();
    WCplx* ySrc   = data->GetySrcArray();
    short* xDst   = data->GetxDstArray();
    short* yDst   = data->GetyDstArray();
    int    order  = data->GetOrder();
    int    flg    = data->GetwCcs2FftNipFlags();
    int    mode   = data->GetScaleMode();
    int    factor = data->GetScaleFactor();
    
    nspwCcs2FftNip(xSrc,xDst,ySrc,yDst,order,flg,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wCcs2FftNipThreadFunc()\n");

  return result;
} // wCcs2FftNipThreadFunc()


UINT dDctThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dDctThreadFunc()\n");

  try
  {
    CdDctData* data = reinterpret_cast<CdDctData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    TRACE("flags  : 0x%08X\n",data->GetdDctFlags());
    
    double* src = data->GetSrcArray();
    double* dst = data->GetDstArray();
    int     flg = data->GetdDctFlags();
    int     len = data->GetArrayLength();
    
    nspdDct(src,dst,len,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dDctThreadFunc()\n");

  return result;
} // dDctThreadFunc()


UINT sDctThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sDctThreadFunc()\n");

  try
  {
    CsDctData* data = reinterpret_cast<CsDctData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    TRACE("flags  : 0x%08X\n",data->GetsDctFlags());
    
    float* src = data->GetSrcArray();
    float* dst = data->GetDstArray();
    int    len = data->GetArrayLength();
    int    flg = data->GetsDctFlags();
    
    nspsDct(src,dst,len,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sDctThreadFunc()\n");

  return result;
} // sDctThreadFunc()


UINT wDctThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wDctThreadFunc()\n");

  try
  {
    CwDctData* data = reinterpret_cast<CwDctData*>(param);
    
    TRACE("src    : 0x%08X\n",data->GetSrcArray());
    TRACE("dst    : 0x%08X\n",data->GetDstArray());
    TRACE("len    : %d\n",data->GetArrayLength());
    TRACE("flags  : 0x%08X\n",data->GetwDctFlags());
    
    short* src    = data->GetSrcArray();
    short* dst    = data->GetDstArray();
    int    len    = data->GetArrayLength();
    int    flg    = data->GetwDctFlags();
    
    nspwDct(src,dst,len,flg);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wDctThreadFunc()\n");

  return result;
} // wDctThreadFunc()


UINT dFirThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dFirThreadFunc()\n");

  try
  {
    CdFirData* data = reinterpret_cast<CdFirData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("len    : %d\n",     data->GetArrayLength());
    TRACE("state  : 0x%08X\n", data->GetFirState());
    
    double*      src   = data->GetSrcArray();
    double*      dst   = data->GetDstArray();
    NSPFirState* state = data->GetFirState();
    int          len   = data->GetArrayLength();
    
    nspdbFir(state,src,dst,len);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dFirThreadFunc()\n");

  return result;
} // dFirThreadFunc()


UINT sFirThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sFirThreadFunc()\n");

  try
  {
    CsFirData* data = reinterpret_cast<CsFirData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("len    : %d\n",     data->GetArrayLength());
    TRACE("state  : 0x%08X\n", data->GetFirState());
    
    float*       src   = data->GetSrcArray();
    float*       dst   = data->GetDstArray();
    NSPFirState* state = data->GetFirState();
    int          len   = data->GetArrayLength();
    
    nspsbFir(state,src,dst,len);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sFirThreadFunc()\n");

  return result;
} // sFirThreadFunc()


UINT wFirThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wFirThreadFunc()\n");

  try
  {
    CwFirData* data = reinterpret_cast<CwFirData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("len    : %d\n",     data->GetArrayLength());
    TRACE("state  : 0x%08X\n", data->GetFirState());
    TRACE("mode   : 0x%08X\n", data->GetScaleMode());
    TRACE("factor : 0x%08X\n", data->GetScaleFactor());
    
    short*       src    = data->GetSrcArray();
    short*       dst    = data->GetDstArray();
    NSPFirState* state  = data->GetFirState();
    int          len    = data->GetArrayLength();
    int          mode   = data->GetScaleMode();
    int          factor = data->GetScaleFactor();
    
    nspwbFir(state,src,dst,len,mode,&factor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wFirThreadFunc()\n");

  return result;
} // wFirThreadFunc()


UINT dWtDecomposeThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dWtDecomposeThreadFunc()\n");

  try
  {
    CdWltData* data = reinterpret_cast<CdWltData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("state  : 0x%08X\n", data->GetWtState());
    
    double*     src   = data->GetSrcArray();
    double*     dst   = data->GetDstArray();
    NSPWtState* state = data->GetWtState();
    
    nspdWtDecompose(state,src,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dWtDecomposeThreadFunc()\n");

  return result;
} // dWtDecomposeThreadFunc()


UINT sWtDecomposeThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sWtDecomposeThreadFunc()\n");

  try
  {
    CsWltData* data = reinterpret_cast<CsWltData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("state  : 0x%08X\n", data->GetWtState());
    
    float*      src   = data->GetSrcArray();
    float*      dst   = data->GetDstArray();
    NSPWtState* state = data->GetWtState();
    
    nspsWtDecompose(state,src,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sWtDecomposeThreadFunc()\n");

  return result;
} // sWtDecomposeThreadFunc()


UINT wWtDecomposeThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wWtDecomposeThreadFunc()\n");

  try
  {
    CwWltData* data = reinterpret_cast<CwWltData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("state  : 0x%08X\n", data->GetWtState());
    
    short*      src   = data->GetSrcArray();
    short*      dst   = data->GetDstArray();
    NSPWtState* state = data->GetWtState();
    
    nspwWtDecompose(state,src,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wWtDecomposeThreadFunc()\n");

  return result;
} // wWtDecomposeThreadFunc()


UINT dWtReconstructThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dWtReconstructThreadFunc()\n");

  try
  {
    CdWltData* data = reinterpret_cast<CdWltData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("state  : 0x%08X\n", data->GetWtState());
    
    double*     src   = data->GetSrcArray();
    double*     dst   = data->GetDstArray();
    NSPWtState* state = data->GetWtState();
    
    nspdWtReconstruct(state,src,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dWtReconstructThreadFunc()\n");

  return result;
} // dWtReconstructThreadFunc()


UINT sWtReconstructThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sWtReconstructThreadFunc()\n");

  try
  {
    CsWltData* data = reinterpret_cast<CsWltData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("state  : 0x%08X\n", data->GetWtState());
    
    float*      src   = data->GetSrcArray();
    float*      dst   = data->GetDstArray();
    NSPWtState* state = data->GetWtState();
    
    nspsWtReconstruct(state,src,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sWtReconstructThreadFunc()\n");

  return result;
} // sWtReconstructThreadFunc()


UINT wWtReconstructThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wWtReconstructThreadFunc()\n");

  try
  {
    CwWltData* data = reinterpret_cast<CwWltData*>(param);
    
    TRACE("src    : 0x%08X\n", data->GetSrcArray());
    TRACE("dst    : 0x%08X\n", data->GetDstArray());
    TRACE("state  : 0x%08X\n", data->GetWtState());
    
    short*      src   = data->GetSrcArray();
    short*      dst   = data->GetDstArray();
    NSPWtState* state = data->GetWtState();
    
    nspwWtReconstruct(state,src,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wWtReconstructThreadFunc()\n");

  return result;
} // wWtReconstructThreadFunc()


UINT zConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> zConvThreadFunc()\n");

  try
  {
    CzConvData* data = reinterpret_cast<CzConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    DCplx* xSrc = data->GetxSrcArray();
    DCplx* hSrc = data->GethSrcArray();
    DCplx* dst  = data->GetDstArray();
    int    xLen = data->GetxLen();
    int    hLen = data->GethLen();
    
    nspzConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- zConvThreadFunc()\n");

  return result;
} // zConvThreadFunc()


UINT cConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> ConvThreadFunc()\n");

  try
  {
    CcConvData* data = reinterpret_cast<CcConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    SCplx* xSrc = data->GetxSrcArray();
    SCplx* hSrc = data->GethSrcArray();
    SCplx* dst  = data->GetDstArray();
    int    xLen = data->GetxLen();
    int    hLen = data->GethLen();
    
    nspcConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- ConvThreadFunc()\n");

  return result;
} // cConvThreadFunc()


UINT dConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dConvThreadFunc()\n");

  try
  {
    CdConvData* data = reinterpret_cast<CdConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    double* xSrc = data->GetxSrcArray();
    double* hSrc = data->GethSrcArray();
    double* dst  = data->GetDstArray();
    int     xLen = data->GetxLen();
    int     hLen = data->GethLen();
    
    nspdConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dConvThreadFunc()\n");

  return result;
} // dConvThreadFunc()


UINT sConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sConvThreadFunc()\n");

  try
  {
    CsConvData* data = reinterpret_cast<CsConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    float* xSrc = data->GetxSrcArray();
    float* hSrc = data->GethSrcArray();
    float* dst  = data->GetDstArray();
    int    xLen = data->GetxLen();
    int    hLen = data->GethLen();
    
    nspsConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sConvThreadFunc()\n");

  return result;
} // sConvThreadFunc()


UINT wConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wConvThreadFunc()\n");

  try
  {
    CwConvData* data = reinterpret_cast<CwConvData*>(param);
    
    TRACE("xSrc        : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc        : 0x%08X\n",data->GethSrcArray());
    TRACE("dst         : 0x%08X\n",data->GetDstArray());
    TRACE("xLen        : 0x%08X\n",data->GetxLen());
    TRACE("hLen        : 0x%08X\n",data->GethLen());
    TRACE("ScaleMode   : 0x%08X\n",data->GetScaleMode());
    TRACE("ScaleFactor : 0x%08X\n",data->GetScaleFactor());
    
    short* xSrc        = data->GetxSrcArray();
    short* hSrc        = data->GethSrcArray();
    short* dst         = data->GetDstArray();
    int    xLen        = data->GetxLen();
    int    hLen        = data->GethLen();
    int    ScaleMode   = data->GetScaleMode();
    int    ScaleFactor = data->GetScaleFactor();
    
    nspwConv(xSrc,xLen,hSrc,hLen,dst,ScaleMode,&ScaleFactor);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- wConvThreadFunc()\n");

  return result;
} // wConvThreadFunc()


UINT zdConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> zdConvThreadFunc()\n");

  try
  {
    CzdConvData* data = reinterpret_cast<CzdConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    DCplx*  xSrc = data->GetxSrcArray();
    double* hSrc = data->GethSrcArray();
    DCplx*  dst  = data->GetDstArray();
    int     xLen = data->GetxLen();
    int     hLen = data->GethLen();
    
    nspzdConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- zdConvThreadFunc()\n");

  return result;
} // zdConvThreadFunc()


UINT dzConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dzConvThreadFunc()\n");

  try
  {
    CdzConvData* data = reinterpret_cast<CdzConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    double* xSrc = data->GetxSrcArray();
    DCplx*  hSrc = data->GethSrcArray();
    DCplx*  dst  = data->GetDstArray();
    int     xLen = data->GetxLen();
    int     hLen = data->GethLen();
    
    nspdzConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dzConvThreadFunc()\n");

  return result;
} // dzConvThreadFunc()


UINT csConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> csConvThreadFunc()\n");

  try
  {
    CcsConvData* data = reinterpret_cast<CcsConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    SCplx* xSrc = data->GetxSrcArray();
    float* hSrc = data->GethSrcArray();
    SCplx* dst  = data->GetDstArray();
    int    xLen = data->GetxLen();
    int    hLen = data->GethLen();
    
    nspcsConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- csConvThreadFunc()\n");

  return result;
} // csConvThreadFunc()


UINT scConvThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> scConvThreadFunc()\n");

  try
  {
    CscConvData* data = reinterpret_cast<CscConvData*>(param);
    
    TRACE("xSrc : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc : 0x%08X\n",data->GethSrcArray());
    TRACE("dst  : 0x%08X\n",data->GetDstArray());
    TRACE("xLen : 0x%08X\n",data->GetxLen());
    TRACE("hLen : 0x%08X\n",data->GethLen());
    
    float* xSrc = data->GetxSrcArray();
    SCplx* hSrc = data->GethSrcArray();
    SCplx* dst  = data->GetDstArray();
    int    xLen = data->GetxLen();
    int    hLen = data->GethLen();
    
    nspscConv(xSrc,xLen,hSrc,hLen,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- scConvThreadFunc()\n");

  return result;
} // scConvThreadFunc()


UINT dConv2DThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dConv2DThreadFunc()\n");

  try
  {
    CdConv2DData* data = reinterpret_cast<CdConv2DData*>(param);
    
    TRACE("xSrc  : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc  : 0x%08X\n",data->GethSrcArray());
    TRACE("dst   : 0x%08X\n",data->GetDstArray());
    TRACE("xCols : 0x%08X\n",data->GetxCols());
    TRACE("xRows : 0x%08X\n",data->GetxRows());
    TRACE("hCols : 0x%08X\n",data->GethCols());
    TRACE("hRows : 0x%08X\n",data->GethRows());
    
    double* xSrc  = data->GetxSrcArray();
    double* hSrc  = data->GethSrcArray();
    double* dst   = data->GetDstArray();
    int     xCols = data->GetxCols();
    int     xRows = data->GetxRows();
    int     hCols = data->GethCols();
    int     hRows = data->GethRows();
    
    nspdConv2D(xSrc,xCols,xRows,hSrc,hCols,hRows,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dConv2DThreadFunc()\n");

  return result;
} // dConv2DThreadFunc()


UINT sConv2DThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sConv2DThreadFunc()\n");

  try
  {
    CsConv2DData* data = reinterpret_cast<CsConv2DData*>(param);
    
    TRACE("xSrc  : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc  : 0x%08X\n",data->GethSrcArray());
    TRACE("dst   : 0x%08X\n",data->GetDstArray());
    TRACE("xCols : 0x%08X\n",data->GetxCols());
    TRACE("xRows : 0x%08X\n",data->GetxRows());
    TRACE("hCols : 0x%08X\n",data->GethCols());
    TRACE("hRows : 0x%08X\n",data->GethRows());
    
    float* xSrc  = data->GetxSrcArray();
    float* hSrc  = data->GethSrcArray();
    float* dst   = data->GetDstArray();
    int    xCols = data->GetxCols();
    int    xRows = data->GetxRows();
    int    hCols = data->GethCols();
    int    hRows = data->GethRows();
    
    nspsConv2D(xSrc,xCols,xRows,hSrc,hCols,hRows,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sConv2DThreadFunc()\n");

  return result;
} // sConv2DThreadFunc()


UINT wConv2DThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> wConv2DThreadFunc()\n");

  TRY

  CwConv2DData* data = reinterpret_cast<CwConv2DData*>(param);

  TRACE("xSrc        : 0x%08X\n",data->GetxSrcArray());
  TRACE("hSrc        : 0x%08X\n",data->GethSrcArray());
  TRACE("dst         : 0x%08X\n",data->GetDstArray());
  TRACE("xCols       : 0x%08X\n",data->GetxCols());
  TRACE("xRows       : 0x%08X\n",data->GetxRows());
  TRACE("hCols       : 0x%08X\n",data->GethCols());
  TRACE("hRows       : 0x%08X\n",data->GethRows());
  TRACE("ScaleMode   : 0x%08X\n",data->GetScaleMode());
  TRACE("ScaleFactor : 0x%08X\n",data->GetScaleFactor());

  short* xSrc        = data->GetxSrcArray();
  short* hSrc        = data->GethSrcArray();
  short* dst         = data->GetDstArray();
  int    xCols       = data->GetxCols();
  int    xRows       = data->GetxRows();
  int    hCols       = data->GethCols();
  int    hRows       = data->GethRows();
  int    ScaleMode   = data->GetScaleMode();
  int    ScaleFactor = data->GetScaleFactor();

  nspwConv2D(xSrc,xCols,xRows,hSrc,hCols,hRows,dst,ScaleMode,&ScaleFactor);

  result = 0;

  CATCH_ALL

  InterlockedIncrement(&g_numExceptions);
  result = 3;

  END_CATCH_ALL

  TRACE("<- wConv2DThreadFunc()\n");

  return result;
} // wConv2DThreadFunc()


UINT dFilter2DThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> dFilter2DThreadFunc()\n");

  try
  {
    CdFilter2DData* data = reinterpret_cast<CdFilter2DData*>(param);
    
    TRACE("xSrc  : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc  : 0x%08X\n",data->GethSrcArray());
    TRACE("dst   : 0x%08X\n",data->GetDstArray());
    TRACE("xCols : 0x%08X\n",data->GetxCols());
    TRACE("xRows : 0x%08X\n",data->GetxRows());
    TRACE("hCols : 0x%08X\n",data->GethCols());
    TRACE("hRows : 0x%08X\n",data->GethRows());
    
    double* xSrc  = data->GetxSrcArray();
    double* hSrc  = data->GethSrcArray();
    double* dst   = data->GetDstArray();
    int     xCols = data->GetxCols();
    int     xRows = data->GetxRows();
    int     hCols = data->GethCols();
    int     hRows = data->GethRows();
    
    nspdFilter2D(xSrc,xCols,xRows,hSrc,hCols,hRows,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- dFilter2DThreadFunc()\n");

  return result;
} // dFilter2DThreadFunc()


UINT sFilter2DThreadFunc(LPVOID param)
{
  UINT result = 0;

  TRACE("-> sFilter2DThreadFunc()\n");

  try
  {
    CsFilter2DData* data = reinterpret_cast<CsFilter2DData*>(param);
    
    TRACE("xSrc  : 0x%08X\n",data->GetxSrcArray());
    TRACE("hSrc  : 0x%08X\n",data->GethSrcArray());
    TRACE("dst   : 0x%08X\n",data->GetDstArray());
    TRACE("xCols : 0x%08X\n",data->GetxCols());
    TRACE("xRows : 0x%08X\n",data->GetxRows());
    TRACE("hCols : 0x%08X\n",data->GethCols());
    TRACE("hRows : 0x%08X\n",data->GethRows());
    
    float* xSrc  = data->GetxSrcArray();
    float* hSrc  = data->GethSrcArray();
    float* dst   = data->GetDstArray();
    int    xCols = data->GetxCols();
    int    xRows = data->GetxRows();
    int    hCols = data->GethCols();
    int    hRows = data->GethRows();
    
    nspsFilter2D(xSrc,xCols,xRows,hSrc,hCols,hRows,dst);

    result = 0;
  }

  catch(...)
  {
    InterlockedIncrement(&g_numExceptions);
    result = 3;
  }

  TRACE("<- sFilter2DThreadFunc()\n");

  return result;
} // sFilter2DThreadFunc()


UINT wFilter2DThreadFunc(LPVOID param)
{
  UINT      result = 0;
  NSPStatus status = NSP_StsOk;

  TRACE("-> wFilter2DThreadFunc()\n");

  TRY

  CwFilter2DData* data = reinterpret_cast<CwFilter2DData*>(param);

  TRACE("xSrc        : 0x%08X\n",data->GetxSrcArray());
  TRACE("hSrc        : 0x%08X\n",data->GethSrcArray());
  TRACE("dst         : 0x%08X\n",data->GetDstArray());
  TRACE("xCols       : 0x%08X\n",data->GetxCols());
  TRACE("xRows       : 0x%08X\n",data->GetxRows());
  TRACE("hCols       : 0x%08X\n",data->GethCols());
  TRACE("hRows       : 0x%08X\n",data->GethRows());
  TRACE("ScaleMode   : 0x%08X\n",data->GetScaleMode());
  TRACE("ScaleFactor : 0x%08X\n",data->GetScaleFactor());

  short* xSrc        = data->GetxSrcArray();
  float* hSrc        = data->GethSrcArray();
  short* dst         = data->GetDstArray();
  int    xCols       = data->GetxCols();
  int    xRows       = data->GetxRows();
  int    hCols       = data->GethCols();
  int    hRows       = data->GethRows();
  int    ScaleMode   = data->GetScaleMode();
  int    ScaleFactor = data->GetScaleFactor();

  CHECK_NSP_STATUS_BEFORE(status,nspwFilter2D);

  nspwFilter2D(xSrc,xCols,xRows,hSrc,hCols,hRows,dst,ScaleMode,&ScaleFactor);

  CHECK_NSP_STATUS_AFTER(status,nspwFilter2D);

  result = 0;

  CATCH_ALL

  InterlockedIncrement(&g_numExceptions);
  result = 3;

  END_CATCH_ALL

  TRACE("<- wFilter2DThreadFunc()\n");

  return result;
} // wFilter2DThreadFunc()

