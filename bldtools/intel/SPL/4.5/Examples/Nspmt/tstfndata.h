
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: TstFnData.h                            $
//    $Revision:: 4                                      $
//    $Modtime:: 14.06.98 15:52           $ $Nokeywords: $
//
//
*/


#ifndef __TSTFNDATA_H__
#define __TSTFNDATA_H__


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
class CTstFnData : public CTestData
{
private:
  float* m_src;
  float* m_dst;
  int    m_len;

public:
  CTstFnData(BOOL init = FALSE);
  virtual ~CTstFnData();

  CTstFnData& operator=(CTstFnData& src);

  float* GetSrcArray(void);
  float* GetDstArray(void);
  int GetArrayLength(void);

  DECLARE_DYNAMIC(CTstFnData)
}; // class CTstFnData


#endif // __TSTFNDATA_H__
