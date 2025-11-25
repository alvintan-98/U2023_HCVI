#if !defined(AFX_LOGFILTERSDLG_H__E5BB807E_21B9_4C6A_B9BE_4C605C0D3F86__INCLUDED_)
#define AFX_LOGFILTERSDLG_H__E5BB807E_21B9_4C6A_B9BE_4C605C0D3F86__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LogFiltersDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// LogFiltersDlg dialog

class LogFiltersDlg : public CDialog
{
// Construction
public:
	LogFiltersDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(LogFiltersDlg)
	enum { IDD = IDD_LOGFILTERS_DLG };
	BOOL	m_chkINFO;
	BOOL	m_chkWARN;
	BOOL	m_chkPERR;
	BOOL	m_chkSERR;
	BOOL	m_chkOERR;
	BOOL	m_chkDI01;
	BOOL	m_chkDI02;
	BOOL	m_chkDI03;
	BOOL	m_chkDI04;
	BOOL	m_chkDI05;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(LogFiltersDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(LogFiltersDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOGFILTERSDLG_H__E5BB807E_21B9_4C6A_B9BE_4C605C0D3F86__INCLUDED_)
