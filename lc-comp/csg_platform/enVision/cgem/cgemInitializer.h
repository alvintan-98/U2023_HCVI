#ifndef __CGEM_EVXA_GEM_INITIALIZER__H__
#define __CGEM_EVXA_GEM_INITIALIZER__H__

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemInitializer.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    LTX-Credence
//
//  Created:        Sep 14, 2012
//
//  Author:         Adapted by Andtanik Araratyan forom Armen Margaryan
//
//  Description:    cgem initialization and support data and objects
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/5/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//  Date:           Sep 14, 2012
//  Author:         Andranik Araratyan
//  Comment:        Adapted to cgemEvxa project by taking out wxWidgets dependency
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "libcgemIF.h"
#include "TSEMResults.h"
#include "TSEMDLPlans.h"
#include "TSEMProcessState.h"
#include "CgemCfg.h"
#include "secsapi.h"
#include "LogCollector.h"
#include "EquipCtrl.h"

// Removed cgemASSERT from here, it is in cgemCmdProcessor.h
// which is included by cgemInitializer.cpp, so not needed.
// #ifndef cgemASSERT


namespace cgemEvxaAPI
{
    const char*   cgemGetVersionStr();
    const char*   cgemGetName();
    const char*   cgemGetDesc();
    int           cgemInitEquipLib(const cgemCB* pCB, const char* pszRTPath);
    int           cgemDoneEquipLib();
    bool          cgemCanClose();
    bool          cgemShowEqConsole(bool bShow);
    int           cgemHostRC(const char* pszRCMD, const void* pMsgIN, void* pMsgOUT, unsigned char& HACK);
    int           cgemHostERC(const char* pszRCMD, const void* pMsgIN, void* pMsgOUT, unsigned char& HACK);
    bool          cgemPPValidate(const char* pszPPID, const unsigned char* pBody, unsigned int uiSize);
    const char*   cgemGetProcessStateDesc(int iProcessState);
    const char*   cgemGetProcessStateEvent(int iProcessState);
    bool          cgemGoRemote();
    bool          cgemGoLocal();
    void          cgemUpdatePPIDList();
    unsigned char cgemHostSetECBefore(const char* pszVarName, const void* pValue);
    void          cgemHostSetECAfter(const char* pszVarName, const void* pValue);
    bool          cgemGetARAMSCode(const char* pszRequestedCode, char* pszEqCode);
    void          cgemOnControlStateChange(int previousState, int currentState);
    void          cgemOnLinkStateChange(int previousState, int currentState);
    void          cgemOnSpoolStateChange(int previousState, int currentState);
    void          cgemOnProcessStateChange(int curState, const char* stateStr);
    bool          cgemDisplayTerminalMessage(const char* pszTermMessage);

}



class cgemEvxaEvent
{
public:
    enum evtID
    {
        EVT_NONE = -1,
        EVT_LOG_INFO = 0,
        EVT_LOG_WARNING,
        EVT_LOG_ERROR,
        EVT_TERM_TEXT,

        EVTS_COMMAND_BEGIN = 10,
        EVT_SIM_ALARM_SET = EVTS_COMMAND_BEGIN,
        EVT_SIM_ALARM_CLEAR,
        EVT_RESTART_TESTER,
        EVT_SHUTDOWN
    };

    cgemEvxaEvent(evtID id, const char* szText);
    virtual ~cgemEvxaEvent() {  free(m_szText); }

    void SetNext(cgemEvxaEvent* pEvttNext) {  m_pNext = pEvttNext; }
    void ClearNext(void) {  m_pNext = NULL; }
    cgemEvxaEvent* GetNext() const {  return m_pNext;  }

    unsigned int GetID()   const {  return m_ID;     }
    const char*  GetText() const {  return m_szText; }

    void SetInt(int ndx, int param) {  if(ndx == 0) m_intParam1 = param; else  m_intParam2 = param; }
    int  GetInt(int ndx) const { if(ndx == 0)  return m_intParam1;  else  return m_intParam2; }

protected:
    cgemEvxaEvent*  m_pNext;
    unsigned int    m_ID;
    int             m_intParam1;
    int             m_intParam2;
    char*           m_szText;
    void*           m_ptrVal1;
    void*           m_ptrVal2;
};

class cgemEvxaEventCollector
{
public:
    cgemEvxaEventCollector();
    virtual ~cgemEvxaEventCollector() noexcept(false);

    static cgemEvxaEventCollector* GetInstancePtr() {   return ms_pThis;  }

    cgemEvxaEvent* Pop();
    void Push(cgemEvxaEvent* pEvent);
    void Push(cgemEvxaEvent::evtID id, const char* szText = NULL) {  Push(new cgemEvxaEvent(id, szText)); }

protected:
    cgemEvxaEvent*   m_pEvtStack;
    amcl::mt::Mutex  m_mutex;
    static cgemEvxaEventCollector* ms_pThis;
};

//extern const char* g_szCGEM_GUI_PATH;

//const char g_szAPPNAME[]        = "cgemGUI";
//const char g_szAPPVER[]         = "1.0.0.0";

struct LogInfo
{
    bool          m_bFLEnable;
    bool          m_bSLEnable;
    bool          m_bFLOverwrite;
    signed int          m_nFLMaxSize;
    signed int          m_nSLMaxLines;
    signed int          m_nSLRefreshInterval;
    std::string   m_sLogFilePath;
    std::string   m_sLogFileName;
    bool          m_bLogMsgSendRecv;
};


class cgemProvider
{
private:
    // Disable base type, if copy constructor is needed, then overload assignment operator.
    cgemProvider();
public:
    cgemProvider(const std::string& strConfigPath, const std::string& strLogPath, const std::string& strTesterName);
    virtual ~cgemProvider();

    void logErr(const char* pszMessage);
    void logInfo(const char* pszMessage, bool bShowMsgBox = false);
    void logWarn(const char* pszMessage, bool bShowMsgBox = false);

    inline cgem::EquipCtrl* getGEM()
    {
        return m_pDrv;
    }

    inline const std::string& getEquipPPTempl()
    {
        return m_sPPTempl;
    }

    // Unused at the moment
    const LogInfo& getLogInfo()
    {
        return m_logInfo;
    }

    // Unused at the moment
    void setLogInfo(const LogInfo& li);


//    static wxBitmap Icon( size_t index );

    void onTimerLog();

    int CheckEvents();
    bool ProcessEvent(cgemEvxaEvent* pEvent);
protected:

/*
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
*/
    std::string m_sEquipCfgFile;
    std::string m_sEquipCfgDir;
    std::string m_sEquipPPTemplFile;
    std::string m_sPPTempl;
//    wxString m_sAdminPassword;
    
    LogInfo m_logInfo;
    cgem::LogCollector m_log;

    cgem::EquipCtrl* m_pDrv;
    bool m_bLogInfoChanged;
    bool m_bPauseLog;

    std::string m_sRTPath;

    cgemEvxaEventCollector  m_EvtCollector;

private:
/*
    DECLARE_CLASS(cgemGUIFrm)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxToolBar* createToolBar(wxWindow* parent);
    
    void initLogWnd();
*/
    bool getRTPath(std::string& sRTPath, bool& usingEnv);
    bool initLogFile(const std::string& sCfgDir, bool extendPath);
    bool readConfig(const std::string& sRTPath);
    bool writeConfigLog(const std::string& sRTPath);
   
    bool loadPPTempl(const std::string& sEquipPPTemplFile);

    void outputToLogWnd(const cgem::LogItem* pLogItem);
    void outputToLogFile(const cgem::LogItem* pLogItem);

//    void refreshStates();

//    static wxBitmap StateImages(int index);
//    static wxBitmap ToolBar(size_t index);

};

void logInfo(const std::string& sMsg, bool bCallAttention); // = false);
void logWarn(const std::string& sMsg, bool bCallAttention); // = false);
void logErrr(const std::string& sMsg);


#endif // __CGEM_EVXA_GEM_INITIALIZER__H__

