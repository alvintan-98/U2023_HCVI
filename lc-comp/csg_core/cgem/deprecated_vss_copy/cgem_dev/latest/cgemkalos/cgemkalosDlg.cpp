//-----------------------------------------------------------------------------
//
//  Workfile:       cgemkalosDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           5/8/2004
//
//  Author:         Armen Margaryan
//
//  Description:    cgemkalosDlg dialog window class implementation
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           5/8/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemkalos.h"
#include "cgemkalosDlg.h"
#include "WndMsg.h"
#include "DlgProxy.h"

#include "PassDlg.h"
#include "DateTimeDlg.h"
#include "PPDlg.h"
#include "PPDlg.h"
#include "DBDlg.h"
#include "TMsgDlg.h"

#include "PropSheet.h"

#include "LogFiltersDlg.h"

#include <direct.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	virtual BOOL OnInitDialog();

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

    CFont m_fontBig;
	CFont m_fontSmall;
    
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

CAboutDlg::OnInitDialog()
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
	pWnd->SetFont(&m_fontBig);
	
	pWnd  = GetDlgItem(IDC_EDIT_COPYRIGHT);
    pWnd->SetFont(&m_fontSmall);

	pWnd->SetWindowText("Warning: this computer program is " \
        "protected by copyright law and international treaties. " \
        "Unathorized reproduction or distribution of this program, " \
        "or any portion of it, may result in severe civil and " \
        "criminal penalties, and will be prosecuted to the "\
        "maximum extent possible under the law");
	

	return TRUE;
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}


BOOL CAboutDlg::DestroyWindow() 
{
	m_fontBig.DeleteObject();
    m_fontSmall.DeleteObject();
    
	return CDialog::DestroyWindow();
}


BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cgemkalosDlg dialog

IMPLEMENT_DYNAMIC(cgemkalosDlg, CDialog);

cgemkalosDlg::cgemkalosDlg(CWnd* pParent /*=NULL*/)
	: CDialog(cgemkalosDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(cgemkalosDlg)
	m_TextFromHost = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_pAutoProxy = NULL;

    m_pLogger = NULL;

    m_pPropSheet = NULL;
}

cgemkalosDlg::~cgemkalosDlg()
{
	// If there is an automation proxy for this dialog, set
	//  its back pointer to this dialog to NULL, so it knows
	//  the dialog has been deleted.
	if (m_pAutoProxy != NULL)
		m_pAutoProxy->m_pDialog = NULL;
}

void cgemkalosDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(cgemkalosDlg)
	DDX_Control(pDX, IDC_BUTTON_CLEAR_LOG, m_btnClearLog);
	DDX_Control(pDX, IDC_BUTTON_LOG_FILTERS, m_btnLogFilters);
	DDX_Control(pDX, IDC_BUTTON_PAUSE_LOG, m_btnPauseLog);
	DDX_Control(pDX, IDC_LIST_LOG, m_Log);
	DDX_Control(pDX, IDC_STATIC_SPOOLSTATE, m_SpoolStateWnd);
	DDX_Control(pDX, IDC_STATIC_COMMSTATE, m_CommStateWnd);
	DDX_Text(pDX, IDC_EDIT_TEXTFROMHOST, m_TextFromHost);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(cgemkalosDlg, CDialog)
	//{{AFX_MSG_MAP(cgemkalosDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_CLOSE()
	ON_COMMAND(ID_FILE_ADMINMODE, OnFileAdminMode)
	ON_COMMAND(ID_FILE_SETTINGS, OnFileSettings)
	ON_COMMAND(ID_FILE_EXIT, OnFileExit)
	ON_COMMAND(ID_COMMANDS_DATETIME, OnCommandsDateTime)
	ON_COMMAND(ID_COMMANDS_PROCESSPROGRAMS, OnCommandsProcessPrograms)
	ON_COMMAND(ID_COMMANDS_DB, OnCommandsDB)
	ON_COMMAND(ID_COMMANDS_TEXTMSG, OnCommandsTextMsg)
	ON_COMMAND(ID_HELP_CONTENTS, OnHelpContents)
	ON_COMMAND(ID_HELP_GEMSPECIFICATION, OnHelpGemSpecification)
	ON_COMMAND(ID_HELP_ABOUT, OnHelpAbout)
    ON_MESSAGE(WM_ADDTOLOG, OnAddToLog)
    ON_MESSAGE(WM_LINKSTATECHANGE, OnLinkStateChange)
    ON_MESSAGE(WM_CONTROLSTATECHANGE, OnControlStateChange)
    ON_MESSAGE(WM_SPOOLSTATECHANGE, OnSpoolStateChange)
    ON_MESSAGE(WM_PROCESSSTATECHANGE, OnProcessStateChange)
    ON_MESSAGE(WM_TERMINALMESSAGE, OnTerminalMessage)
	ON_BN_CLICKED(IDC_BUTTON_ENABLE_DISABLE, OnButtonEnableDisable)
	ON_BN_CLICKED(IDC_BUTTON_REMOTE_LOCAL, OnButtonRemoteLocal)
	ON_BN_CLICKED(IDC_BUTTON_ONLINE_OFFLINE, OnButtonOnlineOffline)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_TEXT, OnButtonClearText)
	ON_BN_CLICKED(IDC_BUTTON_ACKTEXT, OnButtonAcktext)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_PAUSE_LOG, OnButtonPauseLog)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_LOG, OnButtonClearLog)
	ON_BN_CLICKED(IDC_BUTTON_LOG_FILTERS, OnButtonLogFilters)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cgemkalosDlg message handlers

BOOL cgemkalosDlg::OnInitDialog()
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

	//custom initialization part
    addToolBar();
    addStateIcons();
	initLog();
	
    if (initGEM())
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

void cgemkalosDlg::OnDestroy() 
{
    CDialog::OnDestroy();

//	m_rc2kalos.done();
//    m_gem.done();
    
    if (m_pPropSheet)
	{
		delete m_pPropSheet;
		m_pPropSheet = NULL;
	}
}

void cgemkalosDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void cgemkalosDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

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

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR cgemkalosDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void cgemkalosDlg::StayOnTop(BOOL bTopmost) const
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

void cgemkalosDlg::OnStayOnTop()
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

LRESULT cgemkalosDlg::OnAddToLog(WPARAM wParam, LPARAM lParam)
{
	
    Logger::prm* pPrm = (Logger::prm*)wParam;


	static uint32 uiMaxLines = 2048;

    if (pPrm)
    {
		//this allows to provide ring property of m_Log window
		int nCount = m_Log.GetItemCount() % (uiMaxLines + 1);
		if(nCount == uiMaxLines)
		{
			m_Log.DeleteItem(0);
			nCount--;
		}

		LVITEM lvi;

		// Insert the "Date/Time" item
	    lvi.mask =  LVIF_TEXT;
	    lvi.iItem = nCount;
	    lvi.iSubItem = 0;
        
	    lvi.pszText = pPrm->szDateTime;
	    m_Log.InsertItem(&lvi);
        
        // Set subitem "From"
	    lvi.iSubItem = 1;
        lvi.pszText = (char*)pPrm->sFrom.c_str();
	    m_Log.SetItem(&lvi);

        // Set subitem "Type"
	    lvi.iSubItem = 2;
        lvi.pszText = (char*)Logger::getLogTypeDesc(pPrm->type);
	    m_Log.SetItem(&lvi);

        // Set subitem "Msg"
	    lvi.iSubItem = 3;
        lvi.pszText = (char*)pPrm->sMsg.c_str();
	    m_Log.SetItem(&lvi);
        
        delete pPrm;

		// Ensure that the last item is visible.
		nCount = m_Log.GetItemCount();
		if (nCount > 0)
		{
			m_Log.EnsureVisible(nCount - 1, FALSE);
		}

    }

	return 0;
}

LRESULT cgemkalosDlg::OnLinkStateChange(WPARAM wParam, LPARAM lParam)
{
	eCGLinkState LinkState  = *(eCGLinkState*)wParam;
	
    SetDlgItemText(IDC_STATIC_COMMSTATE, CGStatesDesc::getLinkStateDesc(LinkState));
	
    if (LinkState == cgLinkDisabled)
	{
		SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE, _T("&Enable Link"));
        setLinkLight(RedLight);
	}
	else if (LinkState == cgLinkEnabledNotComm)
	{
		SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE,_T("&Disable Link"));
		setLinkLight(YellowLight);
	}
	else
	{
		SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE,_T("&Disable Link"));
		setLinkLight(GreenLight);
	}

	return 0;
}

LRESULT cgemkalosDlg::OnControlStateChange(WPARAM wParam, LPARAM lParam)
{
    eCGControlState* pControlState  = (eCGControlState*)wParam;
	
    SetDlgItemText(IDC_STATIC_CONTROLSTATE, 
        CGStatesDesc::getControlStateDesc(*pControlState));   

    switch (*pControlState)
	{

		case cgEquipOffline:
			GetDlgItem(IDC_BUTTON_REMOTE_LOCAL)->EnableWindow(FALSE);
			SetDlgItemText(IDC_BUTTON_ONLINE_OFFLINE, _T("Go O&nline"));
			break;

		case cgAttemptOnline:
			// No Action this is a substate of Off-Line 
			// CGEM will make another transistion after the request
			// to go online is either accepted or rejected.
			break;

		case cgHostOffline:
	        GetDlgItem(IDC_BUTTON_REMOTE_LOCAL)->EnableWindow(FALSE);
    		SetDlgItemText(IDC_BUTTON_ONLINE_OFFLINE,_T("Go &Offline"));
			break;
			
		case cgOnlineLocal:
			GetDlgItem(IDC_BUTTON_REMOTE_LOCAL)->EnableWindow(TRUE);
			SetDlgItemText(IDC_BUTTON_REMOTE_LOCAL, _T("Go &Remote"));
			SetDlgItemText(IDC_BUTTON_ONLINE_OFFLINE, _T("Go &Offline"));
			break;

		case cgOnlineRemote:
			GetDlgItem(IDC_BUTTON_REMOTE_LOCAL)->EnableWindow(TRUE);
            SetDlgItemText(IDC_BUTTON_REMOTE_LOCAL,"Go &Local");		
			SetDlgItemText(IDC_BUTTON_ONLINE_OFFLINE,_T("Go &Offline"));
			break;

		default: 	
			//do nothing
			break;
	}

	return 0;
}

LRESULT cgemkalosDlg::OnSpoolStateChange(WPARAM wParam, LPARAM lParam)
{
    eCGSpoolState SpoolState  = *(eCGSpoolState*)wParam;
	
    SetDlgItemText(IDC_STATIC_SPOOLSTATE, 
        CGStatesDesc::getSpoolStateDesc(SpoolState));
	
    if (SpoolState == cgSpoolInactive)
	{
        setSpoolLight(GreenLight);
	}
	else
	{
		setSpoolLight(RedLight);
	}

	return 0;
}

LRESULT cgemkalosDlg::OnProcessStateChange(WPARAM wParam, LPARAM lParam)
{
    const char* pszProcessState = (const char*)wParam;
    SetDlgItemText(IDC_STATIC_PROCESSSTATE, pszProcessState);

	return 0;
}

LRESULT cgemkalosDlg::OnTerminalMessage(WPARAM wParam, LPARAM lParam)
{
    const char* pszMessage = (const char*)wParam;
    
    m_TextFromHost = pszMessage;
   
    UpdateData(FALSE);

    if(m_TextFromHost.GetLength() == 0)
    {
        GetDlgItem(IDC_BUTTON_ACKTEXT)->EnableWindow(FALSE);
	    GetDlgItem(IDC_BUTTON_CLEAR_TEXT)->EnableWindow(FALSE);
    }
    else
    {
        GetDlgItem(IDC_BUTTON_ACKTEXT)->EnableWindow(TRUE);
	    GetDlgItem(IDC_BUTTON_CLEAR_TEXT)->EnableWindow(TRUE);
    }

	return 0;
}

void cgemkalosDlg::addToolBar()
{
    m_ToolBar.Create(WS_VISIBLE | WS_CHILD |
					 TBSTYLE_TOOLTIPS | TBSTYLE_AUTOSIZE | TBSTYLE_FLAT,
					 CRect(0,0,0,0),this, IDB_BITMAP_TOOLBAR);

	m_ToolBar.SetBitmapSize(CSize(32, 32));
	VERIFY(m_ToolBar.AddBitmap(TLB_BUTTONS_NUM, IDB_BITMAP_TOOLBAR) != -1);
	
	TBBUTTON sepButton;
	sepButton.idCommand = 0;
	sepButton.fsStyle = TBSTYLE_SEP;
	sepButton.fsState = TBSTATE_ENABLED;
	sepButton.iString = 0;
	sepButton.iBitmap = 0;
	sepButton.dwData = 0;

	m_pTBButtons = new TBBUTTON[TLB_BUTTONS_NUM];

	LPCTSTR lpszStrings = "Date/Time\0Proc.Prog.\0GEM DB\0Text msg.\0Settings\0\0";

	
	for (int nIndex = 0; nIndex < TLB_BUTTONS_NUM; nIndex++)
	{
		m_pTBButtons[nIndex].fsState = TBSTATE_ENABLED;
		m_pTBButtons[nIndex].fsStyle = TBSTYLE_BUTTON;
		m_pTBButtons[nIndex].dwData = 0;
		m_pTBButtons[nIndex].iBitmap = nIndex;
        m_pTBButtons[nIndex].idCommand = nIndex + ID_COMMANDS_DATETIME;
		m_pTBButtons[nIndex].iString = nIndex;
		
	}
	VERIFY(m_ToolBar.AddButtons(TLB_BUTTONS_NUM, m_pTBButtons));	
	m_ToolBar.AddStrings(lpszStrings);
		
	m_ToolBar.InsertButton(4, &sepButton);
	
	delete[] m_pTBButtons;

	//ToolTip Creation
	m_ToolTip.Create(m_ToolBar.GetWindow(GW_CHILD));
	m_ToolBar.SetToolTips(&m_ToolTip);
	
	int id  = IDS_DATETIME;

    //TLB_BUTTONS_NUM + 1 since we insert a separator button before
	for (nIndex = 0; nIndex < TLB_BUTTONS_NUM + 1; nIndex++)
	{
		
		CRect r;
		m_ToolBar.GetItemRect(nIndex, &r);
		m_ToolTip.AddTool(&m_ToolBar, id, &r, nIndex + IDS_DATETIME);
		id++;
   	}
	m_ToolTip.Activate(TRUE);
	m_ToolBar.AutoSize();
	m_ToolBar.SetIndent(10);
}

void cgemkalosDlg::addStateIcons()
{
    // Icons init
	m_iconGreen = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_GREEN));

	m_iconYellow = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_YELLOW));

	m_iconRed = LoadIcon(AfxGetApp()->m_hInstance, 
        MAKEINTRESOURCE(IDI_ICON_RED));
	
    m_StaticIconLink.Create(_T("link"), 
		WS_CHILD|WS_VISIBLE|SS_ICON|SS_CENTERIMAGE, 
        CRect(0,0,0,0), this);

	m_StaticIconSpool.Create(_T("spool"), 
		WS_CHILD|WS_VISIBLE|SS_ICON|SS_CENTERIMAGE, 
        CRect(0,0,0,0), this);

	RECT abs;
	GetWindowRect(&abs);

	RECT clnt;
	GetClientRect(&clnt);
	
	int iVerticalDiff = (abs.bottom - abs.top)  - clnt.bottom;

	RECT absCoord;
	RECT clntCoord;
	RECT relCoord;
	
	//Calculating position of LinkState icon
	m_CommStateWnd.GetWindowRect(&absCoord);
	m_CommStateWnd.GetClientRect(&clntCoord);
	
	relCoord.left = absCoord.left - abs.left;
	relCoord.top  = absCoord.top - abs.top - iVerticalDiff;
	relCoord.right = relCoord.left + clntCoord.right;
	
	m_StaticIconLink.MoveWindow(relCoord.right - 20, relCoord.top + 5, 16, 16);

	//Calculating position of SpoolState icon
	m_SpoolStateWnd.GetWindowRect(&absCoord);
	m_SpoolStateWnd.GetClientRect(&clntCoord);
	
	relCoord.left = absCoord.left - abs.left;
	relCoord.top  = absCoord.top - abs.top - iVerticalDiff;
	relCoord.right = relCoord.left + clntCoord.right;
	
	m_StaticIconSpool.MoveWindow(relCoord.right - 20, relCoord.top + 5, 16, 16);

	m_StaticIconLink.Invalidate();
	m_StaticIconSpool.Invalidate();

    setLinkLight(RedLight);
    setSpoolLight(GreenLight);
    
}

void cgemkalosDlg::initLog()
{
	DWORD dwExStyle = m_Log.GetExtendedStyle();
    m_Log.SetExtendedStyle(dwExStyle | 
        LVS_EX_FULLROWSELECT);

	CRect rect;
    m_Log.GetClientRect(&rect);
    int nColInterval = rect.Width()/32;

    m_Log.InsertColumn(0, _T("Date/Time"), LVCFMT_LEFT, nColInterval * 7);
    m_Log.InsertColumn(1, _T("From"), LVCFMT_LEFT, nColInterval * 3);
    m_Log.InsertColumn(2, _T("Type"), LVCFMT_LEFT, nColInterval * 3);
    m_Log.InsertColumn(3, _T("Message"), LVCFMT_LEFT, nColInterval * 19);

	// Use the 3D button face color for the background.
	COLORREF crBkColor = ::GetSysColor(COLOR_3DFACE);
	m_Log.SetBkColor(crBkColor);
	m_Log.SetTextBkColor(crBkColor);
}

void cgemkalosDlg::setLinkLight(eLightType type)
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

void cgemkalosDlg::setSpoolLight(eLightType type)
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


bool cgemkalosDlg::initGEM()
{
    bool bRet = false;

    try
    {
        m_pLogger = new Win32Logger;

        m_pLogger->setRecieverWnd(this->m_hWnd);
        m_rc2kalos.setRecieverWnd(this->m_hWnd);
        
        //Get the current directory
        char szCurDir[MAX_PATH + 1];
        _getcwd(szCurDir, MAX_PATH);

		//Create RT (RunTime) path string
        strcat(szCurDir, "/ecfg/kalos2/");
        std::string sRTPath = szCurDir;

		//Initialize equipment controller(GEM engine) for Kalos2
        m_gem.init(sRTPath, sRTPath + "gemkalos2.xml", *m_pLogger);
		m_gem.getLog()->add(DiagL03, "MDLG", "CGEM/Kalos 2 started");
        
        //Establish bidirectional link between GEM engine and
        //equipment dependent class, so EquipCntl instance is able to 
        //process SECS messages dependent on equipment and an instance
        //of equipment dependent class is able to call GEM engine functions.
        m_gem.regRC2Instance(&m_rc2kalos);
        m_rc2kalos.regEquipCntl(&m_gem);

		//Perform initialization of equipment dependent class
        if(m_rc2kalos.init())
        {
            //Run GEM engine
            m_gem.run();    
            bRet = true;
        }
        else
        {
            m_pLogger->add(PrgError, "MDLG", "Unable to initialize " \
                "connection to KALOS");
        }
        
    }
    catch(CGEMErr& E)
    {
        if(m_pLogger)
        {
            m_pLogger->add(PrgError, "MDLG", E.what());
        }
        else
        {
            MessageBox(E.what());
        }
    }
    catch(SECSError::SECS_error& S)
    {
        if(m_pLogger)
        {
            m_pLogger->add(PrgError, "MDLG", S.ExDescription());
        }
        else
        {
            MessageBox(S.ExDescription());
        }
    }
    catch(...)
    {
        if(m_pLogger)
        {
            m_pLogger->add(PrgError, "MDLG", "Unknown error while initializing GEM");
        }
        else
        {
            MessageBox("Unknown error while initializing GEM");
        }
    }
        
    return bRet;
}

void cgemkalosDlg::enableControls()
{
    for (int i = 0; i < TLB_BUTTONS_NUM; ++i)
	{
		BOOL bState = m_ToolBar.SetState(ID_COMMANDS_DATETIME + i, 
            TBSTATE_ENABLED);

		GetMenu()->GetSubMenu(1)->EnableMenuItem(i, 
            MF_BYPOSITION | MF_ENABLED);
	}
	GetMenu()->GetSubMenu(0)->EnableMenuItem(1, 
        MF_BYPOSITION | MF_ENABLED);
}

void cgemkalosDlg::disableControls()
{
    for (int i = 0; i < TLB_BUTTONS_NUM; ++i)
	{
		BOOL bState = m_ToolBar.SetState(ID_COMMANDS_DATETIME + i,
            TBSTATE_INDETERMINATE);

		GetMenu()->GetSubMenu(1)->EnableMenuItem(i, 
            MF_BYPOSITION | MF_DISABLED | MF_GRAYED);
	}
	GetMenu()->GetSubMenu(0)->EnableMenuItem(1, 
        MF_BYPOSITION | MF_DISABLED | MF_GRAYED);
}

void cgemkalosDlg::viewerOnly()
{
    //disable all controls

    disableControls();
        
    GetDlgItem(IDC_BUTTON_ENABLE_DISABLE)->EnableWindow(FALSE);
    GetDlgItem(IDC_BUTTON_REMOTE_LOCAL)->EnableWindow(FALSE);
    GetDlgItem(IDC_BUTTON_ONLINE_OFFLINE)->EnableWindow(FALSE);

    GetDlgItem(IDC_BUTTON_PAUSE_LOG)->EnableWindow(FALSE);
    GetDlgItem(IDC_BUTTON_CLEAR_LOG)->EnableWindow(FALSE);
    GetDlgItem(IDC_BUTTON_LOG_FILTERS)->EnableWindow(FALSE);

    GetMenu()->GetSubMenu(0)->EnableMenuItem(0, 
        MF_BYPOSITION | MF_DISABLED | MF_GRAYED);    
}

// Automation servers should not exit when a user closes the UI
//  if a controller still holds on to one of its objects.  These
//  message handlers make sure that if the proxy is still in use,
//  then the UI is hidden but the dialog remains around if it
//  is dismissed.

void cgemkalosDlg::OnClose() 
{
	if (CanExit())
    {
        CDialog::OnClose();        
    }
		
}

void cgemkalosDlg::OnOK() 
{
	if (CanExit())
    {
        CDialog::OnOK();
    }
}

void cgemkalosDlg::OnCancel() 
{
	if (CanExit())
    {
        int iRet = MessageBox("Are you sure you want to exit the aplication?", 
            APP_NAME, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2);

	    if(iRet == IDYES)
	    {
			//m_pLogger->add(DiagL03, "MDLG", "CGEM/Kalos 2 stopped");

            delete m_pLogger;
			
			m_rc2kalos.done();
            m_gem.done();    
		    CDialog::OnCancel();
	    }
    }
}

BOOL cgemkalosDlg::CanExit()
{
	// If the proxy object is still around, then the automation
	//  controller is still holding on to this application.  Leave
	//  the dialog around, but hide its UI.
	if (m_pAutoProxy != NULL)
	{
		ShowWindow(SW_HIDE);
		return FALSE;
	}

	return TRUE;
}

void cgemkalosDlg::OnFileAdminMode() 
{
    CWnd* pWnd = GetDlgItem(IDC_STATIC_STATES);
	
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

void cgemkalosDlg::OnFileSettings() 
{
    if (!m_pPropSheet)
	{
		m_pPropSheet = new PropSheet(CString(APP_NAME) + " settings", this);
	}
	m_pPropSheet->DoModal();
}

void cgemkalosDlg::OnFileExit() 
{
	OnCancel();
}

void cgemkalosDlg::OnCommandsDateTime() 
{
	DateTimeDlg dlg;
    dlg.DoModal();
}

void cgemkalosDlg::OnCommandsProcessPrograms() 
{
	PPDlg dlg;
    dlg.DoModal();
	
}

void cgemkalosDlg::OnCommandsDB() 
{
    DBDlg dlg;
    dlg.DoModal();
}

void cgemkalosDlg::OnCommandsTextMsg() 
{
	TMsgDlg dlg;
    dlg.DoModal();
}

void cgemkalosDlg::OnHelpContents() 
{
	CString strError = "On-line help is not available on this system.\n\n";
	
	int hInst = (int)ShellExecute(NULL, "open",  APP_USER_MANUAL_DOC, 
		"", "", SW_SHOWNORMAL);

	if (hInst <= 32)
	{
		AfxMessageBox(strError + APP_USER_MANUAL_DOC + " is not found!");
	}
}

void cgemkalosDlg::OnHelpGemSpecification() 
{
	CString strError = "On-line help is not available on this system.\n\n";
	
	int hInst = (int)ShellExecute(NULL, "open",  APP_SPEC_DOC, 
		"", "", SW_SHOWNORMAL);

	if (hInst <= 32)
	{
		AfxMessageBox(strError + APP_SPEC_DOC + " is not found!");
	}		
	
}

void cgemkalosDlg::OnHelpAbout() 
{
	CAboutDlg dlgAbout;
    dlgAbout.DoModal();
}

void cgemkalosDlg::OnButtonEnableDisable() 
{
	eCGLinkState LinkState = m_gem.getLinkState();
    eCGStateErr ret;
    CString sButtonCaption;

	if (LinkState == cgLinkEnabledComm ||
        LinkState == cgLinkEnabledNotComm)
	{
		ret = m_gem.disableLink();
        sButtonCaption = _T("&Enable Link");
	}
	else
	{
		ret = m_gem.enableLink();
		sButtonCaption = _T("&Disable Link");
	}

    if (ret == cgSE_OK)
    {
        SetDlgItemText(IDC_BUTTON_ENABLE_DISABLE, sButtonCaption);
    }
    else
    {
        m_gem.getLog()->add(PrgError, "MDLG", 
			CGStatesDesc::getStateErrDesc(ret));
    }
}

void cgemkalosDlg::OnButtonRemoteLocal() 
{
	eCGControlState ControlState = m_gem.getControlState();
    eCGStateErr ret;

    if (ControlState == cgOnlineLocal)
	{
		ret = m_gem.goRemote();
	}
	else
	{
		ret = m_gem.goLocal();
	}

    if (ret != cgSE_OK)
    {
        m_gem.getLog()->add(PrgError, "MDLG", 
			CGStatesDesc::getStateErrDesc(ret));
    }
}

void cgemkalosDlg::OnButtonOnlineOffline() 
{
    eCGControlState ControlState = m_gem.getControlState();
    eCGStateErr ret;

    if (ControlState == cgOnlineLocal  || 
        ControlState == cgOnlineRemote || 
        ControlState == cgHostOffline)
	{
		ret = m_gem.goOffline();
	}
	else
	{
		ret = m_gem.goOnline();
	}

    if (ret != cgSE_OK)
    {
        m_gem.getLog()->add(PrgError, "MDLG", CGStatesDesc::getStateErrDesc(ret));
    }
}

void cgemkalosDlg::OnButtonClearText() 
{
    if(m_rc2kalos.isTerminalTextReceived())
    {
        CString sMsg;
        sMsg.Format("Are you sure you want to clear the text message, "\
            "received from host without acknowledge?");

        int iRet = MessageBox(sMsg, "Terminal message clear confirmation", MB_YESNO);
        if (iRet == IDYES)
        {
            m_TextFromHost.Empty();
            UpdateData(FALSE);
            GetDlgItem(IDC_BUTTON_CLEAR_TEXT)->EnableWindow(FALSE);	
            GetDlgItem(IDC_BUTTON_ACKTEXT)->EnableWindow(FALSE);	

            m_rc2kalos.terminalTextReceived();
        }
    }
    else
    {
        m_TextFromHost.Empty();
        UpdateData(FALSE);
        GetDlgItem(IDC_BUTTON_CLEAR_TEXT)->EnableWindow(FALSE);	
    }

	// Ensure that the last item is visible.
	int iLineCount = m_Log.GetItemCount();
	if (iLineCount > 0)
	{
		m_Log.EnsureVisible(iLineCount - 1, FALSE);
	}

	UpdateData(TRUE);
}

void cgemkalosDlg::OnButtonAcktext() 
{
	if(m_rc2kalos.isTerminalTextReceived())
    {
        try 
        {
			int iRet = m_gem.sendTerminalTextMsgAck();
            if (iRet == MSG_SEND_OK)
            {
				GetDlgItem(IDC_BUTTON_ACKTEXT)->EnableWindow(FALSE);	
                m_gem.getLog()->add(DiagL03, "MDLG", 
                    "Text message acknowledge send OK");
            }
			else if(iRet == MSG_SEND_NOT_ALLOWED)
			{
				m_gem.getLog()->add(DiagL03, "MDLG", 
					"Text message acknowledge send is not allowed");
			}
			else if(iRet == MSG_SEND_SPOOLED)
			{
				m_gem.getLog()->add(DiagL03, "MDLG", 
					"Text message acknowledge send is spooled");
			}
			else
			{
				m_gem.getLog()->add(PrgError, "MDLG", 
					"Text message acknowledge send error");
			}
        }
        catch(CGEMErr& E)
        {
            m_gem.getLog()->add(PrgError, "MDLG", E.what());
        }
    }
}




void cgemkalosDlg::OnButtonPauseLog() 
{
	// TODO: Add your control notification handler code here
	m_gem.getLog()->pauseOutput();


    CString sLable;
    m_btnPauseLog.GetWindowText(sLable);
    if (sLable == "&Pause log")
    {
        m_gem.getLog()->pauseOutput();

        m_btnPauseLog.SetWindowText("R&esume log");
    }
    else
    {   
        m_gem.getLog()->resumeOutput();
        
        m_btnPauseLog.SetWindowText("&Pause log");
    }
}

void cgemkalosDlg::OnButtonClearLog() 
{
	int iRet = MessageBox("Are you sure you want to clear the log?", 
            APP_NAME, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2);

	if(iRet == IDYES)
	{
	    m_Log.DeleteAllItems();
	}
	
}

void cgemkalosDlg::OnButtonLogFilters() 
{
	LogFiltersDlg dlg;

    dlg.m_chkINFO = m_pLogger->isFiltered(Info);
    dlg.m_chkWARN = m_pLogger->isFiltered(Warning);
    dlg.m_chkPERR = m_pLogger->isFiltered(PrgError);
    dlg.m_chkOERR = m_pLogger->isFiltered(OtherError);
    dlg.m_chkSERR = m_pLogger->isFiltered(SysError);
    dlg.m_chkDI01 = m_pLogger->isFiltered(DiagL01);
    dlg.m_chkDI02 = m_pLogger->isFiltered(DiagL02);
    dlg.m_chkDI03 = m_pLogger->isFiltered(DiagL03);
    dlg.m_chkDI04 = m_pLogger->isFiltered(DiagL04);
    dlg.m_chkDI05 = m_pLogger->isFiltered(DiagL05);
    
    if(dlg.DoModal() == IDOK)
    {
        dlg.m_chkINFO ? m_pLogger->addFilter(Info)       : m_pLogger->removeFilter(Info);
        dlg.m_chkWARN ? m_pLogger->addFilter(Warning)    : m_pLogger->removeFilter(Warning);
        dlg.m_chkPERR ? m_pLogger->addFilter(PrgError)   : m_pLogger->removeFilter(PrgError);
        dlg.m_chkOERR ? m_pLogger->addFilter(OtherError) : m_pLogger->removeFilter(OtherError);
        dlg.m_chkSERR ? m_pLogger->addFilter(SysError)   : m_pLogger->removeFilter(SysError);
        dlg.m_chkDI01 ? m_pLogger->addFilter(DiagL01)    : m_pLogger->removeFilter(DiagL01);
        dlg.m_chkDI02 ? m_pLogger->addFilter(DiagL02)    : m_pLogger->removeFilter(DiagL02);
        dlg.m_chkDI03 ? m_pLogger->addFilter(DiagL03)    : m_pLogger->removeFilter(DiagL03);
        dlg.m_chkDI04 ? m_pLogger->addFilter(DiagL04)    : m_pLogger->removeFilter(DiagL04);
        dlg.m_chkDI05 ? m_pLogger->addFilter(DiagL05)    : m_pLogger->removeFilter(DiagL05);
    }
}
