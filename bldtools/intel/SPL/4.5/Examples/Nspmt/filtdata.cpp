
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: FiltData.cpp                           $
//    $Revision:: 6                                      $
//    $Modtime:: 5.05.98 18:01            $ $Nokeywords: $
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
#ifndef __FILTDATA_H__
#include "FiltData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CdFilter2DData,CTestData)
IMPLEMENT_DYNAMIC(CsFilter2DData,CTestData)
IMPLEMENT_DYNAMIC(CwFilter2DData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
CdFilter2DData::CdFilter2DData(BOOL init)
{
  m_xSrc  = NULL;
  m_hSrc  = NULL;
  m_dst   = NULL;
  m_xCols = 0;
  m_xRows = 0;
  m_hCols = 0;
  m_hRows = 0;

  if(FALSE != init)
  {
    m_xCols = GetRandomValue(4,7);
    m_xRows = GetRandomValue(4,7);
    m_hCols = GetRandomValue(4,7);
    m_hRows = GetRandomValue(4,7);
    m_xSrc  = CreateDoubleArray(m_xCols * m_xRows);
    m_hSrc  = CreateDoubleArray(m_hCols * m_hRows);
    m_dst   = CreateDoubleArray(m_xCols * m_xRows);

    FillArray(m_xSrc,m_xCols * m_xRows);
    FillArray(m_hSrc,m_hCols * m_hRows);
    ZeroArray(m_dst, m_xCols * m_xRows);
  }

  return;
} // CdFilter2DData ctor


CdFilter2DData::~CdFilter2DData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_hSrc)
  {
    nspFree(m_hSrc);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;

  return;
} // CdFilter2DData dtor




CdFilter2DData& CdFilter2DData::operator=(CdFilter2DData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_hSrc)
  {
    nspFree(m_hSrc);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_xCols = src.GetxCols();
  m_xRows = src.GetxRows();
  m_hCols = src.GethCols();
  m_hRows = src.GethRows();

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),m_xCols*m_xRows);
  m_hSrc  = DuplicateArray(src.GethSrcArray(),m_hCols*m_hRows);
  m_dst   = DuplicateArray(src.GetDstArray(), m_xCols*m_xRows);

  return *this;
} // operator=()




double* CdFilter2DData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdFilter2DData::GetxSrcArray()


double* CdFilter2DData::GethSrcArray(void)
{
  return m_hSrc;
} // CdFilter2DData::GethSrcArray()


double* CdFilter2DData::GetDstArray(void)
{
  return m_dst;
} // CdFilter2DData::GetDstArray()


int CdFilter2DData::GetDstArrayLength(void)
{
  return m_xCols*m_xRows;
} // CdFilter2DData::GetDstArrayLength()


int CdFilter2DData::GetxCols(void)
{
  return m_xCols;
} // CdFilter2DData::GetxCols()


int CdFilter2DData::GetxRows(void)
{
  return m_xRows;
} // CdFilter2DData::GetxRows()


int CdFilter2DData::GethCols(void)
{
  return m_hCols;
} // CdFilter2DData::GethCols()


int CdFilter2DData::GethRows(void)
{
  return m_hRows;
} // CdFilter2DData::GethRows()




//////////////////////////////////////////////////////////////////////////////
//
CsFilter2DData::CsFilter2DData(BOOL init)
{
  m_xSrc  = NULL;
  m_hSrc  = NULL;
  m_dst   = NULL;
  m_xCols = 0;
  m_xRows = 0;
  m_hCols = 0;
  m_hRows = 0;

  if(FALSE != init)
  {
    m_xCols = GetRandomValue(4,7);
    m_xRows = GetRandomValue(4,7);
    m_hCols = GetRandomValue(4,7);
    m_hRows = GetRandomValue(4,7);
    m_xSrc  = CreateFloatArray(m_xCols * m_xRows);
    m_hSrc  = CreateFloatArray(m_hCols * m_hRows);
    m_dst   = CreateFloatArray(m_xCols * m_xRows);

    FillArray(m_xSrc,m_xCols * m_xRows);
    FillArray(m_hSrc,m_hCols * m_hRows);
    ZeroArray(m_dst, m_xCols * m_xRows);
  }

  return;
} // CsFilter2DData ctor


CsFilter2DData::~CsFilter2DData()
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_hSrc)
  {
    nspFree(m_hSrc);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;

  return;
} // CsFilter2DData dtor




CsFilter2DData& CsFilter2DData::operator=(CsFilter2DData& src)
{
  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_hSrc)
  {
    nspFree(m_hSrc);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_xCols = src.GetxCols();
  m_xRows = src.GetxRows();
  m_hCols = src.GethCols();
  m_hRows = src.GethRows();

  m_xSrc  = DuplicateArray(src.GetxSrcArray(),m_xCols*m_xRows);
  m_hSrc  = DuplicateArray(src.GethSrcArray(),m_hCols*m_hRows);
  m_dst   = DuplicateArray(src.GetDstArray(), m_xCols*m_xRows);

  return *this;
} // operator=()




float* CsFilter2DData::GetxSrcArray(void)
{
  return m_xSrc;
} // CsFilter2DData::GetxSrcArray()


float* CsFilter2DData::GethSrcArray(void)
{
  return m_hSrc;
} // CsFilter2DData::GethSrcArray()


float* CsFilter2DData::GetDstArray(void)
{
  return m_dst;
} // CsFilter2DData::GetDstArray()


int CsFilter2DData::GetDstArrayLength(void)
{
  return m_xCols*m_xRows;
} // CsFilter2DData::GetDstArrayLength()


int CsFilter2DData::GetxCols(void)
{
  return m_xCols;
} // CsFilter2DData::GetxCols()


int CsFilter2DData::GetxRows(void)
{
  return m_xRows;
} // CsFilter2DData::GetxRows()


int CsFilter2DData::GethCols(void)
{
  return m_hCols;
} // CsFilter2DData::GethCols()


int CsFilter2DData::GethRows(void)
{
  return m_hRows;
} // CsFilter2DData::GethRows()





//////////////////////////////////////////////////////////////////////////////
//
CwFilter2DData::CwFilter2DData(BOOL init)
{
  m_xSrc        = NULL;
  m_hSrc        = NULL;
  m_dst         = NULL;
  m_xCols       = 0;
  m_xRows       = 0;
  m_hCols       = 0;
  m_hRows       = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  TRY

  if(FALSE != init)
  {
    m_xCols       = GetRandomValue(4,14);
    m_xRows       = GetRandomValue(4,14);
    m_hCols       = GetRandomValue(4,14);
    m_hRows       = GetRandomValue(4,14);
    m_xSrc        = CreateShortArray(m_xCols * m_xRows);
    m_hSrc        = CreateFloatArray(m_hCols * m_hRows);
    m_dst         = CreateShortArray(m_xCols * m_xRows);
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_xSrc,m_xCols * m_xRows);
    FillArray(m_hSrc,m_hCols * m_hRows);
    ZeroArray(m_dst, m_xCols * m_xRows);
  }

  CATCH(CMyException,exception)

  exception->AddString("It is impossible to construct the object!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in constructor");

  END_CATCH_ALL

  return;
} // CwFilter2DData ctor


CwFilter2DData::~CwFilter2DData()
{
  TRACE("in CwFilter2DData destructor\n");
  TRACE("m_xSrc : 0x%08X\n",m_xSrc);
  TRACE("m_hSrc : 0x%08X\n",m_hSrc);
  TRACE("m_dst  : 0x%08X\n",m_dst);

  TRY

  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_hSrc)
  {
    nspFree(m_hSrc);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  CATCH_ALL

  THROW("nspFree() failed!");

  END_CATCH_ALL

  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;

  return;
} // CwFilter2DData dtor




CwFilter2DData& CwFilter2DData::operator=(CwFilter2DData& src)
{
  TRY

  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }

  if(NULL != m_hSrc)
  {
    nspFree(m_hSrc);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_xCols       = src.GetxCols();
  m_xRows       = src.GetxRows();
  m_hCols       = src.GethCols();
  m_hRows       = src.GethRows();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  m_xSrc        = DuplicateArray(src.GetxSrcArray(),m_xCols*m_xRows);
  m_hSrc        = DuplicateArray(src.GethSrcArray(),m_hCols*m_hRows);
  m_dst         = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());

  CATCH(CMyException,exception)

  exception->AddString("assigment operator failed!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in assigment operator!");

  END_CATCH_ALL
  return *this;
} // operator=()




short* CwFilter2DData::GetxSrcArray(void)
{
  return m_xSrc;
} // CwFilter2DData::GetxSrcArray()


float* CwFilter2DData::GethSrcArray(void)
{
  return m_hSrc;
} // CwFilter2DData::GethSrcArray()


short* CwFilter2DData::GetDstArray(void)
{
  return m_dst;
} // CwFilter2DData::GetDstArray()


int CwFilter2DData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwFilter2DData::GetScaleMode()


int CwFilter2DData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwFilter2DData::GetScaleFactor()


int CwFilter2DData::GetDstArrayLength(void)
{
  return m_xCols*m_xRows;
} // CwFilter2DData::GetDstArrayLength()


int CwFilter2DData::GetxCols(void)
{
  return m_xCols;
} // CwFilter2DData::GetxCols()


int CwFilter2DData::GetxRows(void)
{
  return m_xRows;
} // CwFilter2DData::GetxRows()


int CwFilter2DData::GethCols(void)
{
  return m_hCols;
} // CwFilter2DData::GethCols()


int CwFilter2DData::GethRows(void)
{
  return m_hRows;
} // CwFilter2DData::GethRows()


