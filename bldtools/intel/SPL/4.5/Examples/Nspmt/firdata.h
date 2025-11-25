
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: FirData.h                              $
//    $Revision:: 9                                      $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/


#ifndef __FIRDATA_H__
#define __FIRDATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
class CdFirData : public CTestData
{
private:
  double*      m_src;
  double*      m_dst;
  double*      m_delay;
  double*      m_tapVal;
  int          m_tapLen;
  NSPFirState* m_state;
  int          m_len;

public:
  CdFirData(BOOL init = FALSE);
  virtual ~CdFirData();

  CdFirData& operator=(CdFirData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  double* GetTapVal(void);
  void InitFirState(double* tapVal,int tapLen,double* delay);
  NSPFirState* GetFirState(void);
  int GetArrayLength(void);
  int GetTapLen(void);

  DECLARE_DYNAMIC(CdFirData)
}; // class CdFirData


//////////////////////////////////////////////////////////////////////////////
//
class CsFirData : public CTestData
{
private:
  float*       m_src;
  float*       m_dst;
  float*       m_delay;
  float*       m_tapVal;
  int          m_tapLen;
  NSPFirState* m_state;
  int          m_len;

public:
  CsFirData(BOOL init = FALSE);
  virtual ~CsFirData();

  CsFirData& operator=(CsFirData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  float* GetTapVal(void);
  void InitFirState(float* tapVal,int tapLen,float* delay);
  NSPFirState* GetFirState(void);
  int GetArrayLength(void);
  int GetTapLen(void);

  DECLARE_DYNAMIC(CsFirData)
}; // class CsFirData


//////////////////////////////////////////////////////////////////////////////
//
class CwFirData : public CTestData
{
private:
  short*       m_src;
  short*       m_dst;
  short*       m_delay;
  float*       m_tapVal;
  int          m_tapLen;
  NSPFirState* m_state;
  int          m_len;
  int          m_ScaleMode;
  int          m_ScaleFactor;

public:
  CwFirData(BOOL init = FALSE);
  virtual ~CwFirData();

  CwFirData& operator=(CwFirData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  float* GetTapVal(void);
  void InitFirState(float* tapVal,int tapLen,short* delay);
  NSPFirState* GetFirState(void);
  int GetArrayLength(void);
  int GetTapLen(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  DECLARE_DYNAMIC(CwFirData)
}; // class CwFirData


#endif // __FIRDATA_H__
