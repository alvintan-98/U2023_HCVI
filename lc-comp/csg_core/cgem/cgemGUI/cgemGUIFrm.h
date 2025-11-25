#ifndef cgemGUIFrm_h_included
#define cgemGUIFrm_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemGUIFrm.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "LogCollector.h"
#include "EquipCtrl.h"

const char g_szCGEM_GUI_PATH[]  = "CGEM_GUI_PATH";
const char g_szAPPNAME[]        = "cgemGUI";
const char g_szAPPVER[]         = "1.0.0.0";

class wxListCtrl;

struct LogInfo
{
    bool        m_bFLEnable;
    bool        m_bSLEnable;
    bool        m_bFLOverwrite;
    long        m_nFLMaxSize;
    long        m_nSLMaxLines;
    long        m_nSLRefreshInterval;
    wxString    m_sLogFilePath;
    wxString    m_sLogFileName;
    bool        m_bLogMsgSendRecv;
};

// IDs for timers
enum 
{
    TIMER_LOG       = 500,
    TIMER_STATES    = 501,
    TIMER_DT        = 502
};

// Define a new frame type: this is going to be our main frame
class cgemGUIFrm : public wxFrame
{
public:
    // ctor(s)
    cgemGUIFrm(const wxString& title, const wxPoint& pos, 
        const wxSize& size, long style = wxDEFAULT_FRAME_STYLE);

	virtual ~cgemGUIFrm();

    void logErrr(const char* pszMessage);
    void logInfo(const char* pszMessage, bool bShowMsgBox = false);
    void logWarn(const char* pszMessage, bool bShowMsgBox = false);

    inline cgem::EquipCtrl* getGEM()
    {
        return m_pDrv;
    }

    inline const wxString& getEquipPPTempl()
    {
        return m_sPPTempl;
    }

    const LogInfo& getLogInfo()
    {
        return m_logInfo;
    }

    void setLogInfo(const LogInfo& li);
    
    static wxBitmap Icon( size_t index );

protected:

    enum eMode
    {
        MODE_ADMIN,
        MODE_OPER,
        MODE_VIEWER
    };

    static const char* getModeDesc(eMode);

    // event handlers (these functions should _not_ be virtual)
    void onCloseWindow(wxCloseEvent& event);
    void onAdminMode(wxCommandEvent& event);
    void onShowEquipLibWnd(wxCommandEvent& event);
    void onOptions(wxCommandEvent& event);
    void onExit(wxCommandEvent& event);

    void onDateTime(wxCommandEvent& event);
    void onPPEdit(wxCommandEvent& event);
    void onDSSend(wxCommandEvent& event);
    void onDBView(wxCommandEvent& event);
    void onTextMsgHost(wxCommandEvent& event);
    void onARAMS(wxCommandEvent& event);
    void onAbout(wxCommandEvent& event);
    void onButtonLinkState(wxCommandEvent& event);
    void onButtonControlState(wxCommandEvent& event);
    void onButtonControlOffOnState(wxCommandEvent& event);

    void onButtonARAMSState(wxCommandEvent& event);
    void onButtonTextAck(wxCommandEvent& event);
    void onButtonTextClear(wxCommandEvent& event);
    void onButtonPauseLog(wxCommandEvent& event);
    
    void onButtonClearLog(wxCommandEvent& event);

    void onTimerLog(wxTimerEvent& event);
    void onTimerStates(wxTimerEvent& event);

    void onTermText(wxCommandEvent& event);
    void onLogInfo(wxCommandEvent& event);
    void onLogWarn(wxCommandEvent& event);
    void onLogErrr(wxCommandEvent& event);
    
    void setMode(eMode mode);
    void resize();

    wxToolBar* m_toolbar;

    wxSizer* m_pSizerMain;
    wxFlexGridSizer* m_mainSizer;
    wxFlexGridSizer* m_toolBarSizer;
    wxFlexGridSizer* m_logSizer;
   
    wxStaticText* m_statCommState;
    wxStaticBitmap* m_imCommState;
    wxStaticText* m_statSpoolState;
    wxStaticBitmap* m_imSpoolState;
    wxStaticText* m_statControlState;
    wxStaticBitmap* m_imControlState;
    wxStaticText* m_statProcessState;
    wxStaticBitmap* m_imProcessState;
    wxStaticText* m_statAramsState;
    wxStaticBitmap* m_imAramsState;
    wxButton* m_btnLink;
    wxButton* m_btnControl;
    wxButton* m_btnControlOffOn;
    wxButton* m_btnAramsState;
    wxTextCtrl* m_txtTextFromHost;
    wxButton* m_btnTextAck;
    wxButton* m_btnTextClear;
    wxStaticText* m_lblActivityLog;
    wxButton* m_btnPauseLog;
    wxButton* m_btnClearLog;
    wxListCtrl* m_lstLog;
    wxPanel* m_pPanel;
    
    wxTimer* m_pTimerLog;
    wxTimer* m_pTimerStates;

    wxString m_sEquipLib;
    wxString m_sEquipCfgFile;
    wxString m_sEquipCfgDir;
    wxString m_sEquipPPTemplFile;
    wxString m_sPPTempl;
    wxString m_sAdminPassword;
    
    LogInfo m_logInfo;
    cgem::LogCollector m_log;

    cgem::EquipCtrl* m_pDrv;
	bool m_bLogInfoChanged;
    bool m_bPauseLog;

    wxString m_sRTPath;

private:
    DECLARE_CLASS(cgemGUIFrm)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxToolBar* createToolBar(wxWindow* parent);
    
    void initLogWnd();

    bool getRTPath(wxString& sRTPath);
    bool initLogFile(const wxString& sCfgDir);
    bool readConfig(const wxString& sRTPath);
    bool writeConfigLog(const wxString& sRTPath);
   
    bool loadPPTempl(const wxString& sEquipPPTemplFile);

    void outputToLogWnd(const cgem::LogItem* pLogItem);
    void outputToLogFile(const cgem::LogItem* pLogItem);

    void refreshStates();

    static wxBitmap StateImages(int index);
    static wxBitmap ToolBar(size_t index);
    
};

void logInfo(cgemGUIFrm* pWnd, const wxString& sMsg, bool bShowMsgBox = false);
void logWarn(cgemGUIFrm* pWnd, const wxString& sMsg, bool bShowMsgBox = false);
void logErrr(cgemGUIFrm* pWnd, const wxString& sMsg);

#endif // #ifndef cgemGUIFrm_h_included
