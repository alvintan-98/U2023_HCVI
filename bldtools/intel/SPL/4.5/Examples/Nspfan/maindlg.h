
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  maindlg.h : header file
//
//
*/

#ifndef __MAINDLG_H__
#define __MAINDLG_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  maindlg.h")
#endif


#ifndef __STDAFX_H__
#include "stdafx.h"
#endif
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif
#ifndef __APP_H__
#include "app.h"
#endif
#ifndef __MAINDLG_H__
#include "maindlg.h"
#endif
#ifndef __THANKDLG_H__
#include "thankdlg.h"
#endif
#ifndef __ABOUTDLG_H__
#include "aboutdlg.h"
#endif
#ifndef __WAVEIN_H__
#include "wavein.h"
#endif
#ifndef __WAVEVIEW_H__
#include "waveview.h"
#endif
#ifndef __SPECVIEW_H__
#include "specview.h"
#endif
#ifndef __RECORDER_H__
#include "recorder.h"
#endif
#include "resource.h"




/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

class CMainDlg : public CDialog
{
public:
  CMainDlg(CWnd* pParent = NULL);
  virtual ~CMainDlg();

  //{{AFX_DATA(CMainDlg)
  enum { IDD = IDD_DIALOG };
  CButton       m_bnStart;
  CButton       m_bnAbout;
  CButton       m_bnExit;
  CWaveView     m_waveView;
  CSpectrumView m_specView;
  int           m_idxChannels;
  int           m_idxSampleRate;
  int           m_idxBitsPerSample;
  int           m_idxFftPoints;
  int           m_idxFftPrecision;
  int           m_FftPerSec;
  //}}AFX_DATA

  //{{AFX_VIRTUAL(CMainDlg)
  protected:
  virtual void DoDataExchange(CDataExchange* pDX);
  //}}AFX_VIRTUAL

// Implementation
protected:
  HICON         m_hIcon;
  BOOL          m_bStatus;
  BOOL          m_bDevOk;
  CWaveFormat   m_waveFormat;
  CRecorder     m_waveRecorder;
  CWinThread*   m_pThreadObj;

  BOOL CreateThread(void);
  BOOL DeleteThread(void);
  BOOL WaitThread(void);

  BOOL GetStatus(void);
  void SetStatus(BOOL status);

  CWaveView*     GetWaveViewPtr(void);
  CSpectrumView* GetSpecViewPtr(void);
  CRecorder*     GetRecorderPtr(void);

  static UINT RecordThread(LPVOID pArg);

  WORD  GetChannels(void);
  DWORD GetSampleRate(void);
  WORD  GetBitsPerSample(void);
  int GetFftPrecision(void);

  int GetFftPoints(void);
  int GetBytesPerBuffer(void);
  int GetFftPerSec(void);
  CWaveFormat& GetWaveFormat(void);

  void OnThanks(void);

  //{{AFX_MSG(CMainDlg)
  virtual BOOL    OnInitDialog();
  afx_msg void    OnSysCommand(UINT nID,LPARAM lParam);
  afx_msg void    OnPaint();
  afx_msg void    OnStart();
  afx_msg void    OnAbout();
  afx_msg HCURSOR OnQueryDragIcon();
  afx_msg void    OnClose();
  afx_msg void    OnExit();
  afx_msg void    OnSelendokFftPoints();
  afx_msg void    OnSelendokBitDepth();
  afx_msg void    OnSelendokSampleRate();
  afx_msg void    OnSelendokFftPrecision();
  //}}AFX_MSG

public:

  DECLARE_MESSAGE_MAP()

};


//{{AFX_INSERT_LOCATION}}

#endif // __MAINDLG_H__
