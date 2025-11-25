
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: FirData.cpp                            $
//    $Revision:: 9                                      $
//    $Modtime:: 5.05.98 18:02            $ $Nokeywords: $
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
#ifndef __FIRDATA_H__
#include "FirData.h"
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




IMPLEMENT_DYNAMIC(CdFirData,CTestData)
IMPLEMENT_DYNAMIC(CsFirData,CTestData)
IMPLEMENT_DYNAMIC(CwFirData,CTestData)




//////////////////////////////////////////////////////////////////////////////
//
CdFirData::CdFirData(BOOL init)
{
  m_src    = NULL;
  m_dst    = NULL;
  m_state  = NULL;
  m_delay  = NULL;
  m_tapVal = NULL;
  m_tapLen = 0;
  m_len    = 0;

  if(FALSE != init)
  {
    m_len    = GetRandomValue(32,1024);
    m_tapLen = GetRandomValue(3,7);
    m_tapVal = CreateDoubleArray(m_tapLen);
    m_src    = CreateDoubleArray(m_len);
    m_dst    = CreateDoubleArray(m_len);
    m_state  = CreateNSPFirState();
    m_delay  = NULL;

    FillArray(m_src,m_len);
    FillArray(m_tapVal,m_tapLen);
    ZeroArray(m_dst,m_len);
    InitFirState(m_tapVal,m_tapLen,m_delay);
  }

  return;
} // CdFirData ctor


CdFirData::~CdFirData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_tapVal)
  {
    nspFree(m_tapVal);
  }

  if(NULL != m_delay)
  {
    nspFree(m_delay);
  }

  if(NULL != m_state)
  {
    nspFirFree(m_state);
    nspFree(m_state);
  }

  m_src    = NULL;
  m_dst    = NULL;
  m_tapVal = NULL;
  m_delay  = NULL;
  m_state  = NULL;

  return;
} // CdFirData dtor




CdFirData& CdFirData::operator=(CdFirData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_tapVal)
  {
    nspFree(m_tapVal);
  }

  if(NULL != m_delay)
  {
    nspFree(m_delay);
  }

  if(NULL != m_state)
  {
    nspFirFree(m_state);
    nspFree(m_state);
  }

  m_src    = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst    = DuplicateArray(src.GetDstArray(),src.GetArrayLength());
  m_tapVal = DuplicateArray(src.GetTapVal(),src.GetTapLen());

  m_delay  = NULL;
  m_len    = src.GetArrayLength();
  m_tapLen = src.GetTapLen();

  m_state  = CreateNSPFirState();

  InitFirState(m_tapVal,m_tapLen,m_delay);

  return *this;
} // operator=()




double* CdFirData::GetSrcArray(void)
{
  return m_src;
} // CdFirData::GetSrcArray()


double* CdFirData::GetDstArray(void)
{
  return m_dst;
} // CdFirData::GetDstArray()


double* CdFirData::GetTapVal(void)
{
  return m_tapVal;
} // CdFirData::GetTapVal()


int CdFirData::GetArrayLength(void)
{
  return m_len;
} // CdFirData::GetArrayLength()


NSPFirState* CdFirData::GetFirState(void)
{
  return m_state;
} // CdFirData::GetFirState()


int CdFirData::GetTapLen(void)
{
  return m_tapLen;
} // CdFirData::GetTapLen()


void CdFirData::InitFirState(double* tapVal,int tapLen,double* delay)
{
  nspdFirInit(tapVal,tapLen,delay,m_state);
  return;
} // CdFirData::InitFirState()




//////////////////////////////////////////////////////////////////////////////
//
CsFirData::CsFirData(BOOL init)
{
  m_src    = NULL;
  m_dst    = NULL;
  m_state  = NULL;
  m_delay  = NULL;
  m_tapVal = NULL;
  m_tapLen = 0;
  m_len    = 0;

  if(FALSE != init)
  {
    m_len    = GetRandomValue(32,1024);
    m_tapLen = GetRandomValue(3,7);
    m_tapVal = CreateFloatArray(m_tapLen);
    m_src    = CreateFloatArray(m_len);
    m_dst    = CreateFloatArray(m_len);
    m_state  = CreateNSPFirState();
    m_delay  = NULL;

    FillArray(m_src,m_len);
    FillArray(m_tapVal,m_tapLen);
    ZeroArray(m_dst,m_len);
    InitFirState(m_tapVal,m_tapLen,m_delay);
  }

  return;
} // CsFirData ctor


CsFirData::~CsFirData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_tapVal)
  {
    nspFree(m_tapVal);
  }

  if(NULL != m_delay)
  {
    nspFree(m_delay);
  }

  if(NULL != m_state)
  {
    nspFirFree(m_state);
    nspFree(m_state);
  }

  m_src    = NULL;
  m_dst    = NULL;
  m_tapVal = NULL;
  m_delay  = NULL;
  m_state  = NULL;

  return;
} // CsFirData dtor




CsFirData& CsFirData::operator=(CsFirData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_tapVal)
  {
    nspFree(m_tapVal);
  }

  if(NULL != m_delay)
  {
    nspFree(m_delay);
  }

  if(NULL != m_state)
  {
    nspFirFree(m_state);
    nspFree(m_state);
  }

  m_src    = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst    = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_tapVal = DuplicateArray(src.GetTapVal(),src.GetTapLen());
  m_delay  = NULL;
  m_len    = src.GetArrayLength();
  m_tapLen = src.GetTapLen();

  m_state  = CreateNSPFirState();

  InitFirState(m_tapVal,m_tapLen,m_delay);

  return *this;
} // operator=()




float* CsFirData::GetSrcArray(void)
{
  return m_src;
} // CsFirData::GetSrcArray()


float* CsFirData::GetDstArray(void)
{
  return m_dst;
} // CsFirData::GetDstArray()


float* CsFirData::GetTapVal(void)
{
  return m_tapVal;
} // CsFirData::GetTapVal()


int CsFirData::GetArrayLength(void)
{
  return m_len;
} // CsFirData::GetArrayLength()


NSPFirState* CsFirData::GetFirState(void)
{
  return m_state;
} // CsFirData::GetFirState()


int CsFirData::GetTapLen(void)
{
  return m_tapLen;
} // CsFirData::GetTapLen()


void CsFirData::InitFirState(float* tapVal,int tapLen,float* delay)
{
  nspsFirInit(tapVal,tapLen,delay,m_state);
  return;
} // CsFirData::InitFirState()




//////////////////////////////////////////////////////////////////////////////
//
CwFirData::CwFirData(BOOL init)
{
  m_src         = NULL;
  m_dst         = NULL;
  m_state       = NULL;
  m_delay       = NULL;
  m_tapVal      = NULL;
  m_tapLen      = 0;
  m_len         = 0;
  m_ScaleMode   = 0;
  m_ScaleFactor = 0;

  if(FALSE != init)
  {
    m_len         = GetRandomValue(32,1024);
    m_tapLen      = GetRandomValue(3,7);
    m_tapVal      = CreateFloatArray(m_tapLen);
    m_src         = CreateShortArray(m_len);
    m_dst         = CreateShortArray(m_len);
    m_state       = CreateNSPFirState();
    m_delay       = NULL;
    m_ScaleMode   = CTestData::GetScaleMode();
    m_ScaleFactor = CTestData::GetScaleFactor();

    FillArray(m_src,m_len);
    FillArray(m_tapVal,m_tapLen);
    ZeroArray(m_dst,m_len);
    InitFirState(m_tapVal,m_tapLen,m_delay);
  }

  return;
} // CwFirData ctor


CwFirData::~CwFirData()
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_tapVal)
  {
    nspFree(m_tapVal);
  }

  if(NULL != m_delay)
  {
    nspFree(m_delay);
  }

  if(NULL != m_state)
  {
    nspFirFree(m_state);
    nspFree(m_state);
  }

  m_src    = NULL;
  m_dst    = NULL;
  m_tapVal = NULL;
  m_delay  = NULL;
  m_state  = NULL;

  return;
} // CwFirData dtor




CwFirData& CwFirData::operator=(CwFirData& src)
{
  if(NULL != m_src)
  {
    nspFree(m_src);
  }

  if(NULL != m_dst)
  {
    nspFree(m_dst);
  }

  if(NULL != m_tapVal)
  {
    nspFree(m_tapVal);
  }

  if(NULL != m_delay)
  {
    nspFree(m_delay);
  }

  if(NULL != m_state)
  {
    nspFirFree(m_state);
    nspFree(m_state);
  }

  m_src         = DuplicateArray(src.GetSrcArray(),src.GetArrayLength());
  m_dst         = DuplicateArray(src.GetDstArray(),src.GetArrayLength());

  m_tapVal      = DuplicateArray(src.GetTapVal(),src.GetTapLen());
  m_delay       = NULL;
  m_len         = src.GetArrayLength();
  m_tapLen      = src.GetTapLen();

  m_state       = CreateNSPFirState();

  m_ScaleMode   = src.GetScaleMode();
  m_ScaleFactor = src.GetScaleFactor();

  InitFirState(m_tapVal,m_tapLen,m_delay);

  return *this;
} // operator=()




short* CwFirData::GetSrcArray(void)
{
  return m_src;
} // CwFirData::GetSrcArray()


short* CwFirData::GetDstArray(void)
{
  return m_dst;
} // CwFirData::GetDstArray()


float* CwFirData::GetTapVal(void)
{
  return m_tapVal;
} // CwFirData::GetTapVal()


int CwFirData::GetArrayLength(void)
{
  return m_len;
} // CwFirData::GetArrayLength()


int CwFirData::GetScaleMode(void)
{
  return m_ScaleMode;
} // CwFirData::GetScaleMode()


int CwFirData::GetScaleFactor(void)
{
  return m_ScaleFactor;
} // CwFirData::GetScaleFactor()


NSPFirState* CwFirData::GetFirState(void)
{
  return m_state;
} // CwFirData::GetFirState()


int CwFirData::GetTapLen(void)
{
  return m_tapLen;
} // CwFirData::GetTapLen()


void CwFirData::InitFirState(float* tapVal,int tapLen,short* delay)
{
  nspwFirInit(tapVal,tapLen,delay,m_state);
  return;
} // CwFirData::InitFirState()

