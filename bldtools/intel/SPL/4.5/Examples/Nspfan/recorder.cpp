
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
#ifndef __RECORDER_H__
#include "recorder.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



IMPLEMENT_SERIAL(CRecorder,CObject,1)


static const int NUM_BUFFERS = 10;
static const int LEN_BUFFER  = 1024;


CRecorder::CRecorder()
{
  TRACE("-> constructor CRecorder object\n");

  m_numBuffers  = NUM_BUFFERS;
  m_lenBuffer   = LEN_BUFFER;
  m_bDeviceOpen = FALSE;

  m_array.SetSize(m_numBuffers);
  for(int i = 0; i < m_numBuffers; i++)
  {
    m_array[i] = NULL;
  }

  TRACE("  Set buffer queue size to [%d]\n",m_numBuffers);

  TRACE("<- constructor CRecorder object\n");

  return;
} // default ctor


CRecorder::~CRecorder()
{
  BOOL bres;

  TRACE("-> destructor CRecorder object\n");

  DeleteBuffers();

  if(FALSE != IsDeviceOpen())
  {
    bres = CloseDevice();
    if(FALSE == bres)
    {
      // todo: 
      TRACE("  CloseDevice failed!\n");
    }
  }

  TRACE("<- destructor CRecorder object\n");

  return;
} // dtor




BOOL CRecorder::Create(CWaveFormat& format,int buff_len)
{
  BOOL         bres;

  TRACE("-> CRecorder::Create\n");

  m_waveFormat = format;

  bres = m_waveInDevice.Create();
  if(FALSE == bres)
  {
    TRACE("  Can't create waveIn device...\n");
    goto Exit;
  }

  CreateBuffers(buff_len);

Exit:

  TRACE("<- CRecorder::Create\n");

  return bres;
} // CRecorder::Create()


BOOL CRecorder::OpenDevice(CWaveFormat& format)
{
  BOOL bres = FALSE;

  TRACE("-> CRecorder::OpenDevice()\n");

  if(FALSE == IsDeviceOpen())
  {
    bres = m_waveInDevice.Open(WAVE_MAPPER,format,m_event);
    if(FALSE == bres) {
      // todo: 
      TRACE("  Can't open waveIn device...\n");
    } else {
      TRACE("  open waveIn device successfully\n");
      SetOpenFlag(TRUE);
    }
  }

  TRACE("<- CRecorder::OpenDevice()\n");

  return bres;
} // CRecorder::OpenDevice()


BOOL CRecorder::CloseDevice()
{
  BOOL bres = FALSE;

  TRACE("-> CRecorder::CloseDevice()\n");

  if(FALSE != IsDeviceOpen())
  {
    bres = m_waveInDevice.Close();
    if(FALSE == bres)
    {
      // todo: 
      TRACE("  Can't close waveIn device...\n");
    } else {
      TRACE("  close waveIn device successfully\n");
      SetOpenFlag(FALSE);
    }
  }

  TRACE("<- CRecorder::CloseDevice()\n");

  return bres;
} // CRecorder::CloseDevice()


BOOL CRecorder::ResetDevice(void)
{
  BOOL bres = TRUE;

  TRACE("-> CRecorder::ResetDevice()\n");

  m_waveInDevice.Reset();

  TRACE("<- CRecorder::ResetDevice()\n");

  return bres;
} // CRecorder::ResetDevice()


BOOL CRecorder::ReInitialize(CWaveFormat& format,int buff_len)
{
  BOOL bres = TRUE;

  TRACE("-> CRecorder::ReInitialize()\n");

  m_waveFormat = format;

  DeleteBuffers();
  CreateBuffers(buff_len);

  TRACE("<- CRecorder::ReInitialize()\n");

  return bres;
} // CRecorder::ReInitialize()


void CRecorder::PrepareBuffer(CWaveHeader* pBuffer)
{
  m_waveInDevice.Prepare(pBuffer);
  return;
} // CRecorder::PrepareBuffer()


void CRecorder::UnprepareBuffer(CWaveHeader* pBuffer)
{
  m_waveInDevice.UnPrepare(pBuffer);
  return;
} // CRecorder::UnprepareBuffer()


void CRecorder::SendBuffer(CWaveHeader* pBuffer)
{
  m_waveInDevice.SendBuffer(pBuffer);
  return;
} // CRecorder::SendBuffer()


void CRecorder::ResetEvent(void)
{
  m_event.ResetEvent();
  return;
} // CRecorder::ResetEvent()


BOOL CRecorder::StartRecord(void)
{
  BOOL bres = TRUE;

  TRACE("-> CRecorder::StartRecord()\n");

  m_waveInDevice.Start();

  TRACE("<- CRecorder::StartRecord()\n");

  return bres;
} // CRecorder::StartRecord()


BOOL CRecorder::StopRecord(void)
{
  TRACE("-> CRecorder::StopRecord()\n");

  m_waveInDevice.Stop();

  TRACE("<- CRecorder::StopRecord()\n");

  return TRUE;
} // CRecorder::StopRecord()


void CRecorder::WaitEvent(int time_out)
{
  DWORD res = WaitForSingleObject(m_event,time_out);

  if(WAIT_ABANDONED == res) {
    StopRecord();
    ResetDevice();
    AfxMessageBox("WAIT_ABANDONED");
  }

  if(WAIT_TIMEOUT == res) {
    StopRecord();
    ResetDevice();
    AfxMessageBox("WAIT_TIMEOUT");
  }
  
  return;
} // CRecorder::WaitEvent()


BOOL CRecorder::CreateQueue(void)
{
  TRACE("-> CRecorder::CreateQueue()\n");

  for(int index = 0; index < GetNumBuffers(); index++)
  {
    CWaveHeader* pBuffer = GetBuffer(index);
    PrepareBuffer(pBuffer);
    SendBuffer(pBuffer);
    TRACE("  item %d at 0x%08X\n",index,pBuffer);
  }

  TRACE("<- CRecorder::CreateQueue()\n");

  return TRUE;
} // CRecorder::CreateQueue()


BOOL CRecorder::CreateBuffers(int buff_len)
{
  int          index;
  BOOL         bres = TRUE;
  CWaveHeader* pBuffer;

  TRACE("-> CRecorder::CreateBuffers()\n");

  for(index = 0; index < GetNumBuffers(); index++)
  {
    pBuffer = new CWaveHeader(buff_len);
    if(NULL == pBuffer)
    {
      TRACE("  Can't allocate %d bytes for %d buffer\n",
        sizeof(CWaveHeader),index);
      bres = FALSE;
      goto Exit;
    }
    TRACE("  create %d buffer at 0x%08X\n",index,pBuffer);
    SetBuffer(index,pBuffer);
  }

Exit:

  TRACE("<- CRecorder::CreateBuffers()\n");

  return bres;
} // CRecorder::CreateBuffers()


BOOL CRecorder::DeleteBuffers(void)
{
  int          index;
  BOOL         bres = TRUE;
  CWaveHeader* pBuffer = NULL;

  TRACE("-> CRecorder::DeleteBuffers()\n");

  for(index = 0; index < GetNumBuffers(); index++)
  {
    pBuffer = GetBuffer(index);
    TRACE("  delete %d buffer [%08X]\n",index,pBuffer);
    delete pBuffer;
    SetBuffer(index,NULL);
  }

  TRACE("<- CRecorder::DeleteBuffers()\n");

  return bres;
} // CRecorder::DeleteBuffers()


BOOL CRecorder::SetBuffer(int index,CWaveHeader* pBuffer)
{
  m_array[index] = pBuffer;
  return TRUE;
} // CRecorder::SetBuffer()


CWaveHeader* CRecorder::GetBuffer(int index)
{
  return m_array[index];
} // CRecorder::GetBuffer()


int CRecorder::GetNumBuffers(void)
{
  return m_numBuffers;
} // CRecorder::GetNumBuffers()


void CRecorder::SetNumBuffers(int nBuffers)
{
  m_numBuffers = nBuffers;
  return;
} // CRecorder::SetNumBuffers()


BOOL CRecorder::IsDeviceOpen(void)
{
  return m_bDeviceOpen;
} // CRecorder::IsDeviceOpen()


void CRecorder::SetOpenFlag(BOOL flag)
{
  m_bDeviceOpen = flag;
  return;
} // CRecorder::SetOpenFlag()

