#if !defined(AFX_PROPSTARTUPDLG_H__BE89B03B_2723_4C1F_8FF7_DFADC4D40FE1__INCLUDED_)
#define AFX_PROPSTARTUPDLG_H__BE89B03B_2723_4C1F_8FF7_DFADC4D40FE1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropStartupDlg.h : header file
//
#include "cgemStatesDef.h"

typedef struct 
{
	eCGCommState	        m_InitCommState;
	UINT		            m_InitControlState;
	eCGControlState		    m_OffLineSubstate;
	eCGControlState    	    m_OnlineFailedSubstate;
	eCGControlState    	    m_OnlineSubstate;
	UINT                    m_EstabCommTimer;
	UINT                    m_PollDelay;
	UINT                    m_LimitsDelay;
} sStartUpPageData;

class EquipCntl;

/////////////////////////////////////////////////////////////////////////////
// PropStartupDlg dialog

class PropStartupDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(PropStartupDlg)

// Construction
public:
	PropStartupDlg();
	~PropStartupDlg();

    // Dialog Data
	//{{AFX_DATA(PropStartupDlg)
	enum { IDD = IDD_PROP_STARTUP_DLG };
	int		m_iControlState;
	int		m_iCommState;
	int		m_iOfflineSubst;
	UINT	m_uiPollDelay;
	UINT	m_uiLimitsDelay;
	UINT	m_uiCommTimer;
	int		m_iOnlineFailed;
	int		m_iOnlineSubst;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(PropStartupDlg)
	public:
	virtual BOOL OnApply();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    void initControls();

    sStartUpPageData m_OriginalData;
	sStartUpPageData m_UserData;
    EquipCntl* m_pGem;

	// Generated message map functions
	//{{AFX_MSG(PropStartupDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnRadioCommEnable();
	afx_msg void OnRadioCommDisable();
	afx_msg void OnRadioCntlOnline();
	afx_msg void OnRadioCntlOffline();
	afx_msg void OnRadioOffsubstEquipOffline();
	afx_msg void OnRadioOffsubstAttOnline();
	afx_msg void OnRadioOffsubstHostOffline();
	afx_msg void OnRadioOnsubstLocal();
	afx_msg void OnRadioOnsubstRemote();
	afx_msg void OnRadioOnfsubstEquipOffline();
	afx_msg void OnRadioOnfsubstHostOffline();
	afx_msg void OnChangeEditCommTimer();
	afx_msg void OnChangeEditLimDelay();
	afx_msg void OnChangeEditPollDelay();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPSTARTUPDLG_H__BE89B03B_2723_4C1F_8FF7_DFADC4D40FE1__INCLUDED_)
