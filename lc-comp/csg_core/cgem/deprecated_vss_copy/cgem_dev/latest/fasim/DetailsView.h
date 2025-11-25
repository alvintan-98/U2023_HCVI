//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//  $Revision:      2 $
//  $Date:          09.02.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The control elements are removed from form. $
//                  
//  ---------------------------------------------------------------------------
//  $Revision:      1 $
//  $Date:          13.11.03 19:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      DetailsView.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           01/16/03
//
//  Author:         Victor Dallakyan
//
//  Description:    Defines the CDetailsView class based on CFormView class
//                  used for form views of the select Equipment detail log.
//
//-----------------------------------------------------------------------------
#if !defined(AFX_DETAILSVIEW_H__C44E2C69_6BF7_478E_9DFF_482E9F3EEE6D__INCLUDED_)
#define AFX_DETAILSVIEW_H__C44E2C69_6BF7_478E_9DFF_482E9F3EEE6D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DetailsView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDetailsView form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CDetailsView : public CFormView
{
protected:
	equip_info_S*	m_pEquipment;

protected:
	CDetailsView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CDetailsView)

// Form Data
public:
	//{{AFX_DATA(CDetailsView)
	enum { IDD = IDD_DETAILS };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
	void	SetEquipment(equip_info_S* pEquipment);
    
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDetailsView)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CDetailsView();
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CDetailsView)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DETAILSVIEW_H__C44E2C69_6BF7_478E_9DFF_482E9F3EEE6D__INCLUDED_)
