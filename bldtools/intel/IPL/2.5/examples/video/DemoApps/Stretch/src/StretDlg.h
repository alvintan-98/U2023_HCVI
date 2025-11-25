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

// StretDlg.h : header file
//

#if !defined(AFX_TRANSDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_)
#define AFX_TRANSDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CTransDlg dialog

class CTransDlg : public CDialog
{
// Construction
public:
	CTransDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CTransDlg)
	enum { IDD = IDD_TRANS_DIALOG };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTransDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL      IsIn(int id,CPoint pt);
	void      ShowImage(CDC* dc,int id,HBITMAP hBmp);
    void      LoadImage(HBITMAP &outBmp);
    HBITMAP   CreateBitmap(int w,int h,WORD bpp);
    void      DefaultSettings();
    void      RecreateResult();
    IplImage* Dib2Ipl(HBITMAP hBmp);
    void      UpdateResult();

	HICON     m_hIcon;
    HBITMAP   m_bmpA,m_bmpB,m_bmpC;
    int       m_errStatus;
    int       type;       // Type of transition: VEL_PUSH, VEL_COVER, VEL_CONSTRICT
    int       direction;  // Direction of stretch: VEL_FROM_LEFT, VEL_FROM_RIGHT, VEL_FROM_TOP, VEL_FROM_BOTTOM
    float     fraction;   // Compaction degree of image B: 0 < fraction <= 1.0

    BOOL      killing;
    int       increment;

    CFont   MonospacedFont;

	// Generated message map functions
	//{{AFX_MSG(CTransDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnDefaults();
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg BOOL OnEraseBkgnd(CDC *dc);
	afx_msg void OnRadio1();
	afx_msg void OnRadio2();
	afx_msg void OnRadio3();
	afx_msg void OnRadio4();
	afx_msg void OnRadio5();
	afx_msg void OnRadio6();
	afx_msg void OnRadio7();
	afx_msg void OnLeft();
	afx_msg void OnRight();
	afx_msg void OnTimer(UINT nIDEvent);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRANSDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_)
