#if !defined(AFX_TMSGDLG_H__F9DB6F47_9BC4_4AEA_8503_FFA4C1790DC2__INCLUDED_)
#define AFX_TMSGDLG_H__F9DB6F47_9BC4_4AEA_8503_FFA4C1790DC2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TMsgDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// TMsgDlg dialog

class TMsgDlg : public CDialog
{
// Construction
public:
	TMsgDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(TMsgDlg)
	enum { IDD = IDD_TEXT_DLG };
	CString	m_sText;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(TMsgDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    EquipCntl* m_pGem;

	// Generated message map functions
	//{{AFX_MSG(TMsgDlg)
	afx_msg void OnButtonSend();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TMSGDLG_H__F9DB6F47_9BC4_4AEA_8503_FFA4C1790DC2__INCLUDED_)
