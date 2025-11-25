#if !defined(AFX_SMARTCONSOLEVIEW_H__DBC71FBA_7194_426E_B3D1_EF3BDF36714B__INCLUDED_)
#define AFX_SMARTCONSOLEVIEW_H__DBC71FBA_7194_426E_B3D1_EF3BDF36714B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SmartConsoleView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSmartConsoleView form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "SmartConsole.h"

class CSmartConsoleView : public CFormView
{
protected:
	CSmartConsole   m_SmartConsole;
    
protected:
	CSmartConsoleView();    // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CSmartConsoleView)

// Form Data
public:
	//{{AFX_DATA(CSmartConsoleView)
	enum { IDD = IDD_SMARTCONSOLE_VIEW };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
    //void    SetConsole(PInputCallback OnConsoleInput);
    void SetConsole( PInputCallback OnConsoleInput,
        PConsoleContxtMenuCallback OnConsoleContxtMenuCallback);
    
    HWND    GetConsoleHWND();
    BOOL    GetConsoleSelEditing();
    
    //void getImageListFromToolbar(CImageList*& pImageList);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSmartConsoleView)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, 
        DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, 
        CCreateContext* pContext = NULL);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    void	ArrangeControls();
    
protected:
	virtual ~CSmartConsoleView();
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CSmartConsoleView)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SMARTCONSOLEVIEW_H__DBC71FBA_7194_426E_B3D1_EF3BDF36714B__INCLUDED_)
