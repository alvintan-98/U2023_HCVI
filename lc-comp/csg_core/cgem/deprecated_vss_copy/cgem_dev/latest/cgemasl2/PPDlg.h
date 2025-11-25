#if !defined(AFX_PPDLG_H__1589B69A_65B7_4BD4_8ABE_464A078F9D12__INCLUDED_)
#define AFX_PPDLG_H__1589B69A_65B7_4BD4_8ABE_464A078F9D12__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PPDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// PPDlg dialog

class EquipCntl;

class PPDlg : public CDialog
{
// Construction
public:
	PPDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~PPDlg();

// Dialog Data
	//{{AFX_DATA(PPDlg)
	enum { IDD = IDD_PP_DLG };
	CString	m_sPPID;
	CString	m_sCurPPID;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PPDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	static int downloadPPFromHost(void* pvParam, Event* pEvent = NULL);
	static int uploadPPToHost(void* pvParam, Event* pEvent = NULL);

	// Generated message map functions
	//{{AFX_MSG(PPDlg)
    virtual BOOL OnInitDialog();
	afx_msg void OnButtonPPDownload();
	afx_msg void OnButtonNewPP();
	afx_msg void OnButtonEditPP();
	afx_msg void OnButtonDeletePP();
	afx_msg void OnButtonUploadPP();
	afx_msg void OnDblclkListPPPID();
	virtual void OnCancel();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

    void updatePPIDList();

	Thread*     m_thDownload;
	Thread*     m_thUpload;
    EquipCntl* m_pGem;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PPDLG_H__1589B69A_65B7_4BD4_8ABE_464A078F9D12__INCLUDED_)
