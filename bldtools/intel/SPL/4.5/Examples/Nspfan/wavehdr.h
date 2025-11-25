
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  wavehdr.h
*/

#ifndef __WAVEHDR_H__
#define __WAVEHDR_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  wavehdr.h")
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




class CWaveHeader : public WAVEHDR
{
public:
  CWaveHeader(int length);
  ~CWaveHeader();

  BOOL IsDone(void);
  LPSTR GetDataPtr(void);
  DWORD GetDataLen(void);

  void ClearHeader(void);

  BOOL IsInUse();
  void SetInUse();

private:
  BOOL m_bInUse;
}; // class CWaveHeader


#endif // __WAVEHDR_H__
