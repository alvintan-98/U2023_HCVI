
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: Add3Data.h                             $
//    $Revision:: 13                                     $
//    $Modtime:: 14.06.98 15:50           $ $Nokeywords: $
//
//
*/


#ifndef __ADD3DATA_H__
#define __ADD3DATA_H__


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTDATA_H__
#include "TestData.h"
#endif




//////////////////////////////////////////////////////////////////////////////
//
//
class CsbAdd3Data : public CTestData
{
private:
  float* m_srcA;
  float* m_srcB;
  float* m_dst;
  int    m_len;

public:
  CsbAdd3Data(BOOL init = FALSE);
  virtual ~CsbAdd3Data();

  CsbAdd3Data& operator=(CsbAdd3Data& src);

  float* GetSrcAArray(void);
  float* GetSrcBArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);

  DECLARE_DYNAMIC(CsbAdd3Data)
}; // class CsbAdd3Data




//////////////////////////////////////////////////////////////////////////////
//
//
class CcbAdd3Data : public CTestData
{
private:
  SCplx* m_srcA;
  SCplx* m_srcB;
  SCplx* m_dst;
  int    m_len;

public:
  CcbAdd3Data(BOOL init = FALSE);
  virtual ~CcbAdd3Data();

  CcbAdd3Data& operator=(CcbAdd3Data& src);

  SCplx* GetSrcAArray(void);
  SCplx* GetSrcBArray(void);
  SCplx* GetDstArray(void);
  int GetArrayLength(void);

  DECLARE_DYNAMIC(CcbAdd3Data)
}; // class CcbAdd3Data




//////////////////////////////////////////////////////////////////////////////
//
//
class CdbAdd3Data : public CTestData
{
private:
  double* m_srcA;
  double* m_srcB;
  double* m_dst;
  int    m_len;

public:
  CdbAdd3Data(BOOL init = FALSE);
  virtual ~CdbAdd3Data();

  CdbAdd3Data& operator=(CdbAdd3Data& src);

  double* GetSrcAArray(void);
  double* GetSrcBArray(void);
  double* GetDstArray(void);
  int GetArrayLength(void);

  DECLARE_DYNAMIC(CdbAdd3Data)
}; // class CdbAdd3Data




//////////////////////////////////////////////////////////////////////////////
//
//
class CzbAdd3Data : public CTestData
{
private:
  DCplx* m_srcA;
  DCplx* m_srcB;
  DCplx* m_dst;
  int    m_len;

public:
  CzbAdd3Data(BOOL init = FALSE);
  virtual ~CzbAdd3Data();

  CzbAdd3Data& operator=(CzbAdd3Data& src);

  DCplx* GetSrcAArray(void);
  DCplx* GetSrcBArray(void);
  DCplx* GetDstArray(void);
  int GetArrayLength(void);

  DECLARE_DYNAMIC(CzbAdd3Data)
}; // class CzbAdd3Data


#endif // __ADD3DATA_H__
