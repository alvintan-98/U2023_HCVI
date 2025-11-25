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

// TwirlDlg.h : header file
// Author : Belenov Roman

#if !defined(AFX_TWIRLDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_)
#define AFX_TWIRLDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CTwirlDlg dialog

class CTwirlDlg : public CDialog
{
// Construction
public:
    CTwirlDlg(CWnd* pParent = NULL);        // standard constructor

// Dialog Data
    //{{AFX_DATA(CTwirlDlg)
    enum { IDD = IDD_TWIRL_DIALOG };
    // NOTE: the ClassWizard will add data members here
    //}}AFX_DATA

        // ClassWizard generated virtual function overrides
        //{{AFX_VIRTUAL(CTwirlDlg)
protected:
    virtual void DoDataExchange(CDataExchange* pDX);        // DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation
protected:
    BOOL    IsIn(int id,CPoint pt);
    void    ShowImage(CDC* dc,int id,HBITMAP hBmp);
    HBITMAP Create24Bitmap(int w,int h);
    HBITMAP Create1Bitmap(int w,int h);
    void    DefaultBitmaps();
    void    RecreateResult();
    int     CalcCoords(LPPOINT v,int w,int h,int nSides,
                       float cx,float cy,float cw,float ch,
                       float lambda,float angle);
    IplImage* Dib2Ipl(HBITMAP hBmp);
    void    ShowResult(CDC* dc);

    HICON   m_hIcon;
    HBITMAP m_bmpA,m_bmpB,m_bmpC,m_mask;
    UINT    timer;
    int     increment;
    BOOL    killing;

    CFont   MonospacedFont;

    // Generated message map functions
    //{{AFX_MSG(CTwirlDlg)
    virtual BOOL OnInitDialog();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void OnDestroy();
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
    afx_msg void OnDefaults();
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnFill();
    afx_msg void OnOut();
    afx_msg BOOL OnEraseBkgnd(CDC *dc);
    afx_msg void OnSelchange();
    afx_msg void OnOpen();
    afx_msg void OnTimer(UINT nIDEvent);
    afx_msg void OnClose();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
        };

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TWIRLDLG_H__ED45A6B4_876A_11D1_97BA_00A0C9904580__INCLUDED_)
