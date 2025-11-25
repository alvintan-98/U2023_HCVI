#ifndef LogOptionsDlg_h_included
#define LogOptionsDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       LogOptionsDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/4/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    header file.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/4/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


/////////////////////////////////////////////////////////////////////////////
// CLogOptionsDlg dialog

class CLogOptionsDlg : public CDialog
{
// Construction
public:
	CLogOptionsDlg(CWnd* pParent = NULL);   // standard constructor

    CWnd* m_pParent;    //SessionLogDlg;

    unsigned int m_uiLogFormChanged;

// Dialog Data
	//{{AFX_DATA(CLogOptionsDlg)
	enum { IDD = IDD_DIALOG_LOG_OPTIONS };
	BOOL	m_checkDI01;
	BOOL	m_checkDI03;
	BOOL	m_checkDI04;
	BOOL	m_checkDI06;
	BOOL	m_checkDI07;
	BOOL	m_checkDI08;
	BOOL	m_checkDI09;
	BOOL	m_checkINFO;
	BOOL	m_checkPERR;
	BOOL	m_checkDate;
	BOOL	m_checkFrom;
	BOOL	m_checkTime;
	BOOL	m_checkType;
	int		m_nLogMaxSize;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLogOptionsDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    COLORREF    m_CurColorBk;
    COLORREF*   m_CustomColors;
    bool        m_bIndex;
    int         m_nLogTypeStaticID;


    void SelectLogltColor(LogType lt);
    
    BOOL SelectBgColor();
    BOOL SelectltColor(LogType lt);
    void DrawTick(CPaintDC* pDC);

	// Generated message map functions
	//{{AFX_MSG(CLogOptionsDlg)
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnStaticInfoC();
	afx_msg void OnPaint();
	afx_msg void OnStaticPerrC();
	afx_msg void OnStaticBgC();
	afx_msg void OnStaticDi01C();
	afx_msg void OnStaticDi03C();
	afx_msg void OnStaticDi04C();
	afx_msg void OnStaticDi06C();
	afx_msg void OnStaticDi07C();
	afx_msg void OnStaticDi08C();
	afx_msg void OnStaticDi09C();
	afx_msg void OnCheckDate();
	afx_msg void OnCheckTime();
	afx_msg void OnCheckFrom();
	afx_msg void OnCheckType();
	afx_msg void OnCheckDi01();
	afx_msg void OnCheckDi03();
	afx_msg void OnCheckDi04();
	afx_msg void OnCheckDi06();
	afx_msg void OnCheckDi07();
	afx_msg void OnCheckDi08();
	afx_msg void OnCheckDi09();
	afx_msg void OnCheckInfo();
	afx_msg void OnCheckPerr();
	afx_msg void OnUpdateEditLogMaxSize();
	afx_msg void OnStaticFont();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // #ifndef LogOptionsDlg_h_included
