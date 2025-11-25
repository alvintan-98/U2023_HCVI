//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      fasim.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    Defines the class behaviors for the application.
//
//-----------------------------------------------------------------------------


#include "stdafx.h"
#include "fasim.h"

#include "MainFrm.h"
#include "ChildFrm.h"

#include "FACmdCollection.h"

#include "gemErrors.h"

#include <DIRECT.H>

#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/parserInternals.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFASimApp

BEGIN_MESSAGE_MAP(CFASimApp, CWinApp)
	//{{AFX_MSG_MAP(CFASimApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//ON_COMMAND(ID_FILE_NEW, OnFileNew)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFASimApp construction

CFASimApp::CFASimApp()
{
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CFASimApp object

CFASimApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CFASimApp initialization

BOOL CFASimApp::InitInstance()
{
//	check if fasim is already running
	m_hEvent = CreateEvent(NULL, FALSE, FALSE, FASIM_EVENT);

//	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

    if ( GetLastError() != ERROR_ALREADY_EXISTS )
    //	Server is already started
	{
		// Standard initialization

#ifdef _AFXDLL
	    Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	    Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
		SetRegistryKey(_T("Credence Systems"));
		
        //Getting the current working directory
        char buffer[MAX_PATH + 1];
        _getcwd(buffer, MAX_PATH);
        std::string strCurDir = buffer;

        // Init Command Collection (command.ini)
        if (!InitCmdCollection(strCurDir))
            return TRUE;
        //int Count = m_commands.GetCount();

        
        // Init Host  (SMLMessages.xml)
        if (!InitHost(strCurDir))
            return TRUE;

        // To create the main window, this code creates a new frame window
	    // object and then sets it as the application's main window object.

	    CMDIFrameWnd* pFrame = new CMainFrame;
	    m_pMainWnd = pFrame;

    	// create main MDI frame window
	    if (!pFrame->LoadFrame(IDR_MAINFRAME))
		    return FALSE;

	    // try to load shared MDI menus and accelerator table
	    //TODO: add additional member variables and load calls for
	    //	additional menu types your application may need. 

	    HINSTANCE hInst = AfxGetResourceHandle();
	    m_hMDIMenu  = ::LoadMenu(hInst, MAKEINTRESOURCE(IDR_FASIMTYPE));
	    m_hMDIAccel = ::LoadAccelerators(hInst, MAKEINTRESOURCE(IDR_FASIMTYPE));

    	// The main window has been initialized, so show and update it.
	    pFrame->ShowWindow(SW_SHOWMAXIMIZED);
	    pFrame->UpdateWindow();

	    return TRUE;
    }

    AfxMessageBox("FASim application is already started!"
                  "\nOnly one instance of FASim.exe allowed!",
                    MB_OK | MB_ICONSTOP);
    return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// CFASimApp message handlers

int CFASimApp::ExitInstance() 
{
   	delete m_pCmdCollection;

    if (m_hMDIMenu != NULL)
		DestroyMenu(m_hMDIMenu);
	
    if (m_hMDIAccel != NULL)
		FreeResource(m_hMDIAccel);

	//TODO: handle additional resources you may have added

    //Clean up procedure for created CHostCfg objects
    delete m_pHostCfg;

	CloseHandle(m_hEvent);
    
	return CWinApp::ExitInstance();
}

//  private:    ////////////////////////////////////////////////////////////////
//  bool CFASimApp::InitCmdCollection(std::string strCurDir)
//
//  Description:        Command Collection Initialization.
//
//  Arguments:  IN      std::string strCurDir -
//                      The Current Directory path
//
//              OUT     N/A                   
//
//  Return Value:       bool: true if the Message (Command) Collection 
//                      Initialization.is loaded successfully and 
//                      false otherwise
//
//  Comments:           Parsing HOST Simulator configuration file and add 
//                      information to list. Function creates CFACmdCollection
//                      object.
//
///////////////////////////////////////////////////////////////////////////////
bool CFASimApp::InitCmdCollection(std::string strCurDir)
{
    bool bRet = true;

    // prepare to read configuration data from appropriate ini file
    char chCHostSimRTPath[MAX_PATH + 1];
    sprintf(chCHostSimRTPath, "%s\\%s", strCurDir.c_str(), CONFIG_FOLDER_NAME);
    
    //parsing HOST Simulator configuration file and add information to list
    fprintf(stdout, "Reading configuration data from %s\\%s\n", 
            chCHostSimRTPath, CMD_FILE_NAME);
    
    //Set runtime path
    std::string m_strRTConfigPath = chCHostSimRTPath;
    m_strRTConfigPath += "\\";
    m_strRTConfigPath += CMD_FILE_NAME;

    const char* pszConf = m_strRTConfigPath.c_str();

    if (!m_commands.Load(pszConf))
    {
        CString szMsg;
        if (m_commands.GetLoadedCmdCount() == -1)
        {
            szMsg.Format(_T("The \"%s\" file or COMMANDS section in it not found." 
                        "\n\nDo you wish to continue?"), CMD_FILE_NAME );
            int nPress = AfxMessageBox(szMsg, MB_YESNO | MB_ICONWARNING);
            if (nPress == IDNO)
            { 
                bRet = false;
            }
        }
        else
        {
            szMsg.Format(_T("Parsing error in the \"%s\" file."), CMD_FILE_NAME);
            AfxMessageBox(szMsg, MB_OK | MB_ICONSTOP);
            bRet = false;
        }
    }

    if (bRet)
    {
        m_pCmdCollection = new CFACmdCollection(&m_commands);
    }

    return bRet;
}

//  private:    ////////////////////////////////////////////////////////////////
//  bool CFASimApp::InitHost(std::string strCurDir)
//
//  Description:        SML Messages map initialization
//
//  Arguments:  IN      std::string strCurDir -
//                      The Current Directory path.
//
//              OUT     N/A                   
//
//  Return Value:       bool: true if the reply SML Messages map initialization
//                      Initialization.is accomplished successfully and 
//                      false otherwise
//
//  Comments:           Parsing HOST configuration file and add information to 
//                      CSMLMap. CHostCfg object creation.
//
///////////////////////////////////////////////////////////////////////////////
bool CFASimApp::InitHost(std::string strCurDir)
{
//    //prepare to read configuration data from appropriate xml file
    bool bRet = true;
    
    char chCHostRTPath[MAX_PATH + 1];
    sprintf(chCHostRTPath, "%s\\%s", strCurDir.c_str(), CONFIG_FOLDER_NAME);
    
    //parsing HOST configuration file and add information to CSMLMap
    fprintf(stdout, "Reading configuration data from %s\\%s\n", 
                                        chCHostRTPath, SML_FILE_NAME);
    
    //Set runtime path
    std::string m_strRTConfigFile = chCHostRTPath;
    m_strRTConfigFile += "\\";
    m_strRTConfigFile += SML_FILE_NAME;
    try
    {
        m_pHostCfg = new CHostCfg(m_strRTConfigFile);
    }
    catch(GemConfError::parse_error)
    {
        bRet = false;
        CString szMsg;
        szMsg.Format(_T("XML parsing error in the \"%s\" file!"),
                                SML_FILE_NAME);
        AfxMessageBox(szMsg, MB_OK | MB_ICONHAND);
    }
    return bRet;
}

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

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CFASimApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CFASimApp message handlers
