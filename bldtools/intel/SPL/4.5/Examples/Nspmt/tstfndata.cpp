
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TstFnData.cpp                          $
//    $Revision:: 4                                      $
//    $Modtime:: 6.05.98 12:43            $ $Nokeywords: $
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
#ifndef __TSTFNDATA_H__
#include "TstFnData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CTstFnData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
//
CTstFnData::CTstFnData(BOOL init)
{
  m_src = NULL;
  m_dst = NULL;
  m_len = 0;

  if(FALSE != init)
  {
    m_len = GetRandomValue(32,1024);
    m_src = CreateFloatArray(m_len);
    m_dst = CreateFloatArray(m_len);

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CTstFnData ctor


CTstFnData::~CTstFnData()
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
} // CTstFnData dtor




CTstFnData& CTstFnData::operator=(CTstFnData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_src = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst = DuplicateArray(src.GetDstArray(),src.GetArrayLength());
  m_len = src.GetArrayLength();

  return *this;
} // operator=()




float* CTstFnData::GetSrcArray(void)
{
  return m_src;
} // CTstFnData::GetSrcArray()


float* CTstFnData::GetDstArray(void)
{
  return m_dst;
} // CTstFnData::GetDstArray()


int CTstFnData::GetArrayLength(void)
{
  return m_len;
} // CTstFnData::GetArrayLength()


