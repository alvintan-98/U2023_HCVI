#if !defined(AFX_PROPSHEET_H__2F1A1BE4_F895_4075_98FF_42C9EAE2AED1__INCLUDED_)
#define AFX_PROPSHEET_H__2F1A1BE4_F895_4075_98FF_42C9EAE2AED1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropSheet.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// PropSheet

class PropSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(PropSheet)

// Construction
public:
	PropSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	PropSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PropSheet)
	public:
	virtual BOOL OnInitDialog();
	protected:
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~PropSheet();

	// Generated message map functions
protected:
    
    enum {NUM_SHEETS = 2};
    CPropertyPage*  m_pPropPage[NUM_SHEETS];
	UINT			m_uiLastActivePage; 

	//{{AFX_MSG(PropSheet)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPSHEET_H__2F1A1BE4_F895_4075_98FF_42C9EAE2AED1__INCLUDED_)
