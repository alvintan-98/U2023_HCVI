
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
#ifndef __WAVEFMT_H__
#include "wavefmt.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




CWaveFormat::CWaveFormat(
  WORD  numChannels,
  DWORD nSampleRate,
  WORD  BitsPerSample)
{
  wFormatTag      = WAVE_FORMAT_PCM;
  nChannels       = numChannels;
  nSamplesPerSec  = nSampleRate;
  nAvgBytesPerSec = nSampleRate * nChannels * (BitsPerSample >> 3);
  nBlockAlign     = (WORD)(nChannels * (BitsPerSample >> 3));
  wBitsPerSample  = BitsPerSample;
  cbSize          = 0;
  return;
} // parameter ctor


CWaveFormat& CWaveFormat::operator=(CWaveFormat& format)
{
  wFormatTag      = format.GetFormatTag();
  nChannels       = format.GetChannels();
  nSamplesPerSec  = format.GetSamplesPerSec();
  nAvgBytesPerSec = format.GetAvgBytesPerSec();
  nBlockAlign     = format.GetBlockAlign();
  wBitsPerSample  = format.GetBitsPerSample();
  cbSize          = 0;
  return *this;
} // CWaveFormat::operator=()


void CWaveFormat::Set(
  WORD  numChannels,
  DWORD nSampleRate,
  WORD  BitsPerSample)
{
  wFormatTag      = WAVE_FORMAT_PCM;
  nChannels       = numChannels;
  nSamplesPerSec  = nSampleRate;
  nAvgBytesPerSec = nSampleRate * nChannels * (BitsPerSample >> 3);
  nBlockAlign     = (WORD)(nChannels * (BitsPerSample >> 3));
  wBitsPerSample  = BitsPerSample;
  cbSize          = 0;
} // CWaveFormat::Set()


WORD CWaveFormat::GetFormatTag(void) const
{
  return wFormatTag;
} // CWaveFormat::GetFormatTag()


WORD CWaveFormat::GetChannels(void) const
{
  return nChannels;
} // CWaveFormat::GetChannels()


DWORD CWaveFormat::GetSamplesPerSec(void) const
{
  return nSamplesPerSec;
} // CWaveFormat::GetSamplesPerSec()


DWORD CWaveFormat::GetAvgBytesPerSec(void) const
{
  return nAvgBytesPerSec;
} // CWaveFormat::GetAvgBytesPerSec()


WORD CWaveFormat::GetBlockAlign(void) const
{
  return nBlockAlign;
} // CWaveFormat::GetBlockAlign()


WORD CWaveFormat::GetBitsPerSample(void) const
{
  return wBitsPerSample;
} // CWaveFormat::GetBitsPerSample()

