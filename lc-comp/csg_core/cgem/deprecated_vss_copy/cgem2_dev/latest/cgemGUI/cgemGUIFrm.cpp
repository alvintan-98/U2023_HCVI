//-----------------------------------------------------------------------------
//
//  Workfile:       cgemGUIFrm.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemGUI application main dialog window.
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

#include "wxprec.h"

#include <wx/image.h>
#include <wx/statline.h>
#include <wx/spinbutt.h>
#include <wx/spinctrl.h>
#include <wx/splitter.h>
#include <wx/listctrl.h>
#include <wx/treectrl.h>
#include <wx/notebook.h>
#include <wx/grid.h>
#include <wx/toolbar.h>
#include <wx/config.h>
#include <wx/confbase.h>
#include <wx/fileconf.h>
#include <wx/dynlib.h>
#include <wx/dir.h>
#include <wx/textdlg.h>

#include <vector>
#include <fstream>
#include <sstream>

#include "cgemGUIApp.h"
#include "cgemGUIFrm.h"
#include "cgemGUIid.h"
#include "DateTimeDlg.h"
#include "PPDlg.h"
#include "DSDlg.h"
#include "DBDlg.h"
#include "TextDlg.h"
#include "SheetARAMSDlg.h"
#include "SheetOpt.h"
#include "ARAMSStateDlg.h"
#include "AboutDlg.h"

// ----------------------------------------------------------------------------
// resources
// ----------------------------------------------------------------------------
// the application icon
#if defined(__WXGTK__) || defined(__WXMOTIF__)
    #include "res/cgemGUI.xpm"
#endif

using namespace cgem;
using namespace amcl::mt;

namespace
{

const char g_szFROM[]                       = "GGUI";
const char g_szLogDir[]                     = "equipLog";
const char g_szLogFileName[]                = "cgem.log";
const char szCFG_EquipLib_CfgFile[]         = "EquipLib_CfgFile";
const char szCFG_EquipLib_PPTempl[]         = "EquipLib_PPTempl";
const char szCFG_EquipLib_Name[]            = "EquipLib_Name";
const char szCFG_AdminPassword[]            = "AdminPassword";
const char szCFG_FileLog_Enable[]           = "FileLog_Enable";
const char szCFG_FileLog_MaxFileSize[]      = "FileLog_MaxFileSize";
const char szCFG_FileLog_Overwrite[]        = "FileLog_Overwrite";
const char szCFG_ScreenLog_Enable[]         = "ScreenLog_Enable";
const char szCFG_ScreenLog_RefreshInterval[]= "ScreenLog_RefreshInterval";
const char szCFG_ScreenLog_MaxLinesCount[]  = "ScreenLog_MaxLinesCount";

const char szCFG_LogDetails_LogMsgSendRecv[]= "LogDetails_LogMsgSendRecv";

const bool DEFAULT_SCREEN_LOG_ENA           = true;     
const int  DEFAULT_SCREEN_LOG_REFRESH       = 10;     
const bool DEFAULT_FILE_LOG_ENA             = false;
const int  DEFAULT_LOG_FILE_SIZE            = 256;
const int  DEFAULT_LOG_FILE_OWER            = false;
const int  DEFAULT_LOG_SCREEN_SIZE          = 2048;
const bool DEFAULT_LOG_MSG_SEND_RECV        = false;

const char g_szTEMINAL_TEXT[]               = "Terminal text message"
                                              " acknowledge status";
};

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------
// IDs for the controls and the menu commands
enum
{
    // menu items
    mnuFILE_ADMIN_MODE = 100,
    mnuFILE_SHOW_EQUIP_LIB_WND,
    mnuFILE_EXIT,
    
    mnuTOOLS_DATE_TIME = 200,
    mnuTOOLS_PP_EDIT,
    mnuTOOLS_DS_SEND,
    mnuTOOLS_DB_VIEW,
    mnuTOOLS_TEXT_MSG,
    mnuTOOLS_ARAMS,
    mnuTOOLS_OPTIONS,

    mnuHELP_ABOUT = 300,
};

void logInfo(cgemGUIFrm* pWnd, const wxString& sMsg, 
             bool bShowMsgBox)
{
    wxCommandEvent event(wxEVT_LOG_INFO);
    event.SetString(sMsg);
    event.SetInt(bShowMsgBox);
    pWnd->GetEventHandler()->AddPendingEvent(event);
}

void logWarn(cgemGUIFrm* pWnd, const wxString& sMsg, 
             bool bShowMsgBox)
{
    wxCommandEvent event(wxEVT_LOG_WARN);
    event.SetString(sMsg);
    event.SetInt(bShowMsgBox);
    pWnd->GetEventHandler()->AddPendingEvent(event);
}

void logErrr(cgemGUIFrm* pWnd, const wxString& sMsg)
{
    wxCommandEvent event(wxEVT_LOG_ERRR);
    event.SetString(sMsg);
    pWnd->GetEventHandler()->AddPendingEvent(event);
}

static void logParamCFG(const char* pszParamName)
{
    wxString sMsg = wxString::Format("'%s' parameter is not defined in"
        " the configuration file!", pszParamName);

    wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR);
}

static void logParamCFG(const char* pszParamName, int iDefValue)
{
    wxString sMsg = wxString::Format("'%s' parameter is not defined in"
        " the configuration file, defaulting to %d.", pszParamName, iDefValue);

    wxMessageBox(sMsg, g_szAPPNAME, wxICON_EXCLAMATION);
}

DEFINE_EVENT_TYPE(wxEVT_TERM_TEXT)
DEFINE_EVENT_TYPE(wxEVT_LOG_INFO)
DEFINE_EVENT_TYPE(wxEVT_LOG_WARN)
DEFINE_EVENT_TYPE(wxEVT_LOG_ERRR)

// ----------------------------------------------------------------------------
// event tables and other macros for wxWindows
// ----------------------------------------------------------------------------
// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
IMPLEMENT_CLASS(cgemGUIFrm, wxFrame)
BEGIN_EVENT_TABLE(cgemGUIFrm, wxFrame)
   
    EVT_CLOSE(cgemGUIFrm::onCloseWindow)

    EVT_MENU(mnuFILE_ADMIN_MODE, cgemGUIFrm::onAdminMode)
    EVT_MENU(mnuFILE_SHOW_EQUIP_LIB_WND, cgemGUIFrm::onShowEquipLibWnd)
    EVT_MENU(mnuFILE_EXIT, cgemGUIFrm::onExit)

    EVT_MENU(mnuTOOLS_DATE_TIME, cgemGUIFrm::onDateTime)
    EVT_MENU(mnuTOOLS_PP_EDIT, cgemGUIFrm::onPPEdit)
    EVT_MENU(mnuTOOLS_DS_SEND, cgemGUIFrm::onDSSend)
    EVT_MENU(mnuTOOLS_DB_VIEW, cgemGUIFrm::onDBView)
    EVT_MENU(mnuTOOLS_TEXT_MSG, cgemGUIFrm::onTextMsgHost)
    EVT_MENU(mnuTOOLS_ARAMS, cgemGUIFrm::onARAMS)
    EVT_MENU(mnuTOOLS_OPTIONS, cgemGUIFrm::onOptions)
    EVT_MENU(mnuHELP_ABOUT, cgemGUIFrm::onAbout)

    EVT_BUTTON(ID_BUTTON_LINK, cgemGUIFrm::onButtonLinkState)
    EVT_BUTTON(ID_BUTTON_CONTROL, cgemGUIFrm::onButtonControlState)
    EVT_BUTTON(ID_BUTTON_CONTROL_OFFON, cgemGUIFrm::onButtonControlOffOnState)

    EVT_BUTTON(ID_BUTTON_CHANGE_ARAMS_STATE, cgemGUIFrm::onButtonARAMSState)
    EVT_BUTTON(ID_BUTTON_TEXTCLEAR, cgemGUIFrm::onButtonTextClear)
    EVT_BUTTON(ID_BUTTON_TEXTACK, cgemGUIFrm::onButtonTextAck)

    EVT_BUTTON(ID_BUTTON_PAUSE_LOG, cgemGUIFrm::onButtonPauseLog)
    EVT_BUTTON(ID_BUTTON_CLEAR_LOG, cgemGUIFrm::onButtonClearLog)

    EVT_TIMER(TIMER_LOG, cgemGUIFrm::onTimerLog)
    EVT_TIMER(TIMER_STATES, cgemGUIFrm::onTimerStates)

    EVT_COMMAND  (-1, wxEVT_TERM_TEXT, cgemGUIFrm::onTermText)
    EVT_COMMAND  (-1, wxEVT_LOG_INFO, cgemGUIFrm::onLogInfo)
    EVT_COMMAND  (-1, wxEVT_LOG_WARN, cgemGUIFrm::onLogWarn)
    EVT_COMMAND  (-1, wxEVT_LOG_ERRR, cgemGUIFrm::onLogErrr)

END_EVENT_TABLE()

// ----------------------------------------------------------------------------
// main frame
// ----------------------------------------------------------------------------
cgemGUIFrm::cgemGUIFrm(const wxString& title, const wxPoint& pos, 
                           const wxSize& size, long style)
    : wxFrame((wxFrame*)NULL, -1, title, pos, size, style)
    , m_pTimerLog(NULL)
    , m_pTimerStates(NULL)
    , m_pDrv(NULL)
	, m_bLogInfoChanged(false)
    , m_bPauseLog(false)
{
    m_logInfo.m_bFLEnable = DEFAULT_FILE_LOG_ENA;
    m_logInfo.m_nFLMaxSize = DEFAULT_LOG_FILE_SIZE;
    m_logInfo.m_bFLOverwrite = DEFAULT_LOG_FILE_OWER;
    m_logInfo.m_bSLEnable = DEFAULT_SCREEN_LOG_ENA;
    m_logInfo.m_nSLRefreshInterval = DEFAULT_SCREEN_LOG_REFRESH;
    m_logInfo.m_nSLMaxLines = DEFAULT_LOG_SCREEN_SIZE;
    m_logInfo.m_bLogMsgSendRecv = DEFAULT_LOG_MSG_SEND_RECV;

    // set the frame icon
    SetIcon(wxICON(cgemGUI));

   // create menu bars
    wxMenu* fileMenu    = new wxMenu("", wxMENU_TEAROFF);
    wxMenu* toolsMenu   = new wxMenu("", wxMENU_TEAROFF);
    wxMenu* helpMenu    = new wxMenu("", wxMENU_TEAROFF);

    //Constructing file menu
    fileMenu->Append(mnuFILE_ADMIN_MODE, 
        _("Switch to &Admin mode\tCtrl+A"), 
        _("Switch to admin mode"));

    fileMenu->Append(mnuFILE_SHOW_EQUIP_LIB_WND, 
        _("Show E&quipment Console\tCtrl+Q"), 
        _("Show Equipment Console"));
    
    fileMenu->AppendSeparator();

    fileMenu->Append(mnuFILE_EXIT, 
        _("E&xit"), _("Quit this program"));
    
    //Constructing tools menu
    toolsMenu->Append(mnuTOOLS_DATE_TIME, 
        _("&Date/Time\tCtrl+D"), _(""));

    toolsMenu->Append(mnuTOOLS_PP_EDIT, 
        _("&Process Programs\tCtrl+P"), _(""));

    toolsMenu->Append(mnuTOOLS_DS_SEND, 
        _("Data S&et transfer\tCtrl+E"), _(""));

    toolsMenu->Append(mnuTOOLS_DB_VIEW, 
        _("Data Collect&ion viewer\tCtrl+I"), _(""));

    toolsMenu->Append(mnuTOOLS_TEXT_MSG, 
        _("&Text Msg. to Host\tCtrl+T"), _(""));

    toolsMenu->Append(mnuTOOLS_ARAMS, 
        _("A&RAMS\tCtrl+R"), _(""));
    
    toolsMenu->AppendSeparator();
    
    toolsMenu->Append(mnuTOOLS_OPTIONS, 
        _("&Options\tCtrl+O"), _("Program options"));

    //Constructing help menu
    helpMenu->Append(mnuHELP_ABOUT, 
        _("&About..."), _("Show about dialog"));

    // now append the newly created menu to the menu bar...
    wxMenuBar* menuBar = new wxMenuBar();
    menuBar->Append(fileMenu, _("&File"));
    menuBar->Append(toolsMenu, _("&Tools"));
    menuBar->Append(helpMenu, _("&Help"));

    // ... and attach this menu bar to the frame
    SetMenuBar(menuBar);

    //delete the toolbar, it will be created inside the panel, 
    //but not in the frame
    wxToolBarBase* toolBar = GetToolBar();
    delete toolBar;
    SetToolBar(NULL);
    
    //create the panel and initialize it's content
    m_pPanel = new wxPanel(this);
    m_pSizerMain = InitView(m_pPanel);
    
    m_toolbar = createToolBar(m_pPanel);
    m_toolBarSizer->Add(m_toolbar, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 0);

    //init log window
    initLogWnd();
    
    if(!getRTPath(m_sRTPath))
    {
        setMode(MODE_VIEWER);
        return;
    }
    
    if(!readConfig(m_sRTPath))
    {
        setMode(MODE_VIEWER);
        return;
    }

    if(!initLogFile(m_sEquipCfgDir))
    {
        setMode(MODE_VIEWER);
        return;
    }

    if(!loadPPTempl(m_sEquipPPTemplFile))
    {
        setMode(MODE_VIEWER);
        return;
    }

    //WARNING: do not move the block below, timers should 
    //be initialized after readConfig() and before equipInit

    //BLOCK Begin

    //Timers initialization:
    //Log timer: used to periodically examine the log and output its content
    //to the log window
    m_pTimerLog = new wxTimer(this, TIMER_LOG);
    m_pTimerLog->Start(m_logInfo.m_nSLRefreshInterval);
   
    //Log timer: used to periodically examine equipment states and 
    //output their descriptions to appropriate windows
    m_pTimerStates = new wxTimer(this, TIMER_STATES);
    m_pTimerStates->Start(10);
    
    logInfo(">>>>Begin cgemGUI session<<<<");

    //BLOCK End
 
    try
    {
        m_pDrv = EquipCtrl::getInstance(m_sEquipLib.c_str(), 
            m_sEquipCfgFile.c_str(), m_sEquipCfgDir.c_str(), 
            &m_log, this);

        if(m_logInfo.m_bLogMsgSendRecv)
        {
            m_pDrv->setLogVerbosity(cgLV_01);
        }
        else
        {
            m_pDrv->setLogVerbosity(cgLV_00);
        }

        wxString sEquipLib;
        sEquipLib.Printf("%s [%s - %s]", g_szAPPNAME, m_pDrv->getDesc(),
            m_pDrv->getHSMSDesc());
        SetTitle(sEquipLib);
        
        //switch to operator mode
        setMode(MODE_OPER);
    }
    catch (CGEMErr& GErr) 
    {
        logErrr(GErr.what());
        setMode(MODE_VIEWER);
    }
    catch (std::bad_alloc)
    {
        logErrr("Memory allocation error");
        setMode(MODE_VIEWER);
    }
    catch (...)
    {
        logErrr("Unknown error while creating equipment controller");
        setMode(MODE_VIEWER);
    }
}

cgemGUIFrm::~cgemGUIFrm()
{
}

void cgemGUIFrm::setLogInfo(const LogInfo& li)
{
    m_logInfo = li;

    if(m_logInfo.m_bLogMsgSendRecv)
    {
        m_pDrv->setLogVerbosity(cgLV_01);
    }
    else
    {
        m_pDrv->setLogVerbosity(cgLV_00);
    }

    m_bLogInfoChanged = true;
}

void cgemGUIFrm::onTimerLog(wxTimerEvent& event)
{
    if(m_bPauseLog)
    {
        return;
    }

    std::list<LogItem*> lstLog;
    m_log.get(lstLog);

    if(!lstLog.empty())
    {
        std::list<LogItem*>::iterator iter;
        for(iter = lstLog.begin(); iter != lstLog.end(); ++iter)
        {
            LogItem* pLogItem = (*iter);

            if(m_logInfo.m_bSLEnable)
            {
                outputToLogWnd(pLogItem);
            }

            if(m_logInfo.m_bFLEnable)
            {
                outputToLogFile(pLogItem);
            }
        }

        if(m_logInfo.m_bSLEnable)
        {
            long lCount = (long)m_lstLog->GetItemCount() - 1;
            if(lCount)
            {
                m_lstLog->EnsureVisible(lCount);
            }
        }
        m_log.free(lstLog);
    }
}

void cgemGUIFrm::onTimerStates(wxTimerEvent& event)
{
    refreshStates();
}

void cgemGUIFrm::refreshStates()
{
    if(!m_pDrv)
    {
        return;
    }

    //refresh link state if needed/changed
    static eCGLinkState prevLinkState = cgLinkUndef;
    eCGLinkState linkState = m_pDrv->getLinkState();
    if(prevLinkState == cgLinkUndef || 
        linkState != prevLinkState)
    {
        m_statCommState->SetLabel(CGStatesDesc::getLinkStateDesc(linkState));
        
        if (linkState == cgLinkDisabled)
        {
            m_btnLink->SetLabel(_("&Enable Link"));
            m_imCommState->SetBitmap(StateImages(ID_BITMAP_RED_LIGHT));
        }
        else if (linkState == cgLinkEnabledNotComm)
        {
            m_btnLink->SetLabel(_("&Disable Link"));
            m_imCommState->SetBitmap(StateImages(ID_BITMAP_YELLOW_LIGHT));
        }
        else
        {
            m_btnLink->SetLabel(_("&Disable Link"));
            m_imCommState->SetBitmap(StateImages(ID_BITMAP_GREEN_LIGHT));
        }

        prevLinkState = linkState;
    }

    //refresh control state if needed/changed
    static eCGControlState prevControlState = cgCntlPowerOn;
    eCGControlState controlState = m_pDrv->getControlState();
    if(prevControlState == cgCntlPowerOn || 
        controlState != prevControlState)
    {
        m_statControlState->SetLabel(
            CGStatesDesc::getControlStateDesc(controlState));

        if(controlState == cgEquipOffline)
        {
            m_btnControl->Enable(false);
            m_btnControlOffOn->SetLabel(_("Go O&nline"));
        }
        else if(controlState == cgAttemptOnline)
        {
            // No Action this is a substate of Off-Line 
            // CGEM will make another transition after the request
            // to go online is either accepted or rejected.
        }
        else if(controlState == cgHostOffline)
        {
            m_btnControl->Enable(false);
            m_btnControlOffOn->SetLabel(_("Go &Offline"));
        }
        else if(controlState == cgOnlineLocal)  
        {
            m_btnControl->Enable(true);
            m_btnControl->SetLabel(_("Go &Remote"));
            m_btnControlOffOn->SetLabel(_("Go &Offline"));
        }
        else if(controlState == cgOnlineRemote)  
        {
            m_btnControl->Enable(true);
            m_btnControl->SetLabel(_("Go &Local"));
            m_btnControlOffOn->SetLabel(_("Go &Offline"));
        }
        else
        {
            //do nothing
        }
        prevControlState = controlState;
    }

    //refresh spool state if needed/changed
    static eCGSpoolState prevSpoolState  = cgSpoolUndef;
    eCGSpoolState SpoolState  = m_pDrv->getSpoolState();

    if(prevSpoolState == cgSpoolUndef || 
        SpoolState != prevSpoolState)
    {
        m_statSpoolState->SetLabel(
            CGStatesDesc::getSpoolStateDesc(SpoolState));
        if (SpoolState == cgSpoolInactive)
        {
            m_imSpoolState->SetBitmap(StateImages(ID_BITMAP_GREEN_LIGHT));
        }
        else
        {
            m_imSpoolState->SetBitmap(StateImages(ID_BITMAP_RED_LIGHT));
        }

        prevSpoolState = SpoolState;
    }

    //refresh Process state if needed/changed
    static int iPrevProcessState  = -1;
    int iProcessState  = m_pDrv->getCurProcessState();

    if(iPrevProcessState == -1 || 
        iProcessState != iPrevProcessState)
    {
        m_statProcessState->SetLabel(m_pDrv->getProcessStateDesc(iProcessState));
        iPrevProcessState = iProcessState;
    }
    
    //refresh ARAMS state if needed/changed
    static wxString sPrevARState = "N/A";

    const char* pszARCurState = m_pDrv->getARAMS()->getCurSubstateCode();
    wxString sCurARState(pszARCurState);
    sCurARState += ":";
    sCurARState += m_pDrv->getARAMS()->getCurSubstateText();

    if(sCurARState != sPrevARState)
    {

        m_statAramsState->SetLabel(sCurARState);
        eARAMSState as = ARAMSCtrl::getARAMSBasicState(pszARCurState);

        if(as == PRODUCTIVE)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_GREEN_LIGHT));
        }
        else if(as == STANDBY)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_YELLOW_LIGHT));
        }
        else if(as == ENGINEERING)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_BLUE_LIGHT));
        }
        else if(as == SCHEDULED_DOWNTIME)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_LRED_LIGHT));                
        }
        else if(as == UNSCHEDULED_DOWNTIME)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_RED_LIGHT));                
        }
        else if(as == NON_SCHEDULED_TIME)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_GREY_LIGHT));                
        }
        else
        {
            //other states processing goes here
        }

        sPrevARState = sCurARState;
    }
}

void cgemGUIFrm::onTermText(wxCommandEvent& event)
{
    wxString sTermText = m_pDrv->getTerminalTextMessage();
    //note, that we always set the value of m_txtTextFromHost text control
    //because the empty string has special meaning, it is intended to
    //clear the terminal.
    m_txtTextFromHost->SetValue(sTermText);

    if(sTermText.IsEmpty())
    {
        m_btnTextAck->Enable(false);
        m_btnTextClear->Enable(false);
    }
    else
    {
        m_btnTextAck->Enable(true);
        m_btnTextClear->Enable(true);
    }
}

void cgemGUIFrm::onLogInfo(wxCommandEvent& event)
{
    bool bShowMsgBox = (event.GetInt() != 0);
    wxString sMsg = event.GetString();

    logInfo(sMsg.c_str(), bShowMsgBox);
    
}

void cgemGUIFrm::onLogWarn(wxCommandEvent& event)
{
    bool bShowMsgBox = (event.GetInt() != 0);
    wxString sMsg = event.GetString();

    logWarn(sMsg.c_str(), bShowMsgBox);
}

void cgemGUIFrm::onLogErrr(wxCommandEvent& event)
{
    wxString sMsg = event.GetString();
    logErrr(sMsg.c_str());
}

void cgemGUIFrm::onCloseWindow(wxCloseEvent& event)
{
    if(m_pDrv)
    {
        if(!m_pDrv->canCloseEquipLib())
        {
            wxMessageBox("Can not exit the application,"
                " equipment-dependent library refuses to exit!", g_szAPPNAME,  
                wxICON_ERROR, this);
            return;
        }
    }
    
    wxString sMsg = "Are you sure you want to exit the application?";
    int iRet = wxMessageBox(sMsg, g_szAPPNAME,  
        wxYES_NO | wxICON_QUESTION | wxNO_DEFAULT, this);

    if (iRet == wxYES)
    {
		if(m_bLogInfoChanged)
		{
			if(!writeConfigLog(m_sRTPath))
			{
				wxMessageBox("Unable to store the program configuration.\n"
					"The cgemGUI.ini file write error, probably read-only!\n",
					g_szAPPNAME, wxICON_ERROR);
			}
		}

        EquipCtrl::doneInstance(m_pDrv);
        m_pDrv = NULL;

        if(m_pTimerLog)
        {
            logInfo(">>>>End cgemGUI session<<<<");

            wxTimerEvent event;
            onTimerLog(event);

            m_pTimerLog->Stop();
            delete m_pTimerLog;
        }

        if(m_pTimerStates)
        {
            m_pTimerStates->Stop();
            delete m_pTimerStates;
        }

        this->Destroy();
    }
}

void cgemGUIFrm::onAdminMode(wxCommandEvent& event)
{
    static bool bAdminMode = false;
    bAdminMode = !bAdminMode;

    if(bAdminMode)
    {
        if(!m_sAdminPassword.IsEmpty())
        {
            wxPasswordEntryDialog dlg(this, "Admin's password");
            if(dlg.ShowModal() == wxID_OK)
            {
                if(dlg.GetValue() == m_sAdminPassword)
                {
                    setMode(bAdminMode ? MODE_ADMIN : MODE_OPER);
                }
                else
                {
                    wxMessageBox("Wrong password!", g_szAPPNAME, wxICON_ERROR);
                    bAdminMode = !bAdminMode;
                }
            }
            else
            {
                bAdminMode = !bAdminMode;
            }
        }
        else
        {
            setMode(bAdminMode ? MODE_ADMIN : MODE_OPER);
        }
    }
    else
    {
        setMode(bAdminMode ? MODE_ADMIN : MODE_OPER);
    }
}

void cgemGUIFrm::onShowEquipLibWnd(wxCommandEvent& event)
{
    static bool bShow = false;
    bShow = !bShow;
    m_pDrv->showEqConsole(bShow);

    wxMenuBar* menuBar = GetMenuBar();
    wxMenu* fileMenu = menuBar->GetMenu(0);

    fileMenu->SetLabel(mnuFILE_SHOW_EQUIP_LIB_WND, 
        bShow ? _("Hide E&quipment Console\tCtrl+Q") : 
    _("Show E&quipment Console\tCtrl+Q"));
}

void cgemGUIFrm::onOptions(wxCommandEvent& event)
{
    SheetOpt dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onExit(wxCommandEvent& event)
{
    Close(TRUE);
}

void cgemGUIFrm::onDateTime(wxCommandEvent& event)
{
    DateTimeDlg dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onPPEdit(wxCommandEvent& event)
{
    PPDlg dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onDSSend(wxCommandEvent& event)
{
    DSDlg dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onDBView(wxCommandEvent& event)
{
    DBDlg dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onTextMsgHost(wxCommandEvent& event)
{
    TextDlg dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onARAMS(wxCommandEvent& event)
{
    SheetARAMSDlg dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onAbout(wxCommandEvent& event)
{
    // called when help - about is picked from the menu or toolbar
    AboutDlg dlg(this);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemGUIFrm::onButtonLinkState(wxCommandEvent& event)
{
    eCGLinkState linkState = m_pDrv->getLinkState();
    eCGStateErr ret;
    wxString sButtonCaption;

    if (linkState == cgLinkEnabledComm ||
        linkState == cgLinkEnabledNotComm)
    {
        ret = m_pDrv->disableLink();
        sButtonCaption = _T("&Enable Link");
    }
    else
    {
        ret = m_pDrv->enableLink();
        sButtonCaption = _T("&Disable Link");
    }

    if (ret == cgSE_OK)
    {
        m_btnLink->SetLabel(sButtonCaption);
    }
    else
    {
        wxString sMsg = wxString::Format("State change error: %s!",
            CGStatesDesc::getStateErrDesc(ret));
        logErrr(sMsg);
    }	
}

void cgemGUIFrm::onButtonControlState(wxCommandEvent& event)
{
    eCGControlState controlState = m_pDrv->getControlState();
    eCGStateErr ret;

    if (controlState == cgOnlineLocal)
    {
        ret = m_pDrv->goRemote();
    }
    else
    {
        ret = m_pDrv->goLocal();
    }

    if (ret != cgSE_OK)
    {
        wxString sMsg = wxString::Format("State change error: %s!",
            CGStatesDesc::getStateErrDesc(ret));
        logErrr(sMsg);
    }
}

void cgemGUIFrm::onButtonControlOffOnState(wxCommandEvent& event)
{
    eCGControlState controlState = m_pDrv->getControlState();
    eCGStateErr ret;

    if (controlState == cgOnlineLocal  || 
        controlState == cgOnlineRemote || 
        controlState == cgHostOffline)
    {
        ret = m_pDrv->goOffline();
    }
    else
    {
        ret = m_pDrv->goOnline();
    }

    if (ret != cgSE_OK)
    {
        wxString sMsg = wxString::Format("State change error: %s!",
            CGStatesDesc::getStateErrDesc(ret));
        logErrr(sMsg);
    }
}

void cgemGUIFrm::onButtonARAMSState(wxCommandEvent& event)
{
    ARAMSStateDlg dlg(this);
    dlg.Centre();
    if(dlg.ShowModal() == wxID_OK)
    {
        try
        {
            char szEqCode[CODE_F + 1] = {0};
            if(m_pDrv->getARAMSCode(dlg.m_sSelectedARAMSCode.c_str(), 
                szEqCode))
            {
                DowntimeData dt;
                dt.m_sDowntimeData = dlg.m_sSelectedComment;

                if(!m_pDrv->getARAMS()->switchTo(szEqCode, 
                    false, dlg.m_uiSelectedSymptomID, 
                    dlg.m_sSelectedSymptomText.c_str(), &dt, true))
                {
                    wxMessageBox("The request to change ARAMS state is denied." 
                        "Equipment refuses to change state!", 
                        g_szAPPNAME, wxICON_ERROR);
                }
            }
            else
            {
                wxMessageBox("The request to change ARAMS state is denied."
                    "Production criteria is not satisfied!", 
                    g_szAPPNAME, wxICON_ERROR);            
            }
        }
        catch (CGEMErr& gErr) 
        {
            wxString sMsg = 
                wxString::Format("Error in getARAMSCode() function: %s",
                gErr.what());
            logErrr(sMsg);
        }
    }
}

void cgemGUIFrm::onButtonTextAck(wxCommandEvent& event)
{
    if(m_pDrv->isTerminalTextReceived())
    {
        try 
        {
            eSMStat ret = m_pDrv->sendTerminalTextMsgAck();

            wxString sMsg;
            sMsg.Printf("%s: %s", g_szTEMINAL_TEXT, 
                CGStatesDesc::getSMStatDesc(ret));
            
            if (ret == SM_OK)
            {
                logInfo(sMsg.c_str());
                m_btnTextAck->Enable(false);
            }
            else if(ret == SM_SPOOLED)
            {
                logInfo(sMsg.c_str(), true);
                m_btnTextAck->Enable(false);
            }
            else
            {
                logErrr(sMsg.c_str());
            }
        }
        catch(CGEMErr& E)
        {
            logErrr(E.what());
        }
    }   
}

void cgemGUIFrm::onButtonTextClear(wxCommandEvent& event)
{
    if(m_pDrv->isTerminalTextReceived())
    {
        wxString sMsg = "Are you sure you want to clear the text message,\n"
            "received from the Host without acknowledge?";

        int iRet = wxMessageBox(sMsg, g_szAPPNAME,  
            wxYES_NO | wxICON_QUESTION | wxNO_DEFAULT, this);

        if (iRet == wxYES)
        {
            m_txtTextFromHost->Clear();

            m_btnTextAck->Enable(false);
            m_btnTextClear->Enable(false);
            m_pDrv->terminalTextRecognized();
        }
    }
    else
    {
        m_btnTextAck->Enable(false);
        m_txtTextFromHost->Clear();
        m_btnTextClear->Enable(false);
    }
}

void cgemGUIFrm::onButtonPauseLog(wxCommandEvent& event)
{
    if (!m_bPauseLog)
    {
        m_btnPauseLog->SetLabel("R&esume log");
        m_lblActivityLog->SetLabel("Activity log (PAUSED):");
        m_bPauseLog = true;
    }
    else
    {   
        m_btnPauseLog->SetLabel("&Pause log");
        m_lblActivityLog->SetLabel("Activity log:");
        m_bPauseLog = false;
    }

    //Force a resize of frame. 
    resize();
}

void cgemGUIFrm::onButtonClearLog(wxCommandEvent& event)
{
    if(m_lstLog->GetItemCount())
    {
        if (wxMessageBox("Are you sure you want to clear the log?", 
            g_szAPPNAME, wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
        {
            m_lstLog->DeleteAllItems();
        }
    }
    else
    {
        wxMessageBox("The log is empty, nothing to clear!");
    }
}

const char* cgemGUIFrm::getModeDesc(eMode mode)
{
    const char* pszRet = NULL;
    if(mode == MODE_ADMIN)
    {
        pszRet = "Adm. Mode";
    }
    else if(mode == MODE_OPER)
    {
        pszRet = "Op. Mode";
    }
    else if(mode == MODE_VIEWER)
    {
        pszRet = "Viewer Only";
    }
    else
    {
        pszRet = "Unknown Mode";
    }

    return pszRet;
}

void cgemGUIFrm::setMode(eMode mode)
{
    //delete all toolbar buttons
    size_t ID_TOOL_COUNT = m_toolbar->GetToolsCount();
    for (size_t i = 0; i < ID_TOOL_COUNT; ++i)
    {
        m_toolbar->DeleteToolByPos(0);
    }

    //add tool buttons
    if(mode == MODE_ADMIN)
    {
        m_toolbar->AddTool(mnuFILE_ADMIN_MODE, wxT("Op. Mode"), ToolBar(5), 
            wxNullBitmap, wxITEM_NORMAL, wxT("Switch to Operator Mode"));

        m_toolbar->AddTool(mnuTOOLS_DATE_TIME, wxT("Date/Time"), ToolBar(0), 
            wxNullBitmap, wxITEM_NORMAL, wxT("Get Date and Time from Host"));

        m_toolbar->AddTool(mnuTOOLS_PP_EDIT, wxT("Proc. Prg."), ToolBar(1), 
            wxNullBitmap, wxITEM_NORMAL, wxT("Process Programs Manager"));

        m_toolbar->AddTool(mnuTOOLS_DS_SEND, wxT("Data Set"), ToolBar(7), 
            wxNullBitmap, wxITEM_NORMAL, wxT("Data Set transfer"));

        m_toolbar->AddTool(mnuTOOLS_DB_VIEW, wxT("Data Coll."), ToolBar(2), 
            wxNullBitmap, wxITEM_NORMAL, wxT("GEM Data Collection viewer"));

        m_toolbar->AddTool(mnuTOOLS_TEXT_MSG, wxT("Text Msg."), ToolBar(3), 
            wxNullBitmap, wxITEM_NORMAL, wxT("Text Message to the Host"));

        m_toolbar->AddTool(mnuTOOLS_ARAMS, wxT("ARAMS"), 
            ToolBar(9), wxNullBitmap, wxITEM_NORMAL, 
            wxT("Reliability, Availability, Maintainability..."));

        m_toolbar->AddTool(mnuTOOLS_OPTIONS, wxT("Options"), ToolBar(4), 
            wxNullBitmap, wxITEM_NORMAL, wxT("Program Options"));

        m_toolbar->AddTool(mnuHELP_ABOUT, wxT("About"), ToolBar(10), 
            wxNullBitmap, wxITEM_NORMAL, wxT("About cgemGUI..."));
    }
    else
    {
        if(mode == MODE_OPER)
        {
            m_toolbar->AddTool(mnuFILE_ADMIN_MODE, wxT("Adm. Mode"), 
                ToolBar(6), wxNullBitmap, wxITEM_NORMAL, 
                wxT("Switch to Administrator mode"));
        }

        m_toolbar->AddTool(mnuHELP_ABOUT, wxT("About"), ToolBar(10), 
            wxNullBitmap, wxITEM_NORMAL, wxT("About cgemGUI..."));
    } 

    m_toolbar->Realize();

    wxMenuBar* menuBar = GetMenuBar();
    wxMenu* fileMenu = menuBar->GetMenu(0);
    wxMenu* toolsMenu = menuBar->GetMenu(1);

    fileMenu->SetLabel(mnuFILE_ADMIN_MODE, 
        mode == MODE_ADMIN ? _("Switch to &Operator mode\tCtrl+A") : 
                             _("Switch to &Administrator mode\tCtrl+A"));

    //disable/enable menu items
    //file menu items should be enabled in ADMIN and OPER mode
    bool bOn = (mode == MODE_ADMIN || mode == MODE_OPER);
    fileMenu->Enable(mnuFILE_ADMIN_MODE, bOn);
    fileMenu->Enable(mnuFILE_SHOW_EQUIP_LIB_WND, bOn);

                    
    //the following buttons will be disabled/enabled from other place
    //however in Viewer mode these buttons should be disabled
    if(mode == MODE_VIEWER)
    {
        m_btnLink->Enable(false);
        m_btnTextAck->Enable(false);
        m_btnTextClear->Enable(false);
        m_btnControl->Enable(false);
        m_btnControlOffOn->Enable(false);
    }
    
    m_btnAramsState->Enable(mode == MODE_ADMIN);
    m_btnPauseLog->Enable(mode == MODE_ADMIN);
    m_btnClearLog->Enable(mode == MODE_ADMIN);

    //tools menu items should be enabled in ADMIN mode
    bOn = (mode == MODE_ADMIN);
    toolsMenu->Enable(mnuTOOLS_DATE_TIME, bOn);
    toolsMenu->Enable(mnuTOOLS_PP_EDIT, bOn);
    toolsMenu->Enable(mnuTOOLS_DS_SEND, bOn);
    toolsMenu->Enable(mnuTOOLS_DB_VIEW, bOn);
    toolsMenu->Enable(mnuTOOLS_TEXT_MSG, bOn);
    toolsMenu->Enable(mnuTOOLS_ARAMS, bOn);
    toolsMenu->Enable(mnuTOOLS_OPTIONS, bOn);

    //Hide/show the log part
    m_logSizer->ShowItems((mode == MODE_ADMIN || 
                           mode == MODE_VIEWER) && m_logInfo.m_bSLEnable);
    m_pSizerMain->SetSizeHints(this);
    m_pSizerMain->Fit(this);

    //Force a resize of frame. 
    resize();

    //resize the log columns according to newly set size
    wxRect rect = m_lstLog->GetClientRect();
    int nColInterval = rect.GetWidth()/32;

    m_lstLog->SetColumnWidth(0, nColInterval * 8);
    m_lstLog->SetColumnWidth(1, nColInterval * 3);
    m_lstLog->SetColumnWidth(2, nColInterval * 3);
    m_lstLog->SetColumnWidth(3, nColInterval * 17);

    m_lstLog->Refresh();
}

void cgemGUIFrm::resize()
{
    wxSizeEvent event(wxSize(-1, -1), this->GetId());
    this->OnSize(event);
    this->Show(true);
}

wxToolBar* cgemGUIFrm::createToolBar(wxWindow* parent)
{
    wxToolBar* pToolBar = new wxToolBar(parent, -1, 
        wxDefaultPosition, wxDefaultSize, 
        wxTB_FLAT | wxTB_TEXT | wxTB_NODIVIDER);

    wxSize ToolSize;
    ToolSize.x = 32;
    ToolSize.y = 32;
    pToolBar->SetToolBitmapSize(ToolSize); 

    return pToolBar;
}


bool cgemGUIFrm::getRTPath(wxString& sRTPath)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet

    //read the szCGEM_GUI_PATH environment variable value
    wxString sCfgPath;
    if(!wxGetEnv(g_szCGEM_GUI_PATH, &sCfgPath))
    {
        wxString sMsg = wxString::Format("The '%s' environment variable"
            " does not exist!", g_szCGEM_GUI_PATH);

        wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR, this);
        return false;
    }

    //check if the path referenced by szCGEM_GUI_PATH exists
    if(!wxDir::Exists(sCfgPath))
    {
        wxString sMsg = wxString::Format("The path '%s' referenced by '%s'"
            " environment variable does not exist!", sCfgPath.c_str(),
            g_szCGEM_GUI_PATH);

        wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR, this);

        return false;
    }

    //append the trailing backslash if not present
    if((sCfgPath.Right(1) != "/") &&
        (sCfgPath.Right(1) != "\\"))
    {
        sCfgPath += "/";
    }

    sRTPath = sCfgPath;

    return true;
}

bool cgemGUIFrm::initLogFile(const wxString& sCfgDir)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet
    bool bRet = false;

    wxString sLogFilePath = wxString::Format("%s%s/", 
        sCfgDir.c_str(), g_szLogDir);
    wxString sLogFileName = wxString::Format("%s%s/%s", 
        sCfgDir.c_str(), g_szLogDir, g_szLogFileName);

    try
    {
        File file(sLogFileName.c_str(), "wb");

        m_logInfo.m_sLogFilePath = sLogFilePath;
        m_logInfo.m_sLogFileName = sLogFileName;

        bRet = true;
    }
    catch(...)
    {
        wxString sMsg = wxString::Format("Unable to open the '%s'"
            " file for writing.\n"
            "Make sure if this file is accessible for writing!", 
            sLogFileName.c_str());

        wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR, this);
    }

    return bRet;
}

bool cgemGUIFrm::loadPPTempl(const wxString& sEquipPPTemplFile)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet
    bool bRet = false;

    long lFileSize = File::getSize(sEquipPPTemplFile.c_str());
    if(lFileSize == 0)
    {
        wxString sMsg = wxString::Format("The '%s'"
            " equipment PP template file does not exist!", 
            sEquipPPTemplFile.c_str());

        wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR, this);
        
        return bRet;
    }

    char* pBuf = NULL;
    try
    {
        pBuf = new char[lFileSize + 1];

        File file(sEquipPPTemplFile.c_str(), "rb");
        file.read(pBuf, sizeof(char), lFileSize);
        pBuf[lFileSize] = '\0';
        
        m_sPPTempl = pBuf;

        delete[] pBuf;
        bRet = true;
    }
    catch(...)
    {
        delete[] pBuf;
        wxString sMsg = wxString::Format("Unable to open the '%s'"
            " file for reading.\n"
            "Make sure if this file is accessible for reading!", 
            sEquipPPTemplFile.c_str());

        wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR, this);
    }

    return bRet;
}

bool cgemGUIFrm::readConfig(const wxString& sRTPath)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet

    //create the config file full name
    wxString sCfgFullName = wxString::Format("%s%s.ini", 
        sRTPath.c_str(), g_szAPPNAME);

    if(!File::isExist(sCfgFullName.c_str()))
    {
        wxString sMsg = wxString::Format("Unable to read the '%s'"
            " configuration file.\n"
            "Make sure if this file exist and accessible for reading!", 
            sCfgFullName.c_str());
        wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR, this);
        return false;
    }

    //initialize the INI file
    wxFileConfig config(g_szAPPNAME, wxEmptyString, sCfgFullName);
    config.SetExpandEnvVars();
   
    //read the config file values
    if (!config.Read(szCFG_EquipLib_Name, &m_sEquipLib)) 
    {
        logParamCFG(szCFG_EquipLib_Name);
        return false;
    }

    m_sEquipCfgDir = sRTPath; 

    //append the trailing backslash if not present
    if((m_sEquipCfgDir.Right(1) != "/") &&
        (m_sEquipCfgDir.Right(1) != "\\"))
    {
        m_sEquipCfgDir += "/";
    }

    if (!config.Read(szCFG_EquipLib_CfgFile, &m_sEquipCfgFile)) 
    {
        logParamCFG(szCFG_EquipLib_CfgFile);
        return false;
    }

    m_sEquipCfgFile = m_sEquipCfgDir + m_sEquipCfgFile;

    if (!config.Read(szCFG_EquipLib_PPTempl, &m_sEquipPPTemplFile)) 
    {
        logParamCFG(szCFG_EquipLib_PPTempl);
        return false;
    }

    m_sEquipPPTemplFile = m_sEquipCfgDir + m_sEquipPPTemplFile;

    //TODO: add parameters validation code!

    //read the config file values
    if (!config.Read(szCFG_AdminPassword, &m_sAdminPassword)) 
    {
        m_sAdminPassword = "";   
    }

    if (!config.Read(szCFG_FileLog_Enable, &m_logInfo.m_bFLEnable)) 
    {
        logParamCFG(szCFG_FileLog_Enable, DEFAULT_FILE_LOG_ENA);
    }

    if (!config.Read(szCFG_ScreenLog_RefreshInterval, 
        &m_logInfo.m_nSLRefreshInterval)) 
    {
        logParamCFG(szCFG_ScreenLog_RefreshInterval, 
            DEFAULT_SCREEN_LOG_REFRESH);
    }

    if (!config.Read(szCFG_FileLog_MaxFileSize, &m_logInfo.m_nFLMaxSize)) 
    {
        logParamCFG(szCFG_FileLog_MaxFileSize, DEFAULT_LOG_FILE_SIZE);
    }

    if (!config.Read(szCFG_FileLog_Overwrite, &m_logInfo.m_bFLOverwrite)) 
    {
        logParamCFG(szCFG_FileLog_Overwrite, DEFAULT_LOG_FILE_OWER);
    }

    if (!config.Read(szCFG_ScreenLog_Enable, &m_logInfo.m_bSLEnable)) 
    {
        logParamCFG(szCFG_ScreenLog_Enable, DEFAULT_SCREEN_LOG_ENA);
    }

    if (!config.Read(szCFG_ScreenLog_MaxLinesCount, &m_logInfo.m_nSLMaxLines)) 
    {
        logParamCFG(szCFG_ScreenLog_MaxLinesCount, DEFAULT_LOG_SCREEN_SIZE);
    }

    if (!config.Read(szCFG_LogDetails_LogMsgSendRecv, &m_logInfo.m_bLogMsgSendRecv)) 
    {
        logParamCFG(szCFG_LogDetails_LogMsgSendRecv, DEFAULT_LOG_MSG_SEND_RECV);
    }

    return true;
}

bool cgemGUIFrm::writeConfigLog(const wxString& sRTPath)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet

    //create the config file full name
    wxString sCfgFullName = wxString::Format("%s%s.ini", 
        sRTPath.c_str(), g_szAPPNAME);

    //initialize the INI file
    wxFileConfig config(g_szAPPNAME, wxEmptyString, sCfgFullName);
    config.SetExpandEnvVars();

    //read the config file values
    if (!config.Write(szCFG_FileLog_Enable, m_logInfo.m_bFLEnable)) 
    {
        return false;
    }

    if (!config.Write(szCFG_FileLog_MaxFileSize, m_logInfo.m_nFLMaxSize)) 
    {
        return false;
    }

    if (!config.Write(szCFG_FileLog_Overwrite, m_logInfo.m_bFLOverwrite)) 
    {
        return false;
    }

    if (!config.Write(szCFG_ScreenLog_Enable, m_logInfo.m_bSLEnable)) 
    {
        return false;
    }

    if (!config.Write(szCFG_ScreenLog_MaxLinesCount, m_logInfo.m_nSLMaxLines)) 
    {
        return false;
    }

    if (!config.Write(szCFG_LogDetails_LogMsgSendRecv, m_logInfo.m_bLogMsgSendRecv)) 
    {
        return false;
    }

    return true;
}

void cgemGUIFrm::initLogWnd()
{
    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH | wxLIST_MASK_FORMAT;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    itemCol.m_text = _T("Date/Time");
    m_lstLog->InsertColumn(0, itemCol);

    itemCol.m_text = _T("From");
    m_lstLog->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Type");
    m_lstLog->InsertColumn(2, itemCol);

    itemCol.m_text = _T("Message");
    m_lstLog->InsertColumn(3, itemCol); 
}

void cgemGUIFrm::outputToLogWnd(const LogItem* pLogItem)
{
    assert(pLogItem != NULL);
    
    //this provides the "ring" property of m_Log window
    long lMaxLines = m_logInfo.m_nSLMaxLines;
    long lCount = static_cast<long>(m_lstLog->GetItemCount());
    
    while (lCount >= lMaxLines)
    {
        m_lstLog->DeleteItem(0);
        lCount--;
    }
    
    long tmp = m_lstLog->InsertItem(lCount, pLogItem->szTimeStamp, 0);
    m_lstLog->SetItemData(tmp, lCount);
    m_lstLog->SetItem(lCount, 1, pLogItem->szFrom);
    m_lstLog->SetItem(lCount, 2, LogCollector::getLogTypeDesc(pLogItem->type));
    m_lstLog->SetItem(lCount, 3, pLogItem->szMsg);
}

void cgemGUIFrm::outputToLogFile(const LogItem* pLogItem)
{
    assert(pLogItem != NULL);

    wxString sData;
    sData.Printf("%s\t%s\t%s\t\t%s\n", pLogItem->szTimeStamp,
        LogCollector::getLogTypeDesc(pLogItem->type),
        pLogItem->szFrom,
        pLogItem->szMsg);

    const char* pszLogFileName = m_logInfo.m_sLogFileName.c_str();
    const char* pszLogFilePath = m_logInfo.m_sLogFilePath.c_str();

    try
    {
        if (File::getSize(pszLogFileName) < 
            m_logInfo.m_nFLMaxSize * 1000)
        {
            File file(pszLogFileName, "ab");
            file.write(sData.c_str(), sData.size(), 1);
        }
        else
        {
            if(m_logInfo.m_bFLOverwrite)
            {
                std::fstream fi;
                fi.open(pszLogFileName, std::ios_base::in);

                std::stringbuf sb;
                fi >> &sb;
                fi.close();

                std::string data = sb.str();

                size_t dataSize = data.size();
                size_t dataOffset = 0;

                size_t nFileSizeBytes = (size_t)m_logInfo.m_nFLMaxSize * 1000;

                while ((dataSize - dataOffset) > nFileSizeBytes)
                {
                    std::string::size_type pos = data.find("\n", dataOffset);
                    if(pos == std::string::npos)
                    {
                        break;
                    }
                    dataOffset = pos + 1; //because "\n" is 1 char
                }

                File file(pszLogFileName, "wb");
                file.write(data.c_str() + dataOffset, 
                    data.size() - dataOffset, 1);
                file.write(sData.c_str(), sData.size(), 1);
            }
            else
            {
                char buf[64] = {0};

                time_t ltime;
                struct tm* today;

                time(&ltime);
                today = localtime(&ltime);
                strftime(buf, 63, "%m%d%Y%H%M%S", today);

                static int iSault = 0;

                std::string sTmpFileName;
                format(sTmpFileName, "%scgem_%s%02d.log", 
                    pszLogFilePath, buf, (iSault++)%32);

                File::rename(pszLogFileName, sTmpFileName.c_str());

                File file(pszLogFileName, "wb");
                file.write(sData.c_str(), sData.size(), 1);
            }   
        }
    }
    catch(CGEMErr& gerr)
    {
        wxMessageBox(gerr.what(), g_szAPPNAME, wxICON_ERROR, this);
    }
}

void cgemGUIFrm::logErrr(const char* pszMessage)
{
    m_log.add(Errr, g_szFROM, pszMessage);
    wxMessageBox(pszMessage, g_szAPPNAME, wxICON_ERROR);
}

void cgemGUIFrm::logInfo(const char* pszMessage, bool bShowMsgBox)
{
    m_log.add(Info, g_szFROM, pszMessage);
    if(bShowMsgBox)
    {
        wxMessageBox(pszMessage, g_szAPPNAME, wxOK);
    }
}

void cgemGUIFrm::logWarn(const char* pszMessage, bool bShowMsgBox)
{
    m_log.add(Warn, g_szFROM, pszMessage);
    if(bShowMsgBox)
    {
        wxMessageBox(pszMessage, g_szAPPNAME, wxOK);
    }
}


wxSizer* cgemGUIFrm::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    //Font definition
    wxFont fntDefBold = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    fntDefBold.SetWeight(wxFONTWEIGHT_BOLD);

    m_mainSizer = new wxFlexGridSizer(1, 0, 0);
    m_mainSizer->AddGrowableCol(0);
    m_mainSizer->AddGrowableRow(3);

    m_toolBarSizer = new wxFlexGridSizer(2, 0, 0);
    m_mainSizer->Add(m_toolBarSizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxFlexGridSizer *item2 = new wxFlexGridSizer(2, 0, 0);
    item2->AddGrowableCol(1);
    item2->AddGrowableRow(0);
    item2->AddGrowableRow(1);

    wxFlexGridSizer *item3 = new wxFlexGridSizer(1, 2, 0);

    wxFlexGridSizer *item4 = new wxFlexGridSizer(2, 0, 0);
    item4->AddGrowableCol(1);
    item4->AddGrowableRow(0);

    wxStaticText *item5 = new wxStaticText(parent, ID_TEXT, 
        wxT("Equipment GEM states:"), wxDefaultPosition, wxDefaultSize, 0);

    item5->SetFont(fntDefBold);
    item4->Add(item5, 0, wxALIGN_CENTER|wxALL, 5);

    wxGridSizer *item6 = new wxGridSizer(1, 0, 0);

    wxStaticLine *item7 = new wxStaticLine(parent, ID_LINE, 
        wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);

    item6->Add(item7, 0, wxGROW|wxTOP|wxBOTTOM, 15);

    item4->Add(item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 0);

    item3->Add(item4, 0, wxGROW, 0);

    wxFlexGridSizer *item8 = new wxFlexGridSizer(3, 5, 5);
    item8->AddGrowableCol(1);

    wxStaticText *item9 = new wxStaticText(parent, ID_TEXT, 
        wxT("Comms:"), wxDefaultPosition, wxDefaultSize, 0);

    item9->SetFont(fntDefBold);
    item8->Add(item9, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_statCommState = new wxStaticText(parent, ID_STATIC_COMMSTATE, 
        wxT("N/A"), wxDefaultPosition, wxSize(200,-1), 0);

    m_statCommState->SetName(wxT("m_statCommState;"));
    item8->Add(m_statCommState, 0, 
        wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_imCommState = new wxStaticBitmap(parent, ID_BITMAP_COMMSTATE, 
        StateImages(4), wxDefaultPosition, wxDefaultSize);

    m_imCommState->SetName(wxT("m_imCommState;"));
    item8->Add(m_imCommState, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText *item12 = new wxStaticText(parent, ID_TEXT, 
        wxT("Spool:"), wxDefaultPosition, wxDefaultSize, 0);

    item12->SetFont(fntDefBold);
    item8->Add(item12, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_statSpoolState = new wxStaticText(parent, ID_STATIC_SPOOLSTATE, 
        wxT("N/A"), wxDefaultPosition, wxSize(200,-1), 0);

    m_statSpoolState->SetName(wxT("m_statSpoolState;"));
    item8->Add(m_statSpoolState, 0, 
        wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_imSpoolState = new wxStaticBitmap(parent, ID_BITMAP_SPOOLSTATE, 
        StateImages(4), wxDefaultPosition, wxDefaultSize);

    m_imSpoolState->SetName(wxT("m_imSpoolState;"));
    item8->Add(m_imSpoolState, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText *item15 = new wxStaticText(parent, ID_TEXT, 
        wxT("Control:"), wxDefaultPosition, wxDefaultSize, 0);

    item15->SetFont(fntDefBold);
    item8->Add(item15, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_statControlState = new wxStaticText(parent, ID_STATIC_CONTROLSTATE, 
        wxT("N/A"), wxDefaultPosition, wxSize(200,-1), 0);

    m_statControlState->SetName(wxT("m_statControlState;"));
    item8->Add(m_statControlState, 0, 
        wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_imControlState = new wxStaticBitmap(parent, ID_BITMAP_CONTROLSTATE, 
        StateImages(6), wxDefaultPosition, wxDefaultSize);

    m_imControlState->SetName(wxT("m_imControlState;"));
    item8->Add(m_imControlState, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText *item18 = new wxStaticText(parent, ID_TEXT, 
        wxT("Process:"), wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE);

    item18->SetFont(fntDefBold);
    item8->Add(item18, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_statProcessState = new wxStaticText(parent, ID_STATIC_PROCESSSTATE, 
        wxT("N/A"), wxDefaultPosition, wxSize(200,-1), 0);

    m_statProcessState->SetName(wxT("m_statProcessState;"));
    item8->Add(m_statProcessState, 0, 
        wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_imProcessState = new wxStaticBitmap(parent, ID_BITMAP_PROCESSSTATE, 
        StateImages(6), wxDefaultPosition, wxDefaultSize);

    m_imProcessState->SetName(wxT("m_imProcessState;"));
    item8->Add(m_imProcessState, 0, wxALIGN_CENTER_VERTICAL, 5);

    item3->Add(item8, 0, wxGROW|wxALL, 10);

    wxBoxSizer *item21 = new wxBoxSizer(wxHORIZONTAL);

    m_btnLink = new wxButton(parent, ID_BUTTON_LINK, 
        wxT("Disable Link"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnLink->SetName(wxT("m_btnLink;"));
    item21->Add(m_btnLink, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnControl = new wxButton(parent, ID_BUTTON_CONTROL, 
        wxT("Go Remote"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnControl->SetName(wxT("m_btnControl;"));
    item21->Add(m_btnControl, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnControlOffOn = new wxButton(parent, ID_BUTTON_CONTROL_OFFON, 
        wxT("Go Offline"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnControlOffOn->SetName(wxT("m_btnControlOffOn;"));
    item21->Add(m_btnControlOffOn, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    item3->Add(item21, 0, wxGROW|wxRIGHT|wxTOP, 0);

    item2->Add(item3, 10, wxGROW|wxALIGN_CENTER_VERTICAL, 0);

    wxFlexGridSizer *item25 = new wxFlexGridSizer(1, 0, 0);
    item25->AddGrowableCol(0);
    item25->AddGrowableRow(1);

    wxFlexGridSizer *item26 = new wxFlexGridSizer(2, 0, 0);
    item26->AddGrowableCol(1);
    item26->AddGrowableRow(0);

    wxStaticText *item27 = new wxStaticText(parent, ID_TEXT, 
        wxT("Text message from Host:"), wxDefaultPosition, wxDefaultSize, 0);

    item27->SetFont(fntDefBold);
    item26->Add(item27, 0, wxALIGN_CENTER|wxALL, 5);

    wxGridSizer *item28 = new wxGridSizer(1, 0, 0);

    wxStaticLine *item29 = new wxStaticLine(parent, ID_LINE, 
        wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);

    item28->Add(item29, 0, wxGROW|wxTOP|wxBOTTOM, 15);

    item26->Add(item28, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item25->Add(item26, 0, wxGROW, 0);

    m_txtTextFromHost = new wxTextCtrl(parent, ID_TEXT_TEXTFROMHOST, 
        wxT(""), wxDefaultPosition, wxSize(210,-1), 
        wxTE_MULTILINE|wxTE_READONLY);

    m_txtTextFromHost->SetFont(fntDefBold);
    m_txtTextFromHost->SetName(wxT("m_txtTextFromHost;"));
    m_txtTextFromHost->SetBackgroundColour(parent->GetBackgroundColour());
    item25->Add(m_txtTextFromHost, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer *item31 = new wxBoxSizer(wxHORIZONTAL);

    m_btnTextAck = new wxButton(parent, ID_BUTTON_TEXTACK, 
        wxT("Ack"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnTextAck->SetName(wxT("m_btnTextAck;"));
    m_btnTextAck->Enable(false);
    item31->Add(m_btnTextAck, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnTextClear = new wxButton(parent, ID_BUTTON_TEXTCLEAR, 
        wxT("Clear"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnTextClear->SetName(wxT("m_btnTextClear;"));
    m_btnTextClear->Enable(false);
    item31->Add(m_btnTextClear, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    item25->Add(item31, 0, wxALIGN_CENTER_VERTICAL|wxALL, 0);

    item2->Add(item25, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 0);

    m_mainSizer->Add(item2, 0, wxGROW|wxLEFT|wxRIGHT, 5);

    wxFlexGridSizer *item34 = new wxFlexGridSizer(1, 0, 0);
    item34->AddGrowableCol(0);

    wxFlexGridSizer *item35 = new wxFlexGridSizer(1, 0, 0, 0);
    item35->AddGrowableCol(1);

    wxStaticText *item36 = new wxStaticText(parent, ID_TEXT, 
        wxT("Equipment ARAMS state:"), wxDefaultPosition, wxDefaultSize, 0);

    item36->SetFont(fntDefBold);
    item35->Add(item36, 0, wxALIGN_CENTER|wxALL, 5);

    wxGridSizer *item37 = new wxGridSizer(1, 0, 0);

    wxStaticLine *item38 = new wxStaticLine(parent, ID_LINE, 
        wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);

    item37->Add(item38, 0, wxGROW|wxTOP|wxBOTTOM, 15);

    item35->Add(item37, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 15);

    item34->Add(item35, 0, wxGROW, 0);

    wxFlexGridSizer *item39 = new wxFlexGridSizer(3, 0, 0);
    item39->AddGrowableCol(1);

    m_imAramsState = new wxStaticBitmap(parent, ID_BITMAP_ARAMSSTATE, 
        StateImages(4), wxDefaultPosition, wxDefaultSize);

    m_imAramsState->SetName(wxT("m_imAramsState;"));
    item39->Add(m_imAramsState, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_statAramsState = new wxStaticText(parent, ID_STATIC_ARAMSSTATE, 
        wxT("N/A"), wxDefaultPosition, wxSize(400,-1), 0);

    m_statAramsState->SetName(wxT("m_statAramsState;"));
    item39->Add(m_statAramsState, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_btnAramsState = new wxButton(parent, ID_BUTTON_CHANGE_ARAMS_STATE, 
        wxT("C&hange state"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnAramsState->SetName(wxT("m_btnAramsState;"));
    item39->Add(m_btnAramsState, 0, 
        wxALIGN_CENTER_VERTICAL|wxRIGHT|wxBOTTOM, 5);

    item34->Add(item39, 0, wxGROW, 0);

    m_mainSizer->Add(item34, 0, wxGROW|wxLEFT|wxRIGHT, 5);

    wxFlexGridSizer *item43 = new wxFlexGridSizer(1, 0, 0);
    item43->AddGrowableCol(0);
    item43->AddGrowableRow(2);
    m_logSizer = item43;

    wxFlexGridSizer *item44 = new wxFlexGridSizer(1, 0, 0, 0);
    item44->AddGrowableCol(1);

    m_lblActivityLog = new wxStaticText(parent, ID_TEXT, 
        wxT("Activity log:"), wxDefaultPosition, wxDefaultSize, 0);

    m_lblActivityLog->SetFont(fntDefBold);
    m_lblActivityLog->SetName(wxT("m_lblActivityLog"));
    item44->Add(m_lblActivityLog, 0, wxALIGN_CENTER|wxALL, 5);

    wxGridSizer *item46 = new wxGridSizer(1, 0, 0);

    wxStaticLine *item47 = new wxStaticLine(parent, ID_LINE, 
        wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);

    item46->Add(item47, 0, wxGROW|wxTOP|wxBOTTOM, 15);

    item44->Add(item46, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 15);

    item43->Add(item44, 0, wxGROW, 0);

    wxFlexGridSizer *item48 = new wxFlexGridSizer(0, 0, 0);
    item48->AddGrowableCol(0);
    item48->AddGrowableRow(0);

    m_btnPauseLog = new wxButton(parent, ID_BUTTON_PAUSE_LOG, 
        wxT("&Pause log"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnPauseLog->SetName(wxT("m_btnPauseLog"));
    item48->Add(m_btnPauseLog, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT, 5);

    m_btnClearLog = new wxButton(parent, ID_BUTTON_CLEAR_LOG, 
        wxT("&Clear log"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnClearLog->SetName(wxT("m_btnClearLog"));
    item48->Add(m_btnClearLog, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT, 5);

    item43->Add(item48, 0, 0, 0);

    wxFlexGridSizer *item51 = new wxFlexGridSizer(0, 0, 0);
    item51->AddGrowableCol(0);
    item51->AddGrowableRow(0);

    m_lstLog = new wxListCtrl(parent, ID_LISTCTRL_LOG, 
        wxDefaultPosition, wxSize(-1,155), 
        wxLC_REPORT|wxLC_SINGLE_SEL|wxSUNKEN_BORDER);

    m_lstLog->SetName(wxT("m_lstLog;"));
    m_lstLog->SetBackgroundColour(parent->GetBackgroundColour());
    item51->Add(m_lstLog, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item43->Add(item51, 0, wxGROW, 0);

    m_mainSizer->Add(item43, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);
 

    if (bSetSizer)
    {
        parent->SetSizer(m_mainSizer);
        if (bFit)
            m_mainSizer->SetSizeHints(parent);
    }

    return m_mainSizer;
}

wxBitmap cgemGUIFrm::StateImages(int index)
{
    if ((index == 0) ||
        (index == ID_BITMAP_BLUE_LIGHT))
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "11 11 5 1",
                "  c None",
                "a c #000066",
                "c c #CCCCFF",
                "d c #0000CC",
                "e c #3366FF",
                /* pixels */
                "   aaaaa   ",
                "  aaaaaaa  ",
                " aaccaaaaa ",
                "aaaccaaaaaa",
                "adadadadada",
                "ddddddddddd",
                "ddddddddddd",
                "eededededee",
                " eeeeeeeee ",
                "  eeeeeee  ",
                "   eeeee   "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if ((index == 1) ||
        (index == ID_BITMAP_GREEN_LIGHT))
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "11 11 7 1",
                "  c None",
                "a c #008000",
                "b c #00CC00",
                "d c #99FF66",
                "e c #009900",
                "f c #00FF00",
                "g c #FFFF99",
                /* pixels */
                "   aaaaa   ",
                "  aaaaaaa  ",
                " aaggaaaaa ",
                "aeaggaeaeaa",
                "eeeeeeeeeee",
                "ebebebebebe",
                "bbbbbbbbbbb",
                "bbbbbbbbbdb",
                " bbbbbbbdb ",
                "  bfbfbdf  ",
                "   bfffb   "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if ((index == 2) ||
        (index == ID_BITMAP_GREY_LIGHT))
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "11 11 5 1",
                "  c None",
                "a c #969696",
                "c c #D7D7D7",
                "d c #B2B2B2",
                "e c #777777",
                /* pixels */
                "   eeeee   ",
                "  eeeeeee  ",
                " eecceeeee ",
                "eeecceeeeee",
                "aeaeaeaeaea",
                "aaaaaaaaaaa",
                "aaaaaaaaaaa",
                "ddadadadadd",
                " ddddddddd ",
                "  ddddddd  ",
                "   ddddd   "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if ((index == 3) ||
        (index == ID_BITMAP_LRED_LIGHT))
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "11 11 5 1",
                "  c None",
                "b c #FFCCCC",
                "c c #9933FF",
                "d c #CC33FF",
                "e c #FF33FF",
                /* pixels */
                "   ccccc   ",
                "  ccccccc  ",
                " ccbbccccc ",
                "cccbbcccccc",
                "cdcdcdcdcdc",
                "ddddddddddd",
                "ddddddddddd",
                "eededededee",
                " eeeeeeeee ",
                "  eeeeeee  ",
                "   eeeee   "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if ((index == 4) ||
        (index == ID_BITMAP_RED_LIGHT))
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "11 11 7 1",
                "  c None",
                "b c #990000",
                "c c #CC0000",
                "d c #FFCCFF",
                "e c #800000",
                "f c #FF0000",
                "g c #CC0033",
                /* pixels */
                "   eeeee   ",
                "  eeeeeee  ",
                " eeddeeeee ",
                "bbbddbbbbbb",
                "bbbbbbbbbbb",
                "bbbbbbbcccc",
                "bbbbcccccfc",
                "ggggggggfcc",
                " ggggggfcc ",
                "  fffffff  ",
                "   fffff   "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if ((index == 5) ||
        (index == ID_BITMAP_YELLOW_LIGHT))
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "11 11 10 1",
                "  c None",
                "b c #FF9900",
                "c c #FF9933",
                "d c #996600",
                "e c #CC6600",
                "f c #996633",
                "g c #FF6600",
                "h c #CC6633",
                "i c #FFFF99",
                "j c #FFCC00",
                /* pixels */
                "   deehf   ",
                "  eheeeee  ",
                " hhiihhhhh ",
                "dggiigggggd",
                "gbgbgbgbgbg",
                "ccccccccccc",
                "ccccccccccc",
                "jjcjcjcjcjj",
                " jjjjjjjjj ",
                "  jjjjjjj  ",
                "   jjjjj   "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if ((index == 6) ||
        (index == ID_BITMAP_NO_LIGHT))
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "11 11 1 1",
                "  c None",
                /* pixels */
                "           ",
                "           ",
                "           ",
                "           ",
                "           ",
                "           ",
                "           ",
                "           ",
                "           ",
                "           ",
                "           "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    return wxNullBitmap;
}

wxBitmap cgemGUIFrm::ToolBar(size_t index)
{
    if (index == 0)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 10 1",
                "  c None",
                "a c Black",
                "b c #006760",
                "c c #FFFFFF",
                "d c #9097FF",
                "e c #CFC8FF",
                "g c #90FFCF",
                "h c #60C8CF",
                "i c #707770",
                "j c #2F9790",
                /* pixels */
                "            aaaaa               ",
                "          aahggggaa             ",
                "         ahhgggggcgaa           ",
                "        ahhgggggcgggga          ",
                "       acccccggcgggggha         ",
                "      acjjjjjccggggghhha        ",
                "     ajjjaaajjjccgghhhha        ",
                "    ajjaadddaajjjchhhhjja       ",
                "   ajjaddccdddaajjchhjjja       ",
                "   ajadccccaddddajjcjjjba       ",
                "  ajjadccceeeedddajcjjbbba      ",
                "  ajadccceeaeeeddajjhbbbba      ",
                "  ajadcceeeaeeceddajhbbbba      ",
                "  ajadaceeeaecccddajjbbbba      ",
                "  ajadcceeeaeeceeddajbbbba      ",
                "  ajadcceeeaeeeeeddajbbbba      ",
                "  ajadceeeeaaeeeeddajbbbba      ",
                "  ajjadeeeeeeaaeeddajbbbba      ",
                "  ajjadeeeeeeeeaaddajbbbba      ",
                "  ajjjadeeeeeeeeddajjbbbba      ",
                "  ajjjaddeeaeeedddajjbbbba      ",
                "  ajjjjaaddeeedddajjjbbbba      ",
                "  ajjjjjjaaddddaajjjjbbbba      ",
                "  aajjjjjjjaaaajjjjjjbbbbai     ",
                "    aajjjjjjjjjjjjjjjbbbbaiii   ",
                "      aajjjjjjjjjjjjjbbbbaiiiii ",
                "        aajjjjjjjjjjjbbbbaiiii  ",
                "          aajjjjjjjjjbbbaiiii   ",
                "            aajjjjjjjbbaiiii    ",
                "              aajjjjjbaiiii     ",
                "                aajjjaiiii      ",
                "                  aaaiiii       "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 1)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 21 1",
                "  c None",
                "a c Black",
                "b c #0F0F0F",
                "c c #90672F",
                "d c #CFC8CF",
                "e c #FFFFFF",
                "f c #906760",
                "g c #DFD8DF",
                "h c #9F9FA0",
                "j c #606760",
                "k c #FFF8EF",
                "l c #CF9760",
                "m c #404040",
                "n c #707770",
                "o c #FFC890",
                "p c #505050",
                "q c #1F201F",
                "r c #CF672F",
                "s c #909790",
                "t c #2F302F",
                "u c #603000",
                /* pixels */
                "                                ",
                "                                ",
                "             qn                 ",
                "             qhm                ",
                "           qabggmm              ",
                "           qkmsgggmm            ",
                "         qabgghmggggmm          ",
                "         bkmmgggmmggggma        ",
                "       qjtsgghshgghshjgacnn     ",
                "     qqqkggmmgggmmgggahauooa    ",
                "     qemtggggmsgggmagahauuoa    ",
                "   qqqgeemmggghmgggahahauoca    ",
                "   qemmggeemmgggmagahanaocca    ",
                "   qeeemmggeemsggahahanoccca    ",
                "  aqeggeemmggehagahanaocccca    ",
                " aoqeggggeemmgkahahanocccccan   ",
                "aouqhddggggeemjahanaoccccccan   ",
                "aooqnhhddggggepahanoccccccann   ",
                "alloonnhhddgggpanaoccccccann    ",
                "alllloonnhhddgpanoccccccann     ",
                "alllllloonnhhgtaoccccccann      ",
                "alluulllloonnhtoccccccann       ",
                "allucuulllloojfccccccann        ",
                "allucccuulllcnlcccccann         ",
                "allrlccccollclcccccann          ",
                "allllooccollccccccann           ",
                " aallllooollcccccann            ",
                "   aalllllllccccann             ",
                "     aalllllcccann              ",
                "       aalllccann               ",
                "         aalcann                ",
                "           aann                 "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 2)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 16 1",
                "  c None",
                "a c Black",
                "b c #9097CF",
                "c c #2F3060",
                "d c #FFFFFF",
                "e c #900000",
                "f c #9097FF",
                "g c #CFC8FF",
                "h c #FFC800",
                "j c #BFBFBF",
                "k c #606790",
                "l c #707770",
                "m c #A00000",
                "n c #505050",
                "o c #CF6760",
                "p c #FF9700",
                /* pixels */
                "                                ",
                "      a                         ",
                "     agaa                       ",
                "    aggggaa                     ",
                "   agggggggaa                   ",
                "  aggggggggggaa                 ",
                " aggggggggggggca                ",
                "aggggggggggggcca                ",
                "addgggggggggccca                ",
                "affddggggggcccca                ",
                "affffddgggccccca                ",
                "affffffddcccccca                ",
                "affffffffcccccca                ",
                "affffffffcccccca           naan ",
                "affffffffcccccca          naaaa ",
                "affffffffcccccca         naaaaa ",
                "affffffffcccccaa         aaaaall",
                "aafffffffccccama       abdnaalll",
                "aoaafffffcccammaaaaaaaabdbballl ",
                "aoooaafffccammaadddddddaaballl  ",
                "aoooooaafcammaddaaaaaaaddaall   ",
                "aaooooooaammadaakkkkkkkaadall   ",
                "ahaaooooomeadakkkaaaaakkkada    ",
                "ahhhaaooomeadakanbbdbbnaaadal   ",
                "ahhhhhaaomaadaabbbdbbbbbjadall  ",
                "ahhhhhhhaapandanbdbbbbbnadaalll ",
                "ahhhhhhhhppabadjnaaaaanjdakalll ",
                "ahhhhhhhhppabbandddddddnakkalll ",
                "aahhhhhhhpppabdjaaaaaaakkkalll  ",
                "  aahhhhhpppaajdddbbbbkknalll   ",
                "    aahhhppallnajdbbbbkanlll    ",
                "      aahpallll aaaaaaalll      "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 3)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 9 1",
                "  c None",
                "a c Black",
                "b c #CFC8CF",
                "c c #FFFFFF",
                "d c #DFD8DF",
                "f c #FFC82F",
                "g c #FFFF00",
                "h c #BFBFBF",
                "i c #707770",
                /* pixels */
                "           aa                   ",
                "          aggaa                 ",
                "          agfggaa               ",
                "          agfffggaa             ",
                "          agfffffgga            ",
                "          adfffffffa            ",
                "          adiiiffffa            ",
                "          adicciiffaa           ",
                "          adicccciiddaa         ",
                "          adicccccciiddaa       ",
                "          adicccccccciiddaa     ",
                "          adicccccccccciibbaa   ",
                "          adiccccccccccccibba   ",
                "          adiccccccccccccchba   ",
                "          adiccccccccccccchba   ",
                "          adiccccccccccccchba   ",
                "          adhccccccccccccchba   ",
                "     aa   addhhccccccccccchba   ",
                "    abbaaccaaddhhccccccccchba   ",
                "   abbbbbaaccaabbhhccccccchba   ",
                "  abbbicbbbaaccaabbhhccccchba   ",
                " abbicbbicbbbaaccaabbhhccchba   ",
                "abbbbbicbbicbbbaaccaabbhhchba   ",
                "aiibbbbbicbbicbbbaaccaabbhhba   ",
                " aaiibbbbbicbbicbbbaaccaabbba   ",
                "   aaiibbbbbicbbicbbbaiccaaba   ",
                "     aaiibbbbbicbbbbiaiiiacaa   ",
                "       aaiibbbbbibbiiaaicacci   ",
                "         aaiibbbbbiiaiiaccaai   ",
                "           aaiibbiiaii accccai  ",
                "             aaiiiaii   aaaacci ",
                "               aaaii      iiii  "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 4)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 13 1",
                "  c None",
                "a c Black",
                "b c #2F3060",
                "c c #FFFFFF",
                "d c #9097FF",
                "e c #CFC8FF",
                "f c #FFC800",
                "h c #FF6700",
                "i c #FFFF00",
                "j c #606790",
                "k c #707770",
                "l c #505050",
                "m c #909790",
                /* pixels */
                "          aaaaaaaa              ",
                "     aa   adddddda              ",
                "    adda  adddddda   aa         ",
                "   adddda adddddea  aeeaa       ",
                "   aadddjaaddddeea aeeeea       ",
                "   adadjddadddeeeaaeeeeaa       ",
                "   addaddddddeeeedeeeeada       ",
                "aaaaaaadddddeeeedeeeeaaaaaaa    ",
                "adddjddddddeaaaaeeeeeceecdda    ",
                "addjddddddjabbbbajeeceecddda    ",
                "adjddddddeabbbjjjaeceecdddda    ",
                "ajddddddeejabbjjajceecaaadda    ",
                "aaaaaaaeeeeeaaaaeceecamiiaaakkk ",
                "abbbbaeeeedeeeeeceecamiiimmmakk ",
                "abbbaeeeeaeeeeeceaaamiiimmmcakk ",
                "abbaeeeeajaeeeceeadaccimmmchakk ",
                "abbaaeeajjaeeceecadafflmmchhakk ",
                "aaaajaajjjaeceecdadaflllmhhaakk ",
                " kkajjajjjaeeecddadallllfhaaakk ",
                "   ajjajjjaaaaaaaadalllffaaaa   ",
                "   ajjajjaajdecddaaallfflaahak  ",
                "    ajajakajdecddakalffllahhakk ",
                "     aaakkajdecddakafflllhhhak  ",
                "          ajdecddakaflllfhhaa   ",
                "          aaaaaaaakalllffhaaa   ",
                "                   allfffaaaa   ",
                "                   alffflaaha   ",
                "                   afffllahha   ",
                "                   afflllhhhakk ",
                "                   aalllfhhakkkk",
                "                     aaffhakkkkk",
                "                       aaakkkkk "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 5)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 13 1",
                "  c None",
                "a c Black",
                "b c #90672F",
                "c c #606700",
                "e c #FF9790",
                "f c #FFC860",
                "g c #CF9760",
                "h c #FFC890",
                "i c #FF6760",
                "j c #1F0000",
                "k c #505050",
                "l c #1F201F",
                "m c #909790",
                /* pixels */
                "                                ",
                "          kajak                 ",
                "         klaaaaj                ",
                "         laaakaak       aa      ",
                "         akghkaaa  aaeaaea      ",
                "         lkgbhaaa   aaeaeaaa    ",
                "        aabghhaaa     aaaa      ",
                "       afaabbbbaa   aaiieea     ",
                "      afffkaaaakaaaa aieeia     ",
                "      aff  kkkkkka   aeieia     ",
                "     aaf cf  aafffaa aeeeia     ",
                "     afffaaaa   fffa aeeiia     ",
                "     a faagfffff  fa  aiia      ",
                "    ahaafagffffffafa   aa       ",
                "    ahhaaafffafcaffa            ",
                "    aaaa afffafcaffa            ",
                "          aaabacaffa            ",
                "         abbbbaaaffa            ",
                "         a bgbbbaffa            ",
                "        a  bgg baaaa            ",
                "        a bggg  ahha            ",
                "         abgag  ahha            ",
                "         aggagbbaaa             ",
                "         aggaggbaaa             ",
                "         aagaggba               ",
                "          agaggaa               ",
                "          aaaaba                ",
                "          ahahaammmmmmmmmmm     ",
                "         ahahhhammmmmmmmmmm     ",
                "        ahahhhaammmmmmmm        ",
                "         aaaaammm               ",
                "                                "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 6)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 16 1",
                "  c None",
                "a c Black",
                "b c #0F0F0F",
                "c c #FFC800",
                "e c #60672F",
                "f c #FF6700",
                "g c #606760",
                "h c #FFFF2F",
                "i c #707770",
                "j c #90972F",
                "k c #505050",
                "l c #1F201F",
                "m c #2F302F",
                "n c #7F7F7F",
                "o c #FF9700",
                "p c #603000",
                /* pixels */
                "                                ",
                "             aaaa               ",
                "           lagbglal             ",
                "           agbnbklab            ",
                "         bagbnniblaab           ",
                "        bnabbnnibbalkb          ",
                "        bnnnbbbbbbkknb          ",
                "         bbnnnnnnnnbb           ",
                "           bbbbbbbb             ",
                "           blkgkmla             ",
                "          ahammlma              ",
                "         aneeaaaaeaa            ",
                "         ahnneeeeeeha           ",
                "         ahhhnneehhja           ",
                "         ahhhhhnnjjja           ",
                "         ahhhhhhhjjjan a        ",
                "         ahhhahhhjjjanaa        ",
                "         ahhhhhhhjjjaafa        ",
                "         ahhhahhhjjeaffa        ",
                "        aaahhhhhhjeafffa        ",
                "       apaahhhhhheaffffa        ",
                "      apm ahhehheeaffffcaa      ",
                "     apm  ahhehheeafffccccaa    ",
                "    mpm   ahhehheeaffccccccna   ",
                "    am    ahhehheeafccccccnfa   ",
                "    am    ahhehheeafaccccnaoa   ",
                "     am   ahhehheeaoaaannaaoa   ",
                "      am  aahehheeaoamafamaoa   ",
                "       a    aahheeaoamaoamaoa   ",
                "   aaaa       aaaaaoamaoammam   ",
                "  a             mmmammaoammm    ",
                "   aammmmm            aoamm     "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 7)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 11 1",
                "  c None",
                "a c Black",
                "b c #FFFFFF",
                "c c #900000",
                "d c #9F9FA0",
                "f c #2F30FF",
                "g c #BFBFBF",
                "h c #707770",
                "i c #A00000",
                "j c #505050",
                "k c #1F201F",
                /* pixels */
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "             a  hh              ",
                "            ajaahhhh            ",
                "           ajjkaaahhhh          ",
                "          ajjkaiciaahhhh        ",
                "         ajjkabbicifaahhhh      ",
                "        ajjkabbbbbffffaahhhh    ",
                "       ajjkabbbbbbbbffffaahhhh  ",
                "      ajjkabbbbbbbbbbbffagaahhhh",
                "     ajjjjgaabbbbbbbbbbagjjjahhh",
                "    ajjjjjjggaabbbbbbbagjjjkahhh",
                "   ajjjjjjjjjggaabbbbagjjjkkahh ",
                "  ajjjjdaajjjjjggaabagjjjkkahh  ",
                " ajjjjdaggaajjjjjggagjjjkkahh   ",
                " abbjdaggkjgaajjjjjgjjjkkahh    ",
                " addbaggkakgggaajjjjjjkkahh     ",
                "  aadabbakggggggajjjjkkahh      ",
                "    aaddbbgggggagjjjkkahh       ",
                "      aaddbbggagjjjkkahh        ",
                "        aaddbagjjjkkahh         ",
                "          aadabbjkkahh          ",
                "            aaddkkahh           ",
                "              aakahh            ",
                "                ahh             ",
                "                                "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 8)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 21 1",
                "  c None",
                "a c Black",
                "b c #FFFFFF",
                "c c #900000",
                "d c #9F9FA0",
                "f c #600000",
                "g c #FFF8EF",
                "h c #DF0000",
                "i c #BFBFBF",
                "j c #800000",
                "k c #404040",
                "l c #707770",
                "m c #FF0000",
                "n c #FF6760",
                "o c #A00000",
                "p c #505050",
                "q c #FFC8CF",
                "r c #1F201F",
                "s c #500000",
                "t c #909790",
                "u c #CF0000",
                /* pixels */
                "                                ",
                "                                ",
                "                                ",
                "             aaaaa              ",
                "           aafjjjjaa            ",
                "          afhhhooccfa           ",
                "         ajuubhuucojfa          ",
                "         ahumhhhooojja          ",
                "        ajhmhmuhouooja          ",
                "        afuojfjhoucojal         ",
                "        afufbhujoucojal         ",
                "        aaaahuojoooojal         ",
                "     aaaaligaojsjoojjal   aa    ",
                "   kaaallbgiiajfjcofjal  anna   ",
                "  aiiiirriidtlascfjjal   aqnna  ",
                " airrrrbrtitlpajfjaall  ahuqna  ",
                "tkirrrkrirtlpaaaaall    ahjja   ",
                "airrrkkllbrpaall       ahucja   ",
                "airrkkpllbrkall        ahjja    ",
                "airkkpltilbrall       ahucja    ",
                "airkplldilball  aaa   ahjja     ",
                "tkirltdiilball annna ahucja     ",
                " airlddiilballannnqa ahjja      ",
                " kiblllllball ahuqnnahucja      ",
                "  kabbbbball   ahuqnhucja       ",
                "    aaaaall    ahuqnhucja       ",
                "                ahuhhjja        ",
                "                ahuhhjja        ",
                "                 ahucja         ",
                "                 ahucja         ",
                "                  ahjallllllllll",
                "                  aaalllllllllll"
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 9)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 8 1",
                "  c None",
                "a c Black",
                "b c #FFFFFF",
                "c c #DFD8DF",
                "e c #BFBFBF",
                "f c #00A800",
                "g c #707770",
                "h c #00C800",
                /* pixels */
                "        aa                      ",
                "       accaa                    ",
                "      acccccaa                  ",
                "     accccccccaa                ",
                "    acccccccccccaa              ",
                "   accccccccccccccaa            ",
                "  acccccccccccccccccaa          ",
                " abcccccccccccccccccccaa        ",
                " aebbccccccccccccccccccba       ",
                " aeeebbcccccccccccccccbga       ",
                " aegeeebbccccccccccccbgga       ",
                " aegggeeebbcccccccccbggga       ",
                " aegaaggeeebbccccccbgggga       ",
                " aegaaaaggeeebbcccbggggga       ",
                " aegaaaaaaggeeebcbgggggga       ",
                " aegaafaaaaaggeebggggggga    aaa",
                " aegaafaaaaaaabebggggggga  aaccc",
                " aegfhafaaaaaabebggggggga accggg",
                " aegaaafahafaabebggggggga acg   ",
                " aegaaafhfafaabebggggggga acg   ",
                " aegaaafahffaabebggggggga  aa   ",
                " aegaaaaafaahabebggggggga   ag  ",
                " aebbaaaafaaaabebggggggga   a g ",
                " aeeebbaaaaaaabebgggggggagg a g ",
                "  aaeeebbaaaaabebgggggggagga  g ",
                "    aaeeebbaaabebggggggagga   g ",
                "      aaeeebbabebgggggaaaa   g  ",
                "        aaeeebbebggggaggggggg   ",
                "          aaeeeebgggaggg        ",
                "            aaeebggaggg         ",
                "              aabgaggg          ",
                "                aaggg           "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 10)
    {
        /* XPM */
        static const char* xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 8 1",
                "  c None",
                "a c #FFFFFF",
                "c c #CCCCFF",
                "d c #040404",
                "e c #9999FF",
                "f c #666699",
                "g c #777777",
                "h c #333366",
                /* pixels */
                "            dddd                ",
                "          ddffffdd              ",
                "         dffeeefffd             ",
                "         dfecceeffd             ",
                "        dfecaccefffd            ",
                "        dfeccccefffd            ",
                "        dfeecceefffd            ",
                "        dffeeeeefffd            ",
                "         dffeeefffd             ",
                "        ddffffffffdd            ",
                "       dhhddffffddhhd           ",
                "       dcchhddddhhhcd           ",
                "       deecchhhhhhcfd           ",
                "        ddeecchhhcffd           ",
                "         deeeecccfffd           ",
                "         deeeeeeffffd           ",
                "         deeeeeeffffd           ",
                "         deeeeeeffffd           ",
                "        ddeeeeeeffffd           ",
                "       dhdeeeeeeffffdg          ",
                "      dhhdeeeeeeffffdggg        ",
                "     dcchdeeeeeeffffddgggg      ",
                "     deecdeeeeeeffffhhddgggg    ",
                "     deeeeeeeeeefffhhhhfdggggg  ",
                "     deeeeeeeeeeffhhhhffdggggggg",
                "      ddeeeeeeeefhhhhfffdgggggg ",
                "        ddeeeeeecchhffffdggggg  ",
                "          ddeeeeeecffffdggggg   ",
                "            ddeeeeefffdggggg    ",
                "              ddeeeffdggggg     ",
                "                ddefdggggg      ",
                "                  ddggggg       "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    return wxNullBitmap;
}

wxBitmap cgemGUIFrm::Icon(size_t index)
{
    if (index == 0)
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "16 16 4 1",
                "  c None",
                "a c #000001",
                "c c #FFFF00",
                "d c #00FF00",
                /* pixels */
                "                ",
                "                ",
                "                ",
                "                ",
                "        aaaaaa  ",
                "      a acccc   ",
                "     ad accc    ",
                "    add acc     ",
                "   addd ac      ",
                "  adddd a       ",
                "  ddddd         ",
                "                ",
                "                ",
                "                ",
                "                ",
                "                "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 1)
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "32 32 4 1",
                "  c None",
                "a c #000001",
                "c c #FFFF00",
                "d c #00FF00",
                /* pixels */
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                 aaaaaaaaaaa    ",
                "                 accccccccccc   ",
                "             a   acccccccccc    ",
                "            aad  accccccccc     ",
                "           aadd  acccccccc      ",
                "          aaddd  accccccc       ",
                "         aadddd  acccccc        ",
                "        aaddddd  accccc         ",
                "       aadddddd  acccc          ",
                "      aaddddddd  accc           ",
                "     aadddddddd  acc            ",
                "    aaddddddddd   c             ",
                "   aadddddddddd                 ",
                "    ddddddddddd                 ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                ",
                "                                "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    if (index == 2)
    {
        /* XPM */
        static const char *xpm_data[] = {
            /* columns rows colors chars-per-pixel */
            "48 48 4 1",
                "  c None",
                "b c #FFFF00",
                "c c #040404",
                "d c #00FF00",
                /* pixels */
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                         ccccccccccccccccccc    ",
                "                         ccccccccccccccccccc    ",
                "                   cccd  ccbbbbbbbbbbbbbbbbbb   ",
                "                  cccdd  ccbbbbbbbbbbbbbbbbb    ",
                "                 cccddd  ccbbbbbbbbbbbbbbbb     ",
                "                cccdddd  ccbbbbbbbbbbbbbbb      ",
                "               cccddddd  ccbbbbbbbbbbbbbb       ",
                "              cccdddddd  ccbbbbbbbbbbbbb        ",
                "             cccddddddd  ccbbbbbbbbbbbb         ",
                "            cccdddddddd  ccbbbbbbbbbbb          ",
                "           cccddddddddd  ccbbbbbbbbbb           ",
                "          cccdddddddddd  ccbbbbbbbbb            ",
                "         cccddddddddddd  ccbbbbbbbb             ",
                "        cccdddddddddddd  ccbbbbbbb              ",
                "       cccddddddddddddd  ccbbbbbb               ",
                "      cccdddddddddddddd  ccbbbbb                ",
                "     cccddddddddddddddd  ccbbbb                 ",
                "     ccdddddddddddddddd  ccbbb                  ",
                "     cddddddddddddddddd  ccbb                   ",
                "     dddddddddddddddddd    b                    ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                ",
                "                                                "
        };
        wxBitmap bitmap(xpm_data);
        return bitmap;
    }
    return wxNullBitmap;
}
