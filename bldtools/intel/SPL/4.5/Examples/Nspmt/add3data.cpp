
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: Add3Data.cpp                           $
//    $Revision:: 13                                     $
//    $Modtime:: 5.05.98 17:24            $ $Nokeywords: $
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
#ifndef __ADD3DATA_H__
#include "Add3Data.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CsbAdd3Data,CTestData)
IMPLEMENT_DYNAMIC(CcbAdd3Data,CTestData)
IMPLEMENT_DYNAMIC(CdbAdd3Data,CTestData)
IMPLEMENT_DYNAMIC(CzbAdd3Data,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
//
CsbAdd3Data::CsbAdd3Data(BOOL init)
{
  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;
  m_len  = 0;

  if(FALSE != init)
  {
    m_len  = GetRandomValue(32,1024);
    m_srcA = CreateFloatArray(m_len);
    m_srcB = CreateFloatArray(m_len);
    m_dst  = CreateFloatArray(m_len);

    FillArray(m_srcA,m_len);
    FillArray(m_srcB,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CsbAdd3Data ctor


CsbAdd3Data::~CsbAdd3Data()
{
  if(NULL != m_srcA)
  {
    nspFree(m_srcA);
  }

  if(NULL != m_srcB)
  {
    nspFree(m_srcB);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;

  return;
} // CsbAdd3Data dtor




CsbAdd3Data& CsbAdd3Data::operator=(CsbAdd3Data& src)
{
  if(NULL != m_srcA)
  {
    nspFree(m_srcA);
  }

  if(NULL != m_srcB)
  {
    nspFree(m_srcB);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_srcA = DuplicateArray(src.GetSrcAArray(),src.GetArrayLength());
  m_srcB = DuplicateArray(src.GetSrcBArray(),src.GetArrayLength());
  m_dst  = DuplicateArray(src.GetDstArray(),src.GetArrayLength());
  m_len  = src.GetArrayLength();

  return *this;
} // operator=()




float* CsbAdd3Data::GetSrcAArray(void)
{
  return m_srcA;
} // CsbAdd3Data::GetSrcAArray()


float* CsbAdd3Data::GetSrcBArray(void)
{
  return m_srcB;
} // CsbAdd3Data::GetSrcBArray()


float* CsbAdd3Data::GetDstArray(void)
{
  return m_dst;
} // CsbAdd3Data::GetDstArray()


int CsbAdd3Data::GetArrayLength(void)
{
  return m_len;
} // CsbAdd3Data::GetArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
//
CcbAdd3Data::CcbAdd3Data(BOOL init)
{
  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;
  m_len  = 0;

  if(FALSE != init)
  {
    m_len  = GetRandomValue(32,1024);
    m_srcA = CreateSCplxArray(m_len);
    m_srcB = CreateSCplxArray(m_len);
    m_dst  = CreateSCplxArray(m_len);

    FillArray(m_srcA,m_len);
    FillArray(m_srcB,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CcbAdd3Data ctor


CcbAdd3Data::~CcbAdd3Data()
{
  if(NULL != m_srcA)
  {
    nspFree(m_srcA);
  }

  if(NULL != m_srcB)
  {
    nspFree(m_srcB);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;

  return;
} // CcbAdd3Data dtor




CcbAdd3Data& CcbAdd3Data::operator=(CcbAdd3Data& src)
{
  if(NULL!=m_srcA) {
    nspFree(m_srcA);
  } else {
    m_srcA = DuplicateArray(src.GetSrcAArray(),src.GetArrayLength());
  }

  if(NULL!=m_srcB) {
    nspFree(m_srcB);
  } else {
    m_srcB = DuplicateArray(src.GetSrcBArray(),src.GetArrayLength());
  }

  if(NULL!=m_dst) {
    nspFree(m_dst);
  } else {
    m_dst  = DuplicateArray(src.GetDstArray(),src.GetArrayLength());
  }

  m_len  = src.GetArrayLength();

  return *this;
} // operator=()




SCplx* CcbAdd3Data::GetSrcAArray(void)
{
  return m_srcA;
} // CcbAdd3Data::GetSrcAArray()


SCplx* CcbAdd3Data::GetSrcBArray(void)
{
  return m_srcB;
} // CcbAdd3Data::GetSrcBArray()


SCplx* CcbAdd3Data::GetDstArray(void)
{
  return m_dst;
} // CcbAdd3Data::GetDstArray()


int CcbAdd3Data::GetArrayLength(void)
{
  return m_len;
} // CcbAdd3Data::GetArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
//
CdbAdd3Data::CdbAdd3Data(BOOL init)
{
  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;
  m_len  = 0;

  if(FALSE != init)
  {
    m_len  = GetRandomValue(32,1024);
    m_srcA = CreateDoubleArray(m_len);
    m_srcB = CreateDoubleArray(m_len);
    m_dst  = CreateDoubleArray(m_len);

    FillArray(m_srcA,m_len);
    FillArray(m_srcB,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CdbAdd3Data ctor


CdbAdd3Data::~CdbAdd3Data()
{
  if(NULL != m_srcA)
  {
    nspFree(m_srcA);
  }

  if(NULL != m_srcB)
  {
    nspFree(m_srcB);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;

  return;
} // CdbAdd3Data dtor




CdbAdd3Data& CdbAdd3Data::operator=(CdbAdd3Data& src)
{
  if(NULL != m_srcA)
  {
    nspFree(m_srcA);
  }

  if(NULL != m_srcB)
  {
    nspFree(m_srcB);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_srcA = DuplicateArray(src.GetSrcAArray(),src.GetArrayLength());
  m_srcB = DuplicateArray(src.GetSrcBArray(),src.GetArrayLength());
  m_dst  = DuplicateArray(src.GetDstArray(),src.GetArrayLength());
  m_len  = src.GetArrayLength();

  return *this;
} // operator=()




double* CdbAdd3Data::GetSrcAArray(void)
{
  return m_srcA;
} // CdbAdd3Data::GetSrcAArray()


double* CdbAdd3Data::GetSrcBArray(void)
{
  return m_srcB;
} // CdbAdd3Data::GetSrcBArray()


double* CdbAdd3Data::GetDstArray(void)
{
  return m_dst;
} // CdbAdd3Data::GetDstArray()


int CdbAdd3Data::GetArrayLength(void)
{
  return m_len;
} // CdbAdd3Data::GetArrayLength()




//////////////////////////////////////////////////////////////////////////////
//
//
CzbAdd3Data::CzbAdd3Data(BOOL init)
{
  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;
  m_len  = 0;

  if(FALSE != init)
  {
    m_len  = GetRandomValue(32,1024);
    m_srcA = CreateDCplxArray(m_len);
    m_srcB = CreateDCplxArray(m_len);
    m_dst  = CreateDCplxArray(m_len);

    FillArray(m_srcA,m_len);
    FillArray(m_srcB,m_len);
    ZeroArray(m_dst,m_len);
  }

  return;
} // CzbAdd3Data ctor


CzbAdd3Data::~CzbAdd3Data()
{
  if(NULL != m_srcA)
  {
    nspFree(m_srcA);
  }

  if(NULL != m_srcB)
  {
    nspFree(m_srcB);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_srcA = NULL;
  m_srcB = NULL;
  m_dst  = NULL;

  return;
} // CzbAdd3Data dtor




CzbAdd3Data& CzbAdd3Data::operator=(CzbAdd3Data& src)
{
  if(NULL != m_srcA)
  {
    nspFree(m_srcA);
  }

  if(NULL != m_srcB)
  {
    nspFree(m_srcB);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  m_srcA = DuplicateArray(src.GetSrcAArray(),src.GetArrayLength());
  m_srcB = DuplicateArray(src.GetSrcBArray(),src.GetArrayLength());
  m_dst  = DuplicateArray(src.GetDstArray(),src.GetArrayLength());
  m_len  = src.GetArrayLength();

  return *this;
} // operator=()




DCplx* CzbAdd3Data::GetSrcAArray(void)
{
  return m_srcA;
} // CzbAdd3Data::GetSrcAArray()


DCplx* CzbAdd3Data::GetSrcBArray(void)
{
  return m_srcB;
} // CzbAdd3Data::GetSrcBArray()


DCplx* CzbAdd3Data::GetDstArray(void)
{
  return m_dst;
} // CzbAdd3Data::GetDstArray()


int CzbAdd3Data::GetArrayLength(void)
{
  return m_len;
} // CzbAdd3Data::GetArrayLength()


