
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  wavein.h
*/

#ifndef __WAVEIN_H__
#define __WAVEIN_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  wavein.h")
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
#ifndef __WAVECAPS_H__
#include "wavecaps.h"
#endif
#ifndef __WAVEFMT_H__
#include "wavefmt.h"
#endif
#ifndef __WAVEHDR_H__
#include "wavehdr.h"
#endif




class CWaveInDevice : public CObject
{
public:
  CWaveInDevice();
  CWaveInDevice(UINT idDev,CWaveFormat& format,CEvent& event);
  ~CWaveInDevice();

  BOOL Create(void);

  BOOL Open(UINT idDev,CWaveFormat& format,CEvent& event);
  BOOL Close(void);

  void Reset(void);
  void Start(void);
  void Stop(void);

  void Prepare(CWaveHeader* pHeader);
  void UnPrepare(CWaveHeader* pHeader);
  void SendBuffer(CWaveHeader* pHeader);

  DWORD GetPosition(void);

  BOOL IsInUse(void);
  BOOL IsStatusOk(void);

  UINT GetLastError(void);
  void GetErrorStr(LPSTR buffer,int length);

private:
  UINT        m_numDevs;
  HWAVEIN     m_hWaveInDevice;
  MMRESULT    m_LastStatus;
  CWaveInCaps m_waveInCaps;

public:
  DECLARE_SERIAL(CWaveInDevice)

}; // class CWaveInDevice


#endif // __WAVEIN_H__
