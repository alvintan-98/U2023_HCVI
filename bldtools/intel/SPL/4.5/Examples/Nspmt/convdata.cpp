
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: ConvData.cpp                           $
//    $Revision:: 7                                      $
//    $Modtime:: 5.05.98 17:27            $ $Nokeywords: $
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
#ifndef __CONVDATA_H__
#include "ConvData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CzConvData,CTestData)
IMPLEMENT_DYNAMIC(CcConvData,CTestData)
IMPLEMENT_DYNAMIC(CdConvData,CTestData)
IMPLEMENT_DYNAMIC(CsConvData,CTestData)
IMPLEMENT_DYNAMIC(CwConvData,CTestData)
IMPLEMENT_DYNAMIC(CzdConvData,CTestData)
IMPLEMENT_DYNAMIC(CdzConvData,CTestData)
IMPLEMENT_DYNAMIC(CcsConvData,CTestData)
IMPLEMENT_DYNAMIC(CscConvData,CTestData)

IMPLEMENT_DYNAMIC(CdConv2DData,CTestData)
IMPLEMENT_DYNAMIC(CsConv2DData,CTestData)
IMPLEMENT_DYNAMIC(CwConv2DData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
CzConvData::CzConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateDCplxArray(m_xLen);
    m_hSrc = CreateDCplxArray(m_hLen);
    m_dst  = CreateDCplxArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CzConvData ctor


CzConvData::~CzConvData()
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
} // CzConvData dtor




CzConvData& CzConvData::operator=(CzConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




DCplx* CzConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CzConvData::GetxSrcArray()


DCplx* CzConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CzConvData::GethSrcArray()


DCplx* CzConvData::GetDstArray(void)
{
  return m_dst;
} // CzConvData::GetDstArray()


int CzConvData::GetxLen(void)
{
  return m_xLen;
} // CzConvData::GetxLen()


int CzConvData::GethLen(void)
{
  return m_hLen;
} // CzConvData::GethLen()


int CzConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CzConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CcConvData::CcConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateSCplxArray(m_xLen);
    m_hSrc = CreateSCplxArray(m_hLen);
    m_dst  = CreateSCplxArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CcConvData ctor


CcConvData::~CcConvData()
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
} // CcConvData dtor




CcConvData& CcConvData::operator=(CcConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




SCplx* CcConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CcConvData::GetxSrcArray()


SCplx* CcConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CcConvData::GethSrcArray()


SCplx* CcConvData::GetDstArray(void)
{
  return m_dst;
} // CcConvData::GetDstArray()


int CcConvData::GetxLen(void)
{
  return m_xLen;
} // CcConvData::GetxLen()


int CcConvData::GethLen(void)
{
  return m_hLen;
} // CcConvData::GethLen()


int CcConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CcConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CdConvData::CdConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateDoubleArray(m_xLen);
    m_hSrc = CreateDoubleArray(m_hLen);
    m_dst  = CreateDoubleArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CdConvData ctor


CdConvData::~CdConvData()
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
} // CdConvData dtor




CdConvData& CdConvData::operator=(CdConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




double* CdConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdConvData::GetxSrcArray()


double* CdConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CdConvData::GethSrcArray()


double* CdConvData::GetDstArray(void)
{
  return m_dst;
} // CdConvData::GetDstArray()


int CdConvData::GetxLen(void)
{
  return m_xLen;
} // CdConvData::GetxLen()


int CdConvData::GethLen(void)
{
  return m_hLen;
} // CdConvData::GethLen()


int CdConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CdConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CsConvData::CsConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateFloatArray(m_xLen);
    m_hSrc = CreateFloatArray(m_hLen);
    m_dst  = CreateFloatArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CsConvData ctor


CsConvData::~CsConvData()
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
} // CsConvData dtor




CsConvData& CsConvData::operator=(CsConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




float* CsConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CsConvData::GetxSrcArray()


float* CsConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CsConvData::GethSrcArray()


float* CsConvData::GetDstArray(void)
{
  return m_dst;
} // CsConvData::GetDstArray()


int CsConvData::GetxLen(void)
{
  return m_xLen;
} // CsConvData::GetxLen()


int CsConvData::GethLen(void)
{
  return m_hLen;
} // CsConvData::GethLen()


int CsConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CsConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CwConvData::CwConvData(BOOL init)
{
  m_xSrc        = NULL;
  m_hSrc        = NULL;
  m_dst         = NULL;
  m_xLen        = 0;
  m_hLen        = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_xLen        = GetRandomValue(4,512);
    m_hLen        = GetRandomValue(4,64);
    m_xSrc        = CreateShortArray(m_xLen);
    m_hSrc        = CreateShortArray(m_hLen);
    m_dst         = CreateShortArray(m_xLen+m_hLen-1);
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CwConvData ctor


CwConvData::~CwConvData()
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

  m_xSrc        = NULL;
  m_hSrc        = NULL;
  m_dst         = NULL;
  m_xLen        = 0;
  m_hLen        = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  return;
} // CwConvData dtor




CwConvData& CwConvData::operator=(CwConvData& src)
{
  m_xLen        = src.GetxLen();
  m_hLen        = src.GethLen();
  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  if(NULL != m_xSrc)
  {
    nspFree(m_xSrc);
  }
  else
  {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL != m_hSrc)
  {
    nspFree(m_hSrc);
  }
  else
  {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }
  else
  {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




short* CwConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CwConvData::GetxSrcArray()


short* CwConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CwConvData::GethSrcArray()


short* CwConvData::GetDstArray(void)
{
  return m_dst;
} // CwConvData::GetDstArray()


int CwConvData::GetxLen(void)
{
  return m_xLen;
} // CwConvData::GetxLen()


int CwConvData::GethLen(void)
{
  return m_hLen;
} // CwConvData::GethLen()


int CwConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CwConvData::GetDstArrayLength()


int CwConvData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwConvData::GetScaleMode()


int CwConvData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwConvData::GetScaleFactor()




//////////////////////////////////////////////////////////////////////////////
//
CzdConvData::CzdConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateDCplxArray(m_xLen);
    m_hSrc = CreateDoubleArray(m_hLen);
    m_dst  = CreateDCplxArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CzdConvData ctor


CzdConvData::~CzdConvData()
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
} // CzdConvData dtor




CzdConvData& CzdConvData::operator=(CzdConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




DCplx* CzdConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CzdConvData::GetxSrcArray()


double* CzdConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CzdConvData::GethSrcArray()


DCplx* CzdConvData::GetDstArray(void)
{
  return m_dst;
} // CzdConvData::GetDstArray()


int CzdConvData::GetxLen(void)
{
  return m_xLen;
} // CzdConvData::GetxLen()


int CzdConvData::GethLen(void)
{
  return m_hLen;
} // CzdConvData::GethLen()


int CzdConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CzdConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CdzConvData::CdzConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateDoubleArray(m_xLen);
    m_hSrc = CreateDCplxArray(m_hLen);
    m_dst  = CreateDCplxArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CdzConvData ctor


CdzConvData::~CdzConvData()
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
} // CdzConvData dtor




CdzConvData& CdzConvData::operator=(CdzConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




double* CdzConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdzConvData::GetxSrcArray()


DCplx* CdzConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CdzConvData::GethSrcArray()


DCplx* CdzConvData::GetDstArray(void)
{
  return m_dst;
} // CdzConvData::GetDstArray()


int CdzConvData::GetxLen(void)
{
  return m_xLen;
} // CdzConvData::GetxLen()


int CdzConvData::GethLen(void)
{
  return m_hLen;
} // CdzConvData::GethLen()


int CdzConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CdzConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CcsConvData::CcsConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateSCplxArray(m_xLen);
    m_hSrc = CreateFloatArray(m_hLen);
    m_dst  = CreateSCplxArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CcsConvData ctor


CcsConvData::~CcsConvData()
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
} // CcsConvData dtor




CcsConvData& CcsConvData::operator=(CcsConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




SCplx* CcsConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CcsConvData::GetxSrcArray()


float* CcsConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CcsConvData::GethSrcArray()


SCplx* CcsConvData::GetDstArray(void)
{
  return m_dst;
} // CcsConvData::GetDstArray()


int CcsConvData::GetxLen(void)
{
  return m_xLen;
} // CcsConvData::GetxLen()


int CcsConvData::GethLen(void)
{
  return m_hLen;
} // CcsConvData::GethLen()


int CcsConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CcsConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CscConvData::CscConvData(BOOL init)
{
  m_xSrc = NULL;
  m_hSrc = NULL;
  m_dst  = NULL;
  m_xLen = 0;
  m_hLen = 0;

  if(FALSE != init)
  {
    m_xLen = GetRandomValue(4,512);
    m_hLen = GetRandomValue(4,64);
    m_xSrc = CreateFloatArray(m_xLen);
    m_hSrc = CreateSCplxArray(m_hLen);
    m_dst  = CreateSCplxArray(m_xLen+m_hLen-1);

    FillArray(m_xSrc,m_xLen);
    FillArray(m_hSrc,m_hLen);
    ZeroArray(m_dst, m_xLen+m_hLen-1);
  }

  return;
} // CscConvData ctor


CscConvData::~CscConvData()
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
} // CscConvData dtor




CscConvData& CscConvData::operator=(CscConvData& src)
{
  m_xLen = src.GetxLen();
  m_hLen = src.GethLen();

  if(NULL!=m_xSrc) {
    nspFree(m_xSrc);
  } else {
    m_xSrc = DuplicateArray(src.GetxSrcArray(),src.GetxLen());
  }

  if(NULL!=m_hSrc) {
    nspFree(m_hSrc);
  } else {
    m_hSrc = DuplicateArray(src.GethSrcArray(),src.GethLen());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst = DuplicateArray(src.GetDstArray(),src.GetDstArrayLength());
  }

  return *this;
} // operator=()




float* CscConvData::GetxSrcArray(void)
{
  return m_xSrc;
} // CscConvData::GetxSrcArray()


SCplx* CscConvData::GethSrcArray(void)
{
  return m_hSrc;
} // CscConvData::GethSrcArray()


SCplx* CscConvData::GetDstArray(void)
{
  return m_dst;
} // CscConvData::GetDstArray()


int CscConvData::GetxLen(void)
{
  return m_xLen;
} // CscConvData::GetxLen()


int CscConvData::GethLen(void)
{
  return m_hLen;
} // CscConvData::GethLen()


int CscConvData::GetDstArrayLength(void)
{
  return m_xLen+m_hLen-1;
} // CscConvData::GetDstArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
CdConv2DData::CdConv2DData(BOOL init)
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
    m_dst   = CreateDoubleArray((m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));

    FillArray(m_xSrc,m_xCols * m_xRows);
    FillArray(m_hSrc,m_hCols * m_hRows);
    ZeroArray(m_dst,(m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));
  }

  return;
} // CdConv2DData ctor


CdConv2DData::~CdConv2DData()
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
} // CdConv2DData dtor




CdConv2DData& CdConv2DData::operator=(CdConv2DData& src)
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
  m_dst   = DuplicateArray(src.GetDstArray(),(m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));

  return *this;
} // operator=()




double* CdConv2DData::GetxSrcArray(void)
{
  return m_xSrc;
} // CdConv2DData::GetxSrcArray()


double* CdConv2DData::GethSrcArray(void)
{
  return m_hSrc;
} // CdConv2DData::GethSrcArray()


double* CdConv2DData::GetDstArray(void)
{
  return m_dst;
} // CdConv2DData::GetDstArray()


int CdConv2DData::GetDstArrayLength(void)
{
  return (m_xCols+m_hCols-1)*(m_xRows+m_hRows-1);
} // CdConv2DData::GetDstArrayLength()


int CdConv2DData::GetxCols(void)
{
  return m_xCols;
} // CdConv2DData::GetxCols()


int CdConv2DData::GetxRows(void)
{
  return m_xRows;
} // CdConv2DData::GetxRows()


int CdConv2DData::GethCols(void)
{
  return m_hCols;
} // CdConv2DData::GethCols()


int CdConv2DData::GethRows(void)
{
  return m_hRows;
} // CdConv2DData::GethRows()




//////////////////////////////////////////////////////////////////////////////
//
CsConv2DData::CsConv2DData(BOOL init)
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
    m_dst   = CreateFloatArray((m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));

    FillArray(m_xSrc,m_xCols * m_xRows);
    FillArray(m_hSrc,m_hCols * m_hRows);
    ZeroArray(m_dst,(m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));
  }

  return;
} // CsConv2DData ctor


CsConv2DData::~CsConv2DData()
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
} // CsConv2DData dtor




CsConv2DData& CsConv2DData::operator=(CsConv2DData& src)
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
  m_dst   = DuplicateArray(src.GetDstArray(),(m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));

  return *this;
} // operator=()




float* CsConv2DData::GetxSrcArray(void)
{
  return m_xSrc;
} // CsConv2DData::GetxSrcArray()


float* CsConv2DData::GethSrcArray(void)
{
  return m_hSrc;
} // CsConv2DData::GethSrcArray()


float* CsConv2DData::GetDstArray(void)
{
  return m_dst;
} // CsConv2DData::GetDstArray()


int CsConv2DData::GetDstArrayLength(void)
{
  return (m_xCols+m_hCols-1)*(m_xRows+m_hRows-1);
} // CsConv2DData::GetDstArrayLength()


int CsConv2DData::GetxCols(void)
{
  return m_xCols;
} // CsConv2DData::GetxCols()


int CsConv2DData::GetxRows(void)
{
  return m_xRows;
} // CsConv2DData::GetxRows()


int CsConv2DData::GethCols(void)
{
  return m_hCols;
} // CsConv2DData::GethCols()


int CsConv2DData::GethRows(void)
{
  return m_hRows;
} // CsConv2DData::GethRows()





//////////////////////////////////////////////////////////////////////////////
//
CwConv2DData::CwConv2DData(BOOL init)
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
    m_hSrc        = CreateShortArray(m_hCols * m_hRows);
    m_dst         = CreateShortArray((m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_xSrc,m_xCols * m_xRows);
    FillArray(m_hSrc,m_hCols * m_hRows);
    ZeroArray(m_dst,(m_xCols+m_hCols-1)*(m_xRows+m_hRows-1));
  }

  CATCH(CMyException,exception)

  exception->AddString("It is impossible to construct the object!",THIS_FILE,__LINE__);
  throw exception;

  AND_CATCH_ALL

  THROW("Unexpected exception in constructor");

  END_CATCH_ALL

  return;
} // CwConv2DData ctor


CwConv2DData::~CwConv2DData()
{
  TRACE("in CwConv2DData destructor\n");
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
} // CwConv2DData dtor




CwConv2DData& CwConv2DData::operator=(CwConv2DData& src)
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




short* CwConv2DData::GetxSrcArray(void)
{
  return m_xSrc;
} // CwConv2DData::GetxSrcArray()


short* CwConv2DData::GethSrcArray(void)
{
  return m_hSrc;
} // CwConv2DData::GethSrcArray()


short* CwConv2DData::GetDstArray(void)
{
  return m_dst;
} // CwConv2DData::GetDstArray()


int CwConv2DData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwConv2DData::GetScaleMode()


int CwConv2DData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwConv2DData::GetScaleFactor()


int CwConv2DData::GetDstArrayLength(void)
{
  return (m_xCols+m_hCols-1)*(m_xRows+m_hRows-1);
} // CwConv2DData::GetDstArrayLength()


int CwConv2DData::GetxCols(void)
{
  return m_xCols;
} // CwConv2DData::GetxCols()


int CwConv2DData::GetxRows(void)
{
  return m_xRows;
} // CwConv2DData::GetxRows()


int CwConv2DData::GethCols(void)
{
  return m_hCols;
} // CwConv2DData::GethCols()


int CwConv2DData::GethRows(void)
{
  return m_hRows;
} // CwConv2DData::GethRows()


