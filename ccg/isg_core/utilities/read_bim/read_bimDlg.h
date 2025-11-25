// read_bimDlg.h : header file
//

#if !defined(AFX_READ_BIMDLG_H__E9D358BD_3A34_465A_ACDE_E96F0C2A3BE1__INCLUDED_)
#define AFX_READ_BIMDLG_H__E9D358BD_3A34_465A_ACDE_E96F0C2A3BE1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


/////////////////////////////////////////////////////////////////////////////
// CRead_bimDlg dialog

class CRead_bimDlg : public CDialog
{
// Construction
public:
	CRead_bimDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CRead_bimDlg)
	enum { IDD = IDD_READ_BIM_DIALOG };
	CListCtrl	m_fbmIntDataList;
	CListCtrl	m_fbmDataList;
	CListCtrl	m_fbmAttrList;
	CListCtrl	m_attrList;
	CListCtrl	m_bdh_list;
	CListCtrl	m_bidh_list;
	UINT	m_fastAddrLines;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRead_bimDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

protected:
// Implementation
	CString m_loadFile;
	HICON m_hIcon;
	unsigned int m_bSize, m_xSpan, m_ySpan, m_bitsPerWord, m_nStackedBits;
	bool m_internalWrite;

	bool updateEcrBitmap(int m, int section);
	void updateBimPanel(void);
	void updateFbmPanel(void);

	// Generated message map functions
	//{{AFX_MSG(CRead_bimDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLoadBim();
	afx_msg void OnClickBitImageData(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChangeFastAddr();
	afx_msg void OnBimToFbm();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_READ_BIMDLG_H__E9D358BD_3A34_465A_ACDE_E96F0C2A3BE1__INCLUDED_)
