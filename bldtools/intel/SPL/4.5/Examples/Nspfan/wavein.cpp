
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  Created: 08.06.98 17:43:01 by Vladimir V. Dudnik [dudnik@rstl.vniief.ru]
//
*/

#include "stdafx.h"
#ifndef __WAVEIN_H__
#include "wavein.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




IMPLEMENT_SERIAL(CWaveInDevice,CObject,1)


CWaveInDevice::CWaveInDevice()
{
  TRACE("-> default constructor CWaveInDevice\n");

  m_numDevs       = 0;
  m_hWaveInDevice = NULL;
  m_LastStatus    = MMSYSERR_BADDEVICEID;

  TRACE("<- default constructor CWaveInDevice\n");

  return;
} // default ctor


CWaveInDevice::CWaveInDevice(
  UINT         idDev,
  CWaveFormat& format,
  CEvent&      event)
{
  TRACE("-> parameters constructor CWaveInDevice\n");

  Open(idDev,format,event);

  TRACE("<- parameters constructor CWaveInDevice\n");

  return;
} // parameter ctor


CWaveInDevice::~CWaveInDevice()
{
  TRACE("-> destructor CWaveInDevice\n");
  TRACE("<- destructor CWaveInDevice\n");
  return;
} // dtor




BOOL CWaveInDevice::Create(void)
{
  BOOL bres = FALSE;

  TRACE("-> CWaveInDevice::Create\n");

  try
  {
    m_numDevs = ::waveInGetNumDevs();
    if(0 == m_numDevs)
    {
      bres = FALSE;
      throw("No Sound Card installed!");
    }

    bres = m_waveInCaps.Initialize();
    if(FALSE == bres)
    {
      throw("InitializeWaveInCaps() failed!");
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  TRACE("<- CWaveInDevice::Create\n");

  return bres;
} // CWaveInDevice::Create()


BOOL CWaveInDevice::Open(
  UINT         idDev,
  CWaveFormat& format,
  CEvent&      event)
{
  TRACE("-> CWaveInDevice::Open\n");

  try
  {
    m_LastStatus = ::waveInOpen(
      &m_hWaveInDevice, 
      idDev, 
      &format, 
      (DWORD)(HANDLE)event,
      0, // callback instance data
      CALLBACK_EVENT);

    if(MMSYSERR_NOERROR != m_LastStatus)
    {
      throw("waveInOpen failed!");
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  TRACE("<- CWaveInDevice::Open\n");

  return IsStatusOk();
} // CWaveInDevice::Open()


BOOL CWaveInDevice::Close(void)
{
  BOOL bres = TRUE;

  TRACE("-> CWaveInDevice::Close\n");

  try
  {
    m_LastStatus = ::waveInClose(m_hWaveInDevice);
    if(MMSYSERR_NOERROR != m_LastStatus)
    {
      throw("waveInClose failed!");
    }
  }

  catch(char* string)
  {
    bres = FALSE;
    AfxMessageBox(string);
  }

  TRACE("<- CWaveInDevice::Close\n");

  return bres;
} // CWaveInDevice::Close()


void CWaveInDevice::Reset(void)
{
  TRACE("-> CWaveInDevice::Reset\n");

  try
  {
    if(IsStatusOk())
    {
      m_LastStatus = ::waveInReset(m_hWaveInDevice);
      if(MMSYSERR_NOERROR != m_LastStatus)
      {
        throw("waveInReset failed!");
      }
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  TRACE("<- CWaveInDevice::Reset\n");

  return;
} // CWaveInDevice::Reset()


void CWaveInDevice::Start(void)
{
  TRACE("-> CWaveInDevice::Start\n");

  try
  {
    m_LastStatus = ::waveInStart(m_hWaveInDevice);
    if(MMSYSERR_NOERROR != m_LastStatus)
    {
      throw("waveInStart failed!");
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  TRACE("<- CWaveInDevice::Start\n");

  return;
} // CWaveInDevice::Start()


void CWaveInDevice::Stop(void)
{
  TRACE("-> CWaveInDevice::Stop\n");

  try
  {
    m_LastStatus = ::waveInStop(m_hWaveInDevice);
    if(MMSYSERR_NOERROR != m_LastStatus)
    {
      throw("waveInStop failed!");
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  TRACE("<- CWaveInDevice::Stop\n");

  return;
} // CWaveInDevice::Stop()


void CWaveInDevice::Prepare(CWaveHeader* pHeader)
{
  try
  {
    m_LastStatus = ::waveInPrepareHeader(
      m_hWaveInDevice,pHeader,sizeof(WAVEHDR));
    if(MMSYSERR_NOERROR != m_LastStatus)
    {
      throw("waveInPrepareHeader failed!");
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  return;
} // CWaveInDevice::Prepare()


void CWaveInDevice::UnPrepare(CWaveHeader* pHeader)
{
  try
  {
    m_LastStatus = ::waveInUnprepareHeader(
      m_hWaveInDevice,pHeader,sizeof(WAVEHDR));
    if(MMSYSERR_NOERROR != m_LastStatus)
    {
      throw("waveInUnprepareHeader failed!");
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  return;
} // CWaveInDevice::UnPrepare()


void CWaveInDevice::SendBuffer(CWaveHeader* pHeader)
{
  try
  {
    m_LastStatus = ::waveInAddBuffer(m_hWaveInDevice,pHeader,sizeof(WAVEHDR));
    if(MMSYSERR_NOERROR != m_LastStatus)
    {
      throw("waveInAddBuffer failed!");
    }
  }

  catch(char* string)
  {
    AfxMessageBox(string);
  }

  return;
} // CWaveInDevice::SendBuffer()




DWORD CWaveInDevice::GetPosition(void)
{
  MMTIME mtime;
  mtime.wType = TIME_SAMPLES;
  m_LastStatus = ::waveInGetPosition(m_hWaveInDevice,&mtime,sizeof(MMTIME));
  return mtime.u.sample;
} // CWaveInDevice::GetPosition()


BOOL CWaveInDevice::IsInUse(void)
{
  return (MMSYSERR_ALLOCATED == m_LastStatus);
} // CWaveInDevice::IsInUse()


BOOL CWaveInDevice::IsStatusOk(void)
{
  return (MMSYSERR_NOERROR == m_LastStatus);
} // CWaveInDevice::IsStatusOk()


UINT CWaveInDevice::GetLastError(void)
{
  return m_LastStatus;
} // CWaveInDevice::GetLastError()


void CWaveInDevice::GetErrorStr(LPSTR buffer,int length)
{
  m_LastStatus = ::waveInGetErrorText(m_LastStatus,buffer,length);
  return;
} // CWaveInDevice::GetErrorStr()

