
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: FftData.cpp                            $
//    $Revision:: 10                                     $
//    $Modtime:: 5.05.98 17:59            $ $Nokeywords: $
//
//  Created: 19.04.98 19:20:06 by Vladimir V. Dudnik
//
*/


#include "StdAfx.h"
#ifndef _NSP_H
#define nsp_UsesAll
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif
#ifndef __FFTDATA_H__
#include "FftData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CzFftData,CTestData)
IMPLEMENT_DYNAMIC(CcFftData,CTestData)
IMPLEMENT_DYNAMIC(CvFftData,CTestData)

IMPLEMENT_DYNAMIC(CzrFftData,CTestData)
IMPLEMENT_DYNAMIC(CcrFftData,CTestData)
IMPLEMENT_DYNAMIC(CvrFftData,CTestData)

IMPLEMENT_DYNAMIC(CzFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CcFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CvFftNipData,CTestData)

IMPLEMENT_DYNAMIC(CzrFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CcrFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CvrFftNipData,CTestData)

IMPLEMENT_DYNAMIC(CdRealFftlData,CTestData)
IMPLEMENT_DYNAMIC(CsRealFftlData,CTestData)
IMPLEMENT_DYNAMIC(CwRealFftlData,CTestData)

IMPLEMENT_DYNAMIC(CdRealFftlNipData,CTestData)
IMPLEMENT_DYNAMIC(CsRealFftlNipData,CTestData)
IMPLEMENT_DYNAMIC(CwRealFftlNipData,CTestData)

IMPLEMENT_DYNAMIC(CdCcsFftlData,CTestData)
IMPLEMENT_DYNAMIC(CsCcsFftlData,CTestData)
IMPLEMENT_DYNAMIC(CwCcsFftlData,CTestData)

IMPLEMENT_DYNAMIC(CdCcsFftlNipData,CTestData)
IMPLEMENT_DYNAMIC(CsCcsFftlNipData,CTestData)
IMPLEMENT_DYNAMIC(CwCcsFftlNipData,CTestData)

IMPLEMENT_DYNAMIC(CdRealFftData,CTestData)
IMPLEMENT_DYNAMIC(CsRealFftData,CTestData)
IMPLEMENT_DYNAMIC(CwRealFftData,CTestData)

IMPLEMENT_DYNAMIC(CdRealFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CsRealFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CwRealFftNipData,CTestData)

IMPLEMENT_DYNAMIC(CdCcsFftData,CTestData)
IMPLEMENT_DYNAMIC(CsCcsFftData,CTestData)
IMPLEMENT_DYNAMIC(CwCcsFftData,CTestData)

IMPLEMENT_DYNAMIC(CdCcsFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CsCcsFftNipData,CTestData)
IMPLEMENT_DYNAMIC(CwCcsFftNipData,CTestData)

IMPLEMENT_DYNAMIC(CdReal2FftData,CTestData)
IMPLEMENT_DYNAMIC(CsReal2FftData,CTestData)
IMPLEMENT_DYNAMIC(CwReal2FftData,CTestData)

IMPLEMENT_DYNAMIC(CdReal2FftNipData,CTestData)
IMPLEMENT_DYNAMIC(CsReal2FftNipData,CTestData)
IMPLEMENT_DYNAMIC(CwReal2FftNipData,CTestData)

IMPLEMENT_DYNAMIC(CdCcs2FftData,CTestData)
IMPLEMENT_DYNAMIC(CsCcs2FftData,CTestData)
IMPLEMENT_DYNAMIC(CwCcs2FftData,CTestData)

IMPLEMENT_DYNAMIC(CdCcs2FftNipData,CTestData)
IMPLEMENT_DYNAMIC(CsCcs2FftNipData,CTestData)
IMPLEMENT_DYNAMIC(CwCcs2FftNipData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
CzFftData::CzFftData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDCplxArray(m_len);
    m_flags = InitzFftFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CzFftData ctor


CzFftData::~CzFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CzFftData dtor




CzFftData& CzFftData::operator=(CzFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetzFftFlags();

  return *this;
} // operator=()




DCplx* CzFftData::GetSrcArray(void)
{
  return m_src;
} // CzFftData::GetSrcArray()


DCplx* CzFftData::GetDstArray(void)
{
  return m_src;
} // CzFftData::GetDstArray()


int CzFftData::GetArrayLength(void)
{
  return m_len;
} // CzFftData::GetArrayLength()


int CzFftData::GetOrder(void)
{
  return m_order;
} // CzFftData::GetOrder()


int CzFftData::GetzFftFlags(void)
{
  return m_flags;
} // CzFftData::GetzFftFlags()


int CzFftData::InitzFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CzFftData::InitzFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CcFftData::CcFftData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateSCplxArray(m_len);
    m_flags = InitcFftFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CcFftData ctor


CcFftData::~CcFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CcFftData dtor




CcFftData& CcFftData::operator=(CcFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetcFftFlags();

  return *this;
} // operator=()




SCplx* CcFftData::GetSrcArray(void)
{
  return m_src;
} // CcFftData::GetSrcArray()


SCplx* CcFftData::GetDstArray(void)
{
  return m_src;
} // CcFftData::GetDstArray()


int CcFftData::GetArrayLength(void)
{
  return m_len;
} // CcFftData::GetArrayLength()


int CcFftData::GetOrder(void)
{
  return m_order;
} // CcFftData::GetOrder()


int CcFftData::GetcFftFlags(void)
{
  return m_flags;
} // CcFftData::GetcFftFlags()


int CcFftData::InitcFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CcFftData::InitcFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CvFftData::CvFftData(BOOL init)
{
  m_src         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateWCplxArray(m_len);
    m_flags       = InitvFftFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
  }

  return;
} // CvFftData ctor


CvFftData::~CvFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CvFftData dtor




CvFftData& CvFftData::operator=(CvFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetvFftFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




WCplx* CvFftData::GetSrcArray(void)
{
  return m_src;
} // CvFftData::GetSrcArray()


WCplx* CvFftData::GetDstArray(void)
{
  return m_src;
} // CvFftData::GetDstArray()


int CvFftData::GetArrayLength(void)
{
  return m_len;
} // CvFftData::GetArrayLength()


int CvFftData::GetOrder(void)
{
  return m_order;
} // CvFftData::GetOrder()


int CvFftData::GetvFftFlags(void)
{
  return m_flags;
} // CvFftData::GetvFftFlags()


int CvFftData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CvFftData::GetScaleMode()


int CvFftData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CvFftData::GetScaleFactor()


int CvFftData::InitvFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CvFftData::InitvFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CzrFftData::CzrFftData(BOOL init)
{
  m_reSrc = NULL;
  m_imSrc = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_reSrc = CreateDoubleArray(m_len);
    m_imSrc = CreateDoubleArray(m_len);
    m_flags = InitzrFftFlags();

    FillArray(m_reSrc,m_len);
    FillArray(m_imSrc,m_len);
  }

  return;
} // CzrFftData ctor


CzrFftData::~CzrFftData()
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  m_reSrc = NULL;
  m_imSrc = NULL;

  return;
} // CzrFftData dtor




CzrFftData& CzrFftData::operator=(CzrFftData& src)
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  m_reSrc = DuplicateArray(src.GetReSrcArray(),src.GetArrayLength());
  m_imSrc = DuplicateArray(src.GetImSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetzrFftFlags();

  return *this;
} // operator=()




double* CzrFftData::GetReSrcArray(void)
{
  return m_reSrc;
} // CzrFftData::GetReSrcArray()


double* CzrFftData::GetImSrcArray(void)
{
  return m_imSrc;
} // CzrFftData::GetImSrcArray()


double* CzrFftData::GetReDstArray(void)
{
  return m_reSrc;
} // CzrFftData::GetReDstArray()


double* CzrFftData::GetImDstArray(void)
{
  return m_imSrc;
} // CzrFftData::GetImDstArray()


int CzrFftData::GetArrayLength(void)
{
  return m_len;
} // CzrFftData::GetArrayLength()


int CzrFftData::GetOrder(void)
{
  return m_order;
} // CzrFftData::GetOrder()


int CzrFftData::GetzrFftFlags(void)
{
  return m_flags;
} // CzrFftData::GetzrFftFlags()


int CzrFftData::InitzrFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CzrFftData::InitzrFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CcrFftData::CcrFftData(BOOL init)
{
  m_reSrc = NULL;
  m_imSrc = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_reSrc = CreateFloatArray(m_len);
    m_imSrc = CreateFloatArray(m_len);
    m_flags = InitcrFftFlags();

    FillArray(m_reSrc,m_len);
    FillArray(m_imSrc,m_len);
  }

  return;
} // CcrFftData ctor


CcrFftData::~CcrFftData()
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  m_reSrc = NULL;
  m_imSrc = NULL;

  return;
} // CcrFftData dtor




CcrFftData& CcrFftData::operator=(CcrFftData& src)
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  m_reSrc = DuplicateArray(src.GetReSrcArray(),src.GetArrayLength());
  m_imSrc = DuplicateArray(src.GetImSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetcrFftFlags();

  return *this;
} // operator=()




float* CcrFftData::GetReSrcArray(void)
{
  return m_reSrc;
} // CcrFftData::GetReSrcArray()


float* CcrFftData::GetImSrcArray(void)
{
  return m_imSrc;
} // CcrFftData::GetImSrcArray()


float* CcrFftData::GetReDstArray(void)
{
  return m_reSrc;
} // CcrFftData::GetReDstArray()


float* CcrFftData::GetImDstArray(void)
{
  return m_imSrc;
} // CcrFftData::GetImDstArray()


int CcrFftData::GetArrayLength(void)
{
  return m_len;
} // CcrFftData::GetArrayLength()


int CcrFftData::GetOrder(void)
{
  return m_order;
} // CcrFftData::GetOrder()


int CcrFftData::GetcrFftFlags(void)
{
  return m_flags;
} // CcrFftData::GetcrFftFlags()


int CcrFftData::InitcrFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CcrFftData::InitcrFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CvrFftData::CvrFftData(BOOL init)
{
  m_reSrc       = NULL;
  m_imSrc       = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_reSrc       = CreateShortArray(m_len);
    m_imSrc       = CreateShortArray(m_len);
    m_flags       = InitvrFftFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_reSrc,m_len);
    FillArray(m_imSrc,m_len);
  }

  return;
} // CvrFftData ctor


CvrFftData::~CvrFftData()
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  m_reSrc = NULL;
  m_imSrc = NULL;

  return;
} // CvrFftData dtor




CvrFftData& CvrFftData::operator=(CvrFftData& src)
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  m_reSrc       = DuplicateArray(src.GetReSrcArray(),src.GetArrayLength());
  m_imSrc       = DuplicateArray(src.GetImSrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetvrFftFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CvrFftData::GetReSrcArray(void)
{
  return m_reSrc;
} // CvrFftData::GetReSrcArray()


short* CvrFftData::GetImSrcArray(void)
{
  return m_imSrc;
} // CvrFftData::GetImSrcArray()


short* CvrFftData::GetReDstArray(void)
{
  return m_reSrc;
} // CvrFftData::GetReDstArray()


short* CvrFftData::GetImDstArray(void)
{
  return m_imSrc;
} // CvrFftData::GetImDstArray()


int CvrFftData::GetArrayLength(void)
{
  return m_len;
} // CvrFftData::GetArrayLength()


int CvrFftData::GetOrder(void)
{
  return m_order;
} // CvrFftData::GetOrder()


int CvrFftData::GetvrFftFlags(void)
{
  return m_flags;
} // CvrFftData::GetvrFftFlags()


int CvrFftData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CvrFftData::GetScaleMode()


int CvrFftData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CvrFftData::GetScaleFactor()


int CvrFftData::InitvrFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CvrFftData::InitvrFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CzFftNipData::CzFftNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDCplxArray(m_len);
    m_dst   = CreateDCplxArray(m_len);
    m_flags = InitzFftNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CzFftNipData ctor


CzFftNipData::~CzFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CzFftNipData dtor




CzFftNipData& CzFftNipData::operator=(CzFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetzFftNipFlags();

  return *this;
} // operator=()




DCplx* CzFftNipData::GetSrcArray(void)
{
  return m_src;
} // CzFftNipData::GetSrcArray()


DCplx* CzFftNipData::GetDstArray(void)
{
  return m_dst;
} // CzFftNipData::GetDstArray()


int CzFftNipData::GetArrayLength(void)
{
  return m_len;
} // CzFftNipData::GetArrayLength()


int CzFftNipData::GetOrder(void)
{
  return m_order;
} // CzFftNipData::GetOrder()


int CzFftNipData::GetzFftNipFlags(void)
{
  return m_flags;
} // CzFftNipData::GetzFftNipFlags()


int CzFftNipData::InitzFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CzFftNipData::InitzFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CcFftNipData::CcFftNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateSCplxArray(m_len);
    m_dst   = CreateSCplxArray(m_len);
    m_flags = InitcFftNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CcFftNipData ctor


CcFftNipData::~CcFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CcFftNipData dtor




CcFftNipData& CcFftNipData::operator=(CcFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetcFftNipFlags();

  return *this;
} // operator=()




SCplx* CcFftNipData::GetSrcArray(void)
{
  return m_src;
} // CcFftNipData::GetSrcArray()


SCplx* CcFftNipData::GetDstArray(void)
{
  return m_dst;
} // CcFftNipData::GetDstArray()


int CcFftNipData::GetArrayLength(void)
{
  return m_len;
} // CcFftNipData::GetArrayLength()


int CcFftNipData::GetOrder(void)
{
  return m_order;
} // CcFftNipData::GetOrder()


int CcFftNipData::GetcFftNipFlags(void)
{
  return m_flags;
} // CcFftNipData::GetcFftNipFlags()


int CcFftNipData::InitcFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CcFftNipData::InitcFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CvFftNipData::CvFftNipData(BOOL init)
{
  m_src         = NULL;
  m_dst         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateWCplxArray(m_len);
    m_dst         = CreateWCplxArray(m_len);
    m_flags       = InitvFftNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CvFftNipData ctor


CvFftNipData::~CvFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CvFftNipData dtor




CvFftNipData& CvFftNipData::operator=(CvFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst         = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetvFftNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




WCplx* CvFftNipData::GetSrcArray(void)
{
  return m_src;
} // CvFftNipData::GetSrcArray()


WCplx* CvFftNipData::GetDstArray(void)
{
  return m_dst;
} // CvFftNipData::GetDstArray()


int CvFftNipData::GetArrayLength(void)
{
  return m_len;
} // CvFftNipData::GetArrayLength()


int CvFftNipData::GetOrder(void)
{
  return m_order;
} // CvFftNipData::GetOrder()


int CvFftNipData::GetvFftNipFlags(void)
{
  return m_flags;
} // CvFftNipData::GetvFftNipFlags()


int CvFftNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CvFftNipData::GetScaleMode()


int CvFftNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CvFftNipData::GetScaleFactor()


int CvFftNipData::InitvFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CvFftNipData::InitvFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CzrFftNipData::CzrFftNipData(BOOL init)
{
  m_reSrc = NULL;
  m_imSrc = NULL;
  m_reDst = NULL;
  m_imDst = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_reSrc = CreateDoubleArray(m_len);
    m_imSrc = CreateDoubleArray(m_len);
    m_reDst = CreateDoubleArray(m_len);
    m_imDst = CreateDoubleArray(m_len);
    m_flags = InitzrFftNipFlags();

    FillArray(m_reSrc,m_len);
    FillArray(m_imSrc,m_len);
    ZeroArray(m_reDst,m_len);
    ZeroArray(m_imDst,m_len);
  }

  return;
} // CzrFftNipData ctor


CzrFftNipData::~CzrFftNipData()
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  if(NULL != m_reDst)
  {
    nspFree(m_reDst);
  }

  if(NULL != m_imDst)
  {
    nspFree(m_imDst);
  }

  m_reSrc = NULL;
  m_imSrc = NULL;
  m_reDst = NULL;
  m_imDst = NULL;

  return;
} // CzrFftNipData dtor




CzrFftNipData& CzrFftNipData::operator=(CzrFftNipData& src)
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  if(NULL != m_reDst)
  {
    nspFree(m_reDst);
  }

  if(NULL != m_imDst)
  {
    nspFree(m_imDst);
  }

  m_reSrc = DuplicateArray(src.GetReSrcArray(),src.GetArrayLength());
  m_imSrc = DuplicateArray(src.GetImSrcArray(),src.GetArrayLength());
  m_reDst = DuplicateArray(src.GetReDstArray(),src.GetArrayLength());
  m_imDst = DuplicateArray(src.GetImDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetzrFftNipFlags();

  return *this;
} // operator=()




double* CzrFftNipData::GetReSrcArray(void)
{
  return m_reSrc;
} // CzrFftNipData::GetReSrcArray()


double* CzrFftNipData::GetImSrcArray(void)
{
  return m_imSrc;
} // CzrFftNipData::GetImSrcArray()


double* CzrFftNipData::GetReDstArray(void)
{
  return m_reDst;
} // CzrFftNipData::GetReDstArray()


double* CzrFftNipData::GetImDstArray(void)
{
  return m_imDst;
} // CzrFftNipData::GetImDstArray()


int CzrFftNipData::GetArrayLength(void)
{
  return m_len;
} // CzrFftNipData::GetArrayLength()


int CzrFftNipData::GetOrder(void)
{
  return m_order;
} // CzrFftNipData::GetOrder()


int CzrFftNipData::GetzrFftNipFlags(void)
{
  return m_flags;
} // CzrFftNipData::GetzrFftNipFlags()


int CzrFftNipData::InitzrFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CzrFftNipData::InitzrFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CcrFftNipData::CcrFftNipData(BOOL init)
{
  m_reSrc = NULL;
  m_imSrc = NULL;
  m_reDst = NULL;
  m_imDst = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_reSrc = CreateFloatArray(m_len);
    m_imSrc = CreateFloatArray(m_len);
    m_reDst = CreateFloatArray(m_len);
    m_imDst = CreateFloatArray(m_len);
    m_flags = InitcrFftNipFlags();

    FillArray(m_reSrc,m_len);
    FillArray(m_imSrc,m_len);
    ZeroArray(m_reDst,m_len);
    ZeroArray(m_imDst,m_len);
  }

  return;
} // CcrFftNipData ctor


CcrFftNipData::~CcrFftNipData()
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  if(NULL != m_reDst)
  {
    nspFree(m_reDst);
  }

  if(NULL != m_imDst)
  {
    nspFree(m_imDst);
  }

  m_reSrc = NULL;
  m_imSrc = NULL;
  m_reDst = NULL;
  m_imDst = NULL;

  return;
} // CcrFftNipData dtor




CcrFftNipData& CcrFftNipData::operator=(CcrFftNipData& src)
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  if(NULL != m_reDst)
  {
    nspFree(m_reDst);
  }

  if(NULL != m_imDst)
  {
    nspFree(m_imDst);
  }

  m_reSrc = DuplicateArray(src.GetReSrcArray(),src.GetArrayLength());
  m_imSrc = DuplicateArray(src.GetImSrcArray(),src.GetArrayLength());
  m_reDst = DuplicateArray(src.GetReDstArray(),src.GetArrayLength());
  m_imDst = DuplicateArray(src.GetImDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetcrFftNipFlags();

  return *this;
} // operator=()




float* CcrFftNipData::GetReSrcArray(void)
{
  return m_reSrc;
} // CcrFftNipData::GetReSrcArray()


float* CcrFftNipData::GetImSrcArray(void)
{
  return m_imSrc;
} // CcrFftNipData::GetImSrcArray()


float* CcrFftNipData::GetReDstArray(void)
{
  return m_reDst;
} // CcrFftNipData::GetReDstArray()


float* CcrFftNipData::GetImDstArray(void)
{
  return m_imDst;
} // CcrFftNipData::GetImDstArray()


int CcrFftNipData::GetArrayLength(void)
{
  return m_len;
} // CcrFftNipData::GetArrayLength()


int CcrFftNipData::GetOrder(void)
{
  return m_order;
} // CcrFftNipData::GetOrder()


int CcrFftNipData::GetcrFftNipFlags(void)
{
  return m_flags;
} // CcrFftNipData::GetcrFftNipFlags()


int CcrFftNipData::InitcrFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CcrFftNipData::InitcrFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CvrFftNipData::CvrFftNipData(BOOL init)
{
  m_reSrc       = NULL;
  m_imSrc       = NULL;
  m_reDst       = NULL;
  m_imDst       = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_reSrc       = CreateShortArray(m_len);
    m_imSrc       = CreateShortArray(m_len);
    m_reDst       = CreateShortArray(m_len);
    m_imDst       = CreateShortArray(m_len);
    m_flags       = InitvrFftNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_reSrc,m_len);
    FillArray(m_imSrc,m_len);
    ZeroArray(m_reDst,m_len);
    ZeroArray(m_imDst,m_len);
  }

  return;
} // CvrFftNipData ctor


CvrFftNipData::~CvrFftNipData()
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  if(NULL != m_reDst)
  {
    nspFree(m_reDst);
  }

  if(NULL != m_imDst)
  {
    nspFree(m_imDst);
  }

  m_reSrc = NULL;
  m_imSrc = NULL;
  m_reDst = NULL;
  m_imDst = NULL;

  return;
} // CvrFftNipData dtor




CvrFftNipData& CvrFftNipData::operator=(CvrFftNipData& src)
{
  if(NULL != m_reSrc)
  {
    nspFree(m_reSrc);
  }

  if(NULL != m_imSrc)
  {
    nspFree(m_imSrc);
  }

  if(NULL != m_reDst)
  {
    nspFree(m_reDst);
  }

  if(NULL != m_imDst)
  {
    nspFree(m_imDst);
  }

  m_reSrc       = DuplicateArray(src.GetReSrcArray(),src.GetArrayLength());
  m_imSrc       = DuplicateArray(src.GetImSrcArray(),src.GetArrayLength());
  m_reDst       = DuplicateArray(src.GetReDstArray(),src.GetArrayLength());
  m_imDst       = DuplicateArray(src.GetImDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetvrFftNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CvrFftNipData::GetReSrcArray(void)
{
  return m_reSrc;
} // CvrFftNipData::GetReSrcArray()


short* CvrFftNipData::GetImSrcArray(void)
{
  return m_imSrc;
} // CvrFftNipData::GetImSrcArray()


short* CvrFftNipData::GetReDstArray(void)
{
  return m_reDst;
} // CvrFftNipData::GetReDstArray()


short* CvrFftNipData::GetImDstArray(void)
{
  return m_imDst;
} // CvrFftNipData::GetImDstArray()


int CvrFftNipData::GetArrayLength(void)
{
  return m_len;
} // CvrFftNipData::GetArrayLength()


int CvrFftNipData::GetOrder(void)
{
  return m_order;
} // CvrFftNipData::GetOrder()


int CvrFftNipData::GetvrFftNipFlags(void)
{
  return m_flags;
} // CvrFftNipData::GetvrFftNipFlags()


int CvrFftNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CvrFftNipData::GetScaleMode()


int CvrFftNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CvrFftNipData::GetScaleFactor()


int CvrFftNipData::InitvrFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CvrFftNipData::InitvrFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdRealFftlData::CdRealFftlData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDoubleArray(m_len);
    m_flags = InitdRealFftlFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CdRealFftlData ctor


CdRealFftlData::~CdRealFftlData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CdRealFftlData dtor




CdRealFftlData& CdRealFftlData::operator=(CdRealFftlData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdRealFftlFlags();

  return *this;
} // operator=()




double* CdRealFftlData::GetSrcArray(void)
{
  return m_src;
} // CdRealFftlData::GetSrcArray()


double* CdRealFftlData::GetDstArray(void)
{
  return m_src;
} // CdRealFftlData::GetDstArray()


int CdRealFftlData::GetArrayLength(void)
{
  return m_len;
} // CdRealFftlData::GetArrayLength()


int CdRealFftlData::GetOrder(void)
{
  return m_order;
} // CdRealFftlData::GetOrder()


int CdRealFftlData::GetdRealFftlFlags(void)
{
  return m_flags;
} // CdRealFftlData::GetdRealFftlFlags()


int CdRealFftlData::InitdRealFftlFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdRealFftlData::InitdRealFftlFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsRealFftlData::CsRealFftlData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateFloatArray(m_len);
    m_flags = InitsRealFftlFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CsRealFftlData ctor


CsRealFftlData::~CsRealFftlData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CsRealFftlData dtor




CsRealFftlData& CsRealFftlData::operator=(CsRealFftlData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsRealFftlFlags();

  return *this;
} // operator=()




float* CsRealFftlData::GetSrcArray(void)
{
  return m_src;
} // CsRealFftlData::GetSrcArray()


float* CsRealFftlData::GetDstArray(void)
{
  return m_src;
} // CsRealFftlData::GetDstArray()


int CsRealFftlData::GetArrayLength(void)
{
  return m_len;
} // CsRealFftlData::GetArrayLength()


int CsRealFftlData::GetOrder(void)
{
  return m_order;
} // CsRealFftlData::GetOrder()


int CsRealFftlData::GetsRealFftlFlags(void)
{
  return m_flags;
} // CsRealFftlData::GetsRealFftlFlags()


int CsRealFftlData::InitsRealFftlFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsRealFftlData::InitsRealFftlFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwRealFftlData::CwRealFftlData(BOOL init)
{
  m_src         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateShortArray(m_len);
    m_flags       = InitwRealFftlFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
  }

  return;
} // CwRealFftlData ctor


CwRealFftlData::~CwRealFftlData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CwRealFftlData dtor




CwRealFftlData& CwRealFftlData::operator=(CwRealFftlData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwRealFftlFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwRealFftlData::GetSrcArray(void)
{
  return m_src;
} // CwRealFftlData::GetSrcArray()


short* CwRealFftlData::GetDstArray(void)
{
  return m_src;
} // CwRealFftlData::GetDstArray()


int CwRealFftlData::GetArrayLength(void)
{
  return m_len;
} // CwRealFftlData::GetArrayLength()


int CwRealFftlData::GetOrder(void)
{
  return m_order;
} // CwRealFftlData::GetOrder()


int CwRealFftlData::GetwRealFftlFlags(void)
{
  return m_flags;
} // CwRealFftlData::GetwRealFftlFlags()


int CwRealFftlData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwRealFftlData::GetScaleMode()


int CwRealFftlData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwRealFftlData::GetScaleFactor()


int CwRealFftlData::InitwRealFftlFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwRealFftlData::InitwRealFftlFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdRealFftlNipData::CdRealFftlNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDoubleArray(m_len);
    m_dst   = CreateDoubleArray(m_len);
    m_flags = InitdRealFftlNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CdRealFftlNipData ctor


CdRealFftlNipData::~CdRealFftlNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CdRealFftlNipData dtor




CdRealFftlNipData& CdRealFftlNipData::operator=(CdRealFftlNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdRealFftlNipFlags();

  return *this;
} // operator=()




double* CdRealFftlNipData::GetSrcArray(void)
{
  return m_src;
} // CdRealFftlNipData::GetSrcArray()


double* CdRealFftlNipData::GetDstArray(void)
{
  return m_dst;
} // CdRealFftlNipData::GetDstArray()


int CdRealFftlNipData::GetArrayLength(void)
{
  return m_len;
} // CdRealFftlNipData::GetArrayLength()


int CdRealFftlNipData::GetOrder(void)
{
  return m_order;
} // CdRealFftlNipData::GetOrder()


int CdRealFftlNipData::GetdRealFftlNipFlags(void)
{
  return m_flags;
} // CdRealFftlNipData::GetdRealFftlNipFlags()


int CdRealFftlNipData::InitdRealFftlNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdRealFftlNipData::InitdRealFftlNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsRealFftlNipData::CsRealFftlNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateFloatArray(m_len);
    m_dst   = CreateFloatArray(m_len);
    m_flags = InitsRealFftlNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CsRealFftlNipData ctor


CsRealFftlNipData::~CsRealFftlNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CsRealFftlNipData dtor




CsRealFftlNipData& CsRealFftlNipData::operator=(CsRealFftlNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsRealFftlNipFlags();

  return *this;
} // operator=()




float* CsRealFftlNipData::GetSrcArray(void)
{
  return m_src;
} // CsRealFftlNipData::GetSrcArray()


float* CsRealFftlNipData::GetDstArray(void)
{
  return m_dst;
} // CsRealFftlNipData::GetDstArray()


int CsRealFftlNipData::GetArrayLength(void)
{
  return m_len;
} // CsRealFftlNipData::GetArrayLength()


int CsRealFftlNipData::GetOrder(void)
{
  return m_order;
} // CsRealFftlNipData::GetOrder()


int CsRealFftlNipData::GetsRealFftlNipFlags(void)
{
  return m_flags;
} // CsRealFftlNipData::GetsRealFftlNipFlags()


int CsRealFftlNipData::InitsRealFftlNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsRealFftlNipData::InitsRealFftlNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwRealFftlNipData::CwRealFftlNipData(BOOL init)
{
  m_src         = NULL;
  m_dst         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateShortArray(m_len);
    m_dst         = CreateShortArray(m_len);
    m_flags       = InitwRealFftlNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CwRealFftlNipData ctor


CwRealFftlNipData::~CwRealFftlNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CwRealFftlNipData dtor




CwRealFftlNipData& CwRealFftlNipData::operator=(CwRealFftlNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst         = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwRealFftlNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwRealFftlNipData::GetSrcArray(void)
{
  return m_src;
} // CwRealFftlNipData::GetSrcArray()


short* CwRealFftlNipData::GetDstArray(void)
{
  return m_dst;
} // CwRealFftlNipData::GetDstArray()


int CwRealFftlNipData::GetArrayLength(void)
{
  return m_len;
} // CwRealFftlNipData::GetArrayLength()


int CwRealFftlNipData::GetOrder(void)
{
  return m_order;
} // CwRealFftlNipData::GetOrder()


int CwRealFftlNipData::GetwRealFftlNipFlags(void)
{
  return m_flags;
} // CwRealFftlNipData::GetwRealFftlNipFlags()


int CwRealFftlNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwRealFftlNipData::GetScaleMode()


int CwRealFftlNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwRealFftlNipData::GetScaleFactor()


int CwRealFftlNipData::InitwRealFftlNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwRealFftlNipData::InitwRealFftlNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdCcsFftlData::CdCcsFftlData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDoubleArray(m_len);
    m_flags = InitdCcsFftlFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CdCcsFftlData ctor


CdCcsFftlData::~CdCcsFftlData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CdCcsFftlData dtor




CdCcsFftlData& CdCcsFftlData::operator=(CdCcsFftlData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdCcsFftlFlags();

  return *this;
} // operator=()




double* CdCcsFftlData::GetSrcArray(void)
{
  return m_src;
} // CdCcsFftlData::GetSrcArray()


double* CdCcsFftlData::GetDstArray(void)
{
  return m_src;
} // CdCcsFftlData::GetDstArray()


int CdCcsFftlData::GetArrayLength(void)
{
  return m_len;
} // CdCcsFftlData::GetArrayLength()


int CdCcsFftlData::GetOrder(void)
{
  return m_order;
} // CdCcsFftlData::GetOrder()


int CdCcsFftlData::GetdCcsFftlFlags(void)
{
  return m_flags;
} // CdCcsFftlData::GetdCcsFftlFlags()


int CdCcsFftlData::InitdCcsFftlFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdCcsFftlData::InitdCcsFftlFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsCcsFftlData::CsCcsFftlData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateFloatArray(m_len);
    m_flags = InitsCcsFftlFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CsCcsFftlData ctor


CsCcsFftlData::~CsCcsFftlData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CsCcsFftlData dtor




CsCcsFftlData& CsCcsFftlData::operator=(CsCcsFftlData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsCcsFftlFlags();

  return *this;
} // operator=()




float* CsCcsFftlData::GetSrcArray(void)
{
  return m_src;
} // CsCcsFftlData::GetSrcArray()


float* CsCcsFftlData::GetDstArray(void)
{
  return m_src;
} // CsCcsFftlData::GetDstArray()


int CsCcsFftlData::GetArrayLength(void)
{
  return m_len;
} // CsCcsFftlData::GetArrayLength()


int CsCcsFftlData::GetOrder(void)
{
  return m_order;
} // CsCcsFftlData::GetOrder()


int CsCcsFftlData::GetsCcsFftlFlags(void)
{
  return m_flags;
} // CsCcsFftlData::GetsCcsFftlFlags()


int CsCcsFftlData::InitsCcsFftlFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsCcsFftlData::InitsCcsFftlFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwCcsFftlData::CwCcsFftlData(BOOL init)
{
  m_src         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateShortArray(m_len);
    m_flags       = InitwCcsFftlFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
  }

  return;
} // CwCcsFftlData ctor


CwCcsFftlData::~CwCcsFftlData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CwCcsFftlData dtor




CwCcsFftlData& CwCcsFftlData::operator=(CwCcsFftlData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwCcsFftlFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwCcsFftlData::GetSrcArray(void)
{
  return m_src;
} // CwCcsFftlData::GetSrcArray()


short* CwCcsFftlData::GetDstArray(void)
{
  return m_src;
} // CwCcsFftlData::GetDstArray()


int CwCcsFftlData::GetArrayLength(void)
{
  return m_len;
} // CwCcsFftlData::GetArrayLength()


int CwCcsFftlData::GetOrder(void)
{
  return m_order;
} // CwCcsFftlData::GetOrder()


int CwCcsFftlData::GetwCcsFftlFlags(void)
{
  return m_flags;
} // CwCcsFftlData::GetwCcsFftlFlags()


int CwCcsFftlData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwCcsFftlData::GetScaleMode()


int CwCcsFftlData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwCcsFftlData::GetScaleFactor()


int CwCcsFftlData::InitwCcsFftlFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwCcsFftlData::InitwCcsFftlFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdCcsFftlNipData::CdCcsFftlNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDoubleArray(m_len);
    m_dst   = CreateDoubleArray(m_len);
    m_flags = InitdCcsFftlNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CdCcsFftlNipData ctor


CdCcsFftlNipData::~CdCcsFftlNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CdCcsFftlNipData dtor




CdCcsFftlNipData& CdCcsFftlNipData::operator=(CdCcsFftlNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdCcsFftlNipFlags();

  return *this;
} // operator=()




double* CdCcsFftlNipData::GetSrcArray(void)
{
  return m_src;
} // CdCcsFftlNipData::GetSrcArray()


double* CdCcsFftlNipData::GetDstArray(void)
{
  return m_dst;
} // CdCcsFftlNipData::GetDstArray()


int CdCcsFftlNipData::GetArrayLength(void)
{
  return m_len;
} // CdCcsFftlNipData::GetArrayLength()


int CdCcsFftlNipData::GetOrder(void)
{
  return m_order;
} // CdCcsFftlNipData::GetOrder()


int CdCcsFftlNipData::GetdCcsFftlNipFlags(void)
{
  return m_flags;
} // CdCcsFftlNipData::GetdCcsFftlNipFlags()


int CdCcsFftlNipData::InitdCcsFftlNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdCcsFftlNipData::InitdCcsFftlNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsCcsFftlNipData::CsCcsFftlNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateFloatArray(m_len);
    m_dst   = CreateFloatArray(m_len);
    m_flags = InitsCcsFftlNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CsCcsFftlNipData ctor


CsCcsFftlNipData::~CsCcsFftlNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CsCcsFftlNipData dtor




CsCcsFftlNipData& CsCcsFftlNipData::operator=(CsCcsFftlNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsCcsFftlNipFlags();

  return *this;
} // operator=()




float* CsCcsFftlNipData::GetSrcArray(void)
{
  return m_src;
} // CsCcsFftlNipData::GetSrcArray()


float* CsCcsFftlNipData::GetDstArray(void)
{
  return m_dst;
} // CsCcsFftlNipData::GetDstArray()


int CsCcsFftlNipData::GetArrayLength(void)
{
  return m_len;
} // CsCcsFftlNipData::GetArrayLength()


int CsCcsFftlNipData::GetOrder(void)
{
  return m_order;
} // CsCcsFftlNipData::GetOrder()


int CsCcsFftlNipData::GetsCcsFftlNipFlags(void)
{
  return m_flags;
} // CsCcsFftlNipData::GetsCcsFftlNipFlags()


int CsCcsFftlNipData::InitsCcsFftlNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsCcsFftlNipData::InitsCcsFftlNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwCcsFftlNipData::CwCcsFftlNipData(BOOL init)
{
  m_src         = NULL;
  m_dst         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateShortArray(m_len);
    m_dst         = CreateShortArray(m_len);
    m_flags       = InitwCcsFftlNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CwCcsFftlNipData ctor


CwCcsFftlNipData::~CwCcsFftlNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CwCcsFftlNipData dtor




CwCcsFftlNipData& CwCcsFftlNipData::operator=(CwCcsFftlNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst         = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwCcsFftlNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwCcsFftlNipData::GetSrcArray(void)
{
  return m_src;
} // CwCcsFftlNipData::GetSrcArray()


short* CwCcsFftlNipData::GetDstArray(void)
{
  return m_dst;
} // CwCcsFftlNipData::GetDstArray()


int CwCcsFftlNipData::GetArrayLength(void)
{
  return m_len;
} // CwCcsFftlNipData::GetArrayLength()


int CwCcsFftlNipData::GetOrder(void)
{
  return m_order;
} // CwCcsFftlNipData::GetOrder()


int CwCcsFftlNipData::GetwCcsFftlNipFlags(void)
{
  return m_flags;
} // CwCcsFftlNipData::GetwCcsFftlNipFlags()


int CwCcsFftlNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwCcsFftlNipData::GetScaleMode()


int CwCcsFftlNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwCcsFftlNipData::GetScaleFactor()


int CwCcsFftlNipData::InitwCcsFftlNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwCcsFftlNipData::InitwCcsFftlNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdRealFftData::CdRealFftData(BOOL init)
{
  TRACE("-> ctor CdRealFftData\n");

  m_src   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_src   = CreateDoubleArray(m_len);
    TRACE("allocate %d bytes at 0x%08X for m_src\n",
      m_len*sizeof(double),m_src);
    m_flags = InitdRealFftFlags();

    FillArray(m_src,m_len);
  }

  TRACE("<- ctor CdRealFftData\n");

  return;
} // CdRealFftData ctor


CdRealFftData::~CdRealFftData()
{
  TRACE("-> dtor CdRealFftData\n");

  if(NULL != m_src)
  {
    TRACE("freeing memory at 0x%08X\n",m_src);
    nspFree(m_src);
    m_src = NULL;
  }

  TRACE("<- dtor CdRealFftData\n");

  return;
} // CdRealFftData dtor




CdRealFftData& CdRealFftData::operator=(CdRealFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
    m_src = NULL;
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdRealFftFlags();

  return *this;
} // operator=()




double* CdRealFftData::GetSrcArray(void)
{
  return m_src;
} // CdRealFftData::GetSrcArray()


double* CdRealFftData::GetDstArray(void)
{
  return m_src;
} // CdRealFftData::GetDstArray()


int CdRealFftData::GetArrayLength(void)
{
  return m_len;
} // CdRealFftData::GetArrayLength()


int CdRealFftData::GetOrder(void)
{
  return m_order;
} // CdRealFftData::GetOrder()


int CdRealFftData::GetdRealFftFlags(void)
{
  return m_flags;
} // CdRealFftData::GetdRealFftFlags()


int CdRealFftData::InitdRealFftFlags(void)
{
  TRACE("-> CdRealFftData::InitdRealFftFlags()\n");

  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  TRACE("<- CdRealFftData::InitdRealFftFlags()\n");

  return flg;
} // CdRealFftData::InitdRealFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsRealFftData::CsRealFftData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateFloatArray(m_len);
    m_flags = InitsRealFftFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CsRealFftData ctor


CsRealFftData::~CsRealFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CsRealFftData dtor




CsRealFftData& CsRealFftData::operator=(CsRealFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsRealFftFlags();

  return *this;
} // operator=()




float* CsRealFftData::GetSrcArray(void)
{
  return m_src;
} // CsRealFftData::GetSrcArray()


float* CsRealFftData::GetDstArray(void)
{
  return m_src;
} // CsRealFftData::GetDstArray()


int CsRealFftData::GetArrayLength(void)
{
  return m_len;
} // CsRealFftData::GetArrayLength()


int CsRealFftData::GetOrder(void)
{
  return m_order;
} // CsRealFftData::GetOrder()


int CsRealFftData::GetsRealFftFlags(void)
{
  return m_flags;
} // CsRealFftData::GetsRealFftFlags()


int CsRealFftData::InitsRealFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsRealFftData::InitsRealFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwRealFftData::CwRealFftData(BOOL init)
{
  m_src         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateShortArray(m_len);
    m_flags       = InitwRealFftFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
  }

  return;
} // CwRealFftData ctor


CwRealFftData::~CwRealFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CwRealFftData dtor




CwRealFftData& CwRealFftData::operator=(CwRealFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwRealFftFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwRealFftData::GetSrcArray(void)
{
  return m_src;
} // CwRealFftData::GetSrcArray()


short* CwRealFftData::GetDstArray(void)
{
  return m_src;
} // CwRealFftData::GetDstArray()


int CwRealFftData::GetArrayLength(void)
{
  return m_len;
} // CwRealFftData::GetArrayLength()


int CwRealFftData::GetOrder(void)
{
  return m_order;
} // CwRealFftData::GetOrder()


int CwRealFftData::GetwRealFftFlags(void)
{
  return m_flags;
} // CwRealFftData::GetwRealFftFlags()


int CwRealFftData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwRealFftData::GetScaleMode()


int CwRealFftData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwRealFftData::GetScaleFactor()


int CwRealFftData::InitwRealFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwRealFftData::InitwRealFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdRealFftNipData::CdRealFftNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDoubleArray(m_len);
    m_dst   = CreateDCplxArray(m_len);
    m_flags = InitdRealFftNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CdRealFftNipData ctor


CdRealFftNipData::~CdRealFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CdRealFftNipData dtor




CdRealFftNipData& CdRealFftNipData::operator=(CdRealFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdRealFftNipFlags();

  return *this;
} // operator=()




double* CdRealFftNipData::GetSrcArray(void)
{
  return m_src;
} // CdRealFftNipData::GetSrcArray()


DCplx* CdRealFftNipData::GetDstArray(void)
{
  return m_dst;
} // CdRealFftNipData::GetDstArray()


int CdRealFftNipData::GetArrayLength(void)
{
  return m_len;
} // CdRealFftNipData::GetArrayLength()


int CdRealFftNipData::GetOrder(void)
{
  return m_order;
} // CdRealFftNipData::GetOrder()


int CdRealFftNipData::GetdRealFftNipFlags(void)
{
  return m_flags;
} // CdRealFftNipData::GetdRealFftNipFlags()


int CdRealFftNipData::InitdRealFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdRealFftNipData::InitdRealFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsRealFftNipData::CsRealFftNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateFloatArray(m_len);
    m_dst   = CreateSCplxArray(m_len);
    m_flags = InitsRealFftNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CsRealFftNipData ctor


CsRealFftNipData::~CsRealFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CsRealFftNipData dtor




CsRealFftNipData& CsRealFftNipData::operator=(CsRealFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsRealFftNipFlags();

  return *this;
} // operator=()




float* CsRealFftNipData::GetSrcArray(void)
{
  return m_src;
} // CsRealFftNipData::GetSrcArray()


SCplx* CsRealFftNipData::GetDstArray(void)
{
  return m_dst;
} // CsRealFftNipData::GetDstArray()


int CsRealFftNipData::GetArrayLength(void)
{
  return m_len;
} // CsRealFftNipData::GetArrayLength()


int CsRealFftNipData::GetOrder(void)
{
  return m_order;
} // CsRealFftNipData::GetOrder()


int CsRealFftNipData::GetsRealFftNipFlags(void)
{
  return m_flags;
} // CsRealFftNipData::GetsRealFftNipFlags()


int CsRealFftNipData::InitsRealFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsRealFftNipData::InitsRealFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwRealFftNipData::CwRealFftNipData(BOOL init)
{
  m_src         = NULL;
  m_dst         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateShortArray(m_len);
    m_dst         = CreateWCplxArray(m_len);
    m_flags       = InitwRealFftNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CwRealFftNipData ctor


CwRealFftNipData::~CwRealFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CwRealFftNipData dtor




CwRealFftNipData& CwRealFftNipData::operator=(CwRealFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst         = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwRealFftNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwRealFftNipData::GetSrcArray(void)
{
  return m_src;
} // CwRealFftNipData::GetSrcArray()


WCplx* CwRealFftNipData::GetDstArray(void)
{
  return m_dst;
} // CwRealFftNipData::GetDstArray()


int CwRealFftNipData::GetArrayLength(void)
{
  return m_len;
} // CwRealFftNipData::GetArrayLength()


int CwRealFftNipData::GetOrder(void)
{
  return m_order;
} // CwRealFftNipData::GetOrder()


int CwRealFftNipData::GetwRealFftNipFlags(void)
{
  return m_flags;
} // CwRealFftNipData::GetwRealFftNipFlags()


int CwRealFftNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwRealFftNipData::GetScaleMode()


int CwRealFftNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwRealFftNipData::GetScaleFactor()


int CwRealFftNipData::InitwRealFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_OutRCPack,


    NSP_Forw | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack,
    NSP_Inv  | NSP_OutRCPack | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm,
    NSP_Inv  | NSP_OutRCPerm | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwRealFftNipData::InitwRealFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdCcsFftData::CdCcsFftData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_src   = CreateDoubleArray(m_len);
    m_flags = InitdCcsFftFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CdCcsFftData ctor


CdCcsFftData::~CdCcsFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CdCcsFftData dtor




CdCcsFftData& CdCcsFftData::operator=(CdCcsFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdCcsFftFlags();

  return *this;
} // operator=()




double* CdCcsFftData::GetSrcArray(void)
{
  return m_src;
} // CdCcsFftData::GetSrcArray()


double* CdCcsFftData::GetDstArray(void)
{
  return m_src;
} // CdCcsFftData::GetDstArray()


int CdCcsFftData::GetArrayLength(void)
{
  return m_len;
} // CdCcsFftData::GetArrayLength()


int CdCcsFftData::GetOrder(void)
{
  return m_order;
} // CdCcsFftData::GetOrder()


int CdCcsFftData::GetdCcsFftFlags(void)
{
  return m_flags;
} // CdCcsFftData::GetdCcsFftFlags()


int CdCcsFftData::InitdCcsFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdCcsFftData::InitdCcsFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsCcsFftData::CsCcsFftData(BOOL init)
{
  m_src   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_src   = CreateFloatArray(m_len);
    m_flags = InitsCcsFftFlags();

    FillArray(m_src,m_len);
  }

  return;
} // CsCcsFftData ctor


CsCcsFftData::~CsCcsFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CsCcsFftData dtor




CsCcsFftData& CsCcsFftData::operator=(CsCcsFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsCcsFftFlags();

  return *this;
} // operator=()




float* CsCcsFftData::GetSrcArray(void)
{
  return m_src;
} // CsCcsFftData::GetSrcArray()


float* CsCcsFftData::GetDstArray(void)
{
  return m_src;
} // CsCcsFftData::GetDstArray()


int CsCcsFftData::GetArrayLength(void)
{
  return m_len;
} // CsCcsFftData::GetArrayLength()


int CsCcsFftData::GetOrder(void)
{
  return m_order;
} // CsCcsFftData::GetOrder()


int CsCcsFftData::GetsCcsFftFlags(void)
{
  return m_flags;
} // CsCcsFftData::GetsCcsFftFlags()


int CsCcsFftData::InitsCcsFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsCcsFftData::InitsCcsFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwCcsFftData::CwCcsFftData(BOOL init)
{
  m_src         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = (1 << m_order) + 2;
    m_src         = CreateShortArray(m_len);
    m_flags       = InitwCcsFftFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
  }

  return;
} // CwCcsFftData ctor


CwCcsFftData::~CwCcsFftData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src = NULL;

  return;
} // CwCcsFftData dtor




CwCcsFftData& CwCcsFftData::operator=(CwCcsFftData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwCcsFftFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwCcsFftData::GetSrcArray(void)
{
  return m_src;
} // CwCcsFftData::GetSrcArray()


short* CwCcsFftData::GetDstArray(void)
{
  return m_src;
} // CwCcsFftData::GetDstArray()


int CwCcsFftData::GetArrayLength(void)
{
  return m_len;
} // CwCcsFftData::GetArrayLength()


int CwCcsFftData::GetOrder(void)
{
  return m_order;
} // CwCcsFftData::GetOrder()


int CwCcsFftData::GetwCcsFftFlags(void)
{
  return m_flags;
} // CwCcsFftData::GetwCcsFftFlags()


int CwCcsFftData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwCcsFftData::GetScaleMode()


int CwCcsFftData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwCcsFftData::GetScaleFactor()


int CwCcsFftData::InitwCcsFftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwCcsFftData::InitwCcsFftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdCcsFftNipData::CdCcsFftNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateDCplxArray(m_len);
    m_dst   = CreateDoubleArray(m_len);
    m_flags = InitdCcsFftNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CdCcsFftNipData ctor


CdCcsFftNipData::~CdCcsFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CdCcsFftNipData dtor




CdCcsFftNipData& CdCcsFftNipData::operator=(CdCcsFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdCcsFftNipFlags();

  return *this;
} // operator=()




DCplx* CdCcsFftNipData::GetSrcArray(void)
{
  return m_src;
} // CdCcsFftNipData::GetSrcArray()


double* CdCcsFftNipData::GetDstArray(void)
{
  return m_dst;
} // CdCcsFftNipData::GetDstArray()


int CdCcsFftNipData::GetArrayLength(void)
{
  return m_len;
} // CdCcsFftNipData::GetArrayLength()


int CdCcsFftNipData::GetOrder(void)
{
  return m_order;
} // CdCcsFftNipData::GetOrder()


int CdCcsFftNipData::GetdCcsFftNipFlags(void)
{
  return m_flags;
} // CdCcsFftNipData::GetdCcsFftNipFlags()


int CdCcsFftNipData::InitdCcsFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdCcsFftNipData::InitdCcsFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsCcsFftNipData::CsCcsFftNipData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = 1 << m_order;
    m_src   = CreateSCplxArray(m_len);
    m_dst   = CreateFloatArray(m_len);
    m_flags = InitsCcsFftNipFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CsCcsFftNipData ctor


CsCcsFftNipData::~CsCcsFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CsCcsFftNipData dtor




CsCcsFftNipData& CsCcsFftNipData::operator=(CsCcsFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src   = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst   = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsCcsFftNipFlags();

  return *this;
} // operator=()




SCplx* CsCcsFftNipData::GetSrcArray(void)
{
  return m_src;
} // CsCcsFftNipData::GetSrcArray()


float* CsCcsFftNipData::GetDstArray(void)
{
  return m_dst;
} // CsCcsFftNipData::GetDstArray()


int CsCcsFftNipData::GetArrayLength(void)
{
  return m_len;
} // CsCcsFftNipData::GetArrayLength()


int CsCcsFftNipData::GetOrder(void)
{
  return m_order;
} // CsCcsFftNipData::GetOrder()


int CsCcsFftNipData::GetsCcsFftNipFlags(void)
{
  return m_flags;
} // CsCcsFftNipData::GetsCcsFftNipFlags()


int CsCcsFftNipData::InitsCcsFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsCcsFftNipData::InitsCcsFftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwCcsFftNipData::CwCcsFftNipData(BOOL init)
{
  m_src         = NULL;
  m_dst         = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = 1 << m_order;
    m_src         = CreateWCplxArray(m_len);
    m_dst         = CreateShortArray(m_len);
    m_flags       = InitwCcsFftNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CwCcsFftNipData ctor


CwCcsFftNipData::~CwCcsFftNipData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = NULL;
  m_dst = NULL;

  return;
} // CwCcsFftNipData dtor




CwCcsFftNipData& CwCcsFftNipData::operator=(CwCcsFftNipData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst         = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwCcsFftNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




WCplx* CwCcsFftNipData::GetSrcArray(void)
{
  return m_src;
} // CwCcsFftNipData::GetSrcArray()


short* CwCcsFftNipData::GetDstArray(void)
{
  return m_dst;
} // CwCcsFftNipData::GetDstArray()


int CwCcsFftNipData::GetArrayLength(void)
{
  return m_len;
} // CwCcsFftNipData::GetArrayLength()


int CwCcsFftNipData::GetOrder(void)
{
  return m_order;
} // CwCcsFftNipData::GetOrder()


int CwCcsFftNipData::GetwCcsFftNipFlags(void)
{
  return m_flags;
} // CwCcsFftNipData::GetwCcsFftNipFlags()


int CwCcsFftNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwCcsFftNipData::GetScaleMode()


int CwCcsFftNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwCcsFftNipData::GetScaleFactor()


int CwCcsFftNipData::InitwCcsFftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_InRCPack,


    NSP_Forw | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack,
    NSP_Inv  | NSP_InRCPack | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPack | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPack | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm,
    NSP_Inv  | NSP_InRCPerm | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX,
    NSP_Inv  | NSP_InRCPerm | NSP_DoFastMMX | NSP_NoScale,
  };

  index = GetRandomValue(1,8*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwCcsFftNipData::InitwCcsFftNipFlags()





//////////////////////////////////////////////////////////////////////////////
//
CdReal2FftData::CdReal2FftData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateDoubleArray(m_len);
    m_ySrc  = CreateDoubleArray(m_len);
    m_flags = InitdReal2FftFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
  }

  return;
} // CdReal2FftData ctor


CdReal2FftData::~CdReal2FftData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;

  return;
} // CdReal2FftData dtor




CdReal2FftData& CdReal2FftData::operator=(CdReal2FftData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdReal2FftFlags();

  return *this;
} // operator=()




double* CdReal2FftData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdReal2FftData::GetxSrcArray()


double* CdReal2FftData::GetySrcArray(void)
{
  return m_ySrc;
} // CdReal2FftData::GetySrcArray()


double* CdReal2FftData::GetxDstArray(void)
{
  return m_xSrc;
} // CdReal2FftData::GetxDstArray()


double* CdReal2FftData::GetyDstArray(void)
{
  return m_ySrc;
} // CdReal2FftData::GetyDstArray()


int CdReal2FftData::GetArrayLength(void)
{
  return m_len;
} // CdReal2FftData::GetArrayLength()


int CdReal2FftData::GetOrder(void)
{
  return m_order;
} // CdReal2FftData::GetOrder()


int CdReal2FftData::GetdReal2FftFlags(void)
{
  return m_flags;
} // CdReal2FftData::GetdReal2FftFlags()


int CdReal2FftData::InitdReal2FftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdReal2FftData::InitdReal2FftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsReal2FftData::CsReal2FftData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateFloatArray(m_len);
    m_ySrc  = CreateFloatArray(m_len);
    m_flags = InitsReal2FftFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
  }

  return;
} // CsReal2FftData ctor


CsReal2FftData::~CsReal2FftData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;

  return;
} // CsReal2FftData dtor




CsReal2FftData& CsReal2FftData::operator=(CsReal2FftData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsReal2FftFlags();

  return *this;
} // operator=()




float* CsReal2FftData::GetxSrcArray(void)
{
  return m_xSrc;
} // CsReal2FftData::GetxSrcArray()


float* CsReal2FftData::GetySrcArray(void)
{
  return m_ySrc;
} // CsReal2FftData::GetySrcArray()


float* CsReal2FftData::GetxDstArray(void)
{
  return m_xSrc;
} // CsReal2FftData::GetxDstArray()


float* CsReal2FftData::GetyDstArray(void)
{
  return m_ySrc;
} // CsReal2FftData::GetyDstArray()


int CsReal2FftData::GetArrayLength(void)
{
  return m_len;
} // CsReal2FftData::GetArrayLength()


int CsReal2FftData::GetOrder(void)
{
  return m_order;
} // CsReal2FftData::GetOrder()


int CsReal2FftData::GetsReal2FftFlags(void)
{
  return m_flags;
} // CsReal2FftData::GetsReal2FftFlags()


int CsReal2FftData::InitsReal2FftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsReal2FftData::InitsReal2FftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwReal2FftData::CwReal2FftData(BOOL init)
{
  m_xSrc        = NULL;
  m_ySrc        = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = (1 << m_order) + 2;
    m_xSrc        = CreateShortArray(m_len);
    m_ySrc        = CreateShortArray(m_len);
    m_flags       = InitwReal2FftFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
  }

  return;
} // CwReal2FftData ctor


CwReal2FftData::~CwReal2FftData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;

  return;
} // CwReal2FftData dtor




CwReal2FftData& CwReal2FftData::operator=(CwReal2FftData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc        = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc        = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwReal2FftFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwReal2FftData::GetxSrcArray(void)
{
  return m_xSrc;
} // CwReal2FftData::GetxSrcArray()


short* CwReal2FftData::GetySrcArray(void)
{
  return m_ySrc;
} // CwReal2FftData::GetySrcArray()


short* CwReal2FftData::GetxDstArray(void)
{
  return m_xSrc;
} // CwReal2FftData::GetxDstArray()


short* CwReal2FftData::GetyDstArray(void)
{
  return m_ySrc;
} // CwReal2FftData::GetyDstArray()


int CwReal2FftData::GetArrayLength(void)
{
  return m_len;
} // CwReal2FftData::GetArrayLength()


int CwReal2FftData::GetOrder(void)
{
  return m_order;
} // CwReal2FftData::GetOrder()


int CwReal2FftData::GetwReal2FftFlags(void)
{
  return m_flags;
} // CwReal2FftData::GetwReal2FftFlags()


int CwReal2FftData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwReal2FftData::GetScaleMode()


int CwReal2FftData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwReal2FftData::GetScaleFactor()


int CwReal2FftData::InitwReal2FftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwReal2FftData::InitwReal2FftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdReal2FftNipData::CdReal2FftNipData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_xDst  = NULL;
  m_yDst  = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateDoubleArray(m_len);
    m_ySrc  = CreateDoubleArray(m_len);
    m_xDst  = CreateDCplxArray(m_len);
    m_yDst  = CreateDCplxArray(m_len);
    m_flags = InitdReal2FftNipFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
    ZeroArray(m_xDst,m_len);
    ZeroArray(m_yDst,m_len);
  }

  return;
} // CdReal2FftNipData ctor


CdReal2FftNipData::~CdReal2FftNipData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;
  m_xDst = NULL;
  m_yDst = NULL;

  return;
} // CdReal2FftNipData dtor




CdReal2FftNipData& CdReal2FftNipData::operator=(CdReal2FftNipData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());
  m_xDst  = DuplicateArray(src.GetxDstArray(),src.GetArrayLength());
  m_yDst  = DuplicateArray(src.GetyDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdReal2FftNipFlags();

  return *this;
} // operator=()




double* CdReal2FftNipData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdReal2FftNipData::GetxSrcArray()


double* CdReal2FftNipData::GetySrcArray(void)
{
  return m_ySrc;
} // CdReal2FftNipData::GetySrcArray()


DCplx* CdReal2FftNipData::GetxDstArray(void)
{
  return m_xDst;
} // CdReal2FftNipData::GetxDstArray()


DCplx* CdReal2FftNipData::GetyDstArray(void)
{
  return m_yDst;
} // CdReal2FftNipData::GetyDstArray()


int CdReal2FftNipData::GetArrayLength(void)
{
  return m_len;
} // CdReal2FftNipData::GetArrayLength()


int CdReal2FftNipData::GetOrder(void)
{
  return m_order;
} // CdReal2FftNipData::GetOrder()


int CdReal2FftNipData::GetdReal2FftNipFlags(void)
{
  return m_flags;
} // CdReal2FftNipData::GetdReal2FftNipFlags()


int CdReal2FftNipData::InitdReal2FftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdReal2FftNipData::InitdReal2FftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsReal2FftNipData::CsReal2FftNipData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_xDst  = NULL;
  m_yDst  = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateFloatArray(m_len);
    m_ySrc  = CreateFloatArray(m_len);
    m_xDst  = CreateSCplxArray(m_len);
    m_yDst  = CreateSCplxArray(m_len);
    m_flags = InitsReal2FftNipFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
    ZeroArray(m_xDst,m_len);
    ZeroArray(m_yDst,m_len);
  }

  return;
} // CsReal2FftNipData ctor


CsReal2FftNipData::~CsReal2FftNipData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;
  m_xDst = NULL;
  m_yDst = NULL;

  return;
} // CsReal2FftNipData dtor




CsReal2FftNipData& CsReal2FftNipData::operator=(CsReal2FftNipData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());
  m_xDst  = DuplicateArray(src.GetxDstArray(),src.GetArrayLength());
  m_yDst  = DuplicateArray(src.GetyDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsReal2FftNipFlags();

  return *this;
} // operator=()




float* CsReal2FftNipData::GetxSrcArray(void)
{
  return m_xSrc;
} // CsReal2FftNipData::GetxSrcArray()


float* CsReal2FftNipData::GetySrcArray(void)
{
  return m_ySrc;
} // CsReal2FftNipData::GetySrcArray()


SCplx* CsReal2FftNipData::GetxDstArray(void)
{
  return m_xDst;
} // CsReal2FftNipData::GetxDstArray()


SCplx* CsReal2FftNipData::GetyDstArray(void)
{
  return m_yDst;
} // CsReal2FftNipData::GetyDstArray()


int CsReal2FftNipData::GetArrayLength(void)
{
  return m_len;
} // CsReal2FftNipData::GetArrayLength()


int CsReal2FftNipData::GetOrder(void)
{
  return m_order;
} // CsReal2FftNipData::GetOrder()


int CsReal2FftNipData::GetsReal2FftNipFlags(void)
{
  return m_flags;
} // CsReal2FftNipData::GetsReal2FftNipFlags()


int CsReal2FftNipData::InitsReal2FftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsReal2FftNipData::InitsReal2FftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwReal2FftNipData::CwReal2FftNipData(BOOL init)
{
  m_xSrc        = NULL;
  m_ySrc        = NULL;
  m_xDst        = NULL;
  m_yDst        = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = (1 << m_order) + 2;
    m_xSrc        = CreateShortArray(m_len);
    m_ySrc        = CreateShortArray(m_len);
    m_xDst        = CreateWCplxArray(m_len);
    m_yDst        = CreateWCplxArray(m_len);
    m_flags       = InitwReal2FftNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
    ZeroArray(m_xDst,m_len);
    ZeroArray(m_yDst,m_len);
  }

  return;
} // CwReal2FftNipData ctor


CwReal2FftNipData::~CwReal2FftNipData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;
  m_xDst = NULL;
  m_yDst = NULL;

  return;
} // CwReal2FftNipData dtor




CwReal2FftNipData& CwReal2FftNipData::operator=(CwReal2FftNipData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc        = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc        = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());
  m_xDst        = DuplicateArray(src.GetxDstArray(),src.GetArrayLength());
  m_yDst        = DuplicateArray(src.GetyDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwReal2FftNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwReal2FftNipData::GetxSrcArray(void)
{
  return m_xSrc;
} // CwReal2FftNipData::GetxSrcArray()


short* CwReal2FftNipData::GetySrcArray(void)
{
  return m_ySrc;
} // CwReal2FftNipData::GetySrcArray()


WCplx* CwReal2FftNipData::GetxDstArray(void)
{
  return m_xDst;
} // CwReal2FftNipData::GetxDstArray()


WCplx* CwReal2FftNipData::GetyDstArray(void)
{
  return m_yDst;
} // CwReal2FftNipData::GetyDstArray()


int CwReal2FftNipData::GetArrayLength(void)
{
  return m_len;
} // CwReal2FftNipData::GetArrayLength()


int CwReal2FftNipData::GetOrder(void)
{
  return m_order;
} // CwReal2FftNipData::GetOrder()


int CwReal2FftNipData::GetwReal2FftNipFlags(void)
{
  return m_flags;
} // CwReal2FftNipData::GetwReal2FftNipFlags()


int CwReal2FftNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwReal2FftNipData::GetScaleMode()


int CwReal2FftNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwReal2FftNipData::GetScaleFactor()


int CwReal2FftNipData::InitwReal2FftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwReal2FftNipData::InitwReal2FftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdCcs2FftData::CdCcs2FftData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateDoubleArray(m_len);
    m_ySrc  = CreateDoubleArray(m_len);
    m_flags = InitdCcs2FftFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
  }

  return;
} // CdCcs2FftData ctor


CdCcs2FftData::~CdCcs2FftData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;

  return;
} // CdCcs2FftData dtor




CdCcs2FftData& CdCcs2FftData::operator=(CdCcs2FftData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdCcs2FftFlags();

  return *this;
} // operator=()




double* CdCcs2FftData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdCcs2FftData::GetxSrcArray()


double* CdCcs2FftData::GetySrcArray(void)
{
  return m_ySrc;
} // CdCcs2FftData::GetySrcArray()


double* CdCcs2FftData::GetxDstArray(void)
{
  return m_xSrc;
} // CdCcs2FftData::GetxDstArray()


double* CdCcs2FftData::GetyDstArray(void)
{
  return m_ySrc;
} // CdCcs2FftData::GetyDstArray()


int CdCcs2FftData::GetArrayLength(void)
{
  return m_len;
} // CdCcs2FftData::GetArrayLength()


int CdCcs2FftData::GetOrder(void)
{
  return m_order;
} // CdCcs2FftData::GetOrder()


int CdCcs2FftData::GetdCcs2FftFlags(void)
{
  return m_flags;
} // CdCcs2FftData::GetdCcs2FftFlags()


int CdCcs2FftData::InitdCcs2FftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdCcs2FftData::InitdCcs2FftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsCcs2FftData::CsCcs2FftData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateFloatArray(m_len);
    m_ySrc  = CreateFloatArray(m_len);
    m_flags = InitsCcs2FftFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
  }

  return;
} // CsCcs2FftData ctor


CsCcs2FftData::~CsCcs2FftData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;

  return;
} // CsCcs2FftData dtor




CsCcs2FftData& CsCcs2FftData::operator=(CsCcs2FftData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsCcs2FftFlags();

  return *this;
} // operator=()




float* CsCcs2FftData::GetxSrcArray(void)
{
  return m_xSrc;
} // CsCcs2FftData::GetxSrcArray()


float* CsCcs2FftData::GetySrcArray(void)
{
  return m_ySrc;
} // CsCcs2FftData::GetySrcArray()


float* CsCcs2FftData::GetxDstArray(void)
{
  return m_xSrc;
} // CsCcs2FftData::GetxDstArray()


float* CsCcs2FftData::GetyDstArray(void)
{
  return m_ySrc;
} // CsCcs2FftData::GetyDstArray()


int CsCcs2FftData::GetArrayLength(void)
{
  return m_len;
} // CsCcs2FftData::GetArrayLength()


int CsCcs2FftData::GetOrder(void)
{
  return m_order;
} // CsCcs2FftData::GetOrder()


int CsCcs2FftData::GetsCcs2FftFlags(void)
{
  return m_flags;
} // CsCcs2FftData::GetsCcs2FftFlags()


int CsCcs2FftData::InitsCcs2FftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsCcs2FftData::InitsCcs2FftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwCcs2FftData::CwCcs2FftData(BOOL init)
{
  m_xSrc        = NULL;
  m_ySrc        = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = (1 << m_order) + 2;
    m_xSrc        = CreateShortArray(m_len);
    m_ySrc        = CreateShortArray(m_len);
    m_flags       = InitwCcs2FftFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
  }

  return;
} // CwCcs2FftData ctor


CwCcs2FftData::~CwCcs2FftData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;

  return;
} // CwCcs2FftData dtor




CwCcs2FftData& CwCcs2FftData::operator=(CwCcs2FftData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  m_xSrc        = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc        = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwCcs2FftFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




short* CwCcs2FftData::GetxSrcArray(void)
{
  return m_xSrc;
} // CwCcs2FftData::GetxSrcArray()


short* CwCcs2FftData::GetySrcArray(void)
{
  return m_ySrc;
} // CwCcs2FftData::GetySrcArray()


short* CwCcs2FftData::GetxDstArray(void)
{
  return m_xSrc;
} // CwCcs2FftData::GetxDstArray()


short* CwCcs2FftData::GetyDstArray(void)
{
  return m_ySrc;
} // CwCcs2FftData::GetyDstArray()


int CwCcs2FftData::GetArrayLength(void)
{
  return m_len;
} // CwCcs2FftData::GetArrayLength()


int CwCcs2FftData::GetOrder(void)
{
  return m_order;
} // CwCcs2FftData::GetOrder()


int CwCcs2FftData::GetwCcs2FftFlags(void)
{
  return m_flags;
} // CwCcs2FftData::GetwCcs2FftFlags()


int CwCcs2FftData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwCcs2FftData::GetScaleMode()


int CwCcs2FftData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwCcs2FftData::GetScaleFactor()


int CwCcs2FftData::InitwCcs2FftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwCcs2FftData::InitwCcs2FftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CdCcs2FftNipData::CdCcs2FftNipData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_xDst  = NULL;
  m_yDst  = NULL;
  m_len   = 0;
  m_flags = 0;
  m_order = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateDCplxArray(m_len);
    m_ySrc  = CreateDCplxArray(m_len);
    m_xDst  = CreateDoubleArray(m_len);
    m_yDst  = CreateDoubleArray(m_len);
    m_flags = InitdCcs2FftNipFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
    ZeroArray(m_xDst,m_len);
    ZeroArray(m_yDst,m_len);
  }

  return;
} // CdCcs2FftNipData ctor


CdCcs2FftNipData::~CdCcs2FftNipData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;
  m_xDst = NULL;
  m_yDst = NULL;

  return;
} // CdCcs2FftNipData dtor




CdCcs2FftNipData& CdCcs2FftNipData::operator=(CdCcs2FftNipData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());
  m_xDst  = DuplicateArray(src.GetxDstArray(),src.GetArrayLength());
  m_yDst  = DuplicateArray(src.GetyDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetdCcs2FftNipFlags();

  return *this;
} // operator=()




DCplx* CdCcs2FftNipData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdCcs2FftNipData::GetxSrcArray()


DCplx* CdCcs2FftNipData::GetySrcArray(void)
{
  return m_ySrc;
} // CdCcs2FftNipData::GetySrcArray()


double* CdCcs2FftNipData::GetxDstArray(void)
{
  return m_xDst;
} // CdCcs2FftNipData::GetxDstArray()


double* CdCcs2FftNipData::GetyDstArray(void)
{
  return m_yDst;
} // CdCcs2FftNipData::GetyDstArray()


int CdCcs2FftNipData::GetArrayLength(void)
{
  return m_len;
} // CdCcs2FftNipData::GetArrayLength()


int CdCcs2FftNipData::GetOrder(void)
{
  return m_order;
} // CdCcs2FftNipData::GetOrder()


int CdCcs2FftNipData::GetdCcs2FftNipFlags(void)
{
  return m_flags;
} // CdCcs2FftNipData::GetdCcs2FftNipFlags()


int CdCcs2FftNipData::InitdCcs2FftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdCcs2FftNipData::InitdCcs2FftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsCcs2FftNipData::CsCcs2FftNipData(BOOL init)
{
  m_xSrc  = NULL;
  m_ySrc  = NULL;
  m_xDst  = NULL;
  m_yDst  = NULL;
  m_len   = 0;
  m_order = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_order = GetRandomValue(1,14);
    m_len   = (1 << m_order) + 2;
    m_xSrc  = CreateSCplxArray(m_len);
    m_ySrc  = CreateSCplxArray(m_len);
    m_xDst  = CreateFloatArray(m_len);
    m_yDst  = CreateFloatArray(m_len);
    m_flags = InitsCcs2FftNipFlags();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
    ZeroArray(m_xDst,m_len);
    ZeroArray(m_yDst,m_len);
  }

  return;
} // CsCcs2FftNipData ctor


CsCcs2FftNipData::~CsCcs2FftNipData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;
  m_xDst = NULL;
  m_yDst = NULL;

  return;
} // CsCcs2FftNipData dtor




CsCcs2FftNipData& CsCcs2FftNipData::operator=(CsCcs2FftNipData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc  = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());
  m_xDst  = DuplicateArray(src.GetxDstArray(),src.GetArrayLength());
  m_yDst  = DuplicateArray(src.GetyDstArray(),src.GetArrayLength());

  m_len   = src.GetArrayLength();
  m_order = src.GetOrder();
  m_flags = src.GetsCcs2FftNipFlags();

  return *this;
} // operator=()




SCplx* CsCcs2FftNipData::GetxSrcArray(void)
{
  return m_xSrc;
} // CsCcs2FftNipData::GetxSrcArray()


SCplx* CsCcs2FftNipData::GetySrcArray(void)
{
  return m_ySrc;
} // CsCcs2FftNipData::GetySrcArray()


float* CsCcs2FftNipData::GetxDstArray(void)
{
  return m_xDst;
} // CsCcs2FftNipData::GetxDstArray()


float* CsCcs2FftNipData::GetyDstArray(void)
{
  return m_yDst;
} // CsCcs2FftNipData::GetyDstArray()


int CsCcs2FftNipData::GetArrayLength(void)
{
  return m_len;
} // CsCcs2FftNipData::GetArrayLength()


int CsCcs2FftNipData::GetOrder(void)
{
  return m_order;
} // CsCcs2FftNipData::GetOrder()


int CsCcs2FftNipData::GetsCcs2FftNipFlags(void)
{
  return m_flags;
} // CsCcs2FftNipData::GetsCcs2FftNipFlags()


int CsCcs2FftNipData::InitsCcs2FftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsCcs2FftNipData::InitsCcs2FftNipFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwCcs2FftNipData::CwCcs2FftNipData(BOOL init)
{
  m_xSrc        = NULL;
  m_ySrc        = NULL;
  m_xDst        = NULL;
  m_yDst        = NULL;
  m_len         = 0;
  m_order       = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_order       = GetRandomValue(1,14);
    m_len         = (1 << m_order) + 2;
    m_xSrc        = CreateWCplxArray(m_len);
    m_ySrc        = CreateWCplxArray(m_len);
    m_xDst        = CreateShortArray(m_len);
    m_yDst        = CreateShortArray(m_len);
    m_flags       = InitwCcs2FftNipFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_xSrc,m_len);
    FillArray(m_ySrc,m_len);
    ZeroArray(m_xDst,m_len);
    ZeroArray(m_yDst,m_len);
  }

  return;
} // CwCcs2FftNipData ctor


CwCcs2FftNipData::~CwCcs2FftNipData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc = NULL;
  m_ySrc = NULL;
  m_xDst = NULL;
  m_yDst = NULL;

  return;
} // CwCcs2FftNipData dtor




CwCcs2FftNipData& CwCcs2FftNipData::operator=(CwCcs2FftNipData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_ySrc)
  {
    nspFree(m_ySrc);
  }

  if(NULL != m_xDst)
  {
    nspFree(m_xDst);
  }

  if(NULL != m_yDst)
  {
    nspFree(m_yDst);
  }

  m_xSrc        = DuplicateArray(src.GetxSrcArray(),src.GetArrayLength());
  m_ySrc        = DuplicateArray(src.GetySrcArray(),src.GetArrayLength());
  m_xDst        = DuplicateArray(src.GetxDstArray(),src.GetArrayLength());
  m_yDst        = DuplicateArray(src.GetyDstArray(),src.GetArrayLength());

  m_len         = src.GetArrayLength();
  m_order       = src.GetOrder();
  m_flags       = src.GetwCcs2FftNipFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




WCplx* CwCcs2FftNipData::GetxSrcArray(void)
{
  return m_xSrc;
} // CwCcs2FftNipData::GetxSrcArray()


WCplx* CwCcs2FftNipData::GetySrcArray(void)
{
  return m_ySrc;
} // CwCcs2FftNipData::GetySrcArray()


short* CwCcs2FftNipData::GetxDstArray(void)
{
  return m_xDst;
} // CwCcs2FftNipData::GetxDstArray()


short* CwCcs2FftNipData::GetyDstArray(void)
{
  return m_yDst;
} // CwCcs2FftNipData::GetyDstArray()


int CwCcs2FftNipData::GetArrayLength(void)
{
  return m_len;
} // CwCcs2FftNipData::GetArrayLength()


int CwCcs2FftNipData::GetOrder(void)
{
  return m_order;
} // CwCcs2FftNipData::GetOrder()


int CwCcs2FftNipData::GetwCcs2FftNipFlags(void)
{
  return m_flags;
} // CwCcs2FftNipData::GetwCcs2FftNipFlags()


int CwCcs2FftNipData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwCcs2FftNipData::GetScaleMode()


int CwCcs2FftNipData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwCcs2FftNipData::GetScaleFactor()


int CwCcs2FftNipData::InitwCcs2FftNipFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw | NSP_NoBitRev,


    NSP_Forw | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev,
    NSP_Inv  | NSP_NoBitRev | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_NoBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev,
    NSP_Inv  | NSP_InBitRev | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_InBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_InBitRev | NSP_DoFastMMX | NSP_NoScale,


    NSP_Forw | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev,
    NSP_Inv  | NSP_OutBitRev | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoIntCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFloatCore | NSP_NoScale,

    NSP_Forw | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX,
    NSP_Inv  | NSP_OutBitRev | NSP_DoFastMMX | NSP_NoScale
  };

  index = GetRandomValue(1,12*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwCcs2FftNipData::InitwCcs2FftNipFlags()

