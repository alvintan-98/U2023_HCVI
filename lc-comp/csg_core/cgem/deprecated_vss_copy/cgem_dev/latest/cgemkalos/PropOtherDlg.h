#if !defined(AFX_PROPOTHERDLG_H__6F9C4E0E_3ACE_4FB1_8FE8_5C88A908FE19__INCLUDED_)
#define AFX_PROPOTHERDLG_H__6F9C4E0E_3ACE_4FB1_8FE8_5C88A908FE19__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropOtherDlg.h : header file
//

typedef struct 
{
	BOOL    m_bConfigSpool;	
	BOOL	m_bOverWriteSpool;
	UINT	m_uiMaxSpoolTransmit;

    BOOL	m_bEvtAnnot;	
	BOOL    m_bWBitS6;

    BOOL    m_bWBitS5;

    BOOL    m_bDateTime12Byte;

    UINT	m_uiLogFileSize;
    BOOL    m_bLogAppend;
    BOOL    m_bLogToFile;
    
} sOtherPageData;

class EquipCntl;

/////////////////////////////////////////////////////////////////////////////
// PropOtherDlg dialog

class PropOtherDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(PropOtherDlg)

// Construction
public:
	PropOtherDlg();
	~PropOtherDlg();

// Dialog Data
	//{{AFX_DATA(PropOtherDlg)
	enum { IDD = IDD_PROP_OTHER_DLG };
	int		m_iUseSpool;
	UINT	m_uiMaxSpoolTransmit;
	BOOL	m_bOverwriteSpool;
	BOOL	m_bWBitS6;
	BOOL	m_bEvtAnnot;
	BOOL	m_bWBitS5;
	int		m_iDateTime12Byte;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(PropOtherDlg)
	public:
	virtual BOOL OnApply();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    void initControls();

    sOtherPageData  m_OriginalData;
	sOtherPageData  m_UserData;
    EquipCntl*      m_pGem;

	// Generated message map functions
	//{{AFX_MSG(PropOtherDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnRadioUseSpool();
	afx_msg void OnRadioDisableSpool();
	afx_msg void OnChangeEditMaxSpoolTransmit();
	afx_msg void OnCheckOverwriteSpool();
	afx_msg void OnCheckEvtWbit();
	afx_msg void OnCheckEvtAnnotated();
	afx_msg void OnCheckAlarmWbit();
	afx_msg void OnRadioDt12();
	afx_msg void OnRadioDt16();
	afx_msg void OnChangeEditLogfileSize();
	afx_msg void OnCheckLogappend();
	afx_msg void OnCheckLogToFile();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPOTHERDLG_H__6F9C4E0E_3ACE_4FB1_8FE8_5C88A908FE19__INCLUDED_)
