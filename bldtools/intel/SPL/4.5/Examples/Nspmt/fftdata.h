
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: FftData.h                              $
//    $Revision:: 10                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/


#ifndef __FFTDATA_H__
#define __FFTDATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
class CzFftData : public CTestData
{
private:
  DCplx* m_src;
  int    m_len;
  int    m_order;
  int    m_flags;

public:
  CzFftData(BOOL init = FALSE);
  virtual ~CzFftData();

  CzFftData& operator=(CzFftData& src);

  DCplx* GetSrcArray(void);
  DCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetzFftFlags(void);

  int InitzFftFlags(void);

  DECLARE_DYNAMIC(CzFftData)
}; // class CzFftData


//////////////////////////////////////////////////////////////////////////////
//
class CcFftData : public CTestData
{
private:
  SCplx* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CcFftData(BOOL init = FALSE);
  virtual ~CcFftData();

  CcFftData& operator=(CcFftData& src);

  SCplx* GetSrcArray(void);
  SCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetcFftFlags(void);

  int InitcFftFlags(void);

  DECLARE_DYNAMIC(CcFftData)
}; // class CcFftData


//////////////////////////////////////////////////////////////////////////////
//
class CvFftData : public CTestData
{
private:
  WCplx* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CvFftData(BOOL init = FALSE);
  virtual ~CvFftData();

  CvFftData& operator=(CvFftData& src);

  WCplx* GetSrcArray(void);
  WCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetvFftFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitvFftFlags(void);

  DECLARE_DYNAMIC(CvFftData)
}; // class CvFftData




//////////////////////////////////////////////////////////////////////////////
//
class CzrFftData : public CTestData
{
private:
  double* m_reSrc;
  double* m_imSrc;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CzrFftData(BOOL init = FALSE);
  virtual ~CzrFftData();

  CzrFftData& operator=(CzrFftData& src);

  double* GetReSrcArray(void);
  double* GetImSrcArray(void);
  double* GetReDstArray(void);
  double* GetImDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetzrFftFlags(void);

  int InitzrFftFlags(void);

  DECLARE_DYNAMIC(CzrFftData)
}; // class CzrFftData


//////////////////////////////////////////////////////////////////////////////
//
class CcrFftData : public CTestData
{
private:
  float* m_reSrc;
  float* m_imSrc;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CcrFftData(BOOL init = FALSE);
  virtual ~CcrFftData();

  CcrFftData& operator=(CcrFftData& src);

  float* GetReSrcArray(void);
  float* GetImSrcArray(void);
  float* GetReDstArray(void);
  float* GetImDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetcrFftFlags(void);

  int InitcrFftFlags(void);

  DECLARE_DYNAMIC(CcrFftData)
}; // class CcrFftData


//////////////////////////////////////////////////////////////////////////////
//
class CvrFftData : public CTestData
{
private:
  short* m_reSrc;
  short* m_imSrc;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CvrFftData(BOOL init = FALSE);
  virtual ~CvrFftData();

  CvrFftData& operator=(CvrFftData& src);

  short* GetReSrcArray(void);
  short* GetImSrcArray(void);
  short* GetReDstArray(void);
  short* GetImDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetvrFftFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitvrFftFlags(void);

  DECLARE_DYNAMIC(CvrFftData)
}; // class CvrFftData




//////////////////////////////////////////////////////////////////////////////
//
class CzFftNipData : public CTestData
{
private:
  DCplx* m_src;
  DCplx* m_dst;
  int    m_len;
  int    m_order;
  int    m_flags;

public:
  CzFftNipData(BOOL init = FALSE);
  virtual ~CzFftNipData();

  CzFftNipData& operator=(CzFftNipData& src);

  DCplx* GetSrcArray(void);
  DCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetzFftNipFlags(void);

  int InitzFftNipFlags(void);

  DECLARE_DYNAMIC(CzFftNipData)
}; // class CzFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CcFftNipData : public CTestData
{
private:
  SCplx* m_src;
  SCplx* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CcFftNipData(BOOL init = FALSE);
  virtual ~CcFftNipData();

  CcFftNipData& operator=(CcFftNipData& src);

  SCplx* GetSrcArray(void);
  SCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetcFftNipFlags(void);

  int InitcFftNipFlags(void);

  DECLARE_DYNAMIC(CcFftNipData)
}; // class CcFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CvFftNipData : public CTestData
{
private:
  WCplx* m_src;
  WCplx* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CvFftNipData(BOOL init = FALSE);
  virtual ~CvFftNipData();

  CvFftNipData& operator=(CvFftNipData& src);

  WCplx* GetSrcArray(void);
  WCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetvFftNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitvFftNipFlags(void);

  DECLARE_DYNAMIC(CvFftNipData)
}; // class CvFftNipData




//////////////////////////////////////////////////////////////////////////////
//
class CzrFftNipData : public CTestData
{
private:
  double* m_reSrc;
  double* m_imSrc;
  double* m_reDst;
  double* m_imDst;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CzrFftNipData(BOOL init = FALSE);
  virtual ~CzrFftNipData();

  CzrFftNipData& operator=(CzrFftNipData& src);

  double* GetReSrcArray(void);
  double* GetImSrcArray(void);
  double* GetReDstArray(void);
  double* GetImDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetzrFftNipFlags(void);

  int InitzrFftNipFlags(void);

  DECLARE_DYNAMIC(CzrFftNipData)
}; // class CzrFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CcrFftNipData : public CTestData
{
private:
  float* m_reSrc;
  float* m_imSrc;
  float* m_reDst;
  float* m_imDst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CcrFftNipData(BOOL init = FALSE);
  virtual ~CcrFftNipData();

  CcrFftNipData& operator=(CcrFftNipData& src);

  float* GetReSrcArray(void);
  float* GetImSrcArray(void);
  float* GetReDstArray(void);
  float* GetImDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetcrFftNipFlags(void);

  int InitcrFftNipFlags(void);

  DECLARE_DYNAMIC(CcrFftNipData)
}; // class CcrFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CvrFftNipData : public CTestData
{
private:
  short* m_reSrc;
  short* m_imSrc;
  short* m_reDst;
  short* m_imDst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CvrFftNipData(BOOL init = FALSE);
  virtual ~CvrFftNipData();

  CvrFftNipData& operator=(CvrFftNipData& src);

  short* GetReSrcArray(void);
  short* GetImSrcArray(void);
  short* GetReDstArray(void);
  short* GetImDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetvrFftNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitvrFftNipFlags(void);

  DECLARE_DYNAMIC(CvrFftNipData)
}; // class CvrFftNipData




//////////////////////////////////////////////////////////////////////////////
//
class CdRealFftlData : public CTestData
{
private:
  double* m_src;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdRealFftlData(BOOL init = FALSE);
  virtual ~CdRealFftlData();

  CdRealFftlData& operator=(CdRealFftlData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdRealFftlFlags(void);

  int InitdRealFftlFlags(void);

  DECLARE_DYNAMIC(CdRealFftlData)
}; // class CdRealFftlData


//////////////////////////////////////////////////////////////////////////////
//
class CsRealFftlData : public CTestData
{
private:
  float* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsRealFftlData(BOOL init = FALSE);
  virtual ~CsRealFftlData();

  CsRealFftlData& operator=(CsRealFftlData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsRealFftlFlags(void);

  int InitsRealFftlFlags(void);

  DECLARE_DYNAMIC(CsRealFftlData)
}; // class CsRealFftlData


//////////////////////////////////////////////////////////////////////////////
//
class CwRealFftlData : public CTestData
{
private:
  short* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwRealFftlData(BOOL init = FALSE);
  virtual ~CwRealFftlData();

  CwRealFftlData& operator=(CwRealFftlData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwRealFftlFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwRealFftlFlags(void);

  DECLARE_DYNAMIC(CwRealFftlData)
}; // class CwRealFftlData




//////////////////////////////////////////////////////////////////////////////
//
class CdRealFftlNipData : public CTestData
{
private:
  double* m_src;
  double* m_dst;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdRealFftlNipData(BOOL init = FALSE);
  virtual ~CdRealFftlNipData();

  CdRealFftlNipData& operator=(CdRealFftlNipData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdRealFftlNipFlags(void);

  int InitdRealFftlNipFlags(void);

  DECLARE_DYNAMIC(CdRealFftlNipData)
}; // class CdRealFftlNipData


//////////////////////////////////////////////////////////////////////////////
//
class CsRealFftlNipData : public CTestData
{
private:
  float* m_src;
  float* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsRealFftlNipData(BOOL init = FALSE);
  virtual ~CsRealFftlNipData();

  CsRealFftlNipData& operator=(CsRealFftlNipData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsRealFftlNipFlags(void);

  int InitsRealFftlNipFlags(void);

  DECLARE_DYNAMIC(CsRealFftlNipData)
}; // class CsRealFftlNipData


//////////////////////////////////////////////////////////////////////////////
//
class CwRealFftlNipData : public CTestData
{
private:
  short* m_src;
  short* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwRealFftlNipData(BOOL init = FALSE);
  virtual ~CwRealFftlNipData();

  CwRealFftlNipData& operator=(CwRealFftlNipData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwRealFftlNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwRealFftlNipFlags(void);

  DECLARE_DYNAMIC(CwRealFftlNipData)
}; // class CwRealFftlNipData


//////////////////////////////////////////////////////////////////////////////
//
class CdCcsFftlData : public CTestData
{
private:
  double* m_src;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdCcsFftlData(BOOL init = FALSE);
  virtual ~CdCcsFftlData();

  CdCcsFftlData& operator=(CdCcsFftlData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdCcsFftlFlags(void);

  int InitdCcsFftlFlags(void);

  DECLARE_DYNAMIC(CdCcsFftlData)
}; // class CdCcsFftlData


//////////////////////////////////////////////////////////////////////////////
//
class CsCcsFftlData : public CTestData
{
private:
  float* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsCcsFftlData(BOOL init = FALSE);
  virtual ~CsCcsFftlData();

  CsCcsFftlData& operator=(CsCcsFftlData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsCcsFftlFlags(void);

  int InitsCcsFftlFlags(void);

  DECLARE_DYNAMIC(CsCcsFftlData)
}; // class CsCcsFftlData


//////////////////////////////////////////////////////////////////////////////
//
class CwCcsFftlData : public CTestData
{
private:
  short* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwCcsFftlData(BOOL init = FALSE);
  virtual ~CwCcsFftlData();

  CwCcsFftlData& operator=(CwCcsFftlData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwCcsFftlFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwCcsFftlFlags(void);

  DECLARE_DYNAMIC(CwCcsFftlData)
}; // class CwCcsFftlData




//////////////////////////////////////////////////////////////////////////////
//
class CdCcsFftlNipData : public CTestData
{
private:
  double* m_src;
  double* m_dst;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdCcsFftlNipData(BOOL init = FALSE);
  virtual ~CdCcsFftlNipData();

  CdCcsFftlNipData& operator=(CdCcsFftlNipData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdCcsFftlNipFlags(void);

  int InitdCcsFftlNipFlags(void);

  DECLARE_DYNAMIC(CdCcsFftlNipData)
}; // class CdCcsFftlNipData


//////////////////////////////////////////////////////////////////////////////
//
class CsCcsFftlNipData : public CTestData
{
private:
  float* m_src;
  float* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsCcsFftlNipData(BOOL init = FALSE);
  virtual ~CsCcsFftlNipData();

  CsCcsFftlNipData& operator=(CsCcsFftlNipData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsCcsFftlNipFlags(void);

  int InitsCcsFftlNipFlags(void);

  DECLARE_DYNAMIC(CsCcsFftlNipData)
}; // class CsCcsFftlNipData


//////////////////////////////////////////////////////////////////////////////
//
class CwCcsFftlNipData : public CTestData
{
private:
  short* m_src;
  short* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwCcsFftlNipData(BOOL init = FALSE);
  virtual ~CwCcsFftlNipData();

  CwCcsFftlNipData& operator=(CwCcsFftlNipData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwCcsFftlNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwCcsFftlNipFlags(void);

  DECLARE_DYNAMIC(CwCcsFftlNipData)
}; // class CwCcsFftlNipData




//////////////////////////////////////////////////////////////////////////////
//
class CdRealFftData : public CTestData
{
private:
  double* m_src;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdRealFftData(BOOL init = FALSE);
  virtual ~CdRealFftData();

  CdRealFftData& operator=(CdRealFftData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdRealFftFlags(void);

  int InitdRealFftFlags(void);

  DECLARE_DYNAMIC(CdRealFftData)
}; // class CdRealFftData


//////////////////////////////////////////////////////////////////////////////
//
class CsRealFftData : public CTestData
{
private:
  float* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsRealFftData(BOOL init = FALSE);
  virtual ~CsRealFftData();

  CsRealFftData& operator=(CsRealFftData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsRealFftFlags(void);

  int InitsRealFftFlags(void);

  DECLARE_DYNAMIC(CsRealFftData)
}; // class CsRealFftData


//////////////////////////////////////////////////////////////////////////////
//
class CwRealFftData : public CTestData
{
private:
  short* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwRealFftData(BOOL init = FALSE);
  virtual ~CwRealFftData();

  CwRealFftData& operator=(CwRealFftData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwRealFftFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwRealFftFlags(void);

  DECLARE_DYNAMIC(CwRealFftData)
}; // class CwRealFftData




//////////////////////////////////////////////////////////////////////////////
//
class CdRealFftNipData : public CTestData
{
private:
  double* m_src;
  DCplx*  m_dst;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdRealFftNipData(BOOL init = FALSE);
  virtual ~CdRealFftNipData();

  CdRealFftNipData& operator=(CdRealFftNipData& src);

  double* GetSrcArray(void);
  DCplx*  GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdRealFftNipFlags(void);

  int InitdRealFftNipFlags(void);

  DECLARE_DYNAMIC(CdRealFftNipData)
}; // class CdRealFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CsRealFftNipData : public CTestData
{
private:
  float* m_src;
  SCplx* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsRealFftNipData(BOOL init = FALSE);
  virtual ~CsRealFftNipData();

  CsRealFftNipData& operator=(CsRealFftNipData& src);

  float* GetSrcArray(void);
  SCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsRealFftNipFlags(void);

  int InitsRealFftNipFlags(void);

  DECLARE_DYNAMIC(CsRealFftNipData)
}; // class CsRealFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CwRealFftNipData : public CTestData
{
private:
  short* m_src;
  WCplx* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwRealFftNipData(BOOL init = FALSE);
  virtual ~CwRealFftNipData();

  CwRealFftNipData& operator=(CwRealFftNipData& src);

  short* GetSrcArray(void);
  WCplx* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwRealFftNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwRealFftNipFlags(void);

  DECLARE_DYNAMIC(CwRealFftNipData)
}; // class CwRealFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CdCcsFftData : public CTestData
{
private:
  double* m_src;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdCcsFftData(BOOL init = FALSE);
  virtual ~CdCcsFftData();

  CdCcsFftData& operator=(CdCcsFftData& src);

  double* GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdCcsFftFlags(void);

  int InitdCcsFftFlags(void);

  DECLARE_DYNAMIC(CdCcsFftData)
}; // class CdCcsFftData


//////////////////////////////////////////////////////////////////////////////
//
class CsCcsFftData : public CTestData
{
private:
  float* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsCcsFftData(BOOL init = FALSE);
  virtual ~CsCcsFftData();

  CsCcsFftData& operator=(CsCcsFftData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsCcsFftFlags(void);

  int InitsCcsFftFlags(void);

  DECLARE_DYNAMIC(CsCcsFftData)
}; // class CsCcsFftData


//////////////////////////////////////////////////////////////////////////////
//
class CwCcsFftData : public CTestData
{
private:
  short* m_src;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwCcsFftData(BOOL init = FALSE);
  virtual ~CwCcsFftData();

  CwCcsFftData& operator=(CwCcsFftData& src);

  short* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwCcsFftFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwCcsFftFlags(void);

  DECLARE_DYNAMIC(CwCcsFftData)
}; // class CwCcsFftData




//////////////////////////////////////////////////////////////////////////////
//
class CdCcsFftNipData : public CTestData
{
private:
  DCplx*  m_src;
  double* m_dst;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdCcsFftNipData(BOOL init = FALSE);
  virtual ~CdCcsFftNipData();

  CdCcsFftNipData& operator=(CdCcsFftNipData& src);

  DCplx*  GetSrcArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdCcsFftNipFlags(void);

  int InitdCcsFftNipFlags(void);

  DECLARE_DYNAMIC(CdCcsFftNipData)
}; // class CdCcsFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CsCcsFftNipData : public CTestData
{
private:
  SCplx* m_src;
  float* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsCcsFftNipData(BOOL init = FALSE);
  virtual ~CsCcsFftNipData();

  CsCcsFftNipData& operator=(CsCcsFftNipData& src);

  SCplx* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsCcsFftNipFlags(void);

  int InitsCcsFftNipFlags(void);

  DECLARE_DYNAMIC(CsCcsFftNipData)
}; // class CsCcsFftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CwCcsFftNipData : public CTestData
{
private:
  WCplx* m_src;
  short* m_dst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwCcsFftNipData(BOOL init = FALSE);
  virtual ~CwCcsFftNipData();

  CwCcsFftNipData& operator=(CwCcsFftNipData& src);

  WCplx* GetSrcArray(void);
  short* GetDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwCcsFftNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwCcsFftNipFlags(void);

  DECLARE_DYNAMIC(CwCcsFftNipData)
}; // class CwCcsFftNipData




//////////////////////////////////////////////////////////////////////////////
//
class CdReal2FftData : public CTestData
{
private:
  double* m_xSrc;
  double* m_ySrc;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdReal2FftData(BOOL init = FALSE);
  virtual ~CdReal2FftData();

  CdReal2FftData& operator=(CdReal2FftData& src);

  double* GetxSrcArray(void);
  double* GetySrcArray(void);
  double* GetxDstArray(void);
  double* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdReal2FftFlags(void);

  int InitdReal2FftFlags(void);

  DECLARE_DYNAMIC(CdReal2FftData)
}; // class CdReal2FftData


//////////////////////////////////////////////////////////////////////////////
//
class CsReal2FftData : public CTestData
{
private:
  float* m_xSrc;
  float* m_ySrc;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsReal2FftData(BOOL init = FALSE);
  virtual ~CsReal2FftData();

  CsReal2FftData& operator=(CsReal2FftData& src);

  float* GetxSrcArray(void);
  float* GetySrcArray(void);
  float* GetxDstArray(void);
  float* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsReal2FftFlags(void);

  int InitsReal2FftFlags(void);

  DECLARE_DYNAMIC(CsReal2FftData)
}; // class CsReal2FftData


//////////////////////////////////////////////////////////////////////////////
//
class CwReal2FftData : public CTestData
{
private:
  short* m_xSrc;
  short* m_ySrc;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwReal2FftData(BOOL init = FALSE);
  virtual ~CwReal2FftData();

  CwReal2FftData& operator=(CwReal2FftData& src);

  short* GetxSrcArray(void);
  short* GetySrcArray(void);
  short* GetxDstArray(void);
  short* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwReal2FftFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwReal2FftFlags(void);

  DECLARE_DYNAMIC(CwReal2FftData)
}; // class CwReal2FftData




//////////////////////////////////////////////////////////////////////////////
//
class CdReal2FftNipData : public CTestData
{
private:
  double* m_xSrc;
  double* m_ySrc;
  DCplx*  m_xDst;
  DCplx*  m_yDst;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdReal2FftNipData(BOOL init = FALSE);
  virtual ~CdReal2FftNipData();

  CdReal2FftNipData& operator=(CdReal2FftNipData& src);

  double* GetxSrcArray(void);
  double* GetySrcArray(void);
  DCplx*  GetxDstArray(void);
  DCplx*  GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdReal2FftNipFlags(void);

  int InitdReal2FftNipFlags(void);

  DECLARE_DYNAMIC(CdReal2FftNipData)
}; // class CdReal2FftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CsReal2FftNipData : public CTestData
{
private:
  float* m_xSrc;
  float* m_ySrc;
  SCplx* m_xDst;
  SCplx* m_yDst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsReal2FftNipData(BOOL init = FALSE);
  virtual ~CsReal2FftNipData();

  CsReal2FftNipData& operator=(CsReal2FftNipData& src);

  float* GetxSrcArray(void);
  float* GetySrcArray(void);
  SCplx* GetxDstArray(void);
  SCplx* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsReal2FftNipFlags(void);

  int InitsReal2FftNipFlags(void);

  DECLARE_DYNAMIC(CsReal2FftNipData)
}; // class CsReal2FftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CwReal2FftNipData : public CTestData
{
private:
  short* m_xSrc;
  short* m_ySrc;
  WCplx* m_xDst;
  WCplx* m_yDst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwReal2FftNipData(BOOL init = FALSE);
  virtual ~CwReal2FftNipData();

  CwReal2FftNipData& operator=(CwReal2FftNipData& src);

  short* GetxSrcArray(void);
  short* GetySrcArray(void);
  WCplx* GetxDstArray(void);
  WCplx* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwReal2FftNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwReal2FftNipFlags(void);

  DECLARE_DYNAMIC(CwReal2FftNipData)
}; // class CwReal2FftNipData




//////////////////////////////////////////////////////////////////////////////
//
class CdCcs2FftData : public CTestData
{
private:
  double* m_xSrc;
  double* m_ySrc;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdCcs2FftData(BOOL init = FALSE);
  virtual ~CdCcs2FftData();

  CdCcs2FftData& operator=(CdCcs2FftData& src);

  double* GetxSrcArray(void);
  double* GetySrcArray(void);
  double* GetxDstArray(void);
  double* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdCcs2FftFlags(void);

  int InitdCcs2FftFlags(void);

  DECLARE_DYNAMIC(CdCcs2FftData)
}; // class CdCcs2FftData


//////////////////////////////////////////////////////////////////////////////
//
class CsCcs2FftData : public CTestData
{
private:
  float* m_xSrc;
  float* m_ySrc;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsCcs2FftData(BOOL init = FALSE);
  virtual ~CsCcs2FftData();

  CsCcs2FftData& operator=(CsCcs2FftData& src);

  float* GetxSrcArray(void);
  float* GetySrcArray(void);
  float* GetxDstArray(void);
  float* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsCcs2FftFlags(void);

  int InitsCcs2FftFlags(void);

  DECLARE_DYNAMIC(CsCcs2FftData)
}; // class CsCcs2FftData


//////////////////////////////////////////////////////////////////////////////
//
class CwCcs2FftData : public CTestData
{
private:
  short* m_xSrc;
  short* m_ySrc;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwCcs2FftData(BOOL init = FALSE);
  virtual ~CwCcs2FftData();

  CwCcs2FftData& operator=(CwCcs2FftData& src);

  short* GetxSrcArray(void);
  short* GetySrcArray(void);
  short* GetxDstArray(void);
  short* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwCcs2FftFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwCcs2FftFlags(void);

  DECLARE_DYNAMIC(CwCcs2FftData)
}; // class CwCcs2FftData




//////////////////////////////////////////////////////////////////////////////
//
class CdCcs2FftNipData : public CTestData
{
private:
  DCplx*  m_xSrc;
  DCplx*  m_ySrc;
  double* m_xDst;
  double* m_yDst;
  int     m_len;
  int     m_order;
  int     m_flags;

public:
  CdCcs2FftNipData(BOOL init = FALSE);
  virtual ~CdCcs2FftNipData();

  CdCcs2FftNipData& operator=(CdCcs2FftNipData& src);

  DCplx*  GetxSrcArray(void);
  DCplx*  GetySrcArray(void);
  double* GetxDstArray(void);
  double* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetdCcs2FftNipFlags(void);

  int InitdCcs2FftNipFlags(void);

  DECLARE_DYNAMIC(CdCcs2FftNipData)
}; // class CdCcs2FftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CsCcs2FftNipData : public CTestData
{
private:
  SCplx* m_xSrc;
  SCplx* m_ySrc;
  float* m_xDst;
  float* m_yDst;
  int    m_flags;
  int    m_order;
  int    m_len;

public:
  CsCcs2FftNipData(BOOL init = FALSE);
  virtual ~CsCcs2FftNipData();

  CsCcs2FftNipData& operator=(CsCcs2FftNipData& src);

  SCplx* GetxSrcArray(void);
  SCplx* GetySrcArray(void);
  float* GetxDstArray(void);
  float* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetsCcs2FftNipFlags(void);

  int InitsCcs2FftNipFlags(void);

  DECLARE_DYNAMIC(CsCcs2FftNipData)
}; // class CsCcs2FftNipData


//////////////////////////////////////////////////////////////////////////////
//
class CwCcs2FftNipData : public CTestData
{
private:
  WCplx* m_xSrc;
  WCplx* m_ySrc;
  short* m_xDst;
  short* m_yDst;
  int    m_flags;
  int    m_order;
  int    m_len;
  int    m_ScaleMode;
  int    m_ScaleFactor;

public:
  CwCcs2FftNipData(BOOL init = FALSE);
  virtual ~CwCcs2FftNipData();

  CwCcs2FftNipData& operator=(CwCcs2FftNipData& src);

  WCplx* GetxSrcArray(void);
  WCplx* GetySrcArray(void);
  short* GetxDstArray(void);
  short* GetyDstArray(void);
  int GetArrayLength(void);
  int GetOrder(void);
  int GetwCcs2FftNipFlags(void);
  int GetScaleMode(void);
  int GetScaleFactor(void);

  int InitwCcs2FftNipFlags(void);

  DECLARE_DYNAMIC(CwCcs2FftNipData)
}; // class CwCcs2FftNipData


#endif // __FFTDATA_H__
