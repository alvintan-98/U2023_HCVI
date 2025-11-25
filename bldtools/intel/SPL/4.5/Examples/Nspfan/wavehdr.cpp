
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  Created: 08.06.98 18:45:31 by Vladimir V. Dudnik [dudnik@rstl.vniief.ru]
//
*/

#include "stdafx.h"
#ifndef __WAVEHDR_H__
#include "wavehdr.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




CWaveHeader::CWaveHeader(int length)
{
  dwBufferLength  = 0;
  dwBytesRecorded = 0;
  dwUser          = 0;
  dwFlags         = 0;
  dwLoops         = 0;
  lpNext          = NULL;
  reserved        = 0;

  lpData = (LPSTR) new BYTE[length];

  if(NULL == lpData)
  {
    TRACE("can't alloc %d bytes\n",length);
    goto Exit;
  }

  memset(lpData,0,length);
  dwBufferLength  = length;

Exit:

  return;
} // ctor


CWaveHeader::~CWaveHeader()
{
  delete [] lpData;
  return;
} // dtor




BOOL CWaveHeader::IsDone(void)
{
  return (dwFlags & WHDR_DONE);
} // CWaveHeader::IsDone()


LPSTR CWaveHeader::GetDataPtr(void)
{
  return lpData;
} // CWaveHeader::GetDataPtr()


DWORD CWaveHeader::GetDataLen(void)
{
  return dwBytesRecorded;
} // CWaveHeader::GetDataLen()


void CWaveHeader::ClearHeader(void)
{
  dwBytesRecorded = 0;
  dwFlags         = 0;
  return;
} // CWaveHeader::ClearHeader()


BOOL CWaveHeader::IsInUse(void)
{
  return m_bInUse;
} // CWaveHeader::IsInUse()


void CWaveHeader::SetInUse(void)
{
  m_bInUse = TRUE;
  return;
} // CWaveHeader::SetInUse()

