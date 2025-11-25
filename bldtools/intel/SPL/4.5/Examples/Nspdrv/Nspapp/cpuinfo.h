
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//
*/

#ifndef __CPUINFO_H__
#define __CPUINFO_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  cpuinfo.h")
#endif


#include "stdafx.h"
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif
#ifndef __EXCEPT_H__
#include "except.h"
#endif




/////////////////////////////////////////////////////////////////////////////
// CCPUInfo represent CPU info [clock rate and features]

class CCPUInfo : public CObject
{
private:
  BOOL  m_bCloneFlag;

  DWORD m_cpu_family;
  DWORD m_cpu_features;

  DWORD m_in_cycles;
  DWORD m_ex_ticks;
  DWORD m_raw_freq;
  DWORD m_norm_freq;

  CString m_vendorID;
  CString m_cpuName;
  CString m_cpuDescription;

  BOOL IsClone(void);
  BOOL Is8086(void);
  BOOL Is80286(void);
  BOOL Is80386(void);
  WORD GetCpuFamily(void);
  BOOL GetRDTSCCpuSpeed(void);
  BOOL GetBSFCpuSpeed(void);
  void SetCpuName(void);

public:
  CCPUInfo();

  BOOL Initialize(void);

  WORD GetCpuId(void);
  WORD GetCpuIdEx(void);
  DWORD GetCpuFeatures(void);
  DWORD GetCpuSpeed(void);
  CString& GetCpuVendorID(void);
  CString& GetCpuName(void);
  CString& GetCpuDescription(void);
  BOOL GetTimeStampCounter(LARGE_INTEGER* ticks);
  BOOL IsCpuidSupported(void);
  BOOL IsRdtscSupported(void);
  BOOL IsMMXSupported(void);
  BOOL IsMMX2Supported(void);

  DECLARE_SERIAL(CCPUInfo)
};


#endif // __CPUINFO_H__
