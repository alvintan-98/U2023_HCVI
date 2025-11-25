
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: ConvData.h                             $
//    $Revision:: 7                                      $
//    $Modtime:: 14.06.98 15:50           $ $Nokeywords: $
//
//
*/


#ifndef __CONVDATA_H__
#define __CONVDATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
class CzConvData : public CTestData
{
private:
  DCplx* m_xSrc;
  DCplx* m_hSrc;
  DCplx* m_dst;
  int    m_xLen;
  int    m_hLen;

public:
  CzConvData(BOOL init = FALSE);
  virtual ~CzConvData();

  CzConvData& operator=(CzConvData& src);

  DCplx* GetxSrcArray(void);
  DCplx* GethSrcArray(void);
  DCplx* GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CzConvData)
}; // class CzConvData


//////////////////////////////////////////////////////////////////////////////
//
class CcConvData : public CTestData
{
private:
  SCplx* m_xSrc;
  SCplx* m_hSrc;
  SCplx* m_dst;
  int    m_xLen;
  int    m_hLen;

public:
  CcConvData(BOOL init = FALSE);
  virtual ~CcConvData();

  CcConvData& operator=(CcConvData& src);

  SCplx* GetxSrcArray(void);
  SCplx* GethSrcArray(void);
  SCplx* GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CcConvData)
}; // class CcConvData


//////////////////////////////////////////////////////////////////////////////
//
class CdConvData : public CTestData
{
private:
  double* m_xSrc;
  double* m_hSrc;
  double* m_dst;
  int     m_xLen;
  int     m_hLen;

public:
  CdConvData(BOOL init = FALSE);
  virtual ~CdConvData();

  CdConvData& operator=(CdConvData& src);

  double* GetxSrcArray(void);
  double* GethSrcArray(void);
  double* GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CdConvData)
}; // class CdConvData


//////////////////////////////////////////////////////////////////////////////
//
class CsConvData : public CTestData
{
private:
  float* m_xSrc;
  float* m_hSrc;
  float* m_dst;
  int    m_xLen;
  int    m_hLen;

public:
  CsConvData(BOOL init = FALSE);
  virtual ~CsConvData();

  CsConvData& operator=(CsConvData& src);

  float* GetxSrcArray(void);
  float* GethSrcArray(void);
  float* GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CsConvData)
}; // class CsConvData


//////////////////////////////////////////////////////////////////////////////
//
class CwConvData : public CTestData
{
private:
  short* m_xSrc;
  short* m_hSrc;
  short* m_dst;
  int    m_xLen;
  int    m_hLen;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwConvData(BOOL init = FALSE);
  virtual ~CwConvData();

  CwConvData& operator=(CwConvData& src);

  short* GetxSrcArray(void);
  short* GethSrcArray(void);
  short* GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  DECLARE_DYNAMIC(CwConvData)
}; // class CwConvData


//////////////////////////////////////////////////////////////////////////////
//
class CzdConvData : public CTestData
{
private:
  DCplx*  m_xSrc;
  double* m_hSrc;
  DCplx*  m_dst;
  int     m_xLen;
  int     m_hLen;

public:
  CzdConvData(BOOL init = FALSE);
  virtual ~CzdConvData();

  CzdConvData& operator=(CzdConvData& src);

  DCplx*  GetxSrcArray(void);
  double* GethSrcArray(void);
  DCplx*  GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CzdConvData)
}; // class CzdConvData


//////////////////////////////////////////////////////////////////////////////
//
class CdzConvData : public CTestData
{
private:
  double* m_xSrc;
  DCplx*  m_hSrc;
  DCplx*  m_dst;
  int     m_xLen;
  int     m_hLen;

public:
  CdzConvData(BOOL init = FALSE);
  virtual ~CdzConvData();

  CdzConvData& operator=(CdzConvData& src);

  double* GetxSrcArray(void);
  DCplx*  GethSrcArray(void);
  DCplx*  GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CdzConvData)
}; // class CdzConvData


//////////////////////////////////////////////////////////////////////////////
//
class CcsConvData : public CTestData
{
private:
  SCplx* m_xSrc;
  float* m_hSrc;
  SCplx* m_dst;
  int    m_xLen;
  int    m_hLen;

public:
  CcsConvData(BOOL init = FALSE);
  virtual ~CcsConvData();

  CcsConvData& operator=(CcsConvData& src);

  SCplx* GetxSrcArray(void);
  float* GethSrcArray(void);
  SCplx* GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CcsConvData)
}; // class CcsConvData


//////////////////////////////////////////////////////////////////////////////
//
class CscConvData : public CTestData
{
private:
  float* m_xSrc;
  SCplx* m_hSrc;
  SCplx* m_dst;
  int    m_xLen;
  int    m_hLen;

public:
  CscConvData(BOOL init = FALSE);
  virtual ~CscConvData();

  CscConvData& operator=(CscConvData& src);

  float* GetxSrcArray(void);
  SCplx* GethSrcArray(void);
  SCplx* GetDstArray(void);
  int GetxLen(void);
  int GethLen(void);
  int GetDstArrayLength(void);

  DECLARE_DYNAMIC(CscConvData)
}; // class CscConvData


//////////////////////////////////////////////////////////////////////////////
//
class CdConv2DData : public CTestData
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
  CdConv2DData(BOOL init = FALSE);
  virtual ~CdConv2DData();

  CdConv2DData& operator=(CdConv2DData& src);

  double* GetxSrcArray(void);
  double* GethSrcArray(void);
  double* GetDstArray(void);
  int GetDstArrayLength(void);
  int GetxCols(void);
  int GetxRows(void);
  int GethCols(void);
  int GethRows(void);

  DECLARE_DYNAMIC(CdConv2DData)
}; // class CdConv2DData


//////////////////////////////////////////////////////////////////////////////
//
class CsConv2DData : public CTestData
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
  CsConv2DData(BOOL init = FALSE);
  virtual ~CsConv2DData();

  CsConv2DData& operator=(CsConv2DData& src);

  float* GetxSrcArray(void);
  float* GethSrcArray(void);
  float* GetDstArray(void);
  int GetDstArrayLength(void);
  int GetxCols(void);
  int GetxRows(void);
  int GethCols(void);
  int GethRows(void);

  DECLARE_DYNAMIC(CsConv2DData)
}; // class CsConv2DData


//////////////////////////////////////////////////////////////////////////////
//
class CwConv2DData : public CTestData
{
private:
  short* m_xSrc;
  short* m_hSrc;
  short* m_dst;
  int    m_xCols;
  int    m_xRows;
  int    m_hCols;
  int    m_hRows;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwConv2DData(BOOL init = FALSE);
  virtual ~CwConv2DData();

  CwConv2DData& operator=(CwConv2DData& src);

  short* GetxSrcArray(void);
  short* GethSrcArray(void);
  short* GetDstArray(void);
  int GetDstArrayLength(void);
  int GetxCols(void);
  int GetxRows(void);
  int GethCols(void);
  int GethRows(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  DECLARE_DYNAMIC(CwConv2DData)
}; // class CwConv2DData


#endif // __CONVDATA_H__
