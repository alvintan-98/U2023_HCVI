// xtos2kph.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"

#include <process.h>

#include "robotIF.h"
#include "robotIF_impl.h"
#include "myCorbaHelper.h" // Include this after the class def, as the class def must define two variables.
#include "sharedMem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



#ifndef _STRNICMP_
#define _STRNICMP_(s1, s2) _tcsnicmp(s1, s2, _tcsclen(s1)) // sizeof must remove null terminator count
#endif


#if 1
void xtosSpoolUP(PVOID param);
#else
unsigned int xtosSpoolUP(PVOID param);
#endif

using namespace std; // For cout, cerr & cin

// Pass param class

class CParseCmdLine : public CCommandLineInfo
{
private:
	std::string m_Mutex;
	std::string m_bridgeID;
	std::string m_orbIOR;

	enum NEXT_CMD_IS {
		NEXT_IS_NONE,
		NEXT_IS_MUTEX,
		NEXT_IS_BRIDGE_ID
	};

	int _nextIs;

public:
	CParseCmdLine(void);
	virtual void ParseParam(LPCTSTR szParam, BOOL bFlag, BOOL bLast);

	LPCTSTR mutex(void) { return m_Mutex.c_str();}
	LPCTSTR bridgeID(void) { return m_bridgeID.c_str();}
	LPCTSTR orbIOR(void) { return m_orbIOR.c_str();}
};

CParseCmdLine::CParseCmdLine(void)
{
	_nextIs = NEXT_IS_NONE;

	m_Mutex = "_XTOS_TO_CURI_INTERFACE_MUTEX_";
	m_bridgeID = "_XTOS_TO_CURI_INTERFACE_INTERNAL_SEND_MESSAGE_BRIDGE_";
	m_orbIOR = "";
}


void CParseCmdLine::ParseParam(LPCTSTR szParam, BOOL bFlag, BOOL bLast)
{

	if (bFlag) {
		if      (_STRNICMP_(_T("b"), szParam) == 0) _nextIs = NEXT_IS_BRIDGE_ID;
		else if (_STRNICMP_(_T("m"), szParam) == 0) _nextIs = NEXT_IS_MUTEX;
		else                                    _nextIs = NEXT_IS_NONE;
	}
	else {
		switch (_nextIs) {
		case NEXT_IS_BRIDGE_ID:      m_bridgeID = szParam; break;
		case NEXT_IS_MUTEX:          m_Mutex    = szParam; break;
		default:
			if (_STRNICMP_(_T("IOR:"), szParam) == 0) {
				m_orbIOR = szParam;
			}
		}
	}

}

/////////////////////////////////////////////////////////////////////////////
// CHiddenCommands

BEGIN_MESSAGE_MAP(CHiddenCommands, CFrameWnd)
	//{{AFX_MSG_MAP(CHiddenCommands)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
ON_MESSAGE(WM_NOTIFY_XTOS2ISG_EXIT,      OnExitCommand)
//ON_MESSAGE(WM_NOTIFY_CGEM_PAUSE,     OnPauseCommand)
//ON_MESSAGE(WM_NOTIFY_CGEM_RESUME,    OnResumeCommand)
	// Standard file based document commands
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////

// afx_msg void CHiddenCommands::OnExitCommand(WPARAM wParam, LPARAM lParam)
afx_msg LRESULT CHiddenCommands::OnExitCommand(WPARAM wParam, LPARAM lParam)
{
	PostMessage(WM_QUIT, 0, 0);
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp

BEGIN_MESSAGE_MAP(Cxtos2isgIF, CWinApp)
	//{{AFX_MSG_MAP(CCim_spoolerApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp construction

Cxtos2isgIF::Cxtos2isgIF()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCim_spoolerApp object

Cxtos2isgIF theApp;

/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp initialization
HANDLE appMutex;

BOOL Cxtos2isgIF::InitInstance()
{

	// Parse command line for standard shell commands, DDE, file open
	CParseCmdLine cmdInfo;
	ParseCommandLine(cmdInfo);


	if (!(appMutex = CreateMutex(NULL, FALSE, cmdInfo.mutex())))
	{
		return FALSE;
	}

	if (GetLastError() == ERROR_ALREADY_EXISTS) {
		return FALSE; // already running, dont need another instance of the program.
	}

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.
#if 0
#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif
#endif
	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("xtos2isgRobotIF"));

	LoadStdProfileSettings(0);  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	m_hiddenCommands = new CHiddenCommands;
	if (!m_hiddenCommands->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_hiddenCommands->ShowWindow(SW_HIDE);
	m_pMainWnd = m_hiddenCommands;
    m_hiddenCommands->SetWindowText(cmdInfo.bridgeID());

#if 1
	_beginthread(xtosSpoolUP, 0, (void *)((LPCTSTR) cmdInfo.orbIOR()));
#else
	_beginthreadex(NULL, 0, xtosSpoolUP, (void *)((LPCTSTR) cmdInfo.orbIOR()), 0, NULL);
#endif

	// This is a process only, return control to windows.
	return TRUE;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

int Cxtos2isgIF::ExitInstance() 
{
    CloseHandle(appMutex);

	return CWinApp::ExitInstance();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


#if 1
void xtosSpoolUP(PVOID param)
#else
unsigned int xtosSpoolUP(PVOID param)
#endif
{
	myCorbaHelper<robotIF> *mch = new myCorbaHelper<robotIF>("xtos2isgRobots");


	// Now that we are in the thread, set the CORBA Going.

	int argc = 0;
	char *argv[] = { "" };

	mch->startIt(argc, argv, false, "omniORB3");

	_endthread();
#if 0
	return 0;
#endif
}

