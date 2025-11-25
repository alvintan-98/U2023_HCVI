
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: FiltData.h                             $
//    $Revision:: 6                                      $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/


#ifndef __FILTDATA_H__
#define __FILTDATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
class CdFilter2DData : public CTestData
{
private:
  double* m_xSrc;
  double* m_hSrc;
  double* m_dst;
  int     m_xCols;
  int     m_xRows;
  int     m_hCols;
  int     m_hRows;

public:
  CdFilter2DData(BOOL init = FALSE);
  virtual ~CdFilter2DData();

  CdFilter2DData& operator=(CdFilter2DData& src);

  double* GetxSrcArray(void);
  double* GethSrcArray(void);
  double* GetDstArray(void);
  int GetDstArrayLength(void);
  int GetxCols(void);
  int GetxRows(void);
  int GethCols(void);
  int GethRows(void);

  DECLARE_DYNAMIC(CdFilter2DData)
}; // class CdFilter2DData


//////////////////////////////////////////////////////////////////////////////
//
class CsFilter2DData : public CTestData
{
private:
  float* m_xSrc;
  float* m_hSrc;
  float* m_dst;
  int    m_xCols;
  int    m_xRows;
  int    m_hCols;
  int    m_hRows;

public:
  CsFilter2DData(BOOL init = FALSE);
  virtual ~CsFilter2DData();

  CsFilter2DData& operator=(CsFilter2DData& src);

  float* GetxSrcArray(void);
  float* GethSrcArray(void);
  float* GetDstArray(void);
  int GetDstArrayLength(void);
  int GetxCols(void);
  int GetxRows(void);
  int GethCols(void);
  int GethRows(void);

  DECLARE_DYNAMIC(CsFilter2DData)
}; // class CsFilter2DData


//////////////////////////////////////////////////////////////////////////////
//
class CwFilter2DData : public CTestData
{
private:
  short* m_xSrc;
  float* m_hSrc;
  short* m_dst;
  int    m_xCols;
  int    m_xRows;
  int    m_hCols;
  int    m_hRows;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwFilter2DData(BOOL init = FALSE);
  virtual ~CwFilter2DData();

  CwFilter2DData& operator=(CwFilter2DData& src);

  short* GetxSrcArray(void);
  float* GethSrcArray(void);
  short* GetDstArray(void);
  int GetDstArrayLength(void);
  int GetxCols(void);
  int GetxRows(void);
  int GethCols(void);
  int GethRows(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  DECLARE_DYNAMIC(CwFilter2DData)
}; // class CwFilter2DData


#endif // __FILTDATA_H__
