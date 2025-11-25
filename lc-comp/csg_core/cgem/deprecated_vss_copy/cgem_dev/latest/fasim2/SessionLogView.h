#ifndef SessionLogView_h_included
#define SessionLogView_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       SessionLogView.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2004 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    The form view for Session log dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/3/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


/////////////////////////////////////////////////////////////////////////////
// CSessionLogView form view

//#ifndef __AFXEXT_H__
//#include <afxext.h>
//#endif


#include "SessionLogDlg.h"

class CSessionLogView : public CFormView
{
protected:
	CSessionLogDlg	m_LogDlg;
    
protected:
	CSessionLogView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CSessionLogView)

// Form Data
public:
	//{{AFX_DATA(CSessionLogView)
	enum { IDD = IDD_SESSIONLOG_VIEW };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:

// Operations
public:

//    void SetLogMazSize();
    void SetLogMazSize();
    void SetLogBgColor();

    /**
    * Add text to log with given colour.
    *
    * @param pLogData A pointer to Logger::prm object
    */
    void    AddLog(void* pLogData);

    void    SetLoggger(void* pSimLogger);

    void    SetLogFont();

    void SetLogOptions();

    void    SaveAs();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSessionLogView)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, 
        DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, 
        CCreateContext* pContext = NULL);
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CSessionLogView();
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

void	ArrangeControls(void);

	// Generated message map functions
	//{{AFX_MSG(CSessionLogView)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // #ifndef SessionLogView_h_included
