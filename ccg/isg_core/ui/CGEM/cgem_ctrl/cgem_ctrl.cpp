// start_cgem_tp.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "cgem_ctrl.h"
#include <cgem_cnx.h>
#include <fstream>
#include <algorithm>
#include <cctype>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifndef _STRNICMP_
#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1)) // sizeof must remove null terminator count
#endif


std::ofstream f_debugInfo;
std::ofstream f_reportInfo;

// Switch to allow me to turn threading on and off.
#define _DO_MULTI_THREADED_CTRL_ (1)

#ifdef _DO_MULTI_THREADED_CTRL_

#include <process.h>

void testerCtrl(PVOID param);
#endif // _DO_MULTI_THREADED_CTRL_


bool cgem_attach_complete(const std::string & equipID, bool first, unsigned int devID, const std::string & equipName, void *pParam);
bool cgem_dispatch_func (unsigned int msg, WPARAM wp, LPARAM lp, void *pParam);


class cgemSettings {
private:
	Str2Str _progParameters;
	Str2Str _reportData;
	bool _batchMode;
	bool _doCal;
	bool _doDeEmbed;
	bool _doExit;
	bool _doPause;
	bool _doResume;
	bool _quit;
	unsigned int _wafer_num;
	bool _newNum;
	bool m_ppUpdateTrigger;
	bool m_setHandler;
	bool m_delayedStart;

public:
	cgemSettings(void);
	~cgemSettings(void);

	inline const std::string& pParam(const char *parameter) { return _progParameters[parameter]; }
	inline const std::string& pParam(const char *parameter, const char *value, bool toUpper = false) { 
		_progParameters[parameter] = value;
		if (toUpper) {
			Str2Str::iterator iter = _progParameters.find(parameter);
			if (iter != _progParameters.end()) { // Sanity check.
				std::transform(iter->second.begin(), iter->second.end(), iter->second.begin(), toupper);
			}
		}
		return _progParameters[parameter];
	}

	inline const std::string& reportData(const std::string& lookup) { return _reportData[lookup]; }
	bool         isReportData(const std::string& lookup) {
		Str2Str::iterator findMe = _reportData.find(lookup);
		if (findMe == _reportData.end()) return false;
		return true;
	}

	inline const std::string& reportData(const std::string& lookup, const std::string& value) { _reportData[lookup] = value; return _reportData[lookup]; }

	inline unsigned int waferNum(const char *num) { _wafer_num = atoi(num); _newNum = true; return _wafer_num; }
	inline unsigned int waferNum(void) { return _wafer_num; }
	inline unsigned int  nextWaferNum(void) { if (_newNum) _newNum = false; else _wafer_num++; return _wafer_num; }

	inline bool batchMode(void) { return _batchMode; }
	inline bool batchMode(bool b) { _batchMode = b; return _batchMode; }

	inline bool Cal(void) { return _doCal; }
	inline bool Cal(bool b) { _doCal = b; return _doCal; }

	inline bool DeEmbed(void) { return _doDeEmbed; }
	inline bool DeEmbed(bool b) { _doDeEmbed = b; return _doDeEmbed; }

	inline bool exit(void) { return _doExit; }
	inline bool exit(bool b) { _doExit = b; return _doExit; }

	inline bool quit(void) { return _quit; }
	inline bool quit(bool b) { _quit = b; return _quit; }

	inline bool pause(void) { return _doPause; }
	inline bool pause(bool b) { _doPause = b; return _doPause; }

	inline bool resume(void) { return _doResume; }
	inline bool resume(bool b) { _doResume = b; return _doResume; }
	inline bool ppSelectTrigger(bool b) { m_ppUpdateTrigger = b; return m_ppUpdateTrigger; }
	inline bool ppSelectTrigger(void) { return m_ppUpdateTrigger; }
	inline bool setHandler(bool b) { m_setHandler = b; return m_setHandler; }
	inline bool setHandler(void) { return m_setHandler; }
	inline bool delayedStart(bool b) { m_delayedStart = b; return m_delayedStart; }
	inline bool delayedStart(void) { return m_delayedStart; }

} CGEM_Info;

cgemSettings::cgemSettings(void)
{
	_batchMode = false;
	_doCal = false;
	_doDeEmbed = false;
	_doExit = false;
	_doPause = false;
	_doResume = false;
	_quit = false;
	_wafer_num = 0;
	_newNum = true;
	m_ppUpdateTrigger = false;
	m_setHandler = false;
	m_delayedStart = false;



	_progParameters.clear();
	_reportData.clear();

	TCHAR _testerID[MAX_COMPUTERNAME_LENGTH +2];
	DWORD nBufLen = MAX_COMPUTERNAME_LENGTH +2;
	
	GetComputerName(_testerID, &nBufLen);
	_progParameters["CONNECT_TO"] = _testerID;
}

cgemSettings::~cgemSettings(void)
{

	_progParameters.clear();
}


// Pass param class

class CParseCmdLine : public CCommandLineInfo
{
private:

	enum NEXT_CMD_IS {
		NEXT_IS_NONE,
		NEXT_IS_BATCH_MODE,
		NEXT_IS_LOTID,
		NEXT_IS_WAFER_ID,
		NEXT_IS_WAFER_NUM,
		NEXT_IS_LIMITS,
		NEXT_IS_PROGRAM_DIR,
		NEXT_IS_INI_FILE,
		NEXT_IS_XML_FILE,
		NEXT_IS_REPORT_DIR,
		NEXT_IS_REPEAT_COUNT,
		NEXT_IS_TRANSFORM_FILE,
		NEXT_IS_DUTS_IN_LOT,
		NEXT_IS_PROGRAM,
		NEXT_IS_HANDLER,
		NEXT_IS_OPERATOR,
		NEXT_IS_CONNECT_TO,
		NEXT_IS_EVENT_FILE,
		NEXT_IS_SITE_COUNT
	};

	int _nextIs;
public:
	CParseCmdLine(void);
	virtual void ParseParam(LPCTSTR szParam, BOOL bFlag, BOOL bLast);

};

CParseCmdLine::CParseCmdLine(void)
{
	_nextIs = NEXT_IS_NONE;
}


void CParseCmdLine::ParseParam(LPCTSTR szParam, BOOL bFlag, BOOL bLast)
{
	if (f_debugInfo.is_open()) {
		f_debugInfo << "bFlag: " << bFlag << " " << szParam << std::endl;
	}

	char *p;

	if (bFlag) {
		if      (_STRNICMP_(_T("b"), szParam) == 0) CGEM_Info.batchMode(true);
		else if (_STRNICMP_(_T("lot"), szParam) == 0) _nextIs = NEXT_IS_LOTID;
		else if (_STRNICMP_(_T("waferid"), szParam) == 0) _nextIs = NEXT_IS_WAFER_ID;
		else if (_STRNICMP_(_T("wafernum"), szParam) == 0) _nextIs = NEXT_IS_WAFER_NUM;
		else if (_STRNICMP_(_T("lim"), szParam) == 0) _nextIs = NEXT_IS_LIMITS;
		else if (_STRNICMP_(_T("pDir"), szParam) == 0) _nextIs = NEXT_IS_PROGRAM_DIR;
		else if (_STRNICMP_(_T("duts"), szParam) == 0) _nextIs = NEXT_IS_DUTS_IN_LOT;
		else if (_STRNICMP_(_T("repeat"), szParam) == 0) _nextIs = NEXT_IS_REPEAT_COUNT;
		else if (_STRNICMP_(_T("report"), szParam) == 0) _nextIs = NEXT_IS_REPORT_DIR;
		else if (_STRNICMP_(_T("ini"), szParam) == 0) _nextIs = NEXT_IS_INI_FILE;
		else if (_STRNICMP_(_T("xml"), szParam) == 0) _nextIs = NEXT_IS_XML_FILE;
		else if (_STRNICMP_(_T("xf"), szParam) == 0) _nextIs = NEXT_IS_TRANSFORM_FILE;
		else if (_STRNICMP_(_T("tester"), szParam) == 0) _nextIs = NEXT_IS_CONNECT_TO;
		else if (_STRNICMP_(_T("cal"), szParam) == 0) _nextIs = CGEM_Info.Cal(true);
		else if (_STRNICMP_(_T("nocal"), szParam) == 0) _nextIs = CGEM_Info.Cal(false);
		else if (_STRNICMP_(_T("dembed"), szParam) == 0) _nextIs = CGEM_Info.DeEmbed(true);
		else if (_STRNICMP_(_T("nodembed"), szParam) == 0) _nextIs = CGEM_Info.DeEmbed(false);
		else if (_STRNICMP_(_T("pause"), szParam) == 0) CGEM_Info.pause(true);
		else if (_STRNICMP_(_T("exit"), szParam) == 0) CGEM_Info.exit(true);
		else if (_STRNICMP_(_T("resume"), szParam) == 0) CGEM_Info.resume(true);
		else if (_STRNICMP_(_T("quit"), szParam) == 0) CGEM_Info.quit(true);
		// Single char switches should appear after all others so as to insure the correct switch is loaded.
		else if (_STRNICMP_(_T("p"), szParam) == 0) _nextIs = NEXT_IS_PROGRAM;
		else if (_STRNICMP_(_T("handler"), szParam) == 0) _nextIs = NEXT_IS_HANDLER;
		else if (_STRNICMP_(_T("site_count"), szParam) == 0) _nextIs = NEXT_IS_SITE_COUNT;
		else if (_STRNICMP_(_T("o"), szParam) == 0) _nextIs = NEXT_IS_OPERATOR;
		else if (_STRNICMP_(_T("eventFile"), szParam) == 0)  _nextIs = NEXT_IS_EVENT_FILE;
		else                                        _nextIs = NEXT_IS_NONE;
	}
	else {
		switch (_nextIs) {
		case NEXT_IS_LOTID:          CGEM_Info.pParam("LOT_ID",      szParam); break;
		case NEXT_IS_WAFER_ID:       CGEM_Info.pParam("WAFER_ID",    szParam); break;
		case NEXT_IS_WAFER_NUM:      CGEM_Info.pParam("WAFER_ID",    szParam); break;
		case NEXT_IS_LIMITS:         CGEM_Info.pParam("LIMITS",      szParam); break;
		case NEXT_IS_PROGRAM_DIR:    CGEM_Info.pParam("PROGRAM_DIR", szParam); break;
		case NEXT_IS_INI_FILE:       CGEM_Info.pParam("INI_FILE",    szParam); break;
		case NEXT_IS_XML_FILE:       CGEM_Info.pParam("XML_FILE",    szParam); break;
		case NEXT_IS_DUTS_IN_LOT:    CGEM_Info.pParam("DUT_CNT",     szParam); break;
		case NEXT_IS_REPEAT_COUNT:   CGEM_Info.pParam("REPEAT_CNT",  szParam); break;
		case NEXT_IS_REPORT_DIR:     CGEM_Info.pParam("REPORT_DIR",  szParam); break;
		case NEXT_IS_TRANSFORM_FILE: CGEM_Info.pParam("XF_FILE",     szParam); break;
		case NEXT_IS_PROGRAM:        
			CGEM_Info.pParam("PROGRAM",     szParam);
			p = strchr((char *)szParam, '.');
			if (p) {
				*p = '\0';
				CGEM_Info.pParam("PROGRAM_PPID", szParam);
			}
			else CGEM_Info.pParam("PROGRAM_PPID", szParam);
			break;
		case NEXT_IS_HANDLER:        CGEM_Info.pParam("EQUIPMENT",   szParam); break;
		case NEXT_IS_SITE_COUNT:     CGEM_Info.pParam("SITE_COUNT",  szParam); break;
		case NEXT_IS_OPERATOR:       CGEM_Info.pParam("OPERATOR",    szParam); break;
		case NEXT_IS_CONNECT_TO:     CGEM_Info.pParam("CONNECT_TO",  szParam, true); break;
		case NEXT_IS_EVENT_FILE:     CGEM_Info.pParam("EVENT_FILE",  szParam); break;
			
		}
	}

}

/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp

BEGIN_MESSAGE_MAP(C_CGEM_Ctrl, CWinApp)
	//{{AFX_MSG_MAP(CCim_spoolerApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp construction

C_CGEM_Ctrl::C_CGEM_Ctrl()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
#ifdef _DEBUG
//	f_debugInfo.open("c:\\cgem_ctrl.log", std::ios::out | std::ios::ate, std::filebuf::sh_read);

	try { f_debugInfo.open("c:\\cgem_ctrl.log", std::ios::out | std::ios::ate); }
	catch (...) {}
#endif
}

/////////////////////////////////////////////////////////////////////////////
// CCim_xferCmds

BEGIN_MESSAGE_MAP(CHiddenCommands, CFrameWnd)
	//{{AFX_MSG_MAP(CCim_spoolerApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
ON_MESSAGE(WM_NOTIFY_CGEM_EXIT,      OnExitCommand)
ON_MESSAGE(WM_NOTIFY_CGEM_PAUSE,     OnPauseCommand)
ON_MESSAGE(WM_NOTIFY_CGEM_RESUME,    OnResumeCommand)
ON_MESSAGE(WM_NOTIFY_CGEM_QUIT,    OnQuitNowCommand)
	// Standard file based document commands
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////

afx_msg MSG_FUNC_CALLBACK_RETURN CHiddenCommands::OnExitCommand(WPARAM wParam, LPARAM lParam)
//afx_msg LRESULT CHiddenCommands::OnExitCommand(WPARAM wParam, LPARAM lParam)
{
	CGEM_Info.exit(true); // This is the local copy of this variable.
	cgem_request_process_state(CGEM_Info.pParam("CONNECT_TO"));

#ifdef MSG_FUNC_NEED_RETURN
	return (LRESULT)0;
#endif
}

afx_msg MSG_FUNC_CALLBACK_RETURN CHiddenCommands::OnPauseCommand(WPARAM wParam, LPARAM lParam)
//afx_msg LRESULT CHiddenCommands::OnPauseCommand(WPARAM wParam, LPARAM lParam)
{
	CGEM_Info.pause(true); // This is the local copy of this variable.
	cgem_request_process_state(CGEM_Info.pParam("CONNECT_TO"));
	
#ifdef MSG_FUNC_NEED_RETURN
	return (LRESULT)0;
#endif
}

afx_msg MSG_FUNC_CALLBACK_RETURN CHiddenCommands::OnResumeCommand(WPARAM wParam, LPARAM lParam)
//afx_msg LRESULT CHiddenCommands::OnResumeCommand(WPARAM wParam, LPARAM lParam)
{
	CGEM_Info.resume(true); // This is the local copy of this variable.
	cgem_request_process_state(CGEM_Info.pParam("CONNECT_TO"));

#ifdef MSG_FUNC_NEED_RETURN
	return (LRESULT)0;
#endif
}

afx_msg MSG_FUNC_CALLBACK_RETURN CHiddenCommands::OnQuitNowCommand(WPARAM wParam, LPARAM lParam)
//afx_msg LRESULT CHiddenCommands::OnQuitNowCommand(WPARAM wParam, LPARAM lParam)
{
	exit(0);

#ifdef MSG_FUNC_NEED_RETURN
	return (LRESULT)0;
#endif
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCim_spoolerApp object

C_CGEM_Ctrl theApp;
HANDLE appMutex;



/////////////////////////////////////////////////////////////////////////////
// C_CGEM_Ctrl initialization

BOOL C_CGEM_Ctrl::InitInstance()
{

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

	// Parse command line for standard shell commands, DDE, file open
	CParseCmdLine cmdInfo;
	ParseCommandLine(cmdInfo); // Do this before the CFrame/CDialog switch to read batch mode setting

	if (!(appMutex = CreateMutex(NULL, FALSE, "CGEM_CTRL_SYSTEM_MUTEX")))
	{
		return FALSE;
	}

	if (GetLastError() == ERROR_ALREADY_EXISTS) {
		// Need to echo to screen that it is already running.
		//
		// Need to check for special commands before exiting.
		int pMsg = 0;
		if      (CGEM_Info.exit()) pMsg = WM_NOTIFY_CGEM_EXIT;
		else if (CGEM_Info.pause()) pMsg = WM_NOTIFY_CGEM_PAUSE;
		else if (CGEM_Info.resume()) pMsg = WM_NOTIFY_CGEM_RESUME;
		else if (CGEM_Info.quit()) pMsg = WM_NOTIFY_CGEM_QUIT;
		
		if (pMsg) { // Local memory of structure, pass to running app.
			HWND hWnd = ::FindWindow(NULL, "CGEM CGEM Controller");
			if (!hWnd) return FALSE; // Not sure what happened, should have found window of running app.

			// SendMessage waits, PostMessage() does not wait, we dont need to wait so using post.
			::PostMessage(hWnd, pMsg, (WPARAM) pMsg, (LPARAM) 0);
		}

		return FALSE; // already running, dont need another instance of the program.
	}

	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("cgem_cgem_ctrl"));

	LoadStdProfileSettings(0);  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	hidCmd = new CHiddenCommands;
	if (!hidCmd->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	hidCmd->ShowWindow(SW_HIDE);
	m_pMainWnd = hidCmd;
    hidCmd->SetWindowText("CGEM CGEM Controller");


    std::string evtFile = CGEM_Info.pParam("EVENT_FILE");
	if (evtFile.length() > 0) {
		if (_STRNICMP_(_T("default"), evtFile.c_str()) == 0) {
			evtFile = std::string("c:\\") + CGEM_Info.pParam("CONNECT_TO") + std::string("_events.log");
		}
//		f_reportInfo.open(evtFile.c_str(), std::ios::out | std::ios::trunc, std::filebuf::sh_read); 
		f_reportInfo.open(evtFile.c_str(), std::ios::out | std::ios::trunc); 
	}



#ifdef _DO_MULTI_THREADED_CTRL_
	_beginthread(testerCtrl, 0, (void *)(this));
#endif // _DO_MULTI_THREADED_CTRL_

	std::string cTo = CGEM_Info.pParam("CONNECT_TO");

	cgem_cnx_init(cTo, 
				cgem_attach_complete, 
				(void *)(this), 
				CGEM_Info.pParam("INI_FILE"),
				CGEM_Info.pParam("XML_FILE")
				); 

	// This is a process only, return control to windows.
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

int C_CGEM_Ctrl::ExitInstance() 
{
    CloseHandle(appMutex);

	if (f_debugInfo.is_open()) f_debugInfo.close();
	if (f_reportInfo.is_open()) f_reportInfo.close();

	return CWinApp::ExitInstance();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

#ifdef _DO_MULTI_THREADED_CTRL_

void testerCtrl(PVOID param)
{
	C_CGEM_Ctrl *pApp = (C_CGEM_Ctrl *) param;

	_endthread();
}
#endif // _DO_MULTI_THREADED_CTRL_



bool cgem_attach_complete(const std::string & equipID, bool first, unsigned int devID, const std::string & equipName, void *pParam)
{
	
	C_CGEM_Ctrl *pDlg = (C_CGEM_Ctrl *) pParam;

	if (f_debugInfo.is_open()) {
		f_debugInfo << "Attach to [" << equipID << "] " << devID << " completed" << std::endl;
	}

	if (first) {
		uIntPairVector mMap;
		mMap.clear();

		mMap.push_back(uIntPair(CGEM_UPDATE_PROC_STATE,         WM_CGEM_UPDATE_PROCESS_STATE));
		mMap.push_back(uIntPair(CGEM_UPDATE_CTRL_STATE,         WM_CGEM_UPDATE_CONTROL_STATE));
		mMap.push_back(uIntPair(CGEM_UPDATE_CUR_PP_DATA,        WM_CGEM_UPDATE_CUR_PP_DATA));
		mMap.push_back(uIntPair(CGEM_PRODUCT_DOWNLOAD_STATUS,   WM_CGEM_PRODUCT_DOWNLOAD_STATUS));
		mMap.push_back(uIntPair(CGEM_EQUIPMENT_CONSTANT_UPDATE, WM_CGEM_EQUIPMENT_CONSTANT_UPDATE));
		mMap.push_back(uIntPair(CGEM_UPDATE_LOT_INFORMATION,    WM_CGEM_UPDATE_LOT_INFORMATION));
		mMap.push_back(uIntPair(CGEM_REPORT_UPDATE,             WM_CGEM_REPORT_UPDATE));
		

		// By setting equipID to "", the same message map will be used for all equipment
		cgem_declare_message_map(mMap, "");
		cgem_declare_dispatch_func(cgem_dispatch_func, pParam, "");
	}
	
	return false; // all good, let the cTo variable set the machine to connect to,
				  // if we returned true, then the system would try to connect to the equipment
}

bool cgem_dispatch_func (unsigned int msg, WPARAM wParam, LPARAM lp, void *pParam)
{
	if (!pParam) return true; // Finished with this, let the caller know it can clear all temp data.
	C_CGEM_Ctrl *pDlg = (C_CGEM_Ctrl *) pParam;
	cnx_wParam **_wP, *wP;
	if (wParam) { _wP = (cnx_wParam **) wParam; wP = *_wP; } // use wP as it is simpler.


	if (f_debugInfo.is_open()) {
		f_debugInfo << "[" << wP->equipID() << "] " << wP->eventID() << std::endl;
	}

	const std::string & cmpToken = wP->eventID();
	switch (msg) {
	case WM_CGEM_UPDATE_PROCESS_STATE:
		if (_stricmp("WORKSTATION_READY", cmpToken.c_str()) == 0) {
			if (!CGEM_Info.exit()) cgem_startExec_equip(wP->equipID());
			else {
				cgem_shutdown();
				exit(0); // No exec is running, so exit.
			}
		}
		else if (_stricmp("IDLE", cmpToken.c_str()) == 0) {
			if (CGEM_Info.exit()) cgem_stopExec_equip(wP->equipID()); // Stop the exec.
			else { // Add the program
				// Set the operator name, can only be set in Idle
				cgem_set_equipment_constant(wP->equipID(), "OperatorName", CGEM_Info.pParam("OPERATOR"));

				// We tell it to set the login name aswell incase we are on an ASL,
				// if we are, then setting the LoginName will set the default operator name for major state
				// changes.
#ifndef CGEM_1_2_x
				cgem_set_equipment_constant(wP->equipID(), "LoginName", CGEM_Info.pParam("OPERATOR"));
#endif

				std::string pp = CGEM_Info.pParam("PROGRAM_DIR");
			    pp += "\\";
			    pp += CGEM_Info.pParam("PROGRAM");
			    pp += ";";
			    pp += CGEM_Info.pParam("LIMITS");
			    cgem_add_product(wP->equipID(), CGEM_Info.pParam("PROGRAM_PPID"), pp);
			}
		}
		else if (_stricmp("READY", cmpToken.c_str()) == 0) {
			// Add the lot, sublot ID and start testing.
			if (CGEM_Info.exit()) cgem_stopExec_equip(wP->equipID()); // Stop the exec.
			else { // Lets check the equipConst logic here.
#if 0
				if (CGEM_Info.setHandler()) CGEM_Info.delayedStart(true);
				else cgem_start_equip(wP->equipID());
#endif
				cgem_start_equip(wP->equipID());
			}
		}
		else if (_stricmp("INIT", cmpToken.c_str()) == 0) {
//			if (CGEM_Info.exit()) { cgem_shutdown(); exit(0); }
		}
		else if ((_stricmp("PAUSED", cmpToken.c_str()) == 0) || (_stricmp("AlarmPaused", cmpToken.c_str()) == 0)) {
			if (CGEM_Info.exit()) {
				cgem_stop_equip(wP->equipID());
				CGEM_Info.pause(false); // Disable pause and resume on exit.
				CGEM_Info.resume(false);
			}
		    else if (CGEM_Info.resume()) { 
				CGEM_Info.resume(false); 
				cgem_resume_equip(wP->equipID()); 
			}
		}
		else if (_stricmp("WORKING", cmpToken.c_str()) == 0) {
			if (CGEM_Info.exit()) {
				cgem_stop_equip(wP->equipID());
				CGEM_Info.pause(false); // Disable pause and resume on exit.
				CGEM_Info.resume(false);
			}
			else if (CGEM_Info.pause()) { 
				CGEM_Info.pause(false);
				cgem_pause_equip(wP->equipID());
			}
		}
		else if (_stricmp("SETTING_UP_LOT", cmpToken.c_str()) == 0) {
			if (CGEM_Info.exit()) {
				cgem_stop_equip(wP->equipID());
				CGEM_Info.pause(false); // Disable pause and resume on exit.
				CGEM_Info.resume(false);
			}
			else {
				if (CGEM_Info.pParam("EQUIPMENT").length() > 0) {
					// Set the handler type.
					unsigned long sCount = 1;
					sscanf(CGEM_Info.pParam("SITE_COUNT").c_str(), "%ld", &sCount);
					std::vector<unsigned long> activeSites;
					for (unsigned long idx = 0; idx < sCount; idx++) activeSites.push_back((idx+1));
					CGEM_Info.setHandler(true);
//					cgem_selectHandler(wP->equipID(), CGEM_Info.pParam("EQUIPMENT"), sCount, ((CGEM_Info.pParam("LOT_ID").length() < 1) && (CGEM_Info.pParam("WAFER_ID").length() < 1)), activeSites);
					cgem_selectHandler(wP->equipID(), CGEM_Info.pParam("EQUIPMENT"), sCount, (CGEM_Info.pParam("LOT_ID").length() < 1), activeSites);
				}
				else { // Just set the lot ID
					cgem_set_lot_info(wP->equipID(), (CGEM_Info.pParam("WAFER_ID").length() > 0), CGEM_Info.pParam("LOT_ID"), CGEM_Info.pParam("WAFER_ID"), CGEM_Info.nextWaferNum());
//					cgem_set_lot_info(wP->equipID(), false, CGEM_Info.pParam("LOT_ID"), "", 0);
				}
				cgem_set_equipment_constant(wP->equipID(), "OperatorName", CGEM_Info.pParam("OPERATOR"));
			}
			
		}
		else { // just check if we are shutting down for all other states.
			if (CGEM_Info.exit()) {
				CGEM_Info.pause(false); // Disable pause and resume on exit.
				CGEM_Info.resume(false);
				cgem_stop_equip(wP->equipID());
			}
		}


		break;


	case WM_CGEM_UPDATE_LOT_INFORMATION: // Never called,review this.
		cgem_set_lot_info(wP->equipID(), wP->b(), CGEM_Info.pParam("LOT_ID"), CGEM_Info.pParam("WAFER_ID"), CGEM_Info.nextWaferNum());
		break;

	case WM_CGEM_UPDATE_CONTROL_STATE:
		break;
	case WM_CGEM_UPDATE_CUR_PP_DATA:
		break;
	case WM_CGEM_PRODUCT_DOWNLOAD_STATUS:
		if (wP->b() == 1) { // Product spec uploaded correctly so now load the program to the tester
			CGEM_Info.ppSelectTrigger(true);
			cgem_load_product(wP->equipID(), CGEM_Info.pParam("PROGRAM_PPID"));
		}
		break;
	case WM_CGEM_EQUIPMENT_CONSTANT_UPDATE:
		{
			bool ecUpdate = true;
		}
	case WM_CGEM_REPORT_UPDATE:
		// Lets add the report to the tester event log.
		{ // Block it so we can have local variables.
			const std::string& whichReport = wP->eventID();
			const StrPairVector& reportData = wP->reportData();
			StrPairVector::const_iterator rdIter;
			// Move the reports into the internal data structrure.
			for (rdIter = reportData.begin(); rdIter != reportData.end(); rdIter++) {
				CGEM_Info.reportData(rdIter->first, rdIter->second);
			}

			if (msg == WM_CGEM_REPORT_UPDATE) {
				if (f_reportInfo.is_open()) {
					const std::string& nextSer = CGEM_Info.reportData("NextSerialNumber");
					int serNum = 0;
					sscanf(nextSer.c_str(), "%d", &serNum);
					serNum--;

						
						f_reportInfo <<  "[" << wP->equipID() << "] ";
						f_reportInfo <<  "[" << whichReport << "] ";
						f_reportInfo <<  "[";
						
						if (_stricmp("BinInfoAvailable", whichReport.c_str()) == 0) {
							f_reportInfo << " ";
							f_reportInfo <<  serNum;
							bool changeOver = false;
							if (!(changeOver = CGEM_Info.isReportData("BinNumberInt"))) {
								f_reportInfo << " 1 ";
								f_reportInfo <<  CGEM_Info.reportData("BinNumber");
							} else {
								f_reportInfo << " ";
								f_reportInfo <<  CGEM_Info.reportData("SiteNumber");
								f_reportInfo << " ";
								f_reportInfo <<  CGEM_Info.reportData("BinNumberInt");
								f_reportInfo << " ";
							}
							f_reportInfo <<  CGEM_Info.reportData("Yield");
							
							if (changeOver) {
								f_reportInfo << " ";
								f_reportInfo <<  CGEM_Info.reportData("XCoord");
								f_reportInfo << " ";
								f_reportInfo <<  CGEM_Info.reportData("YCoord");
							}
					}
					else if (_stricmp("RobotDeviceSet", whichReport.c_str()) == 0) {
						std::string v("");
						f_reportInfo <<  (v = CGEM_Info.reportData("RobotName"));
						f_reportInfo <<  (v = CGEM_Info.reportData("DeviceScheme"));
						if (CGEM_Info.ppSelectTrigger()) CGEM_Info.ppSelectTrigger(false);
						else { // Trigger delayed start.
//							if ((CGEM_Info.pParam("LOT_ID").length() > 0) || (CGEM_Info.pParam("WAFER_ID").length() > 0)) {
							if (CGEM_Info.setHandler()) {
								CGEM_Info.setHandler(false);
								cgem_set_lot_info(wP->equipID(), (CGEM_Info.pParam("WAFER_ID").length() > 0), CGEM_Info.pParam("LOT_ID"), CGEM_Info.pParam("WAFER_ID"), CGEM_Info.nextWaferNum());
							}
//							}
#if 0
							if (CGEM_Info.delayedStart()) {
								cgem_start_equip(wP->equipID());
								CGEM_Info.setHandler(false); // Setup complete.
								CGEM_Info.delayedStart(false);
							}
#endif

						}
					}

					f_reportInfo <<  "] " << std::endl;
				}
			} else { // WM_CGEM_EQUIPMENT_CONSTANT_UPDATE
				// Check if the operator ID was updated.
				if ((_stricmp(CGEM_Info.reportData("OperatorName").c_str(), CGEM_Info.pParam("OPERATOR").c_str())) != 0) {
					cgem_set_equipment_constant(wP->equipID(), "OperatorName", CGEM_Info.pParam("OPERATOR"));
				}
			}
		}
		break;
	}
	

	// For Windows GUI programs, the following comments are of interest.

//	pDlg->SendMessage(msg, wp, lp); // Figure out what we really want to do.
// Finished with processing. If we had used PostMessage() then we would need
// to copy the parameters of interest from the wP structure because as soon
// as this function returns, this wP structure and all it's references are
// invalid
	
	return true;
}

