#if !defined(AFX_PROPERTYPAGETO_H__D9B5ED64_270A_47AC_ABDD_D2D7D881DD35__INCLUDED_)
#define AFX_PROPERTYPAGETO_H__D9B5ED64_270A_47AC_ABDD_D2D7D881DD35__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropertyPageTO.h : header file
//

#include "EqCfgData.h"

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageTO dialog

class CPropertyPageTO : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropertyPageTO)

// Construction
public:
	CPropertyPageTO();
	~CPropertyPageTO();

// Dialog Data
	//{{AFX_DATA(CPropertyPageTO)
	enum { IDD = IDD_PAGE_2 };
	UINT	m_CA;
	UINT	m_T3;
	UINT	m_T5;
	UINT	m_T6;
	//}}AFX_DATA
    BOOL m_bEnable;
    CEqCfgData*         m_pEqCfgData;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropertyPageTO)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropertyPageTO)
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPERTYPAGETO_H__D9B5ED64_270A_47AC_ABDD_D2D7D881DD35__INCLUDED_)
