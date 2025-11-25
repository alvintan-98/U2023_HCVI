#if !defined(AFX_ODPROPEDITCTRL_H__3C243BE0_DB29_11D2_B37B_006008AFB3D7__INCLUDED_)
#define AFX_ODPROPEDITCTRL_H__3C243BE0_DB29_11D2_B37B_006008AFB3D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ODPropEditCtrl.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CODPropEditCtrl window

class CODPropEditCtrl : public CEdit
{
// Construction
public:
	CODPropEditCtrl();

// Attributes
public:

// Operations
	void SetProperty(sfl::IPropertyContainer* pContainer, sfl::IProperty* pProp);
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODPropEditCtrl)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CODPropEditCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CODPropEditCtrl)
	afx_msg void OnChange();
	afx_msg UINT OnGetDlgCode();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()

protected:
	sfl::IPropertyContainer* m_pContainer;
	sfl::IProperty* m_pProp;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ODPROPEDITCTRL_H__3C243BE0_DB29_11D2_B37B_006008AFB3D7__INCLUDED_)
