#if !defined(AFX_DBDLG_H__DB942740_6E18_496B_9E09_A6683519D886__INCLUDED_)
#define AFX_DBDLG_H__DB942740_6E18_496B_9E09_A6683519D886__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DBDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DBDlg dialog

class EquipCntl;

class DBDlg : public CDialog
{
// Construction
public:
	DBDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DBDlg)
	enum { IDD = IDD_DB_DLG };
	CListCtrl	m_ListObj;
	int		m_iType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DBDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    
    void removeAllItems();
    void fillEC();
    void fillSV();
    void fillDV();
    void fillAL();
    void fillCE();

    EquipCntl* m_pGem;

	// Generated message map functions
	//{{AFX_MSG(DBDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnRadioEC();
	afx_msg void OnRadioSV();
	afx_msg void OnRadioDV();
	afx_msg void OnRadioAL();
	afx_msg void OnRadioCE();
	virtual void OnOK();
	afx_msg void OnButtonUpdate();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DBDLG_H__DB942740_6E18_496B_9E09_A6683519D886__INCLUDED_)
