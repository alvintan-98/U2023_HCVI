#ifndef cgemK3Dlg_h_included
#define cgemK3Dlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       cgemK3Dlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Application main dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "LogCollector.h"
#include "K3API.h"

/**
* Application name string
*/
#define APP_NAME "cgemK3"

/**
* Application's user manual document
*/
#define APP_USER_MANUAL_DOC "cgemK3_UM.pdf"

/**
* Application's specification document
*/
#define APP_SPEC_DOC "cgemK3_GS.pdf"

/**
* Application name w/ version
*/
#define APP_NAME_VER "cgemK3 Ver. 1.0.0.0\n\n" \
    "Credence Kalos3 Integrated Controller\n" \
    "with GEM/SECS support."

class PropSheet;
class PropARAMSSheet;

struct LogInfo
{
    bool m_bFLEnable;
    bool m_bSLEnable;
    bool m_bFLOverwrite;
    unsigned int m_uiFLMaxSize;
    unsigned int m_uiSLMaxLines;
};

class cgemK3Dlg : public CDialog
{

public:
	cgemK3Dlg(CWnd* pParent = NULL);
	enum { IDD = IDD_CGEMK3_DIALOG };
    enum { LOG_TIMER = 1, STATES_TIMER = 2  };
    enum { TLB_BUTTONS_NUM = 11 };

    inline cgem::K3API* getGEM()
    {
        return m_pDrv;
    }

    inline cgem::LogCollector* getLog()
    {
        return &m_log;
    }

    const LogInfo& getLogInfo()
    {
        return m_logInfo;
    }

    void setLogInfo(const LogInfo& logInfo)
    {
        m_logInfo = logInfo;
    }

    const char* getRTPath()
    {
        return m_sRTPath.c_str();
    }

    const char* getBasePath()
    {
        return m_sBasePath.c_str();
    }
   
protected:
    virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
    virtual BOOL DestroyWindow();
    virtual void OnOK();
    virtual void OnCancel();

    DECLARE_MESSAGE_MAP()
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void OnTimer(UINT nIDEvent);
    afx_msg void OnClose();

    afx_msg void OnButtonOk();
	afx_msg void OnButtonEnableDisableLink();
	afx_msg void OnButtonGoRemoteLocal();
	afx_msg void OnButtonGoOfflineOnline();
	afx_msg void OnButtonAckTextMsg();
	afx_msg void OnButtonClearTextMsg();
	afx_msg void OnButtonChangeAramsState();
	afx_msg void OnButtonPauseResumeLog();
	afx_msg void OnButtonClearLog();
	afx_msg void OnButtonLogFilters();
    afx_msg void OnFileAdminMode();
    afx_msg void OnFileExit();
    afx_msg void OnToolsDateTime();
    afx_msg void OnToolsProcessPrograms();
    afx_msg void OnToolsDataset();
    afx_msg void OnToolsDataCollection();
    afx_msg void OnToolsAlarms();
    afx_msg void OnToolsTextServices();
    afx_msg void OnToolsArams();
    afx_msg void OnToolsOptions();
    afx_msg void OnHelpUserManual();
    afx_msg void OnHelpSpecification();
    afx_msg void OnHelpAbout();
    afx_msg LRESULT OnTerminalMessage(WPARAM wParam, LPARAM lParam);

private:

    /**
    * 'Light' types/colors
    */
    enum eLightType
    {
        GreenLight,
        YellowLight,
        RedLight,
        LRedLight,
        BlueLight,
        GreyLight
    };

    
    void addToolBar();
    void addStateIcons();
    void initLog();
    bool initGEM();
    void outputToLogWnd(cgem::LogItem* pLogItem);
    void outputToFile(cgem::LogItem* pLogItem);
    void terminate();

    void setLightPos(CStatic& wnd, CStatic& light);
    
    void enableControls();
    void disableControls();
    void viewerOnly();

    void setLinkLight(eLightType type);
    void setSpoolLight(eLightType type);
    void setARAMSLight(eLightType type);

    void refreshStates();

    void OnStayOnTop();
    void StayOnTop(BOOL bTopmost) const;

    void readLogInfo(const char* pszRTPath);
    bool writeLogInfo(const char* pszRTPath);

    static void* thLogReader(void* pvParam);
    
    PropSheet* m_pPropSheet;
    PropARAMSSheet* m_pPropARAMSSheet;

    HICON m_hIcon;
    HICON m_iconGreen;
    HICON m_iconYellow;
    HICON m_iconRed;
    HICON m_iconLRed;
    HICON m_iconBlue;
    HICON m_iconGrey;
    
    CToolBarCtrl m_ToolBar;
    CToolTipCtrl m_ToolTip;
        
    CString m_sTextFromHost;
    CListCtrl m_LogWnd;
    UINT_PTR m_nLogTimer;
    UINT_PTR m_nStatesTimer;
    CFont m_fontCour;

    cgem::LogCollector m_log;
    cgem::K3API* m_pDrv;

    std::string m_sLogFileName;
    std::string m_sRTPath;
    std::string m_sBasePath;
    
    bool m_bIsAdminMode;
    bool m_bPauseLog;

    CStatic m_CommStateWnd;
    CStatic m_SpoolStateWnd;
    CStatic m_ControlStateWnd;
    CStatic m_ProcessStateWnd;
    CStatic m_ARAMSStateWnd;

    CStatic m_StaticIconLink;
    CStatic m_StaticIconSpool;
    CStatic m_StaticIconARAMS;

    CStatic m_wndActivityLog;
    CButton m_btnPauseLog;

    LogInfo m_logInfo;
};

#endif // #ifndef cgemK3Dlg_h_included