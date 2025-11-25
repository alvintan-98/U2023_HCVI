//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Suren Baghdasaryan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      CaptButton.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           16/01/03
//
//  Author:         Suren Baghdasaryan
//
//  Description:    Interface for the CaptButton class.
//
//-----------------------------------------------------------------------------

// CaptButton.h : header file
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(CaptButton_H_INCLUDED)
#define CaptButton_H_INCLUDED

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CCaptButton class

class CCaptButton : public CButton
{
	DECLARE_DYNAMIC(CCaptButton)

// Construction
public:
	CCaptButton();

// Attributes
protected:
	CRect		m_rcItem;
	CRect		m_rcIcon;
	UINT		m_nState;
	BOOL		m_bLBtnDown;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCaptButton)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetIconRect();
	virtual ~CCaptButton();

// Generated message map functions
protected:
	//{{AFX_MSG(CCaptButton)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(CaptButton_H_INCLUDED)

