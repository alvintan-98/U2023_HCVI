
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
#ifndef __WAVECAPS_H__
#include "wavecaps.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




CWaveInCaps::CWaveInCaps()
{
  wMid           = 0;
  wPid           = 0;
  vDriverVersion = 0;
  memset(szPname,0,MAXPNAMELEN);
  dwFormats      = 0;
  wChannels      = 0;
  return;
} // default ctor




BOOL CWaveInCaps::Initialize(void)
{
  BOOL     bres   = TRUE;
  MMRESULT result = MMSYSERR_NOERROR;

  result = waveInGetDevCaps(WAVE_MAPPER,this,sizeof(WAVEINCAPS));

  if(MMSYSERR_NOERROR != result) {
    bres = FALSE;
  }

  return bres;
} // CWaveInCaps::Initialize()




WORD CWaveInCaps::GetManufacturerID(void)
{
  return wMid;
} // CWaveInCaps::GetManufacturerID()


WORD CWaveInCaps::GetProductID(void)
{
  return wPid;
} // CWaveInCaps::GetProductID()


MMVERSION CWaveInCaps::GetDriverVersion(void)
{
  return vDriverVersion;
} // CWaveInCaps::GetDriverVersion()


LPSTR CWaveInCaps::GetProductString(void)
{
  return szPname;
} // CWaveInCaps::GetProductString()


DWORD CWaveInCaps::GetFormats(void)
{
  return dwFormats;
} // CWaveInCaps::GetFormats()


WORD CWaveInCaps::GetChannels(void)
{
  return wChannels;
} // CWaveInCaps::GetChannels()

