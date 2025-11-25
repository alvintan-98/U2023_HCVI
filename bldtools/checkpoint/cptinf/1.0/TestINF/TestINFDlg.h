// TestINFDlg.h : header file
//
//{{AFX_INCLUDES()
#include "cptinf.h"
//}}AFX_INCLUDES

#if !defined(AFX_TESTINFDLG_H__C6541626_549B_41FF_877F_0408B4B7C378__INCLUDED_)
#define AFX_TESTINFDLG_H__C6541626_549B_41FF_877F_0408B4B7C378__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CTestINFDlg dialog

class CTestINFDlg : public CDialog
{
// Construction
public:
	CTestINFDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CTestINFDlg)
	enum { IDD = IDD_TESTINF_DIALOG };
	CSpinButtonCtrl	m_LaserIndex_spin;
	CStatic	m_Line;
	CStatic	m_LaserPower;
	CStatic	m_Frm_info;
	CButton	m_Set_btn;
	CButton	m_Park_btn;
	CButton	m_Abort_btn;
	CStatic	m_Screen;
	CSliderCtrl	m_Zoom_ctl;
	CSliderCtrl	m_Offset_ctl;
	CSliderCtrl	m_Gain_ctl;
	CButton	m_Start_btn;
	CComboBox	m_Channels_ctl;
	CComboBox	m_Speed_ctl;
	CComboBox	m_Size_ctl;
	int		m_Direction;
	int		m_XPos;
	int		m_YPos;
	int		m_ShowCh;
	BOOL	m_bPark;
	int		m_Size;
	int		m_Speed;
	int		m_Channels;
	BOOL	m_bAreaScan;
	CCPTINF	m_ScanModule;
	BOOL	m_bExtSync;
	int		m_LaserIndex;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTestINFDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	BOOL m_bScan;
	int m_Frames;
	int m_Timer;
	int m_TimerLaser;

	CRect m_AreaScanRect;

	BYTE* m_pDibheader;
	SAFEARRAY FAR* m_pSA;

	void CreateDibHead();
	BOOL CheckRect(CRect& rect);
	void CheckButtons();
	void UpdateSpeedList();
	void SetScanModule();
	void UpdateImage();
	CRect GetScreenRect();
	void UpdateLaserPower();

	// Generated message map functions
	//{{AFX_MSG(CTestINFDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnButtonSet();
	afx_msg void OnCheckPark();
	afx_msg void OnRadioShow();
	afx_msg void OnRadioDir();
	afx_msg void OnSelchangeComboSize();
	afx_msg void OnSelchangeComboSpeed();
	afx_msg void OnSelchangeComboChannels();
	afx_msg void OnButtonAbort();
	afx_msg void OnButtonStart();
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnCheckAreascan();
	afx_msg void OnFrameEnd();
	afx_msg void OnRadioLSM();
	afx_msg void OnRadioCamera();
	afx_msg void OnCheckExtSync();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TESTINFDLG_H__C6541626_549B_41FF_877F_0408B4B7C378__INCLUDED_)
