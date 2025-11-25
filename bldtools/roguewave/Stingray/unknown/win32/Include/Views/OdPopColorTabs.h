#if !defined(AFX_ODPOPCOLORTABS_H__65C437B4_D566_11D2_B377_006008AFB3D7__INCLUDED_)
#define AFX_ODPOPCOLORTABS_H__65C437B4_D566_11D2_B377_006008AFB3D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ODPopColorTabs.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CODPopColorTabs window

class CODPopColorTabs : public CTabCtrl
{
// Construction
public:
	CODPopColorTabs();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODPopColorTabs)
	//}}AFX_VIRTUAL

// Implementation
public:
	void AdviseWindow(IODWindowNotifySink* pSink);
	virtual ~CODPopColorTabs();

	// Generated message map functions
protected:
	IODWindowNotifySink* m_pSink;
	//{{AFX_MSG(CODPopColorTabs)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ODPOPCOLORTABS_H__65C437B4_D566_11D2_B377_006008AFB3D7__INCLUDED_)
