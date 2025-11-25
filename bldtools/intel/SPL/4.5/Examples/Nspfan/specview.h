
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  specview.h
*/

#ifndef __SPECVIEW_H__
#define __SPECVIEW_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  specview.h")
#endif


#ifndef __STDAFX_H__
#include "stdafx.h"
#endif
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif
#ifndef __BASEVIEW_H__
#include "baseview.h"
#endif
#ifndef __WAVEHDR_H__
#include "wavehdr.h"
#endif
#ifndef __WAVEFMT_H__
#include "wavefmt.h"
#endif
#ifndef _NSP_H
#define nsp_UsesAll
#include "nsp.h"
#endif




class CSpectrumView : public CBaseView
{
public:
  CSpectrumView();
  ~CSpectrumView();

  BOOL Create(CWnd* pParentWnd,int nResourceID);

  COLORREF MapColor(double dB);

  void Draw(CWaveHeader* pBuffer);
  void DrawSpectrum(void);
  void DrawScale(int rate,int points);
  BOOL DrawLevelScale(void);

  void iCopy(CWaveHeader* pBuffer);
  void fCopy(CWaveHeader* pBuffer);
  void iFft(void);
  void fFft(void);
  double Mag2dB(int magnitude);
  double Mag2dB(float magnitude);
  int  Length2Order(int length);
  void Initialize(CWaveFormat& format,int n_samples,int precision);

private:
  int         m_x;
  int         m_y;
  int         m_precision;
  int         m_order;
  int         m_length;
  int         m_factor;
  short       m_sqrlen;

  short*      m_ibuffer;
  short*      m_imag;
  float*      m_fbuffer;
  float*      m_fmag;
  CWaveFormat m_waveFormat;

  int m_num_pitch;
  CArray<COLORREF,COLORREF> m_colors;
  CStringArray m_strings;

}; // class CSpectrumView


#endif // __SPECVIEW_H__
