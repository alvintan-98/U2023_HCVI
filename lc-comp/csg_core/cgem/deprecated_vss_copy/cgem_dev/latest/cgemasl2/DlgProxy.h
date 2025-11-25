// DlgProxy.h : header file
//

#if !defined(AFX_DLGPROXY_H__8EA07A8A_397C_4EA4_A9CD_8D399CE166E2__INCLUDED_)
#define AFX_DLGPROXY_H__8EA07A8A_397C_4EA4_A9CD_8D399CE166E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class cgemaslDlg;

/////////////////////////////////////////////////////////////////////////////
// cgemaslDlgAutoProxy command target

class cgemaslDlgAutoProxy : public CCmdTarget
{
	DECLARE_DYNCREATE(cgemaslDlgAutoProxy)

	cgemaslDlgAutoProxy();           // protected constructor used by dynamic creation

// Attributes
public:
	cgemaslDlg* m_pDialog;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(cgemaslDlgAutoProxy)
	public:
	virtual void OnFinalRelease();
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~cgemaslDlgAutoProxy();

	// Generated message map functions
	//{{AFX_MSG(cgemaslDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
	DECLARE_OLECREATE(cgemaslDlgAutoProxy)

	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(cgemaslDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROXY_H__8EA07A8A_397C_4EA4_A9CD_8D399CE166E2__INCLUDED_)
