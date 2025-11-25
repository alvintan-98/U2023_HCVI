/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

// FlipDlg.h : header file
//

#if !defined(AFX_IRISDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_)
#define AFX_IRISDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_

#if ( _MSC_VER >= 1000 )
    #pragma once
#endif // _MSC_VER >= 1000

#include "ipl.h"

/////////////////////////////////////////////////////////////////////////////
// CFlipOverDlg dialog

struct Lst {
    char const * str;
    int          type;
};

class CFlipOverDlg : public CDialog
{
// Construction
public:

  CFlipOverDlg(CWnd* pParent = NULL);       // standard constructor
  
// Dialog Data
    //{{AFX_DATA(CFlipOverDlg)
	enum { IDD = IDD_FLIP_DIALOG };
	//}}AFX_DATA

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CFlipOverDlg)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
    //}}AFX_VIRTUAL

// Implementation
protected:
  BOOL      IsIn(int id,CPoint pt);
  void      ShowImage(CDC* dc,int id,HBITMAP hBmp);
  BOOL      LoadBitmapFromFile(HBITMAP& hBmp);
  BOOL      LoadBitmapFromResource(LPCTSTR lpResourceName,
                                   HBITMAP& hBmp);
  BOOL      CreateBitmapFromBIH(BITMAPINFOHEADER *bih,
                                HBITMAP& hBmp);
  HBITMAP   CreateBitmap(int w,int h,WORD bpp);
  void      DefaultSettings();
  void      RecreateResult();
  IplImage* Dib2Ipl(HBITMAP hBmp);
  void      UpdateResult();
  void		ResetCombo(int nID, Lst * Table);
  int		GetCombo(int nID, Lst * Table);
  int		str_to_type(CString const &  s, Lst * Table);

  HICON   m_hIcon;
  HBITMAP m_bmpA,m_bmpB,m_bmpC;

    CFont   MonospacedFont;

  // Generated message map functions
  //{{AFX_MSG(CFlipOverDlg)
  virtual BOOL OnInitDialog();
  afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
  afx_msg void OnPaint();
  afx_msg HCURSOR OnQueryDragIcon();
  afx_msg void OnDestroy();
  afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
  afx_msg void OnDefaults();
  afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
  afx_msg BOOL OnEraseBkgnd(CDC *dc);
	afx_msg void OnColor();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnStart();
	afx_msg void OnEnd();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKill();
	//}}AFX_MSG
  DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IRISDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_)
