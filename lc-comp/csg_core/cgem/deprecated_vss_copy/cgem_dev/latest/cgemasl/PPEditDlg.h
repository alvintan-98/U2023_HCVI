#if !defined(AFX_PPEDITDLG_H__E930C62D_27E0_48C0_A8BB_6198E0705344__INCLUDED_)
#define AFX_PPEDITDLG_H__E930C62D_27E0_48C0_A8BB_6198E0705344__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PPEditDlg.h : header file
//

#define MAX_PRG_SECTION_STR_LEN 2001

/////////////////////////////////////////////////////////////////////////////
// PPEditDlg dialog

class PPEditDlg : public CDialog
{
// Construction
public:
	PPEditDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(PPEditDlg)
	enum { IDD = IDD_PPEDIT_DLG };
	CListBox	m_wndPrg;
	CString	m_sProject;
	CString	m_sPPID;
	CString	m_sPrg;
	//}}AFX_DATA

    void setEditorMode(bool bNew);
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PPEditDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

    bool processPRG(const char* pszFileName, 
		std::list<std::string>& lstLimits);
	
    void updateLimitsets();

    //true - new process program, 
    //false - edit existing process program
    bool m_bMode;   

	// Generated message map functions
	//{{AFX_MSG(PPEditDlg)
	virtual void OnOK();
	afx_msg void OnButtonBrowse();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PPEDITDLG_H__E930C62D_27E0_48C0_A8BB_6198E0705344__INCLUDED_)
