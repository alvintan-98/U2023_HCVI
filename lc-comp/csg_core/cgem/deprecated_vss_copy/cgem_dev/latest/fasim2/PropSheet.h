#if !defined(AFX_PROPSHEET_H__AAB3F49F_B7A7_44B2_A494_30CD630985B6__INCLUDED_)
#define AFX_PROPSHEET_H__AAB3F49F_B7A7_44B2_A494_30CD630985B6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropSheet.h : header file
//

#include "PropertyPageNet.h"
#include "PropertyPageTO.h"
#include "PropertyPageBuf.h"

/////////////////////////////////////////////////////////////////////////////
// CPropSheet

class CPropSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CPropSheet)

// Construction
public:
	CPropSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CPropSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attributes
public:
    BOOL    m_bEnable;
    CEqCfgData*         m_pEqCfgData;
    
    CPropertyPageNet    m_PropertyPageNet;
    CPropertyPageTO     m_PropertyPageTO;
    CPropertyPageBuf    m_PropertyPageBuf;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPropSheet)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPropSheet();

	// Generated message map functions
protected:
	//{{AFX_MSG(CPropSheet)
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPSHEET_H__AAB3F49F_B7A7_44B2_A494_30CD630985B6__INCLUDED_)
