
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: DctData.h                              $
//    $Revision:: 9                                      $
//    $Modtime:: 14.06.98 15:50           $ $Nokeywords: $
//
//
*/


#ifndef __DCTDATA_H__
#define __DCTDATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
class CdDctData : public CTestData
{
private:
  double* m_src;
  double* m_dst;
  int     m_flags;
  int     m_len;

public:
  CdDctData(BOOL init = FALSE);
  virtual ~CdDctData();

  CdDctData& operator=(CdDctData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetdDctFlags(void);

  int InitdDctFlags(void);

  DECLARE_DYNAMIC(CdDctData)
}; // class CdDctData


//////////////////////////////////////////////////////////////////////////////
//
class CsDctData : public CTestData
{
private:
  float* m_src;
  float* m_dst;
  int    m_flags;
  int    m_len;

public:
  CsDctData(BOOL init = FALSE);
  virtual ~CsDctData();

  CsDctData& operator=(CsDctData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetsDctFlags(void);

  int InitsDctFlags(void);

  DECLARE_DYNAMIC(CsDctData)
}; // class CsDctData


//////////////////////////////////////////////////////////////////////////////
//
class CwDctData : public CTestData
{
private:
  short* m_src;
  short* m_dst;
  int    m_flags;
  int    m_len;

public:
  CwDctData(BOOL init = FALSE);
  virtual ~CwDctData();

  CwDctData& operator=(CwDctData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetwDctFlags(void);

  int InitwDctFlags(void);

  DECLARE_DYNAMIC(CwDctData)
}; // class CwDctData


#endif // __DCTDATA_H__
