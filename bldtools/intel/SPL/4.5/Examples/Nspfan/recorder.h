
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  recorder.h
*/

#ifndef __RECORDER_H__
#define __RECORDER_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  recorder.h")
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
#ifndef __WAVEFMT_H__
#include "wavefmt.h"
#endif
#ifndef __WAVEHDR_H__
#include "wavehdr.h"
#endif
#ifndef __WAVEIN_H__
#include "wavein.h"
#endif




class CRecorder : public CObject
{
public:
  CRecorder();
  ~CRecorder();

  BOOL Create(CWaveFormat& format,int buff_len);
  BOOL ReInitialize(CWaveFormat& format,int buff_len);


  BOOL OpenDevice(CWaveFormat& format);
  BOOL CloseDevice(void);
  BOOL ResetDevice(void);

  void PrepareBuffer(CWaveHeader* pBuffer);
  void UnprepareBuffer(CWaveHeader* pBuffer);
  void SendBuffer(CWaveHeader* pBuffer);
  void ResetEvent(void);
  void WaitEvent(int time_out = 1000);

  BOOL CreateQueue(void);

  BOOL CreateBuffers(int buff_len);
  BOOL DeleteBuffers(void);

  BOOL SetBuffer(int index,CWaveHeader* pBuffer);
  CWaveHeader* GetBuffer(int index);

  BOOL StartRecord(void);
  BOOL StopRecord(void);

  int GetNumBuffers(void);
  void SetNumBuffers(int nBuffers);

  BOOL IsDeviceOpen(void);
  void SetOpenFlag(BOOL flag);

private:
  int           m_numBuffers;
  int           m_lenBuffer;
  BOOL          m_bDeviceOpen;
  CEvent        m_event;
  CWaveFormat   m_waveFormat;
  CWaveInDevice m_waveInDevice;
  CTypedPtrArray<CPtrArray,CWaveHeader*> m_array;

public:
  DECLARE_SERIAL(CRecorder)

}; // class CRecorder


#endif // __RECORDER_H__
