//-----------------------------------------------------------------------------
//
//  Workfile:       cgemK3Dlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/9/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemK3 main dialog.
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

#include "stdafx.h"
#include <direct.h>
#include "cgemK3.h"
#include "cgemK3Dlg.h"

#include "PassDlg.h"
#include "DateTimeDlg.h"
#include "PPDlg.h"
#include "DSDlg.h"
#include "DBDlg.h"
#include "AlarmsDlg.h"
#include "TextDlg.h"
#include "ARAMSStateDlg.h"

#include "PropSheet.h"
#include "PropARAMSSheet.h"

#include "CfgEquip.h"
#include "WndMsg.h"
#include "CfgItemNVM.h"
#include "FileCatalog.h"
#include "ARAMSCtrlK3.h"

#include <fstream>
#include <sstream>
#include <cassert>


#ifdef DEBUG
#define new DEBUG_NEW
#endif

using namespace cgem;
using namespace amcl::mt;

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();
	enum { IDD = IDD_ABOUTBOX };

protected:	
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual BOOL DestroyWindow();

private:
    CFont m_fontBig;
    CFont m_fontSmall;
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BOOL CAboutDlg::OnInitDialog()
{
    CString sWndText = "About ";
    sWndText += APP_NAME;
    SetWindowText(sWndText);

    VERIFY(m_fontBig.CreateFont(
        10,                      // nHeight
        0,                       // nWidth
        0,                       // nEscapement
        0,                       // nOrientation
        FW_BOLD,					// nWeight
        FALSE,                   // bItalic
        FALSE,                   // bUnderline
        0,                       // cStrikeOut
        ANSI_CHARSET,            // nCharSet
        OUT_DEFAULT_PRECIS,      // nOutPrecision
        CLIP_DEFAULT_PRECIS,     // nClipPrecision
        PROOF_QUALITY,			// nQuality
        DEFAULT_PITCH | FF_SWISS,// nPitchAndFamily
        "MS Sans Serif"));       // lpszFacename

    VERIFY(m_fontSmall.CreateFont(
        11,                      // nHeight
        0,                       // nWidth
        0,                       // nEscapement
        0,                       // nOrientation
        FW_NORMAL,					// nWeight
        FALSE,                   // bItalic
        FALSE,                   // bUnderline
        0,                       // cStrikeOut
        ANSI_CHARSET,            // nCharSet
        OUT_DEFAULT_PRECIS,      // nOutPrecision
        CLIP_DEFAULT_PRECIS,     // nClipPrecision
        PROOF_QUALITY,			// nQuality
        DEFAULT_PITCH | FF_SWISS,// nPitchAndFamily
        "Tahoma"));       // lpszFacename

    CWnd* pWnd  = GetDlgItem(IDC_STATIC_PRGNAME);
    pWnd->SetFont(&m_fontBig);
    pWnd->SetWindowText(APP_NAME_VER);

    pWnd  = GetDlgItem(IDC_STATIC_PRGCOPYRIGHT);
    //pWnd->SetFont(&m_fontBig);

    pWnd  = GetDlgItem(IDC_EDIT_COPYRIGHT);
    pWnd->SetFont(&m_fontSmall);

    pWnd->SetWindowText("Warning: this computer program is " \
        "protected by copyright law and international treaties. " \
        "Unauthorized reproduction or distribution of this program, " \
        "or any portion of it, may result in severe civil and " \
        "criminal penalties, and will be prosecuted to the "\
        "maximum extent possible under the law.");

    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    pWnd  = GetDlgItem(IDC_EDIT_RT_PATH);
    pWnd->SetWindowText(pMainDlg->getRTPath());

    return TRUE;
}

BOOL CAboutDlg::DestroyWindow() 
{
    m_fontBig.DeleteObject();
    m_fontSmall.DeleteObject();

    return CDialog::DestroyWindow();
}

cgemK3Dlg::cgemK3Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(cgemK3Dlg::IDD, pParent)
	, m_sTextFromHost(_T(""))
    , m_pDrv(NULL)
    , m_pPropSheet(NULL)
    , m_pPropARAMSSheet(NULL)
    , m_bPauseLog(false)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void cgemK3Dlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_TEXT_FROM_HOST, m_sTextFromHost);
    DDX_Control(pDX, IDC_LIST_ACTIVITY_LOG, m_LogWnd);
    DDX_Control(pDX, IDC_STATIC_COMM_STATE, m_CommStateWnd);
    DDX_Control(pDX, IDC_STATIC_SPOOL_STATE, m_SpoolStateWnd);
    DDX_Control(pDX, IDC_STATIC_CONTROL_STATE, m_ControlStateWnd);
    DDX_Control(pDX, IDC_STATIC_PROCESS_STATE, m_ProcessStateWnd);
    DDX_Control(pDX, IDC_STATIC_ARAMS_STATE, m_ARAMSStateWnd);
    DDX_Control(pDX, IDC_BUTTON_PAUSE_RESUME_LOG, m_btnPauseLog);
    DDX_Control(pDX, IDC_STATIC_ACTIVITY_LOG, m_wndActivityLog);
}

BEGIN_MESSAGE_MAP(cgemK3Dlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
    ON_WM_TIMER()
    ON_WM_CLOSE()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_ENABLE_DISABLE_LINK, OnButtonEnableDisableLink)
	ON_BN_CLICKED(IDC_BUTTON_GO_REMOTE_LOCAL, OnButtonGoRemoteLocal)
	ON_BN_CLICKED(IDC_BUTTON_GO_OFFLINE_ONLINE, OnButtonGoOfflineOnline)
	ON_BN_CLICKED(IDC_BUTTON_ACK_TEXT_MSG, OnButtonAckTextMsg)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_TEXT_MSG, OnButtonClearTextMsg)
	ON_BN_CLICKED(IDC_BUTTON_CHANGE_ARAMS_STATE, OnButtonChangeAramsState)
	ON_BN_CLICKED(IDC_BUTTON_PAUSE_RESUME_LOG, OnButtonPauseResumeLog)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_LOG, OnButtonClearLog)
	ON_BN_CLICKED(IDC_BUTTON_LOG_FILTERS, OnButtonLogFilters)
    ON_COMMAND(ID_FILE_OPERMODE, OnFileAdminMode)
    ON_COMMAND(ID_FILE_ADMINMODE, OnFileAdminMode)
    ON_COMMAND(ID_FILE_EXIT, OnFileExit)
    ON_COMMAND(ID_TOOLS_DATETIME, OnToolsDateTime)
    ON_COMMAND(ID_TOOLS_PROCESSPROGRAMS, OnToolsProcessPrograms)
    ON_COMMAND(ID_TOOLS_DATASET, OnToolsDataset)
    ON_COMMAND(ID_TOOLS_DATACOLLECTION, OnToolsDataCollection)
    ON_COMMAND(ID_TOOLS_ALARMS, OnToolsAlarms)
    ON_COMMAND(ID_TOOLS_TEXTSERVICES, OnToolsTextServices)
    ON_COMMAND(ID_TOOLS_ARAMS, OnToolsArams)
    ON_COMMAND(ID_TOOLS_OPTIONS, OnToolsOptions)
    ON_COMMAND(ID_HELP_USERMANUAL, OnHelpUserManual)
    ON_COMMAND(ID_HELP_SPECIFICATION, OnHelpSpecification)
    ON_COMMAND(ID_HELP_ABOUT, OnHelpAbout)
    ON_MESSAGE(WM_TERMINALMESSAGE, OnTerminalMessage)
    ON_BN_CLICKED(IDOK, OnButtonOk)
END_MESSAGE_MAP()

BOOL cgemK3Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

    // Add "Stay on top..." menu item to system menu.

    // IDM_STAYONTOP must be in the system command range.
    ASSERT((IDM_STAYONTOP & 0xFFF0) == IDM_STAYONTOP);
    ASSERT(IDM_STAYONTOP < 0xF000);

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
        pSysMenu->AppendMenu(MF_SEPARATOR);
        pSysMenu->AppendMenu(MF_STRING, IDM_STAYONTOP, "Always On &Top");

		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);		// Set big icon
	SetIcon(m_hIcon, TRUE);		// Set small icon

    SetWindowText(APP_NAME);
	
    addToolBar();
    addStateIcons();

    char szCurDir[MAX_PATH + 1] = {0};
    LPTSTR lpszVal = ((GetEnvironmentVariable("CGEM_K3_PATH", 
        szCurDir, MAX_PATH) > 0) ? szCurDir : NULL); 

    if(lpszVal == NULL)
    {
        //the environment variable does not exist, 
        //set the path string to current directory.
        _getcwd(szCurDir, MAX_PATH);
    }

    m_sBasePath = szCurDir;

    //Create RT (RunTime) path string
    strcat(szCurDir, "\\ecfg\\kalos3");
    m_sRTPath = szCurDir;
    
    //Create LogFile path string
    m_sLogFileName = szCurDir;
    m_sLogFileName += "\\equipLog\\cgemK3.log";

    readLogInfo(m_sRTPath.c_str());

    initLog();
    if(initGEM())
    {
        m_bIsAdminMode = true;
        OnFileAdminMode();
    }
    else
    {
        viewerOnly();
    }
			
	return TRUE;  // return TRUE  unless you set the focus to a control
}

BOOL cgemK3Dlg::DestroyWindow() 
{
    return CDialog::DestroyWindow();
}

void cgemK3Dlg::OnOK()
{
    int iRet = AfxMessageBox("Are you sure you want to exit the application?",
        MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2);

    if(iRet == IDYES)
    {
        terminate();
        CDialog::OnOK();
    }
}

void cgemK3Dlg::OnClose()
{
    OnOK();
}

void cgemK3Dlg::OnCancel()
{
    //OnOK();
}

void cgemK3Dlg::OnButtonOk()
{

}

void cgemK3Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
    else if ((nID & 0xFFF0) == IDM_STAYONTOP)
    {
        OnStayOnTop();
    }
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

void cgemK3Dlg::StayOnTop(BOOL bTopmost) const
{	
    CRect rect;

    // get the current window size and position
    GetWindowRect(rect);

    // now change the size, position, and Z order 
    // of the window.
    if (bTopmost)
    {
        ::SetWindowPos(m_hWnd, HWND_TOPMOST, 
            rect.left,	rect.top, rect.Width(), 
            rect.Height(), SWP_SHOWWINDOW);
    }
    else
    {
        ::SetWindowPos(m_hWnd, HWND_NOTOPMOST,
            rect.left, rect.top, rect.Width(), 
            rect.Height(), SWP_SHOWWINDOW);
    }
}

void cgemK3Dlg::OnStayOnTop()
{
    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        UINT state = pSysMenu->GetMenuState(IDM_STAYONTOP, MF_BYCOMMAND);
        ASSERT(state != 0xFFFFFFFF);

        if (state & MF_CHECKED)
        {
            pSysMenu->CheckMenuItem(IDM_STAYONTOP, MF_UNCHECKED | MF_BYCOMMAND);
            StayOnTop(FALSE);
        }
        else
        {
            pSysMenu->CheckMenuItem(IDM_STAYONTOP, MF_CHECKED | MF_BYCOMMAND);
            StayOnTop(TRUE);
        }
    }
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.
void cgemK3Dlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, 
            reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display 
// while the user drags the minimized window.
HCURSOR cgemK3Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void cgemK3Dlg::OnButtonEnableDisableLink()
{
    eCGLinkState LinkState = m_pDrv->getLinkState();
    eCGStateErr ret;
    CString sButtonCaption;

    if (LinkState == cgLinkEnabledComm ||
        LinkState == cgLinkEnabledNotComm)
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
        SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE_LINK, sButtonCaption);
    }
    else
    {
        m_log.add(Errr, "MDLG", CGStatesDesc::getStateErrDesc(ret));
    }	
}

void cgemK3Dlg::OnButtonGoRemoteLocal()
{
    eCGControlState ControlState = m_pDrv->getControlState();
    eCGStateErr ret;

    if (ControlState == cgOnlineLocal)
    {
        ret = m_pDrv->goRemote();
    }
    else
    {
        ret = m_pDrv->goLocal();
    }

    if (ret != cgSE_OK)
    {
        m_log.add(Errr, "MDLG", CGStatesDesc::getStateErrDesc(ret));
    }
}

void cgemK3Dlg::OnButtonGoOfflineOnline()
{
    eCGControlState ControlState = m_pDrv->getControlState();
    eCGStateErr ret;

    if (ControlState == cgOnlineLocal  || 
        ControlState == cgOnlineRemote || 
        ControlState == cgHostOffline)
    {
        ret = m_pDrv->goOffline();
    }
    else
    {
        ret = m_pDrv->goOnline();
    }

    if (ret != cgSE_OK)
    {
        m_log.add(Errr, "MDLG", CGStatesDesc::getStateErrDesc(ret));
    }
}

void cgemK3Dlg::OnButtonAckTextMsg()
{
    if(m_pDrv->isTerminalTextReceived())
    {
        try 
        {
            eSMStat ret = m_pDrv->sendTerminalTextMsgAck();
            if (ret == SM_OK)
            {
                GetDlgItem(IDC_BUTTON_ACK_TEXT_MSG)->EnableWindow(FALSE);	
                m_log.add(Info, "MDLG", "Text message acknowledge send OK");
            }
            else if(ret == SM_SPOOLED)
            {
                m_log.add(Info, "MDLG", 
                    "Text message acknowledge send is spooled");
            }
            else
            {
                std::string sErrDesc;
                format(sErrDesc, "Text message acknowledge error: %s", 
                    CGStatesDesc::getSMStatDesc(ret));
                m_log.add(Errr, "MDLG", sErrDesc.c_str());
            }
        }
        catch(CGEMErr& E)
        {
            m_log.add(Errr, "MDLG", E.what());
        }
    }
}

void cgemK3Dlg::OnButtonClearTextMsg()
{
    if(m_pDrv->isTerminalTextReceived())
    {
        CString sMsg;
        sMsg.Format("Are you sure you want to clear the text message,"
            " received from the Host without acknowledge?");

        int iRet = AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2);

        if (iRet == IDYES)
        {
            m_sTextFromHost.Empty();
            GetDlgItem(IDC_BUTTON_CLEAR_TEXT_MSG)->EnableWindow(FALSE);	
            GetDlgItem(IDC_BUTTON_ACK_TEXT_MSG)->EnableWindow(FALSE);	
            m_pDrv->terminalTextRecognized();
        }
    }
    else
    {
        m_sTextFromHost.Empty();
        GetDlgItem(IDC_BUTTON_CLEAR_TEXT_MSG)->EnableWindow(FALSE);	
    }

    UpdateData(FALSE);
}

void cgemK3Dlg::OnButtonChangeAramsState()
{
	ARAMSStateDlg dlg;
    
    if(dlg.DoModal() == IDOK)
    {
        const char* pszReqCode = dlg.getSelectedARAMSCode();
        try
        {
            std::string sEqCode;
            if(m_pDrv->k3_getARAMSCode(pszReqCode, sEqCode))
            {
                DowntimeData dt;
                dt.m_sDowntimeData = dlg.getSelectedComment();

                if(!m_pDrv->getARAMS()->switchTo(sEqCode.c_str(), 
                    false, dlg.getSelectedSymptomID(), 
                    dlg.getSelectedSymptomText(), &dt, true))
                {
                    AfxMessageBox("The request to change ARAMS state is denied.\n\r" 
                        "Equipment refuses to change state!", MB_ICONERROR);
                }
            }
            else
            {
                AfxMessageBox("The request to change ARAMS state is denied.\n\r"
                    "Production criteria is not satisfied!", MB_ICONERROR);            
            }
        }
        catch (CGEMErr& GErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error in k3_getARAMSCode() function: %s",
                GErr.what());
            m_log.add(Errr, "MDLG", sErrDesc.c_str());
        }
    }
}

void cgemK3Dlg::OnButtonPauseResumeLog()
{
    CString sLable;
    m_btnPauseLog.GetWindowText(sLable);
    if (sLable == "&Pause log")
    {
        m_bPauseLog = true;
        m_btnPauseLog.SetWindowText("R&esume log");
        m_wndActivityLog.SetWindowText("Activity log - PAUSED");
    }
    else
    {   
        m_bPauseLog = false;
        m_btnPauseLog.SetWindowText("&Pause log");
        m_wndActivityLog.SetWindowText("Activity log");
    }
}

void cgemK3Dlg::OnButtonClearLog()
{
    if(m_LogWnd.GetItemCount())
    {
        int iRet = AfxMessageBox("Are you sure you want to clear the log?",
            MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2);

        if(iRet == IDYES)
        {
            m_LogWnd.DeleteAllItems();
        }
    }
    else
    {
        AfxMessageBox("Nothing to clear, the log is empty.");
    }
}

void cgemK3Dlg::OnButtonLogFilters()
{
    
}

void cgemK3Dlg::OnFileAdminMode()
{
    CWnd* pWnd = GetDlgItem(IDC_STATIC_ARAMS);

    CRect rect_small;
    pWnd->GetWindowRect(&rect_small);

    CRect rect_wnd;
    GetWindowRect(&rect_wnd);

    static int height_diff = rect_wnd.bottom - rect_small.bottom - 13;

    bool bIsChanged = false;
    if (!m_bIsAdminMode)
    {
        PassDlg dlg;
        if (dlg.DoModal() == IDOK)
        {
            enableControls();
            rect_wnd.bottom += height_diff;
            bIsChanged = true;
        }
    }
    else
    {
        disableControls();
        rect_wnd.bottom -= height_diff;
        bIsChanged = true;
    }

    if (bIsChanged)
    {
        MoveWindow(rect_wnd);
        m_bIsAdminMode = !m_bIsAdminMode;

        if (m_bIsAdminMode)
        {
            GetMenu()->GetSubMenu(0)->ModifyMenu(0, MF_BYPOSITION | MF_STRING,
                ID_FILE_ADMINMODE, "Switch to &Operator Mode\tCtrl+A");
        }
        else
        {
            GetMenu()->GetSubMenu(0)->ModifyMenu(0, MF_BYPOSITION | MF_STRING, 
                ID_FILE_ADMINMODE, "Switch to &Admin Mode\tCtrl+A");
        }
    }
}

void cgemK3Dlg::OnFileExit()
{
    OnOK();
}

void cgemK3Dlg::OnToolsDateTime()
{
    DateTimeDlg dlg;
    dlg.DoModal();
}

void cgemK3Dlg::OnToolsProcessPrograms()
{
    PPDlg dlg;
    dlg.DoModal();
}

void cgemK3Dlg::OnToolsDataset()
{
    DSDlg dlg;
    dlg.DoModal();
}

void cgemK3Dlg::OnToolsDataCollection()
{
    DBDlg dlg;
    dlg.DoModal();
}

void cgemK3Dlg::OnToolsAlarms()
{
    AlarmsDlg dlg;
    dlg.DoModal();
}

void cgemK3Dlg::OnToolsTextServices()
{
    TextDlg dlg;
    dlg.DoModal();
}

void cgemK3Dlg::OnToolsArams()
{
    if (!m_pPropARAMSSheet)
    {
        m_pPropARAMSSheet = new PropARAMSSheet(CString(APP_NAME) + " ARAMS info", 
            this);
    }
    m_pPropARAMSSheet->DoModal();
}

void cgemK3Dlg::OnToolsOptions()
{
    if (!m_pPropSheet)
    {
        m_pPropSheet = new PropSheet(CString(APP_NAME) + " options", this);
    }
    m_pPropSheet->DoModal();
}

void cgemK3Dlg::OnHelpUserManual()
{
    CString strError = "On-line help is not available on this system.\n";

    std::string sUMDoc = m_sBasePath + "/" + APP_USER_MANUAL_DOC;
    int hInst = (int)ShellExecute(NULL, "open",  sUMDoc.c_str(), 
        "", "", SW_SHOWNORMAL);

    if (hInst <= 32)
    {
        AfxMessageBox(strError + APP_USER_MANUAL_DOC + 
            " is not found or can not be opened!", MB_ICONERROR);
    }
}

void cgemK3Dlg::OnHelpSpecification()
{
    CString strError = "On-line help is not available on this system.\n";

    std::string sGSDoc = m_sBasePath + "/" + APP_SPEC_DOC;

    int hInst = (int)ShellExecute(NULL, "open",  sGSDoc.c_str(), 
        "", "", SW_SHOWNORMAL);

    if (hInst <= 32)
    {
        AfxMessageBox(strError + APP_SPEC_DOC + 
            " is not found or can not be opened!", MB_ICONERROR);
    }
}

void cgemK3Dlg::OnHelpAbout()
{
    CAboutDlg dlgAbout;
    dlgAbout.DoModal();   
}

LRESULT cgemK3Dlg::OnTerminalMessage(WPARAM wParam, LPARAM lParam)
{
    m_sTextFromHost = m_pDrv->getTerminalTextMessage();

    if(m_sTextFromHost.IsEmpty())
    {
        GetDlgItem(IDC_BUTTON_ACK_TEXT_MSG)->EnableWindow(FALSE);
        GetDlgItem(IDC_BUTTON_CLEAR_TEXT_MSG)->EnableWindow(FALSE);
    }
    else
    {
        GetDlgItem(IDC_BUTTON_ACK_TEXT_MSG)->EnableWindow(TRUE);
        GetDlgItem(IDC_BUTTON_CLEAR_TEXT_MSG)->EnableWindow(TRUE);
    }
    UpdateData(FALSE);

    return 0;
}

void cgemK3Dlg::OnTimer(UINT nIDEvent)
{
    if(nIDEvent == LOG_TIMER && !m_bPauseLog)
    {
        std::list<LogItem*> lstLog;
        m_log.get(lstLog);

        std::list<LogItem*>::iterator iter;
        for(iter = lstLog.begin(); iter != lstLog.end(); ++iter)
        {
            LogItem* pLogItem = (*iter);

            if(getLogInfo().m_bSLEnable)
            {
                outputToLogWnd(pLogItem);
            }

            if(getLogInfo().m_bFLEnable)
            {
                outputToFile(pLogItem);
            }
        }
        m_log.free(lstLog);
    }
    else if(nIDEvent == STATES_TIMER)
    {
        refreshStates();
    }

    CDialog::OnTimer(nIDEvent);
}

void cgemK3Dlg::outputToLogWnd(LogItem* pLogItem)
{
    assert(pLogItem != NULL);
    unsigned int uiMaxLines = getLogInfo().m_uiSLMaxLines;

    //this provides ring property of m_Log window
    unsigned int nCount = m_LogWnd.GetItemCount();
    if(nCount >= uiMaxLines)
    {
        while (nCount >= uiMaxLines)
        {
            m_LogWnd.DeleteItem(0);
            nCount--;
        }
    }

    LVITEM lvi;

    // Insert the "Date/Time" item
    lvi.mask =  LVIF_TEXT;
    lvi.iItem = nCount;
    lvi.iSubItem = 0;

    lvi.pszText = pLogItem->szTimeStamp;
    m_LogWnd.InsertItem(&lvi);

    // Set sub-item "Type"
    lvi.iSubItem = 1;
    lvi.pszText = (char*)LogCollector::getLogTypeDesc(pLogItem->type);
    m_LogWnd.SetItem(&lvi);

    // Set sub-item "From"
    lvi.iSubItem = 2;
    lvi.pszText = pLogItem->szFrom;
    m_LogWnd.SetItem(&lvi);

    // Set sub-item "Msg"
    lvi.iSubItem = 3;
    lvi.pszText = pLogItem->szMsg;
    m_LogWnd.SetItem(&lvi);

    // Ensure that the last item is visible.
    nCount = m_LogWnd.GetItemCount();
    if (nCount > 0)
    {
        m_LogWnd.EnsureVisible(nCount - 1, FALSE);
    }    
}

void cgemK3Dlg::outputToFile(LogItem* pLogItem)
{
    assert(pLogItem != NULL);

    std::string sData;
    format(sData, "%s\t%s\t%s\t\t%s\n", 
        pLogItem->szTimeStamp,
        LogCollector::getLogTypeDesc(pLogItem->type),
        pLogItem->szFrom,
        pLogItem->szMsg);

    try
    {
        if (File::getSize(m_sLogFileName.c_str()) < 
            (long)getLogInfo().m_uiFLMaxSize * 1000)
        {
            File file(m_sLogFileName.c_str(), "ab");
            file.write(sData.c_str(), sData.size(), 1);
        }
        else
        {
            if(getLogInfo().m_bFLOverwrite)
            {
                std::fstream fi;
                fi.open(m_sLogFileName.c_str(), std::ios_base::in);
                std::stringbuf sb;
                fi >> &sb;
                fi.close();

                std::string data = sb.str();
                
                /*
                //load file into std::string
                std::ifstream ar(m_sLogFileName.c_str(), 
                    std::ios::in|std::ios::binary);

                std::istreambuf_iterator<char> begin(ar), end;
                std::string data(begin, end);
                */

                size_t dataSize = data.size();
                size_t dataOffset = 0;

                while ((dataSize - dataOffset) >
                        getLogInfo().m_uiFLMaxSize * 1000)
                {
                    std::string::size_type pos = data.find("\n", dataOffset);
                    if(pos == std::string::npos)
                    {
                        break;
                    }
                    dataOffset = pos + 1; //because "\n" is 1 char
                }

                File file(m_sLogFileName.c_str(), "wb");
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
                format(sTmpFileName, "%s\\equipLog\\cgemK3_%s%02d.log", 
                    m_sRTPath.c_str(), buf, (iSault++)%32);

                File::rename(m_sLogFileName.c_str(), sTmpFileName.c_str());

                File file(m_sLogFileName.c_str(), "wb");
                file.write(sData.c_str(), sData.size(), 1);
            }   
        }
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void cgemK3Dlg::initLog()
{
    DWORD dwExStyle = m_LogWnd.GetExtendedStyle();
    m_LogWnd.SetExtendedStyle(dwExStyle | 
        LVS_EX_FULLROWSELECT);

    CRect rect;
    m_LogWnd.GetClientRect(&rect);
    int nColInterval = rect.Width()/32;

    m_LogWnd.InsertColumn(0, _T("Date/Time"), LVCFMT_LEFT, nColInterval * 7);
    m_LogWnd.InsertColumn(1, _T("Type"), LVCFMT_LEFT, nColInterval * 3);
    m_LogWnd.InsertColumn(2, _T("From"), LVCFMT_LEFT, nColInterval * 3 + 7);
    m_LogWnd.InsertColumn(3, _T("Message"), LVCFMT_LEFT, nColInterval * 19);

    // Use the 3D button face color for the background.
    COLORREF crBkColor = ::GetSysColor(COLOR_3DFACE);
    m_LogWnd.SetBkColor(crBkColor);
    m_LogWnd.SetTextBkColor(crBkColor);

    //m_fontCour.CreatePointFont(70, "Courier");
    VERIFY(m_fontCour.CreateFont(
        13,                         // nHeight
        0,                          // nWidth
        0,                          // nEscapement
        0,                          // nOrientation
        FW_NORMAL,					// nWeight
        FALSE,                      // bItalic
        FALSE,                      // bUnderline
        0,                          // cStrikeOut
        ANSI_CHARSET,               // nCharSet
        OUT_DEFAULT_PRECIS,         // nOutPrecision
        CLIP_DEFAULT_PRECIS,        // nClipPrecision
        DEFAULT_QUALITY,		    // nQuality
        DEFAULT_PITCH | FF_SWISS,   // nPitchAndFamily
        "Tahoma"));                 // lpszFacename
    m_LogWnd.SetFont(&m_fontCour);

    m_LogWnd.SetItemCount(getLogInfo().m_uiSLMaxLines);

    m_nLogTimer = SetTimer(LOG_TIMER, 1, 0);
}

bool cgemK3Dlg::initGEM()
{
    bool bRet = false;
    try
    {
        std::string sCfgName = m_sRTPath;
        sCfgName += "\\cgemK3.xml";

        m_log.add(Diag, "MDLG", ">>>>Begin K3 Integrated Controller session<<<<");
        m_pDrv = K3API::getInstance(sCfgName.c_str(), 
            m_sRTPath.c_str(), &m_log, m_hWnd);

        refreshStates();
        m_nStatesTimer = SetTimer(STATES_TIMER, 1, 0);

        bRet = true;
    }
    catch (CGEMErr& GErr) 
    {
        m_log.add(Errr, "MDLG", GErr.what());
    }
    catch (std::bad_alloc)
    {
        m_log.add(Errr, "MDLG", "Memory allocation error");
    }

    return bRet;
}

void cgemK3Dlg::terminate()
{
    OnTimer(STATES_TIMER);
    KillTimer(STATES_TIMER);

    K3API::doneInstance(m_pDrv);    
    bool bWriteOK = writeLogInfo(m_sRTPath.c_str());
    if(!bWriteOK)
    {
        AfxMessageBox("Unable to store the program configuration!\n"
            "The cgemK3.ini file write error, probably read-only!", MB_ICONERROR);
    }

    m_log.add(Diag, "MDLG", ">>>>End K3 Integrated Controller session<<<<");

    OnTimer(LOG_TIMER);
    KillTimer(LOG_TIMER);

    if (m_pPropSheet)
    {
        delete m_pPropSheet;
        m_pPropSheet = NULL;
    }

    if (m_pPropARAMSSheet)
    {
        delete m_pPropARAMSSheet;
        m_pPropARAMSSheet = NULL;
    }   
}

void cgemK3Dlg::addToolBar()
{
    m_ToolBar.Create(WS_VISIBLE | WS_CHILD |
        TBSTYLE_TOOLTIPS | TBSTYLE_AUTOSIZE | TBSTYLE_FLAT ,
        CRect(0,0,0,0),this, IDB_BITMAP_TOOLBAR);

    m_ToolBar.SetBitmapSize(CSize(32, 32));
    VERIFY(m_ToolBar.AddBitmap(TLB_BUTTONS_NUM, IDB_BITMAP_TOOLBAR) != -1);

    TBBUTTON buttons[TLB_BUTTONS_NUM] = {0};
    LPCTSTR lpszStrings = "Op. Mode\0Adm. Mode\0Date/Time\0Proc.Prog.\0Data Set\0"
        "Data Coll.\0Alarms\0Text Msg.\0ARAMS\0Options\0About\0\0";

    for (int nIndex = 0; nIndex < TLB_BUTTONS_NUM; nIndex++)
    {
        buttons[nIndex].fsState = TBSTATE_ENABLED;
        buttons[nIndex].fsStyle = TBSTYLE_BUTTON;
        buttons[nIndex].dwData = 0;
        buttons[nIndex].iBitmap = nIndex;
        buttons[nIndex].idCommand = nIndex + ID_FILE_OPERMODE;
        buttons[nIndex].iString = nIndex;

    }

    VERIFY(m_ToolBar.AddButtons(TLB_BUTTONS_NUM, buttons));	
    m_ToolBar.AddStrings(lpszStrings);

    //ToolTip Creation
    m_ToolTip.Create(m_ToolBar.GetWindow(GW_CHILD));
    m_ToolBar.SetToolTips(&m_ToolTip);

    CRect r;
    TBBUTTONINFO bInfo={0};
    for (nIndex = 0; nIndex < TLB_BUTTONS_NUM; nIndex++)
    {
        m_ToolBar.GetItemRect(nIndex, &r);
        m_ToolTip.AddTool(&m_ToolBar, nIndex + IDS_OPER_MODE, &r, 
            nIndex + IDS_OPER_MODE);
   	}
    m_ToolTip.Activate(FALSE);
    m_ToolBar.AutoSize();
    m_ToolBar.SetIndent(10);
}

void cgemK3Dlg::addStateIcons()
{
    // Icons init
    m_iconGreen = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_GREEN));

    m_iconYellow = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_YELLOW));

    m_iconRed = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_RED));

    m_iconLRed = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_LRED));

    m_iconBlue = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_BLUE));

    m_iconGrey = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_GREY));

    m_StaticIconLink.Create(_T("link"), 
        WS_CHILD|WS_VISIBLE|SS_ICON|SS_CENTERIMAGE, 
        CRect(0,0,0,0), this);

    m_StaticIconSpool.Create(_T("spool"), 
        WS_CHILD|WS_VISIBLE|SS_ICON|SS_CENTERIMAGE, 
        CRect(0,0,0,0), this);

    m_StaticIconARAMS.Create(_T("ARAMS"), 
        WS_CHILD|WS_VISIBLE|SS_ICON|SS_CENTERIMAGE, 
        CRect(0,0,0,0), this);

    setLightPos(m_CommStateWnd, m_StaticIconLink);
    setLightPos(m_SpoolStateWnd, m_StaticIconSpool);
    setLightPos(m_ARAMSStateWnd, m_StaticIconARAMS);
    
    setLinkLight(RedLight);
    setSpoolLight(GreenLight);
    setARAMSLight(GreenLight);
}

void cgemK3Dlg::setLightPos(CStatic& wnd, CStatic& light)
{
    RECT abs;
    GetWindowRect(&abs);

    RECT clnt;
    GetClientRect(&clnt);

    int iVerticalDiff = (abs.bottom - abs.top)  - clnt.bottom;

    RECT absCoord;
    RECT clntCoord;
    RECT relCoord;

    wnd.GetWindowRect(&absCoord);
    wnd.GetClientRect(&clntCoord);

    relCoord.left = absCoord.left - abs.left;
    relCoord.top  = absCoord.top - abs.top - iVerticalDiff;
    relCoord.right = relCoord.left + clntCoord.right;

    light.MoveWindow(relCoord.right - 20, relCoord.top + 5, 16, 16);
    light.Invalidate();
}

void cgemK3Dlg::enableControls()
{
    for (int i = 0; i < TLB_BUTTONS_NUM; ++i)
    {
        BOOL bState = m_ToolBar.SetState(ID_FILE_OPERMODE + i, 
            TBSTATE_ENABLED);

        GetMenu()->GetSubMenu(1)->EnableMenuItem(i, 
            MF_BYPOSITION | MF_ENABLED);
    }

    m_ToolBar.SetState(ID_FILE_ADMINMODE, TBSTATE_HIDDEN);

    GetMenu()->GetSubMenu(0)->EnableMenuItem(1, 
        MF_BYPOSITION | MF_ENABLED);

    GetDlgItem(IDC_BUTTON_CHANGE_ARAMS_STATE)->EnableWindow(TRUE);
}

void cgemK3Dlg::disableControls()
{
    for (int i = 0; i < TLB_BUTTONS_NUM; ++i)
    {
        BOOL bState = m_ToolBar.SetState(ID_FILE_OPERMODE + i,
            TBSTATE_HIDDEN);

        GetMenu()->GetSubMenu(1)->EnableMenuItem(i, 
            MF_BYPOSITION | MF_DISABLED | MF_GRAYED);
    }
    m_ToolBar.SetState(ID_FILE_ADMINMODE, TBSTATE_ENABLED);
    m_ToolBar.SetState(ID_HELP_ABOUT, TBSTATE_ENABLED);

    GetMenu()->GetSubMenu(0)->EnableMenuItem(1, 
        MF_BYPOSITION | MF_DISABLED | MF_GRAYED);

    GetDlgItem(IDC_BUTTON_CHANGE_ARAMS_STATE)->EnableWindow(FALSE);
}

void cgemK3Dlg::viewerOnly()
{
    //disable all controls
    disableControls();

    //switch to admin is disabled
    m_ToolBar.SetState(ID_FILE_ADMINMODE, TBSTATE_HIDDEN);

    GetDlgItem(IDC_BUTTON_ENABLE_DISABLE_LINK)->EnableWindow(FALSE);
    GetDlgItem(IDC_BUTTON_GO_REMOTE_LOCAL)->EnableWindow(FALSE);
    GetDlgItem(IDC_BUTTON_GO_OFFLINE_ONLINE)->EnableWindow(FALSE);
    
    GetDlgItem(IDC_BUTTON_PAUSE_RESUME_LOG)->EnableWindow(FALSE);
    GetDlgItem(IDC_BUTTON_CLEAR_LOG)->EnableWindow(FALSE);
    
    GetMenu()->GetSubMenu(0)->EnableMenuItem(0, 
        MF_BYPOSITION | MF_DISABLED | MF_GRAYED);    
}

void cgemK3Dlg::setLinkLight(eLightType type)
{
    if (type == GreenLight)
    {
        m_StaticIconLink.SetIcon(m_iconGreen);
    }
    else if (type == YellowLight)
    {
        m_StaticIconLink.SetIcon(m_iconYellow);
    }
    else
    {
        m_StaticIconLink.SetIcon(m_iconRed);
    }

    m_StaticIconLink.ShowWindow(SW_SHOW);
    m_StaticIconLink.Invalidate();
}

void cgemK3Dlg::setSpoolLight(eLightType type)
{
    if (type == GreenLight)
    {
        m_StaticIconSpool.SetIcon(m_iconGreen);
    }
    else if (type == YellowLight)
    {
        m_StaticIconSpool.SetIcon(m_iconYellow);
    }
    else
    {
        m_StaticIconSpool.SetIcon(m_iconRed);
    }

    m_StaticIconSpool.ShowWindow(SW_SHOW);
    m_StaticIconSpool.Invalidate();
}

void cgemK3Dlg::setARAMSLight(eLightType type)
{
    if (type == GreenLight)
    {
        m_StaticIconARAMS.SetIcon(m_iconGreen);
    }
    else if (type == YellowLight)
    {
        m_StaticIconARAMS.SetIcon(m_iconYellow);
    }
    else if (type == RedLight)
    {
        m_StaticIconARAMS.SetIcon(m_iconRed);
    }
    else if (type == LRedLight)
    {
        m_StaticIconARAMS.SetIcon(m_iconLRed);
    }
    else if (type == BlueLight)
    {
        m_StaticIconARAMS.SetIcon(m_iconBlue);
    }
    else
    {
        m_StaticIconARAMS.SetIcon(m_iconGrey);
    }

    m_StaticIconARAMS.ShowWindow(SW_SHOW);
    m_StaticIconARAMS.Invalidate();
}

void cgemK3Dlg::refreshStates()
{
    if(!m_pDrv)
    {
        return;
    }

    //refresh link state if needed/changed
    static eCGLinkState prevLinkState = cgLinkUndef;
    eCGLinkState LinkState = m_pDrv->getLinkState();
    if(prevLinkState == cgLinkUndef || 
       LinkState != prevLinkState)
    {
        SetDlgItemText(IDC_STATIC_COMM_STATE, 
            CGStatesDesc::getLinkStateDesc(LinkState));

        if (LinkState == cgLinkDisabled)
        {
            SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE_LINK, 
                _T("&Enable Link"));
            setLinkLight(RedLight);
        }
        else if (LinkState == cgLinkEnabledNotComm)
        {
            SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE_LINK,
                _T("&Disable Link"));
            setLinkLight(YellowLight);
        }
        else
        {
            SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE_LINK,
                _T("&Disable Link"));
            setLinkLight(GreenLight);
        }

        prevLinkState = LinkState;
    }

    //refresh control state if needed/changed
    static eCGControlState prevControlState = cgCntlPowerOn;
    eCGControlState ControlState = m_pDrv->getControlState();
    if(prevControlState == cgCntlPowerOn || 
        ControlState != prevControlState)
    {
        SetDlgItemText(IDC_STATIC_CONTROL_STATE, 
            CGStatesDesc::getControlStateDesc(ControlState));   

        if(ControlState == cgEquipOffline)
        {
            GetDlgItem(IDC_BUTTON_GO_REMOTE_LOCAL)->EnableWindow(FALSE);
            SetDlgItemText(IDC_BUTTON_GO_OFFLINE_ONLINE, _T("Go O&nline"));
            SetWindowText("cgemK3 - Equip. Off.");
        }
        else if(ControlState == cgAttemptOnline)
        {
            // No Action this is a substate of Off-Line 
            // CGEM will make another transition after the request
            // to go online is either accepted or rejected.
        }
        else if(ControlState == cgHostOffline)
        {
            GetDlgItem(IDC_BUTTON_GO_REMOTE_LOCAL)->EnableWindow(FALSE);
            SetDlgItemText(IDC_BUTTON_GO_OFFLINE_ONLINE,_T("Go &Offline"));

            SetWindowText("cgemK3 - Host Off.");
        }
        else if(ControlState == cgOnlineLocal)  
        {
            GetDlgItem(IDC_BUTTON_GO_REMOTE_LOCAL)->EnableWindow(TRUE);
            SetDlgItemText(IDC_BUTTON_GO_REMOTE_LOCAL, _T("Go &Remote"));
            SetDlgItemText(IDC_BUTTON_GO_OFFLINE_ONLINE, _T("Go &Offline"));
            
            SetWindowText("cgemK3 - Local");
        }
        else if(ControlState == cgOnlineRemote)  
        {
            GetDlgItem(IDC_BUTTON_GO_REMOTE_LOCAL)->EnableWindow(TRUE);
            SetDlgItemText(IDC_BUTTON_GO_REMOTE_LOCAL,"Go &Local");		
            SetDlgItemText(IDC_BUTTON_GO_OFFLINE_ONLINE,_T("Go &Offline"));

            SetWindowText("cgemK3 - Remote");
        }
        else
        {
            //do nothing
        }
        prevControlState = ControlState;
    }

    //refresh spool state if needed/changed
    static eCGSpoolState prevSpoolState  = cgSpoolUndef;
    eCGSpoolState SpoolState  = m_pDrv->getSpoolState();

    if(prevSpoolState == cgSpoolUndef || 
       SpoolState != prevSpoolState)
    {
        SetDlgItemText(IDC_STATIC_SPOOL_STATE, 
            CGStatesDesc::getSpoolStateDesc(SpoolState));

        if (SpoolState == cgSpoolInactive)
        {
            setSpoolLight(GreenLight);
        }
        else
        {
            setSpoolLight(RedLight);
        }
        
        prevSpoolState = SpoolState;
    }

    //refresh process state if needed/changed
    static eTSEMState prevProcessState  = POWER_OFF;
    eTSEMState ProcessState  = m_pDrv->getCurProcessState();

    if(prevProcessState == POWER_OFF || 
        ProcessState != prevProcessState)
    {
        SetDlgItemText(IDC_STATIC_PROCESS_STATE, 
            K3API::getProcessStateDesc(ProcessState));

        prevProcessState = ProcessState;
    }

    //refresh ARAMS state if needed/changed
    static std::string sPrevARState = "N/A";

    const char* pszARCurState = m_pDrv->getARAMS()->getCurSubstateCode();
    std::string sCurARState(pszARCurState);
    sCurARState += ":";
    sCurARState += m_pDrv->getARAMS()->getCurSubstateText();
    
    if(sCurARState != sPrevARState)
    {
        SetDlgItemText(IDC_STATIC_ARAMS_STATE, sCurARState.c_str());

        eARAMSState as = ARAMSCtrl::getARAMSBasicState(pszARCurState);
        
        if(as == PRODUCTIVE)
        {
            setARAMSLight(GreenLight);
        }
        else if(as == STANDBY)
        {
            setARAMSLight(YellowLight);
        }
        else if(as == ENGINEERING)
        {
            setARAMSLight(BlueLight);
        }
        else if(as == SCHEDULED_DOWNTIME)
        {
            setARAMSLight(LRedLight);
        }
        else if(as == UNSCHEDULED_DOWNTIME)
        {
            setARAMSLight(RedLight);
        }
        else if(as == NON_SCHEDULED_TIME)
        {
            setARAMSLight(GreyLight);
        }
        else
        {
            //other states processing goes here
        }

        sPrevARState = sCurARState;
    }

}

void cgemK3Dlg::readLogInfo(const char* pszRTPath)
throw (CGEMErr)
{
    assert(pszRTPath != NULL);

    char szFULLCFG[MAX_PATH + 1];
    sprintf(szFULLCFG, "%s\\%s", pszRTPath, "cgemK3.ini");

    UINT uiEnableFileLog = GetPrivateProfileInt("FILELOG", 
        "Enable", 1, szFULLCFG);

    UINT uiMaxFileSize = GetPrivateProfileInt("FILELOG", 
        "MaxFileSize", 512, szFULLCFG);

    if(uiMaxFileSize < 4 ||
        uiMaxFileSize > 20000)
    {
        throw CGEMErr("Max log file size is incorrect,"
            " should be in [4, 20000] KB range!");
    }

    UINT uiOverwrite = GetPrivateProfileInt("FILELOG", 
        "Overwrite", 0, szFULLCFG);

    UINT uiEnableScreenLog = GetPrivateProfileInt("SCREENLOG", 
        "Enable", 1, szFULLCFG);

    UINT uiMaxLinesCount = GetPrivateProfileInt("SCREENLOG", 
        "MaxLinesCount", 10000, szFULLCFG);

    if(uiMaxLinesCount < 4 ||
        uiMaxFileSize > 20000)
    {
        throw CGEMErr("Max screen log lines count is incorrect,"
            " should be in [4, 20000] range!");
    }

    m_logInfo.m_bFLEnable = (uiEnableFileLog != 0);
    m_logInfo.m_bFLOverwrite = (uiOverwrite != 0);
    m_logInfo.m_uiFLMaxSize = uiMaxFileSize;
    m_logInfo.m_bSLEnable = (uiEnableScreenLog != 0);
    m_logInfo.m_uiSLMaxLines = uiMaxLinesCount;
}

bool cgemK3Dlg::writeLogInfo(const char* pszRTPath)
{

    bool bRet = false;

    assert(pszRTPath != NULL);

    char szFULLCFG[MAX_PATH + 1];
    sprintf(szFULLCFG, "%s\\%s", pszRTPath, "cgemK3.ini");

    char buf[10];

    sprintf(buf, "%u", m_logInfo.m_bFLEnable);
    if (WritePrivateProfileString("FILELOG", 
        "Enable", buf, szFULLCFG))
    {
        sprintf(buf, "%u", m_logInfo.m_uiFLMaxSize);
        if(WritePrivateProfileString("FILELOG", 
            "MaxFileSize", buf, szFULLCFG))
        {
            sprintf(buf, "%u", m_logInfo.m_bFLOverwrite);
            if(WritePrivateProfileString("FILELOG", 
                "Overwrite", buf, szFULLCFG))
            {
                sprintf(buf, "%u", m_logInfo.m_bSLEnable);
                if(WritePrivateProfileString("SCREENLOG", 
                    "Enable", buf, szFULLCFG))
                {
                    sprintf(buf, "%u", m_logInfo.m_uiSLMaxLines);
                    if(WritePrivateProfileString("SCREENLOG", 
                        "MaxLinesCount", buf, szFULLCFG))
                    {
                        bRet = true;
                    }
                }
            }
        }
    }
    return bRet;
}