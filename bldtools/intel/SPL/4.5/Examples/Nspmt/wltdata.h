
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: WltData.h                              $
//    $Revision:: 8                                      $
//    $Modtime:: 14.06.98 15:52           $ $Nokeywords: $
//
//
*/


#ifndef __WLTDATA_H__
#define __WLTDATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
class CdWltData : public CTestData
{
private:
  double*      m_src;
  double*      m_dst;
  int          m_len;
  int          m_par1;
  int          m_par2;
  int          m_dataOrder;
  int          m_level;
  NSPWtState*  m_wtState;
  int          m_wtType;

public:
  CdWltData(BOOL init = FALSE);
  virtual ~CdWltData();

  CdWltData& operator=(CdWltData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetPar1(void);
  int GetPar2(void);
  int GetDataOrder(void);
  int GetLevel(void);
  int GetWtType(void);
  NSPWtState* GetWtState(void);

  int InitPar1(int type);
  int InitPar2(int type);
  void InitWtState(int par1,int par2,int order,int level,int type);

  DECLARE_DYNAMIC(CdWltData)
}; // class CdWltData


//////////////////////////////////////////////////////////////////////////////
//
class CsWltData : public CTestData
{
private:
  float*       m_src;
  float*       m_dst;
  int          m_len;
  int          m_par1;
  int          m_par2;
  int          m_dataOrder;
  int          m_level;
  NSPWtState*  m_wtState;
  int          m_wtType;

public:
  CsWltData(BOOL init = FALSE);
  virtual ~CsWltData();

  CsWltData& operator=(CsWltData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetPar1(void);
  int GetPar2(void);
  int GetDataOrder(void);
  int GetLevel(void);
  int GetWtType(void);
  NSPWtState* GetWtState(void);

  int InitPar1(int type);
  int InitPar2(int type);
  void InitWtState(int par1,int par2,int order,int level,int type);

  DECLARE_DYNAMIC(CsWltData)
}; // class CsWltData


//////////////////////////////////////////////////////////////////////////////
//
class CwWltData : public CTestData
{
private:
  short*      m_src;
  short*      m_dst;
  int          m_len;
  int          m_par1;
  int          m_par2;
  int          m_dataOrder;
  int          m_level;
  NSPWtState*  m_wtState;
  int          m_wtType;

public:
  CwWltData(BOOL init = FALSE);
  virtual ~CwWltData();

  CwWltData& operator=(CwWltData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetPar1(void);
  int GetPar2(void);
  int GetDataOrder(void);
  int GetLevel(void);
  int GetWtType(void);
  NSPWtState* GetWtState(void);

  int InitPar1(int type);
  int InitPar2(int type);
  void InitWtState(int par1,int par2,int order,int level,int type);

  DECLARE_DYNAMIC(CwWltData)
}; // class CwWltData


#endif // __WLTDATA_H__
