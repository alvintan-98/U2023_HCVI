// DlgProxy.h : header file
//

#if !defined(AFX_DLGPROXY_H__2ACE4E58_E5A8_4E13_A682_19AD9C66D3AB__INCLUDED_)
#define AFX_DLGPROXY_H__2ACE4E58_E5A8_4E13_A682_19AD9C66D3AB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class cgemkalosDlg;

/////////////////////////////////////////////////////////////////////////////
// cgemkalosDlgAutoProxy command target

class cgemkalosDlgAutoProxy : public CCmdTarget
{
	DECLARE_DYNCREATE(cgemkalosDlgAutoProxy)

	cgemkalosDlgAutoProxy();           // protected constructor used by dynamic creation

// Attributes
public:
	cgemkalosDlg* m_pDialog;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(cgemkalosDlgAutoProxy)
	public:
	virtual void OnFinalRelease();
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~cgemkalosDlgAutoProxy();

	// Generated message map functions
	//{{AFX_MSG(cgemkalosDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
	DECLARE_OLECREATE(cgemkalosDlgAutoProxy)

	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(cgemkalosDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROXY_H__2ACE4E58_E5A8_4E13_A682_19AD9C66D3AB__INCLUDED_)
