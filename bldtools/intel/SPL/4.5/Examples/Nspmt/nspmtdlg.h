
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: NspMtDlg.h                             $
//    $Revision:: 19                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
//  NspMtDlg.h : header file
*/


#ifndef __NSPMTDLG_H__
#define __NSPMTDLG_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#include "StdAfx.h"
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __TESTOBJ_H__
#include "TestObj.h"
#endif
#include "Resource.h"




/////////////////////////////////////////////////////////////////////////////
// CNspMtDlg dialog

class CNspMtDlg : public CDialog
{
// Construction
public:
  CNspMtDlg(CWnd* pParent = NULL);
  ~CNspMtDlg();

  void InitFuncList(void);
  void SetSelected(int index);

  BOOL GetRunStatus(void);
  void SetRunStatus(BOOL status);

  void SetNumErrors(int  errors);
  void SetNumSucces(int  succes);
  void SetNumExcept(int  except);
  void SetNumThread(int  thread);
  void SetStrFunc(LPCTSTR func);

  void ProgressSetRange(int minVal,int maxVal);
  void ProgressSetPos(int pos);
  void ProgressSetStep(int step);
  void ProgressStepIt(void);

  int GetFuncID(void);
  int GetNumThreads(void);
  int GetTestMode(void);

  //{{AFX_DATA(CNspMtDlg)
	enum { IDD = IDD_NSPMT_DIALOG };
  CEdit           m_NumThread;
  CEdit           m_NumSucces;
  CEdit           m_StrFunc;
  CEdit           m_NumExcept;
  CEdit           m_NumErrors;
  CProgressCtrl   m_TestProgress;
  CButton         m_ButtonGo;
  CListBox        m_FuncList;
  CSpinButtonCtrl m_UpDown;
  CString         m_LibDate;
  CString         m_LibName;
  CString         m_LibType;
  CString         m_LibVers;
  int             m_InpThread;
  int             m_ModeAuto;
	//}}AFX_DATA

  //{{AFX_VIRTUAL(CNspMtDlg)
  public:
  virtual void Serialize(CArchive& ar);
  protected:
  virtual void DoDataExchange(CDataExchange* pDX);
  //}}AFX_VIRTUAL

// Implementation
protected:
  BOOL           m_bRunning;
  HICON          m_hIcon;
  NSPLibVersion* m_LibVersion;
  CTestObj*      m_TestObj;

  //{{AFX_MSG(CNspMtDlg)
  virtual BOOL OnInitDialog();
  afx_msg void OnSysCommand(UINT nID,LPARAM lParam);
  afx_msg void OnPaint();
  afx_msg HCURSOR OnQueryDragIcon();
  afx_msg void OnExit();
  afx_msg void OnAbout();
  afx_msg void OnGo();
  afx_msg void OnDblclkLstFunc();
  //}}AFX_MSG

  DECLARE_MESSAGE_MAP()
};


//{{AFX_INSERT_LOCATION}}


#endif // __NSPMTDLG_H__
