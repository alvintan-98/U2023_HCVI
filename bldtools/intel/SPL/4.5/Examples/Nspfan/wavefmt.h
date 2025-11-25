
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  wavefmt.h
*/

#ifndef __WAVEFMT_H__
#define __WAVEFMT_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  wavefmt.h")
#endif


#ifndef __STDAFX_H__
#include "stdafx.h"
#endif
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif
#ifndef _INC_MMREG
#include "mmreg.h"
#endif




class CWaveFormat : public WAVEFORMATEX
{
public:
  CWaveFormat(
    WORD  nChannels     = 1,
    DWORD nSampleRate   = 11025,
    WORD  BitsPerSample = 16);

  CWaveFormat& operator=(CWaveFormat& format);

  void Set(WORD nChannels,DWORD nSampleRate,WORD BitsPerSample);

  WORD  GetFormatTag(void)      const;
  WORD  GetChannels(void)       const;
  DWORD GetSamplesPerSec(void)  const;
  DWORD GetAvgBytesPerSec(void) const;
  WORD  GetBlockAlign(void)     const;
  WORD  GetBitsPerSample(void)  const;

}; // class CWaveFormat


#endif // __WAVEFMT_H__
