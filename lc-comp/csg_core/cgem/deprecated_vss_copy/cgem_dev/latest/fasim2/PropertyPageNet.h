#if !defined(AFX_PROPERTYPAGENET_H__7338A8FB_0C8B_4536_B313_3DA499D1447C__INCLUDED_)
#define AFX_PROPERTYPAGENET_H__7338A8FB_0C8B_4536_B313_3DA499D1447C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropertyPageNet.h : header file
//

#include "EqCfgData.h"

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageNet dialog

class CPropertyPageNet : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropertyPageNet)

// Construction
public:
	CPropertyPageNet();
	~CPropertyPageNet();

// Dialog Data
	//{{AFX_DATA(CPropertyPageNet)
	enum { IDD = IDD_PAGE_1 };
	CIPAddressCtrl	m_IPAddress;
	short	m_EqID;
	UINT	m_Port;
	//}}AFX_DATA
    
    BOOL m_bEnable;
    CEqCfgData*         m_pEqCfgData;
    char m_szIPAddress[16];

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropertyPageNet)
	public:
	virtual BOOL OnApply();
	virtual void OnCancel();
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropertyPageNet)
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnChangeEditId();
	afx_msg void OnFieldchangedIpaddress1(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPERTYPAGENET_H__7338A8FB_0C8B_4536_B313_3DA499D1447C__INCLUDED_)
