
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  wavecaps.h
*/

#ifndef __WAVECAPS_H__
#define __WAVECAPS_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  wavecaps.h")
#endif


#ifndef __STDAFX_H__
#include "stdafx.h"
#endif
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif
#ifndef _INC_MMSYSTEM
#include "mmsystem.h"
#endif




class CWaveInCaps : public WAVEINCAPS
{
public:
  CWaveInCaps();

  BOOL Initialize(void);

  WORD      GetManufacturerID(void);
  WORD      GetProductID(void);
  MMVERSION GetDriverVersion(void);
  LPSTR     GetProductString(void);
  DWORD     GetFormats(void);
  WORD      GetChannels(void);

  BOOL Is1M08Supported(void);
  BOOL Is2M08Supported(void);
  BOOL Is4M08Supported(void);
  BOOL Is1M16Supported(void);
  BOOL Is2M16Supported(void);
  BOOL Is4M16Supported(void);

}; // class CWaveInCaps


#endif // __WAVECAPS_H__
