// fasim2.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "fasim2.h"

#include "MainFrm.h"
#include "ChildFrm.h"
#include "fasim2Doc.h"

#include "fasimDef.h"

#include <DIRECT.H>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CFasim2App

BEGIN_MESSAGE_MAP(CFasim2App, CWinApp)
	//{{AFX_MSG_MAP(CFasim2App)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFasim2App construction

CFasim2App::CFasim2App()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
    m_bIsNewEqDoc = false;
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CFasim2App object

CFasim2App theApp;

/////////////////////////////////////////////////////////////////////////////
// CFasim2App initialization

BOOL CFasim2App::InitInstance()
{
//	check if fasim is already running
//	m_hEvent = CreateEvent(NULL, FALSE, FALSE, FASIM_EVENT);

//	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

    if ( GetLastError() != ERROR_ALREADY_EXISTS )
    //	Server is already started
	{

#ifdef _AFXDLL
	    Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	    Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
		SetRegistryKey(_T("Credence Systems"));

	    LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	    CMultiDocTemplate* pDocTemplate;
	    pDocTemplate = new CMultiDocTemplate(
		    IDR_FASIM2TYPE,
		    RUNTIME_CLASS(CFasim2Doc),
		    RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		    NULL);
	    AddDocTemplate(pDocTemplate);

        //Getting the current working directory
        char buffer[MAX_PATH + 1];
        _getcwd(buffer, MAX_PATH);
        m_strCurDir = buffer;


        // Init Command Collection (command.ini)
        const char* pCmdMsgFile = SetCmdMsgCfgFile();
        if (!InitCmdCollection(pCmdMsgFile))
            return TRUE;

        const char* pszLogCfgFile = GenerateOptionsFile();

        try
        {
            //m_pLogFormat = new CLogFormat(pszLogCfgFile);
            //m_pSimLogger = new SimLogger(pszLogCfgFile);
            m_pOptions = new Options(pszLogCfgFile);
        }
        catch(FAHSErr)
        {
            CString szMsg;
            szMsg.Format(_T("The \"%s\" file or a section in it not found." 
                        "\n\nDo you wish to continue?"), pszLogCfgFile);
            int nPress = AfxMessageBox(szMsg, MB_YESNO | MB_ICONWARNING);
            if (nPress == IDNO)
            { 
                //bRet = false;
                return FALSE;
            }
        }
        
	    // create main MDI Frame window
	    CMainFrame* pMainFrame = new CMainFrame;
	    if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		    return FALSE;
	    m_pMainWnd = pMainFrame;

	    // Parse command line for standard shell commands, DDE, file open
	    CCommandLineInfo cmdInfo;
	    ParseCommandLine(cmdInfo);

//	// Dispatch commands specified on the command line
//	if (!ProcessShellCommand(cmdInfo))
//		return FALSE;

	    // The main window has been initialized, so show and update it.
	    pMainFrame->ShowWindow(m_nCmdShow);

	    pMainFrame->UpdateWindow();

	    return TRUE;
    }

    AfxMessageBox("FASim application is already started!"
                  "\nOnly one instance of FASim.exe allowed!",
                    MB_OK | MB_ICONSTOP);
    return FALSE;
}

int CFasim2App::ExitInstance() 
{
	// TODO: Add your specialized code here and/or call the base class
    delete m_pCmdCollection;

/*
    try
    {
        if (m_pLogFormat->IsModified())
        {
            m_pLogFormat->setLogCfg();
        }
    }
    catch(DataErr& excErr)
    {
        CString sMsg;
        sMsg.Format(_T("Log Format Data error: %s"), excErr.what());
        AfxMessageBox(sMsg, MB_OK | MB_ICONSTOP);
    }
*/

    delete m_pOptions;
    
    //delete m_pSimLogger;


   
/*
    if (m_hMDIMenu != NULL)
		DestroyMenu(m_hMDIMenu);
	
    if (m_hMDIAccel != NULL)
		FreeResource(m_hMDIAccel);
*/
	//TODO: handle additional resources you may have added

	//CloseHandle(m_hEvent);

	//
    return CWinApp::ExitInstance();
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
void CFasim2App::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CFasim2App message handlers



void CFasim2App::OnFileNew() 
{
	// TODO: Add your command handler code here
    m_bIsNewEqDoc = true;

    bool bRet = ((CMainFrame*)m_pMainWnd)->SetNewEquipment();
    
    if (bRet)
        CWinApp::OnFileNew();
    else
        m_bIsNewEqDoc = false;
}


void CFasim2App::OnFileOpen() 
{
	// TODO: Add your command handler code here
    m_CloseWnd = NULL;
    m_bIsNewEqDoc = false;

    CWinApp::OnFileOpen();

    if (m_CloseWnd)
    {
        m_CloseWnd->SendMessage(WM_CLOSE,0,0);
        m_CloseWnd = NULL;
    }
}

//////////////////////////////////////////////////////////////////////////

bool CFasim2App::GetFlagNewEqDoc(void)
{
    return m_bIsNewEqDoc;
}

void CFasim2App::ResetFlagNewEqDoc(void)
{
    m_bIsNewEqDoc = false;
}


//////////////////////////////////////////////////////////////////////////
//  Configuration

const char* CFasim2App::GetCurDir(void) const
{
    return m_strCurDir.c_str();
}

//////////////////////////////////////////////////////////////////////////
//  Cmd Collection

//  private:    ////////////////////////////////////////////////////////////////
//  bool CFASimApp::InitCmdCollection(str strCurDir)
//
//  Description:        Command Collection Initialization.
//
//  Arguments:  IN      str strCurDir -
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
bool CFasim2App::InitCmdCollection(const char* pszCmdMsgFile)
{
    bool bRet = true;

    const char* pszConf = pszCmdMsgFile;

    if (!m_commands.Load(pszConf))
    {
        CString szMsg;
        if (m_commands.GetLoadedCmdCount() == -1)
        {
            szMsg.Format(_T("The \"%s\" file or COMMANDS section in it not found." 
                        "\n\nDo you wish to continue?"), pszCmdMsgFile);
            int nPress = AfxMessageBox(szMsg, MB_YESNO | MB_ICONWARNING);
            if (nPress == IDNO)
            { 
                bRet = false;
            }
        }
        else
        {
            szMsg.Format(_T("Parsing error in the \"%s\" file."), pszCmdMsgFile);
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


const char* CFasim2App::GetCmdMsgCfgFile() const
{
    return m_strCmdMsgFile.c_str();
}


const char* CFasim2App::SetCmdMsgCfgFile()
{
    // prepare to read configuration data from appropriate ini file
    char chCHostSimRTPath[MAX_PATH + 1];
    sprintf(chCHostSimRTPath, "%s\\%s", m_strCurDir.c_str(), CONFIG_FOLDER_NAME);
    
    //parsing HOST Simulator configuration file and add information to list
    fprintf(stdout, "Reading configuration data from %s\\%s\n", 
            chCHostSimRTPath, CMD_FILE_NAME);
    
    //Set runtime path
    m_strCmdMsgFile = chCHostSimRTPath;
    m_strCmdMsgFile += "\\";
    m_strCmdMsgFile += CMD_FILE_NAME;
    return (m_strCmdMsgFile.c_str());
}


//////////////////////////////////////////////////////////////////////////
//  Log Configuration (Color Collection, Format

//  Generate Log Configuration file name
const char* CFasim2App::GenerateOptionsFile()
{
    // prepare to read configuration data from appropriate ini file
    char chCHostSimRTPath[MAX_PATH + 1];
    sprintf(chCHostSimRTPath, "%s\\%s", m_strCurDir.c_str(), CONFIG_FOLDER_NAME);
    
    //parsing HOST Simulator configuration file and add information to list
    fprintf(stdout, "Reading configuration data from %s\\%s\n", 
            chCHostSimRTPath, OPTIONS_FILE_NAME);   //LOG_FILE_NAME);
    
    //Set runtime path
    m_strLogCfgFile = chCHostSimRTPath;
    m_strLogCfgFile += "\\";
    m_strLogCfgFile += OPTIONS_FILE_NAME;
    return (m_strLogCfgFile.c_str());
}


const char* CFasim2App::GetOptionsFile(void) const
{
    return m_strLogCfgFile.c_str();
}

void CFasim2App::SaveOptions()
{
    m_pOptions->SaveOptions();
}

//SimLogger* CFasim2App::getSimLogger()
//{
//    return NULL;    //m_pSimLogger;
//}

int CFasim2App::GetLogMaxSize()
{
    return m_pOptions->GetLogMaxSize();
}

void CFasim2App::SetLogMaxSize(int nSize)
{
    m_pOptions->SetLogMaxSize(nSize);
}

COLORREF CFasim2App::GetLogBgColor()
{
    return m_pOptions->GetLogBgColor();
}

void CFasim2App::SetLogBgColor(COLORREF rValue)
{
    m_pOptions->SetLogBgColor(rValue);
}


CHARFORMAT* CFasim2App::GetLogCharFormat()
{
    return m_pOptions->GetLogCharFormat();
}

void CFasim2App::SetLogCharFormat(CHARFORMAT* pCharFormat)
{
    m_pOptions->SetLogCharFormat(pCharFormat);
}


bool CFasim2App::GetLogPrefixFilter(LogPrefix eLogPrefix)
{
    return m_pOptions->GetLogPrefixFilter(eLogPrefix);
}

void CFasim2App::SetLogPrefixFilter(LogPrefix eLogPrefix, bool bValue)
{
    m_pOptions->SetLogPrefixFilter(eLogPrefix, bValue);
}

bool CFasim2App::GetLogTypeFilter(LogType eLogType)
{
    return m_pOptions->GetLogTypeFilter(eLogType);
}

void CFasim2App::SetLogTypeFilter(LogType eLogType, bool bFilter)
{
    m_pOptions->SetLogTypeFilter(eLogType, bFilter);
}

COLORREF CFasim2App::GetLogltColor(LogType eLogType)
{
    return m_pOptions->GetLogltColor(eLogType);
}

void CFasim2App::SetLogltColor(LogType eLogType, COLORREF rValue)
{
    m_pOptions->SetLogltColor(eLogType, rValue);
}


void CFasim2App::SetLogltColorByDesc(CString szltDesc,COLORREF rValue)
{
    LogType ltKey = SimLogger::GetLogTypeByDesc((LPCTSTR)szltDesc);
    m_pOptions->SetLogltColor(ltKey, rValue);
}


void CFasim2App::GetLogTypeDescs(CStringArray& arrStrings)
{
    m_pOptions->GetLogTypeDescs(arrStrings);
}

//////////////////////////////////////////////////////////////////////////

