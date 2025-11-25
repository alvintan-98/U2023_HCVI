
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: DctData.cpp                            $
//    $Revision:: 9                                      $
//    $Modtime:: 5.05.98 17:29            $ $Nokeywords: $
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
#ifndef __DCTDATA_H__
#include "DctData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CdDctData,CTestData)
IMPLEMENT_DYNAMIC(CsDctData,CTestData)
IMPLEMENT_DYNAMIC(CwDctData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
CdDctData::CdDctData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_len   = GetRandomValue(32,1024);
    m_src   = CreateDoubleArray(m_len);
    m_dst   = CreateDoubleArray(m_len);
    m_flags = InitdDctFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CdDctData ctor


CdDctData::~CdDctData()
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
} // CdDctData dtor




CdDctData& CdDctData::operator=(CdDctData& src)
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
  m_flags = src.GetdDctFlags();

  return *this;
} // operator=()




double* CdDctData::GetSrcArray(void)
{
  return m_src;
} // CdDctData::GetSrcArray()


double* CdDctData::GetDstArray(void)
{
  return m_dst;
} // CdDctData::GetDstArray()


int CdDctData::GetArrayLength(void)
{
  return m_len;
} // CdDctData::GetArrayLength()


int CdDctData::GetdDctFlags(void)
{
  return m_flags;
} // CdDctData::GetdDctFlags()


int CdDctData::InitdDctFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_DCT_Forward,

    NSP_DCT_Forward,
    NSP_DCT_Inverse,
  };

  index = GetRandomValue(1,2);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CdDctData::InitdDctFlags()




//////////////////////////////////////////////////////////////////////////////
//
CsDctData::CsDctData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_len   = GetRandomValue(32,1024);
    m_src   = CreateFloatArray(m_len);
    m_dst   = CreateFloatArray(m_len);
    m_flags = InitsDctFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CsDctData ctor


CsDctData::~CsDctData()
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
} // CsDctData dtor




CsDctData& CsDctData::operator=(CsDctData& src)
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
  m_flags = src.GetsDctFlags();

  return *this;
} // operator=()




float* CsDctData::GetSrcArray(void)
{
  return m_src;
} // CsDctData::GetSrcArray()


float* CsDctData::GetDstArray(void)
{
  return m_dst;
} // CsDctData::GetDstArray()


int CsDctData::GetArrayLength(void)
{
  return m_len;
} // CsDctData::GetArrayLength()


int CsDctData::GetsDctFlags(void)
{
  return m_flags;
} // CsDctData::GetsDctFlags()


int CsDctData::InitsDctFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_DCT_Forward,

    NSP_DCT_Forward,
    NSP_DCT_Inverse,
  };

  index = GetRandomValue(1,2);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CsDctData::InitsDctFlags()




//////////////////////////////////////////////////////////////////////////////
//
CwDctData::CwDctData(BOOL init)
{
  m_src   = NULL;
  m_dst   = NULL;
  m_len   = 0;
  m_flags = 0;

  if(FALSE != init)
  {
    m_len   = GetRandomValue(32,1024);
    m_src   = CreateShortArray(m_len);
    m_dst   = CreateShortArray(m_len);
    m_flags = InitwDctFlags();

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CwDctData ctor


CwDctData::~CwDctData()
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
} // CwDctData dtor




CwDctData& CwDctData::operator=(CwDctData& src)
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
  m_flags = src.GetwDctFlags();

  return *this;
} // operator=()




short* CwDctData::GetSrcArray(void)
{
  return m_src;
} // CwDctData::GetSrcArray()


short* CwDctData::GetDstArray(void)
{
  return m_dst;
} // CwDctData::GetDstArray()


int CwDctData::GetArrayLength(void)
{
  return m_len;
} // CwDctData::GetArrayLength()


int CwDctData::GetwDctFlags(void)
{
  return m_flags;
} // CwDctData::GetwDctFlags()


int CwDctData::InitwDctFlags(void)
{
  int flg   = 0;
  int index = 0;

  int flags[] =
  {
    NSP_DCT_Forward,

    NSP_DCT_Forward,
    NSP_DCT_Inverse,
  };

  index = GetRandomValue(1,2);
  flg = flags[index];

  TRACE("index : %d\n",index);
  TRACE("flags : 0x%08X\n",flg);

  return flags[index];
} // CwDctData::InitwDctFlags()

