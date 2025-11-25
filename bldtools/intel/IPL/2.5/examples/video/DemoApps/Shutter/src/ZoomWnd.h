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

#if !defined(AFX_ZOOMWND_H__0AF7CCFB_AD34_11D1_8993_00A0C9989B65__INCLUDED_)
#define AFX_ZOOMWND_H__0AF7CCFB_AD34_11D1_8993_00A0C9989B65__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ZoomWnd.h : header file
//

#include "stdafx.h"
#include <afxwin.h>

#define ZOOMSIZE 10


/////////////////////////////////////////////////////////////////////////////
// CZoomWnd dialog

class CZoomWnd : public CDialog
{
// Construction
public:
	void ChangeResult (HBITMAP res);
    CZoomWnd(CPoint start, CPoint end, HBITMAP bmp);
	CZoomWnd(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CZoomWnd)
	enum { IDD = IDD_ZOOM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CZoomWnd)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

    // Generated message map functions
    //{{AFX_MSG(CZoomWnd)
    afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
    DECLARE_MESSAGE_MAP();
    

private:
	HBITMAP result;
	CPoint zoom_end;
	CPoint zoom_start;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ZOOMWND_H__0AF7CCFB_AD34_11D1_8993_00A0C9989B65__INCLUDED_)
