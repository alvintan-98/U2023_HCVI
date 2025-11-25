// cgemaslDlg.h : header file
//

#if !defined(AFX_CGEMASLDLG_H__6970C574_84F9_4EC2_8646_0485B5B035B0__INCLUDED_)
#define AFX_CGEMASLDLG_H__6970C574_84F9_4EC2_8646_0485B5B035B0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Win32Logger.h"
#include "EquipCntl.h"
#include "RC2Asl.h"

class cgemaslDlgAutoProxy;
class PropSheet;

/**
* Application name string
*/
#define APP_NAME "CGEM/ASL"

/**
* Application's user manual document
*/
#define APP_USER_MANUAL_DOC "cgemASL_UM.pdf"

/**
* Application's specification document
*/
#define APP_SPEC_DOC "cgemASL_GS.pdf"

/**
* Application name w/ version
*/
#define APP_NAME_VER "CGEM/ASL Ver. 2.6.0.0"

/**
* Number of buttons in the main toolbar
*/
#define TLB_BUTTONS_NUM 5

/**
* 'Light' types/colors
*/
enum eLightType
{
    GreenLight,
    YellowLight,
    RedLight
};

/////////////////////////////////////////////////////////////////////////////
// cgemaslDlg dialog

class cgemaslDlg : public CDialog
{
	DECLARE_DYNAMIC(cgemaslDlg);
	friend class cgemaslDlgAutoProxy;

// Construction
public:
	cgemaslDlg(CWnd* pParent = NULL);	// standard constructor
	virtual ~cgemaslDlg();

	
	EquipCntl& getGEM()
    {
        return m_gem;
    }


    Win32Logger* getLogger()
    {
        return m_pLogger;
    }
	

// Dialog Data
	//{{AFX_DATA(cgemaslDlg)
	enum { IDD = IDD_CGEMASL_DIALOG };
	CButton	m_btnPauseLog;
	CListCtrl	m_Log;
	CStatic	m_SpoolStateWnd;
	CStatic	m_CommStateWnd;
	CString	m_TextFromHost;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(cgemaslDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	void addToolBar();
    void addStateIcons();
	void initLog();
    void setLinkLight(eLightType type);
    void setSpoolLight(eLightType type);
    bool initGEM();

    BOOL CanExit();
    void OnStayOnTop();
    void StayOnTop(BOOL bTopmost) const;
    void enableControls();
	void disableControls();
    void viewerOnly();

	void openHelpDoc(const char* pszHelpFile);

	cgemaslDlgAutoProxy* m_pAutoProxy;
	HICON               m_hIcon;
    TBBUTTON*           m_pTBButtons;
	CToolBarCtrl		m_ToolBar;
	CToolTipCtrl		m_ToolTip;
    HICON				m_iconGreen;
    HICON				m_iconYellow;
    HICON				m_iconRed;

    CStatic				m_StaticIconLink;
	CStatic				m_StaticIconSpool;

    EquipCntl           m_gem;
    Win32Logger*        m_pLogger;

    bool                m_bIsAdminMode;
    PropSheet*          m_pPropSheet;

	// Generated message map functions
	//{{AFX_MSG(cgemaslDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnClose();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnFileAdminMode();
	afx_msg void OnFileSettings();
	afx_msg void OnFileExit();
	afx_msg void OnCommandsDateTime();
	afx_msg void OnCommandsProcessPrograms();
	afx_msg void OnCommandsDB();
	afx_msg void OnCommandsTextMsg();
	afx_msg void OnHelpContents();
	afx_msg void OnHelpGemSpecification();
	afx_msg void OnHelpAbout();
	afx_msg LRESULT OnAddToLog(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnLinkStateChange(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnControlStateChange(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnSpoolStateChange(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnProcessStateChange(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnTerminalMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnButtonEnableDisable();
	afx_msg void OnButtonRemoteLocal();
	afx_msg void OnButtonOnlineOffline();
	afx_msg void OnButtonClearText();
	afx_msg void OnButtonAcktext();
	afx_msg void OnDestroy();
	afx_msg void OnNcDestroy();
	afx_msg void OnButtonResumeLog();
	afx_msg void OnButtonPauseLog();
	afx_msg void OnButtonClearLog();
	afx_msg void OnButtonLogFilters();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CGEMASLDLG_H__6970C574_84F9_4EC2_8646_0485B5B035B0__INCLUDED_)
