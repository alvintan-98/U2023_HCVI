
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: DftData.h                              $
//    $Revision:: 14                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/


#ifndef __DFTDATA_H__
#define __DFTDATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
class CzDftData : public CTestData
{
private:
  DCplx* m_src;
  DCplx* m_dst;
  int    m_flags;
  int    m_len;

public:
  CzDftData(BOOL init = FALSE);
  virtual ~CzDftData();

  CzDftData& operator=(CzDftData& src);

  DCplx* GetSrcArray(void);
  DCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetzDftFlags(void);

  int InitzDftFlags(void);

  DECLARE_DYNAMIC(CzDftData)
}; // class CzDftData


//////////////////////////////////////////////////////////////////////////////
//
class CcDftData : public CTestData
{
private:
  SCplx* m_src;
  SCplx* m_dst;
  int    m_flags;
  int    m_len;

public:
  CcDftData(BOOL init = FALSE);
  virtual ~CcDftData();

  CcDftData& operator=(CcDftData& src);

  SCplx* GetSrcArray(void);
  SCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetcDftFlags(void);

  int InitcDftFlags(void);

  DECLARE_DYNAMIC(CcDftData)
}; // class CcDftData


//////////////////////////////////////////////////////////////////////////////
//
class CvDftData : public CTestData
{
private:
  WCplx* m_src;
  WCplx* m_dst;
  int    m_flags;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CvDftData(BOOL init = FALSE);
  virtual ~CvDftData();

  CvDftData& operator=(CvDftData& src);

  WCplx* GetSrcArray(void);
  WCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetvDftFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitvDftFlags(void);

  DECLARE_DYNAMIC(CvDftData)
}; // class CvDftData


#endif // __DFTDATA_H__
