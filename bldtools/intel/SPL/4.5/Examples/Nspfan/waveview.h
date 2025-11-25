
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  waveview.h
*/

#ifndef __WAVEVIEW_H__
#define __WAVEVIEW_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  waveview.h")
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




class CWaveView : public CBaseView
{
public:
  CWaveView();
  ~CWaveView();

  BOOL Create(CWnd* pParentWnd,int nResourceID);
  void Initialize(CWaveFormat& format,int buff_len);
  void Copy(CWaveHeader* pBuffer);
  void Draw(CWaveHeader* pBuffer);
  BOOL DrawScale(void);

private:
  int         m_pos_x;
  CPen        m_sclPen;
  CPen        m_sigPen;
  WORD*       m_buffer;
  POINT*      m_points;
  CWaveFormat m_waveFormat;

}; // class CWaveView


#endif // __WAVEVIEW_H__
