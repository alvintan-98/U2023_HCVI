
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: WltData.cpp                            $
//    $Revision:: 8                                      $
//    $Modtime:: 5.05.98 18:04            $ $Nokeywords: $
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
#ifndef __WLTDATA_H__
#include "WltData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CdWltData,CTestData)
IMPLEMENT_DYNAMIC(CsWltData,CTestData)
IMPLEMENT_DYNAMIC(CwWltData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
CdWltData::CdWltData(BOOL init)
{
  m_src       = NULL;
  m_dst       = NULL;
  m_wtState   = NULL;
  m_len       = 0;
  m_par1      = 0;
  m_par2      = 0;
  m_dataOrder = 0;
  m_level     = 0;
  m_wtType    = 0;

  if(FALSE != init)
  {
    m_dataOrder = GetRandomValue(4,14);
    m_level     = GetRandomValue(1,m_dataOrder-1);
    m_len       = 1 << m_dataOrder;
    m_src       = CreateDoubleArray(m_len);
    m_dst       = CreateDoubleArray(m_len);
    m_wtState   = CreateNSPWtState();
    m_wtType    = GetRandomValue(1,5);
    m_par1      = InitPar1(m_wtType);
    m_par2      = InitPar2(m_wtType);

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
    InitWtState(m_par1,m_par2,m_dataOrder,m_level,m_wtType);
  }

  return;
} // CdWltData ctor


CdWltData::~CdWltData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_wtState)
  {
    nspWtFree(m_wtState);
    nspFree(m_wtState);
  }

  m_src     = NULL;
  m_dst     = NULL;
  m_wtState = NULL;

  return;
} // CdWltData dtor




CdWltData& CdWltData::operator=(CdWltData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_wtState)
  {
    nspWtFree(m_wtState);
    nspFree(m_wtState);
  }

  m_dataOrder = src.GetDataOrder();
  m_len       = 1 << m_dataOrder;
  m_src       = DuplicateArray(src.GetSrcArray(),m_len);
  m_dst       = DuplicateArray(src.GetDstArray(),m_len);
  m_par1      = src.GetPar1();
  m_par2      = src.GetPar2();
  m_level     = src.GetLevel();
  m_wtType    = src.GetWtType();
  m_wtState   = CreateNSPWtState();

  InitWtState(m_par1,m_par2,m_dataOrder,m_level,m_wtType);

  return *this;
} // operator=()




double* CdWltData::GetSrcArray(void)
{
  return m_src;
} // CdWltData::GetSrcArray()


double* CdWltData::GetDstArray(void)
{
  return m_dst;
} // CdWltData::GetDstArray()


NSPWtState* CdWltData::GetWtState(void)
{
  return m_wtState;
} // CdWltData::GetWtState()


int CdWltData::GetPar1(void)
{
  return m_par1;
} // CdWltData::GetPar1()


int CdWltData::GetPar2(void)
{
  return m_par2;
} // CdWltData::GetPar2()


int CdWltData::GetLevel(void)
{
  return m_level;
} // CdWltData::GetLevel()


int CdWltData::GetDataOrder(void)
{
  return m_dataOrder;
} // CdWltData::GetDataOrder()


int CdWltData::GetWtType(void)
{
  return m_wtType;
} // CdWltData::GetWtType()


int CdWltData::InitPar1(int type)
{
  int p1 = 0;

  switch(type)
  {
    case NSP_Haar:
      p1 = 0;
      break;

    case NSP_Daublet:
      p1 = GetRandomValue(1,10);
      break;

    case NSP_Symmlet:
      p1 = GetRandomValue(1,7);
      break;

    case NSP_Coiflet:
      p1 = GetRandomValue(1,5);
      break;

    case NSP_Vaidyanathan:
      p1 = 0;
      break;
  }

  return p1;
} // CdWltData::InitPar1()


int CdWltData::InitPar2(int type)
{
  int p2 = 0;

  switch(type)
  {
    case NSP_Haar:
      p2 = 0;
      break;

    case NSP_Daublet:
      p2 = 0;
      break;

    case NSP_Symmlet:
      p2 = 0;
      break;

    case NSP_Coiflet:
      p2 = 0;
      break;

    case NSP_Vaidyanathan:
      p2 = 0;
      break;
  }

  return p2;
} // CdWltData::InitPar2()


void CdWltData::InitWtState(int par1,int par2,int order,int level,int type)
{
  nspdWtInit(par1,par2,order,level,m_wtState,type);
  return;
} // CdWltData::InitWtState()




//////////////////////////////////////////////////////////////////////////////
//
CsWltData::CsWltData(BOOL init)
{
  m_src       = NULL;
  m_dst       = NULL;
  m_wtState   = NULL;
  m_len       = 0;
  m_par1      = 0;
  m_par2      = 0;
  m_dataOrder = 0;
  m_level     = 0;
  m_wtType    = 0;

  if(FALSE != init)
  {
    m_dataOrder = GetRandomValue(4,14);
    m_level     = GetRandomValue(1,m_dataOrder-1);
    m_len       = 1 << m_dataOrder;
    m_src       = CreateFloatArray(m_len);
    m_dst       = CreateFloatArray(m_len);
    m_wtState   = CreateNSPWtState();
    m_wtType    = GetRandomValue(1,5);
    m_par1      = InitPar1(m_wtType);
    m_par2      = InitPar2(m_wtType);

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
    InitWtState(m_par1,m_par2,m_dataOrder,m_level,m_wtType);
  }

  return;
} // CsWltData ctor


CsWltData::~CsWltData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_wtState)
  {
    nspWtFree(m_wtState);
    nspFree(m_wtState);
  }

  m_src     = NULL;
  m_dst     = NULL;
  m_wtState = NULL;

  return;
} // CsWltData dtor




CsWltData& CsWltData::operator=(CsWltData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_wtState)
  {
    nspWtFree(m_wtState);
    nspFree(m_wtState);
  }

  m_dataOrder = src.GetDataOrder();
  m_len       = 1 << m_dataOrder;
  m_src       = DuplicateArray(src.GetSrcArray(),m_len);
  m_dst       = DuplicateArray(src.GetDstArray(),m_len);
  m_par1      = src.GetPar1();
  m_par2      = src.GetPar2();
  m_level     = src.GetLevel();
  m_wtType    = src.GetWtType();
  m_wtState   = CreateNSPWtState();

  InitWtState(m_par1,m_par2,m_dataOrder,m_level,m_wtType);

  return *this;
} // operator=()




float* CsWltData::GetSrcArray(void)
{
  return m_src;
} // CsWltData::GetSrcArray()


float* CsWltData::GetDstArray(void)
{
  return m_dst;
} // CsWltData::GetDstArray()


NSPWtState* CsWltData::GetWtState(void)
{
  return m_wtState;
} // CsWltData::GetWtState()


int CsWltData::GetPar1(void)
{
  return m_par1;
} // CsWltData::GetPar1()


int CsWltData::GetPar2(void)
{
  return m_par2;
} // CsWltData::GetPar2()


int CsWltData::GetLevel(void)
{
  return m_level;
} // CsWltData::GetLevel()


int CsWltData::GetDataOrder(void)
{
  return m_dataOrder;
} // CsWltData::GetDataOrder()


int CsWltData::GetWtType(void)
{
  return m_wtType;
} // CsWltData::GetWtType()


int CsWltData::InitPar1(int type)
{
  int p1 = 0;

  switch(type)
  {
    case NSP_Haar:
      p1 = 0;
      break;

    case NSP_Daublet:
      p1 = GetRandomValue(1,10);
      break;

    case NSP_Symmlet:
      p1 = GetRandomValue(1,7);
      break;

    case NSP_Coiflet:
      p1 = GetRandomValue(1,5);
      break;

    case NSP_Vaidyanathan:
      p1 = 0;
      break;
  }

  return p1;
} // CsWltData::InitPar1()


int CsWltData::InitPar2(int type)
{
  int p2 = 0;

  switch(type)
  {
    case NSP_Haar:
      p2 = 0;
      break;

    case NSP_Daublet:
      p2 = 0;
      break;

    case NSP_Symmlet:
      p2 = 0;
      break;

    case NSP_Coiflet:
      p2 = 0;
      break;

    case NSP_Vaidyanathan:
      p2 = 0;
      break;
  }

  return p2;
} // CsWltData::InitPar2()


void CsWltData::InitWtState(int par1,int par2,int order,int level,int type)
{
  nspsWtInit(par1,par2,order,level,m_wtState,type);
  return;
} // CsWltData::InitWtState()





//////////////////////////////////////////////////////////////////////////////
//
CwWltData::CwWltData(BOOL init)
{
  m_src       = NULL;
  m_dst       = NULL;
  m_wtState   = NULL;
  m_len       = 0;
  m_par1      = 0;
  m_par2      = 0;
  m_dataOrder = 0;
  m_level     = 0;
  m_wtType    = 0;

  if(FALSE != init)
  {
    m_dataOrder = GetRandomValue(4,14);
    m_level     = GetRandomValue(1,m_dataOrder-1);
    m_len       = 1 << m_dataOrder;
    m_src       = CreateShortArray(m_len);
    m_dst       = CreateShortArray(m_len);
    m_wtState   = CreateNSPWtState();
    m_wtType    = GetRandomValue(1,5);
    m_par1      = InitPar1(m_wtType);
    m_par2      = InitPar2(m_wtType);

    FillArray(m_src,m_len);
    ZeroArray(m_dst,m_len);
    InitWtState(m_par1,m_par2,m_dataOrder,m_level,m_wtType);
  }

  return;
} // CwWltData ctor


CwWltData::~CwWltData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_wtState)
  {
    nspWtFree(m_wtState);
    nspFree(m_wtState);
  }

  m_src     = NULL;
  m_dst     = NULL;
  m_wtState = NULL;

  return;
} // CwWltData dtor




CwWltData& CwWltData::operator=(CwWltData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_wtState)
  {
    nspWtFree(m_wtState);
    nspFree(m_wtState);
  }

  m_dataOrder = src.GetDataOrder();
  m_len       = 1 << m_dataOrder;
  m_src       = DuplicateArray(src.GetSrcArray(),m_len);
  m_dst       = DuplicateArray(src.GetDstArray(),m_len);
  m_par1      = src.GetPar1();
  m_par2      = src.GetPar2();
  m_level     = src.GetLevel();
  m_wtType    = src.GetWtType();
  m_wtState   = CreateNSPWtState();

  InitWtState(m_par1,m_par2,m_dataOrder,m_level,m_wtType);

  return *this;
} // operator=()




short* CwWltData::GetSrcArray(void)
{
  return m_src;
} // CwWltData::GetSrcArray()


short* CwWltData::GetDstArray(void)
{
  return m_dst;
} // CwWltData::GetDstArray()


NSPWtState* CwWltData::GetWtState(void)
{
  return m_wtState;
} // CwWltData::GetWtState()


int CwWltData::GetPar1(void)
{
  return m_par1;
} // CwWltData::GetPar1()


int CwWltData::GetPar2(void)
{
  return m_par2;
} // CwWltData::GetPar2()


int CwWltData::GetLevel(void)
{
  return m_level;
} // CwWltData::GetLevel()


int CwWltData::GetDataOrder(void)
{
  return m_dataOrder;
} // CwWltData::GetDataOrder()


int CwWltData::GetWtType(void)
{
  return m_wtType;
} // CwWltData::GetWtType()


int CwWltData::InitPar1(int type)
{
  int p1 = 0;
  switch(type)
  {
    case NSP_Haar:
      p1 = 0;
      break;

    case NSP_Daublet:
      p1 = GetRandomValue(1,10);
      break;

    case NSP_Symmlet:
      p1 = GetRandomValue(1,7);
      break;

    case NSP_Coiflet:
      p1 = GetRandomValue(1,5);
      break;

    case NSP_Vaidyanathan:
      p1 = 0;
      break;
  }

  return p1;
} // CwWltData::InitPar1()


int CwWltData::InitPar2(int type)
{
  int p2 = 0;

  switch(type)
  {
    case NSP_Haar:
      p2 = 0;
      break;

    case NSP_Daublet:
      p2 = 0;
      break;

    case NSP_Symmlet:
      p2 = 0;
      break;

    case NSP_Coiflet:
      p2 = 0;
      break;

    case NSP_Vaidyanathan:
      p2 = 0;
      break;
  }

  return p2;
} // CwWltData::InitPar2()


void CwWltData::InitWtState(int par1,int par2,int order,int level,int type)
{
  nspwWtInit(par1,par2,order,level,m_wtState,type);
  return;
} // CwWltData::InitWtState()


