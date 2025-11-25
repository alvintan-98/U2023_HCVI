#if !defined(AFX_PROPERTYPAGEBUF_H__51DCC8C6_5372_47F7_821F_BA653121C4A0__INCLUDED_)
#define AFX_PROPERTYPAGEBUF_H__51DCC8C6_5372_47F7_821F_BA653121C4A0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropertyPageBuf.h : header file
//

#include "EqCfgData.h"

/////////////////////////////////////////////////////////////////////////////
// PropertyPageBuf dialog

class PropertyPageBuf : public CPropertyPage
{
	DECLARE_DYNCREATE(PropertyPageBuf)

// Construction
public:
	PropertyPageBuf();
	~PropertyPageBuf();

// Dialog Data
	//{{AFX_DATA(PropertyPageBuf)
	enum { IDD = IDD_PAGE_3 };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA
    BOOL            m_bEnable;

    CEqCfgData*     m_pEqCfgData;

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(PropertyPageBuf)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(PropertyPageBuf)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageBuf dialog

class CPropertyPageBuf : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropertyPageBuf)

// Construction
public:
	CPropertyPageBuf();
	~CPropertyPageBuf();

// Dialog Data
	//{{AFX_DATA(CPropertyPageBuf)
	enum { IDD = IDD_PAGE_3 };
	UINT	m_BufSize;
	UINT	m_VectorSize;
	//}}AFX_DATA
    BOOL m_bEnable;
    CEqCfgData*     m_pEqCfgData;

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropertyPageBuf)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropertyPageBuf)
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPERTYPAGEBUF_H__51DCC8C6_5372_47F7_821F_BA653121C4A0__INCLUDED_)
