
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: DftData.cpp                            $
//    $Revision:: 14                                     $
//    $Modtime:: 5.05.98 17:30            $ $Nokeywords: $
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
#ifndef __DFTDATA_H__
#include "DftData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CzDftData,CTestData)
IMPLEMENT_DYNAMIC(CcDftData,CTestData)
IMPLEMENT_DYNAMIC(CvDftData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
CzDftData::CzDftData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_len   = GetRandomValue(32,1024);
    m_src   = CreateDCplxArray(m_len);
    m_dst   = CreateDCplxArray(m_len);
    m_flags = InitzDftFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CzDftData ctor


CzDftData::~CzDftData()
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
} // CzDftData dtor




CzDftData& CzDftData::operator=(CzDftData& src)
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
  m_flags = src.GetzDftFlags();

  return *this;
} // operator=()




DCplx* CzDftData::GetSrcArray(void)
{
  return m_src;
} // CzDftData::GetSrcArray()


DCplx* CzDftData::GetDstArray(void)
{
  return m_dst;
} // CzDftData::GetDstArray()


int CzDftData::GetArrayLength(void)
{
  return m_len;
} // CzDftData::GetArrayLength()


int CzDftData::GetzDftFlags(void)
{
  return m_flags;
} // CzDftData::GetzDftFlags()


int CzDftData::InitzDftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw,


    NSP_Forw,
    NSP_Inv,
    NSP_Inv  | NSP_NoScale,


    NSP_Forw | NSP_DoIntCore,
    NSP_Inv  | NSP_DoIntCore,
    NSP_Inv  | NSP_DoIntCore | NSP_NoScale,


    NSP_Forw | NSP_DoFloatCore,
    NSP_Inv  | NSP_DoFloatCore,
    NSP_Inv  | NSP_DoFloatCore | NSP_NoScale
  };

  index = GetRandomValue(1,3*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CzDftData::InitzDftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CcDftData::CcDftData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_len   = GetRandomValue(32,1024);
    m_src   = CreateSCplxArray(m_len);
    m_dst   = CreateSCplxArray(m_len);
    m_flags = InitcDftFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CcDftData ctor


CcDftData::~CcDftData()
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
} // CcDftData dtor




CcDftData& CcDftData::operator=(CcDftData& src)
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
  m_flags = src.GetcDftFlags();

  return *this;
} // operator=()




SCplx* CcDftData::GetSrcArray(void)
{
  return m_src;
} // CcDftData::GetSrcArray()


SCplx* CcDftData::GetDstArray(void)
{
  return m_dst;
} // CcDftData::GetDstArray()


int CcDftData::GetArrayLength(void)
{
  return m_len;
} // CcDftData::GetArrayLength()


int CcDftData::GetcDftFlags(void)
{
  return m_flags;
} // CcDftData::GetcDftFlags()


int CcDftData::InitcDftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw,


    NSP_Forw,
    NSP_Inv,
    NSP_Inv  | NSP_NoScale,


    NSP_Forw | NSP_DoIntCore,
    NSP_Inv  | NSP_DoIntCore,
    NSP_Inv  | NSP_DoIntCore | NSP_NoScale,


    NSP_Forw | NSP_DoFloatCore,
    NSP_Inv  | NSP_DoFloatCore,
    NSP_Inv  | NSP_DoFloatCore | NSP_NoScale
  };

  index = GetRandomValue(1,3*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CcDftData::InitcDftFlags()




//////////////////////////////////////////////////////////////////////////////
//
CvDftData::CvDftData(BOOL init)
{
  m_src         = NULL;
  m_dst         = NULL;
  m_len         = 0;
  m_flags       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_len         = GetRandomValue(32,1024);
    m_src         = CreateWCplxArray(m_len);
    m_dst         = CreateWCplxArray(m_len);
    m_flags       = InitvDftFlags();
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CvDftData ctor


CvDftData::~CvDftData()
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
} // CvDftData dtor




CvDftData& CvDftData::operator=(CvDftData& src)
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
  m_flags       = src.GetvDftFlags();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  return *this;
} // operator=()




WCplx* CvDftData::GetSrcArray(void)
{
  return m_src;
} // CvDftData::GetSrcArray()


WCplx* CvDftData::GetDstArray(void)
{
  return m_dst;
} // CvDftData::GetDstArray()


int CvDftData::GetArrayLength(void)
{
  return m_len;
} // CvDftData::GetArrayLength()


int CvDftData::GetvDftFlags(void)
{
  return m_flags;
} // CvDftData::GetvDftFlags()


int CvDftData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CvDftData::GetScaleMode()


int CvDftData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CvDftData::GetScaleFactor()


int CvDftData::InitvDftFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_Forw,


    NSP_Forw,
    NSP_Inv,
    NSP_Inv  | NSP_NoScale,


    NSP_Forw | NSP_DoIntCore,
    NSP_Inv  | NSP_DoIntCore,
    NSP_Inv  | NSP_DoIntCore | NSP_NoScale,


    NSP_Forw | NSP_DoFloatCore,
    NSP_Inv  | NSP_DoFloatCore,
    NSP_Inv  | NSP_DoFloatCore | NSP_NoScale
  };

  index = GetRandomValue(1,3*3);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CvDftData::InitvDftFlags()

