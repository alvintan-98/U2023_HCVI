// AslCtrl.cpp : Defines the entry point for the DLL application.
//
/*----------------------------------------------------------------------------------------------------------
// 25.05.2005	for GoLocal - set m_bAttachedToAsl = FALSE when transaction returns (err == ERROR_BAD_PIPE)
// 05/06/2006 vsinenko : FREmn10689 - NetConfigPath API call to be added to AslCtrl.dll
// 05/17/2006 vsinenko : FREmn11117 - GEM and AslCtrl launching problem 
-----------------------------------------------------------------------------------------------------------*/


#include "stdafx.h"
#include "AslCtrl.h"
#include "Receiver.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static	CAslCtrl* s_pAslCtrl = NULL;

static	AFX_EXTENSION_MODULE CAslCtrlDLL = { NULL, NULL };
extern HINSTANCE	g_hinst = NULL;

/////////////////////////////////////////////////////////////////////////////
HANDLE	hServerPipe = NULL;
HANDLE	hClientPipe = NULL;
HANDLE	hRemoteEvent = NULL;
HANDLE	g_hReceiverThread = NULL;
HANDLE	g_hStartEvent  = NULL;
HANDLE	g_hAslStartEvent[2] = {NULL,NULL};
HANDLE	g_hRemoteSwitchEvent = NULL;
HANDLE	g_hWaitAslThread = NULL;
LPSTR	lpPipeName = "\\\\.\\pipe\\$AslPipe$";
HANDLE	g_hAslPollingThread = NULL;
HANDLE	g_hAslCloseEvent = NULL;

// begin Logger /////////////////////////////////////////////////////////////
#include "LogUser.h"
#define LOGUSER_PATH "LogUser.dll"
// end Logger ///////////////////////////////////////////////////////////////

HINSTANCE g_hLogUserDLL = NULL;

LPLOGUSERCONFIG LogUserConfig = NULL;
LPLOGUSERSTRING LogUserString = NULL;

void VladLoggerInit()
{
	g_hLogUserDLL = LoadLibrary(LOGUSER_PATH);
	if (g_hLogUserDLL)
	{
		LogUserConfig = (LPLOGUSERCONFIG)GetProcAddress(g_hLogUserDLL, "LogUserConfig");
		LogUserString = (LPLOGUSERSTRING)GetProcAddress(g_hLogUserDLL, "LogUserString");
		if ((!LogUserConfig) || (!LogUserString))
		{
			FreeLibrary(g_hLogUserDLL);
			g_hLogUserDLL = 0;
		}
	}
	if (g_hLogUserDLL)
		LogUserConfig(LOGFLAG_ALL);
}

void VladLoggerDone()
{
	if (g_hLogUserDLL)
	{
		FreeLibrary(g_hLogUserDLL);
		g_hLogUserDLL = 0;
	}
}

char s_szLog[1000];

void VladLogger(LPCSTR szSource, LPCSTR szString)
{
	if (!g_hLogUserDLL)
		return;
	char tmp[1024];
	sprintf(tmp, "%s\t%s", szSource, szString);
	char buf[256];
	memset(buf, 0, 256);
	strncpy(buf, tmp, 256);
	int iErr = LogUserString(LOGFLAG_DEBUG, buf);
	if (LOGUSER_OK != iErr)
	{
		CString sErr = "LOGUSER_ERROR_";
		switch (iErr)
		{
			case LOGUSER_ERROR_INTERNAL        : sErr += "INTERNAL"       ; break;
			case LOGUSER_ERROR_CREATEEVENT     : sErr += "CREATEEVENT"    ; break;
			case LOGUSER_ERROR_OPENMUTEX       : sErr += "OPENMUTEX"      ; break;
			case LOGUSER_ERROR_OPENFILEMAPPING : sErr += "OPENFILEMAPPING"; break;
			case LOGUSER_ERROR_MAPVIEWOFFILE   : sErr += "MAPVIEWOFFILE"  ; break;
			case LOGUSER_ERROR_CREATETHREAD    : sErr += "CREATETHREAD"   ; break;
			case LOGUSER_ERROR_OVERFLOW        : sErr += "OVERFLOW"       ; break;
		}
		TRACE1("Error: %s\n", sErr);
	}
}

// end Logger /////////////////////////////////////////////////////////////////

//thread released on CGEM (RC) closing 
DWORD WINAPI WaitForAslStartEvent(LPVOID pvParam)
{
	DWORD rez = 0;
	CAslCtrl* g_asl = CAslCtrl::Instate();
	VladLogger("--- WaitForAslStartEvent ", "---------------");

wait_vate_start:
	// FALSE - wait for any event 
	rez = WaitForMultipleObjects(2,g_hAslStartEvent,FALSE,INFINITE);
	switch(rez)
	{
		case WAIT_OBJECT_0:
			ResetEvent(g_hAslStartEvent[0]);
			if(!g_asl->m_bStartExecBegin)
			{
				g_asl->m_bStartExecBegin =TRUE;
				g_asl->AslStarted();
			}
			goto wait_vate_start;

		case WAIT_OBJECT_0 + 1:
			CloseHandle(g_hAslStartEvent[1]);
			g_hAslStartEvent[1] = NULL;
			VladLogger(" WaitForAslStartEvent Thread - Closed ", "-------------");
			if(g_hAslCloseEvent)
				SetEvent(g_hAslCloseEvent);
			break;
	}
	return 0;
}

//thread released after crashing or closing Asl.exe or on CGEM (RC) closing
DWORD WINAPI AslPollingThread(PVOID pvParam)
{
	DWORD rez = 0;
	CAslCtrl* g_asl = CAslCtrl::Instate();

wait_loop:

	rez = WaitForSingleObject(g_hAslCloseEvent,2000);
	switch(rez)
	{
		case WAIT_OBJECT_0:
			VladLogger(" AslPolling Thread - Closed ", "----- Event ------");
			break;

		case WAIT_TIMEOUT:
			if(g_asl)
			{
				if(g_asl->IsAslActive())
					goto wait_loop;
				else
				{
					if(!g_asl->m_bStopExecBegin)
						g_asl->m_pReceiver->ParamToClient(GEM_ALARM_ON, eAslExeCloseAlarm);
					else
						VladLogger(" AslPolling Thread - Closed ", "----- OnTimeOut --------");
				}
			}
			break;
	}
	CloseHandle(g_hAslCloseEvent);
	g_hAslCloseEvent = NULL;
	return 0;
}

DWORD WINAPI SendStopAndAlarmThread(PVOID pvParam)
{
	BOOL bAbort = (BOOL)pvParam;
	CAslCtrl* g_asl = CAslCtrl::Instate();

	if(g_asl)
	{
		if(bAbort)
		{
			g_asl->m_pReceiver->MessageToClient(GEM_ABORT_BEGIN);
			g_asl->m_pReceiver->MessageToClient(GEM_ABORT_SUCCESS);
		}
		else
		{
			g_asl->m_pReceiver->MessageToClient(STOP_BEGIN);
			g_asl->m_pReceiver->MessageToClient(STOP_SUCCESS);
		}
	}

	return 0;
}

DWORD WINAPI SendStopExecThread(PVOID pvParam)
{
	CAslCtrl* g_asl = CAslCtrl::Instate();

	if(g_asl)
	{
		g_asl->m_pReceiver->MessageToClient(STOP_EXEC_BEGIN);
		g_asl->m_pReceiver->MessageToClient(STOP_EXEC_SUCCESS);
	}

	return 0;
}


DWORD WINAPI PipeReaderThread(PVOID pvParam)
{
	BOOL	bSuccess = TRUE;
	char	sBuf[80];
	CString str;
	DWORD	cbRead;
	struct buf
	{
		short	n_ID;
		union
		{
			short	n_Val;
			char	msg[1000];
		};

	} buff;

	short	nID, nVal;
		
	CAslCtrl* g_asl = CAslCtrl::Instate();

	while(1)
	{
		bSuccess = ReadFile(hClientPipe, (LPVOID)&buff ,sizeof(buff), &cbRead, NULL);
		if( !bSuccess || cbRead == 0)
			break;
		if(buff.n_ID == GEM_CLOSE_DLL_PIPE)
			break;
		else
		{
			nID = buff.n_ID;
			nVal = buff.n_Val;
			str = buff.msg;

			if(buff.n_ID < GEM_PARAMID_FIRSTID)
			{
				g_asl->m_pReceiver->MessageToClient(nID);
				if(cbRead != sizeof(buff.n_ID))
				{
					sprintf(sBuf,"*** Pipe Message: %d - incorrect lenght: %d\n", buff.n_ID, cbRead);
					g_asl->m_pReceiver->StringToClient(GEM_STRID_ERROR_MES, sBuf);
				}
			}
			else
			{
				if(buff.n_ID < GEM_STRID_INFO_FIRSTID)
				{
					g_asl->m_pReceiver->ParamToClient(nID, nVal);
					// +1 is extra and should be deleted if Anet.cpp in VisualATE will changed
					if(cbRead != sizeof(buff.n_ID) + sizeof(buff.n_Val) + 1)
					{
						sprintf(sBuf,"*** Pipe Message: %d - incorrect lenght - %d\n", buff.n_ID, cbRead);
						g_asl->m_pReceiver->StringToClient(GEM_STRID_ERROR_MES, sBuf);
					}
				}
				else
					if(buff.n_ID < GEM_STRID_INFO_LASTID)
						g_asl->m_pReceiver->StringToClient(nID, str);
					else
						if(buff.n_ID < GEM_STRID_PP_INFO_LASTID || !g_asl->m_bHideErrorMsg)
							g_asl->m_pReceiver->StringToClient(nID, str);
			}
		}
	}
	CloseHandle(hClientPipe);
	hClientPipe = NULL;

	return 0;
}

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	//UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		//Init();
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(CAslCtrlDLL, hInstance))
			return 0;

		// Insert this DLL into the resource chain
		// NOTE: If this Extension DLL is being implicitly linked to by
		//  an MFC Regular DLL (such as an ActiveX Control)
		//  instead of an MFC application, then you will want to
		//  remove this line from DllMain and put it in a separate
		//  function exported from this Extension DLL.  The Regular DLL
		//  that uses this Extension DLL should then explicitly call that
		//  function to initialize this Extension DLL.  Otherwise,
		//  the CDynLinkLibrary object will not be attached to the
		//  Regular DLL's resource chain, and serious problems will
		//  result.

		new CDynLinkLibrary(CAslCtrlDLL);
		g_hinst = hInstance;
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		// Terminate the library before destructors are called
		AfxTermExtensionModule(CAslCtrlDLL);
	}
	return 1;   // ok
}

// This is the constructor of a class that has been exported.
// see AslCtrl.h for the class definition
CAslCtrl::CAslCtrl()
{ 
	cbWrite = 0;
	s_pAslCtrl = this;
	m_pReceiver = new CReceiver;
	m_bAttachedToAsl = FALSE;
	m_bRemote	= FALSE;
	m_bOtherMode = FALSE;
	m_bStartExecBegin = FALSE;
	m_bHideErrorMsg = FALSE;
	m_pStrArray = NULL;
	m_nNumWafers = DEFAULT_WAFERS_NUM;
	m_nScheme = eLastScheme;
	m_sProgName.Empty();
	m_sLimitsName.Empty();
	m_sNetConfigPath.Empty();
	strcpy(szUserName,"GEM_User");
	strcpy(szLoginName,"GEM_User");
	strcpy(szMissing,"\0");
	m_nSendInfo = 0;
	m_nAlarm = 0;
	m_bAllowedManual = FALSE;
	m_nAslInterfaceVer = 0;
	m_bConnected = FALSE;
	m_bStopExecBegin = FALSE;
	m_bSkipSystemReset = FALSE;
	VladLoggerInit();
	VladLogger("------ Controller  Started","");
	return; 
}


BOOL CAslCtrl::Disconnect()
{
	VladLogger("-------------Disconnect()", "");
	
	m_bConnected = FALSE;
	ClosePipe();
	SetEvent(g_hAslStartEvent[1]);
	Sleep(0);

	DetachConnection();

	if(m_pReceiver)
	{
		delete m_pReceiver;
		m_pReceiver = NULL;
	}
	
	ClearStrArray();

	if(g_hStartEvent)
	{
		CloseHandle(g_hStartEvent);
		g_hStartEvent = NULL;
	}
	
	if(g_hWaitAslThread)
	{
		CloseHandle(g_hWaitAslThread);
		g_hWaitAslThread = NULL;
	}

	delete this;
	return TRUE;
}

CAslCtrl::~CAslCtrl()
{
	VladLogger("------ RemoteController  Closed","");
	VladLoggerDone();
	s_pAslCtrl = NULL;
}

CAslCtrl* CAslCtrl::Instate()
{
	if (s_pAslCtrl)
		return s_pAslCtrl;
	s_pAslCtrl = new CAslCtrl;
	return s_pAslCtrl;
}

BOOL CAslCtrl::IsAslActive()
{
	HANDLE hEvent = OpenEvent(EVENT_ALL_ACCESS,FALSE,"$Event_VATE_Started$");
	CloseHandle(hEvent);
	return hEvent != NULL;
}

BOOL CAslCtrl::LaunchAsl()
{
	VladLogger("AslCtrl", "Running VisATELauncher...");
	if (run_launcher_exe())
		return TRUE;
	VladLogger("AslCtrl", "Running VATE...");
	return run_asl_exe();
}

BOOL CAslCtrl::run_launcher_exe()
{
	// Get full path to "All Users" "Desktop"

	char str[1000];
	*str = 0;
	char* pchar = getenv("ALLUSERSPROFILE"); // XP
	if (pchar)
		strcpy(str, pchar);
	else
	{	
		strcpy(str, getenv("USERPROFILE")); // NT
		pchar = strrchr(str, '\\');
		if (!pchar)
		{
			VladLogger("AslCtrl", "error: Cannot get path to All Users Desktop.");
			return FALSE;
		}
		*pchar = 0;
		strcat(str, "\\All Users");
	}	
	strcat(str, "\\Desktop\\");

	// Compose command line

	char sCommandLine[1000];
	strcpy(sCommandLine, "\"");
	strcat(sCommandLine, str);
	strcat(sCommandLine, "VisATE Launcher.exe\" Asl.exe");

	append_command_line(sCommandLine);

	// Run VisATELauncher

	STARTUPINFO			StartupInfo;
	PROCESS_INFORMATION ProcessInfo;

	DWORD theSize = sizeof(STARTUPINFO);;
	ZeroMemory(&StartupInfo, theSize);
	StartupInfo.cb = theSize;

	if (!CreateProcess(	NULL,				// Application Name
						sCommandLine,
						NULL,				// Process Attributes
						NULL,				// Thread Attributes
						FALSE,				// Inherit Handles (TRUE,FALSE)
						CREATE_NEW_CONSOLE,	// Creation flags
						NULL,				// environment block - use Create's
						NULL,				// current directory of child process - use Create's
						&StartupInfo,			
						&ProcessInfo))
	{
		DWORD dwLastError = GetLastError();
		sprintf(s_szLog, "error %d in CreateProcess", dwLastError);
		VladLogger("AslCtrl", s_szLog);
		return FALSE;
	}

	return TRUE;
}

BOOL CAslCtrl::run_asl_exe()
{
	// Get VATE base path

	char base_path[_MAX_PATH];
	char* pchar = getenv("CSC_VATE_BASE");
	if (pchar)
		strcpy(base_path, pchar);
	else
	{
		strcpy(base_path, "C:\\Asl_nt"); // VATE 5.2.x
		sprintf(s_szLog, "warning: CSC_VATE_BASE not found, using \"%s\"", base_path);
		VladLogger("AslCtrl.dll", s_szLog);
	}

	// Compose command line

	char sCommandLine[1000];
	strcpy(sCommandLine, "\"");
	strcat(sCommandLine, base_path);
	strcat(sCommandLine, "\\System\\Bin\\Asl.exe\"");

	append_command_line(sCommandLine);

	// Run VisualATE

	char sCurrentDir[1000];
	strcpy(sCurrentDir, base_path);
	strcat(sCurrentDir,"\\System\\Config");

	STARTUPINFO			StartupInfo;
	PROCESS_INFORMATION ProcessInfo;

	DWORD theSize = sizeof(STARTUPINFO);;
	ZeroMemory(&StartupInfo, theSize);
	StartupInfo.cb = theSize;

	if (!CreateProcess(	NULL,				// Application Name
						sCommandLine,
						NULL,				// Process Attributes
						NULL,				// Thread Attributes
						FALSE,				// Inherit Handles (TRUE,FALSE)
						CREATE_NEW_CONSOLE,	// Creation flags
						NULL,				// environment block - use Create's
						sCurrentDir,
						&StartupInfo,			
						&ProcessInfo))
	{
		DWORD dwLastError = GetLastError();
		sprintf(s_szLog, "error %d in CreateProcess", dwLastError);
		VladLogger("AslCtrl", s_szLog);
		return FALSE;
	}

	return TRUE;
}

void CAslCtrl::append_command_line(char* sCommandLine)
{
	if (getenv("CSC_ARMENIA_DEVELOP"))
		strcat(sCommandLine," /Develop");

	strcat(sCommandLine, " /GemOperator=");
	strcat(sCommandLine, szLoginName); // should NOT contain white-spaces!

	if(m_bSkipSystemReset)
		strcat(sCommandLine, " /SKIP_SYSTEM_RESET");

	if(!m_sNetConfigPath.IsEmpty())
	{
		strcat(sCommandLine, " /NetConfigPath="); // should NOT contain white-spaces!
		strcat(sCommandLine, m_sNetConfigPath);
	}
}

int CAslCtrl::Init()
{
	VladLogger("--- Init- AslCtrl ", "---------------");

	g_hStartEvent = ::CreateEvent(NULL, FALSE, FALSE, "$Event_RemoteController_Started$");
	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		VladLogger("Controller is already started!","AslCtrl.dll");
		return eErrorInstance2;
	}

	if(IsAslActive())
	{
		VladLogger("Please close VisATE before starting Controller","AslCtrl.dll");
		return eErrorAslActive;
	}

	// VATE will set this event on startup
	g_hAslStartEvent[0] = CreateEvent(NULL, TRUE, FALSE, "$VisATE_Started_Successfully$");
	if (!g_hAslStartEvent[0])
	{
		VladLogger("Failed to create event0", "AslCtrl.dll");
		return eCreateEventFailed;
	}

	// this event used for switching transactions (GoLocal GoRemote)
	g_hRemoteSwitchEvent = CreateEvent(NULL, TRUE, FALSE, "$Remote_Switched$");
	if (!g_hRemoteSwitchEvent)
	{
		VladLogger("Failed to create event1", "AslCtrl.dll");
		return eCreateEventFailed1;
	}
	
	// this event used to close waiting (for new VATE instance) thread
	g_hAslStartEvent[1] = ::CreateEvent(NULL, TRUE, FALSE, NULL);
	if (!g_hAslStartEvent[1])
	{
		VladLogger("Failed to create event2","AslCtrl.dll");
		return eCreateEventFailed2;
	}
	
	// Thread that waits $VisATE_Started_Successfully$ event on VATE start
	// This thread closed on Disconnect
	g_hWaitAslThread = CreateThread(NULL,0,WaitForAslStartEvent,NULL,0,NULL);
	if(!g_hWaitAslThread)
	{
		VladLogger("Failed to create AslStart Wait Tread", "AslCtrl.dll");
		return eCreateThreadFailed;
	}

	return PreparePipes();
}

int CAslCtrl::PreparePipes()
{
	VladLogger("--- PreparePipes ", "---------------");


//	hServerPipe = CreateNamedPipe(lpPipeName,PIPE_ACCESS_DUPLEX, \
//					PIPE_TYPE_MESSAGE|PIPE_WAIT,1,512,512,5000,NULL);
	hServerPipe = CreateNamedPipe(lpPipeName,PIPE_ACCESS_DUPLEX, \
					PIPE_TYPE_MESSAGE|PIPE_READMODE_MESSAGE|PIPE_WAIT,1,512,512,5000,NULL);

    if (hServerPipe == INVALID_HANDLE_VALUE) 
	{
		VladLogger("Failed to create Server Pipe", "AslCtrl.dll");
		return eCreatePipeFailed;
	}

	DWORD mode = PIPE_WAIT|PIPE_READMODE_MESSAGE;
	if(!SetNamedPipeHandleState(hServerPipe,&mode,NULL,NULL))
	{
		VladLogger("Failed to set Server Pipe state", "AslCtrl.dll");
		return eSetPipeStateFailed;
	}

	m_bConnected = TRUE;
	return eInitOK;
}

// Before call this function sProgramName should be validated
// by IsProgramValid() function
// If sLimSet absent in sProgName - VATE will use active LimitSet 
int CAslCtrl::LoadProgram(LPCTSTR sProgName, LPCTSTR sLimSet)
{
	int retval = TRANS_ERROR;

	if(sProgName)
	{
		m_sProgName = sProgName;
		if(m_sProgName.IsEmpty() || m_sProgName.GetLength() >= MAX_PROGRMNAME_STR_LEN)
			return PARAMETER_ERROR;
	}
	else
		return PARAMETER_ERROR;

	m_sLimitsName = sLimSet ? sLimSet : "";
	if(m_sLimitsName.GetLength() >= MAX_LIMITSET_STR_LEN)
		return PARAMETER_ERROR;

	int len = 0;
	
	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnLoad()", "");
		sprintf(szBuf, "%d,", eLoadProgram);
		strcat(szBuf, m_sProgName);

		if(0 == m_nAslInterfaceVer)
			strcat(szBuf, ",");
		else
			strcat(szBuf, "\1");

		strcat(szBuf, m_sLimitsName);
		len = strlen(szBuf) + 1;
		retval = WriteFile(hServerPipe, szBuf, len, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe);
		if(retval)
			retval = TRANS_OK;
	}

	return retval;

}

int CAslCtrl::AllowManualHandler()
{
	int retval = TRANS_ERROR;
	
	if(m_bAttachedToAsl)
	{
		if(m_bAllowedManual)
		{
			VladLogger("------------- AllowManual", "");
			sprintf(szBuf,"%d",eAllowedManual); 
			retval = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
			FlushFileBuffers(hServerPipe); 
			if(retval)
				retval = TRANS_OK;
		}
		else 
			retval = TRANS_OK;		//	default value (Manual is not allowed) - will be used in VATE 
	}

	return retval;
}

void CAslCtrl::SetAllowManual(BOOL allow)
{
	m_bAllowedManual = allow;
}

BOOL CAslCtrl::GetAllowManual()
{
	return m_bAllowedManual;
}

BOOL CAslCtrl::SetWaferNumber(int num)
{
	if(num <= MAX_WAFERS_NUM && num > 0)
		m_nNumWafers = num;
	else
	{
		VladLogger("*** Wafers number incorrect", "AslCtrl.dll");
		return FALSE;
	}
	return TRUE;
}

int CAslCtrl::SendWaferNumber()
{
	int retval = TRANS_ERROR;
	
	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendWaferNumber", "");
		sprintf(szBuf, "%d,%d", eNumWaferInLot, m_nNumWafers);
		retval = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe);
		if(retval)
			retval = TRANS_OK;
	}

	return retval;
}

int CAslCtrl::SendCtrlVersion()
{
	int retval = TRANS_ERROR;
	
	if(0 == m_nAslInterfaceVer)		// more than 0 needed
	{
		VladLogger("-------------SendCtrlVersion()", "*****  REJECTED  *****");
		retval = TRANS_REJECTED;
	}
	else
	{
		if(m_bAttachedToAsl)
		{
			VladLogger("-------------SendCtrlVersion", "");
			sprintf(szBuf, "%d,%d", eCtrlVersion, GEM_INTERFACE_VER);
			retval = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
			FlushFileBuffers(hServerPipe);
			if(retval)
				retval = TRANS_OK;
		}
	}
	return retval;
}

BOOL CAslCtrl::SetScheme(int num)
{
	if(num < eLastScheme)
		m_nScheme = num;
	else
	{
		m_pReceiver->StringToClient(GEM_STRID_ERROR_MES, "Scheme number greater than Max value");
		return false;
	}
	return true;
}

WORD CAslCtrl::GetScheme()
{
	return m_nScheme;
}

BOOL CAslCtrl::SetStatusSendInfo(int yes_no)
{
	m_nSendInfo = yes_no;
	return TRUE;
}

BOOL CAslCtrl::GetStatusSendInfo()
{
	return m_nSendInfo;
}

int CAslCtrl::SendStatusSendInfo()
{
	int retval = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnSendStatusSendInfo()", "");
		sprintf(szBuf, "%d,%d", eSendInfo, m_nSendInfo);
		retval = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retval)
			retval = TRANS_OK;
	}

	return retval;
}

BOOL CAslCtrl::SetMissingWafers(char* pArray)
{
	int len = strlen(pArray);
	
	if(len > MAX_MISWAFERS_STR_LEN - 1)
	{
		VladLogger("*** Missing wafers array is long", "AslCtrl.dll");
		return FALSE;
	}

	strcpy(szMissing, pArray);
	return TRUE;
}

int CAslCtrl::SendMissingWafers()
{
	int retc = TRANS_ERROR;
	int len = 0;
	
	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendMissingWafers", "");
		sprintf(szBuf, "%d,", eMissingWafers);
		strcat(szBuf,szMissing);
		len = strlen(szBuf) + 1; 
		if(len > 4)
		{
			retc = WriteFile(hServerPipe, szBuf, len, &cbWrite, NULL);
			FlushFileBuffers(hServerPipe);
			if(retc)
				retc = TRANS_OK;
		}
	}

	return retc;
}

//For GEM_INTERFACE_VER 2
//RobotCategory parameter added to control robots behavoiur
//RobotCategory = 0 - Operator should set LotID( not_intelligent robot) 
//RobotCategory = 1 - Equipment should set LotID(intelligent robot) 
//WARNING - if VATE compiled with old GEM_INTERFACE_VER = 1 this parameter ignored
int CAslCtrl::SetupHandler(LPCTSTR sHandlerName, int NumSites, int RobotCategory,  char* pActiveSites)
{
	int retc = TRANS_ERROR;
	int len = 0;
	DWORD cbRead = 0;

	CString sHandler = sHandlerName ? sHandlerName : "";
	
	if(0 == m_nAslInterfaceVer)		// more than 0 needed
	{
		VladLogger("-------------OnSetupHandler()", "*****  REJECTED  *****");
		retc = TRANS_REJECTED;
	}
	else
	{
		if(m_bAttachedToAsl)
		{
			VladLogger("-------------OnSetupHandler()", "");

			memset(szBuf,0,sizeof(szBuf));
			int len = 0;
	
			sprintf(szBuf, "%d,", eSetupHandler);
			strncpy(szBuf + 4, sHandler, MAX_HANDLERNAME_STR_LEN);
			sprintf(szBuf + 4 + MAX_HANDLERNAME_STR_LEN, "%d", NumSites);
			if(m_nAslInterfaceVer > 1)
			{	// ADD RobotCategory to transaction 
				sprintf(szBuf + 4 + MAX_HANDLERNAME_STR_LEN + sizeof(int), "%d", RobotCategory);
				strcpy(szBuf + 4 + MAX_HANDLERNAME_STR_LEN + 2*sizeof(int), pActiveSites);
				len = 5 + MAX_HANDLERNAME_STR_LEN + 2*sizeof(int) + strlen(pActiveSites);
			}
			else
			{	// old behaviour
				strcpy(szBuf + 4 + MAX_HANDLERNAME_STR_LEN + sizeof(int), pActiveSites);
				len = 5 + MAX_HANDLERNAME_STR_LEN + sizeof(int) + strlen(pActiveSites);
			}
			retc = WriteFile(hServerPipe, szBuf, len, &cbWrite, NULL);
			FlushFileBuffers(hServerPipe);
			if(retc)
				retc = TRANS_OK;
		}
	}
	return retc;
}


int CAslCtrl::StartProgram()
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnStart()","");
		sprintf(szBuf,"%d",eStartProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
	}
	return retc;
}

int CAslCtrl::StopProgram() 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnStop()","");
		sprintf(szBuf,"%d",eStopProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
		else
			if(CheckAslExistanceAndGenerateAlarm(FALSE))
				retc = TRANS_OK;
	}
	else
		if(CheckAslExistanceAndGenerateAlarm(FALSE))
			retc = TRANS_OK;

	return retc;
}


int CAslCtrl::ClosePipe() 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnClosePipe()","");
		sprintf(szBuf,"%d",eClosePipe); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

int CAslCtrl::CloseAsl() 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnCloseASL()","");
		sprintf(szBuf,"%d",eCloseAsl); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
		{
			m_nAslInterfaceVer = 0;
			return TRANS_OK;
		}
		else
			m_bAttachedToAsl = FALSE;
	}

	if(!IsAslActive())
	{
		HANDLE hSendThread = CreateThread(NULL,0,SendStopExecThread,NULL,0,NULL);
		if(!hSendThread)
			VladLogger("Failed to create Send Stop EXEC Thread", "AslCtrl.dll");
		else
			retc = TRANS_OK;
	}

	m_nAslInterfaceVer = 0;

	return retc;
}

BOOL CAslCtrl::DetachConnection()
{
	VladLogger("--- DetachConnection", "---------------");

	if(hServerPipe)
	{
		DisconnectNamedPipe(hServerPipe);
		CloseHandle(hServerPipe);
		hServerPipe = NULL;
	}
	m_bAttachedToAsl = FALSE;
	Sleep(0);

	return TRUE;
}

int CAslCtrl::SetOperName(LPCTSTR sName)
{
	int retc = TRANS_ERROR;
	int len = 0;

	if(m_bAttachedToAsl)
	{
		if(strcmp(szUserName,sName))
		{
			memset(szUserName, 0, MAX_USERNAME_STR_LEN);
			strncpy(szUserName, sName, MAX_USERNAME_STR_LEN - 1);
			VladLogger("-------------OnSetOperName","");
			sprintf(szBuf,"%d,",eSetOperName); 
			strcat(szBuf,szUserName);
			len = strlen(szBuf) + 1;
			if(len > 8)
			{
				retc = WriteFile(hServerPipe, szBuf, sizeof(szBuf), &cbWrite, NULL);
				FlushFileBuffers(hServerPipe);
				if(retc)
					retc = TRANS_OK;
			}
			else
				retc = PARAMETER_ERROR;
		}
		else
			retc = TRANS_OK;  // the same name of operator - return w/o transaction
	}

	return retc;
}


BOOL  CAslCtrl::SetLoginName(LPCTSTR sName)
{
	int len = strlen(sName);

	if(len >= MAX_USERNAME_STR_LEN - 1)
	{
		strncpy(szLoginName, sName, MAX_USERNAME_STR_LEN - 1);
		strcpy(&szLoginName[MAX_USERNAME_STR_LEN - 1], "");
	}
	else
	{
		if(len < 4)
			return FALSE;
		else
			strcpy(szLoginName, sName);
	}

	return TRUE;
}


BOOL CAslCtrl::GoRemote() 
{
	DWORD rez = 0;
	DWORD cbRead = 0; 
	BOOL retc = FALSE;

	VladLogger("-------------OnGoRemote()","");
	if(m_bAttachedToAsl)
	{
		if(!IsAslActive())
		{
			m_bAttachedToAsl = FALSE;
			GoRemoteSuccess();
			return TRUE;
		}

		if(!m_bRemote)
		{
			sprintf(szBuf, "%d", eGoRemote); 

			struct buf
			{
				short	n_ID;
//				char	msg[1000];
			} buff;			

			BOOL fSuccess = TransactNamedPipe( 
								hServerPipe,    // pipe handle 
								szBuf,          // message to server 
								COMMAND_SIZE,	// message length 
								&buff,           // buffer to receive reply 
								sizeof(buff),   // size of read buffer 
								&cbRead,        // number of bytes read 
								NULL);               // not overlapped 

			if(buff.n_ID == GEM_ASL_GO_REMOTE && fSuccess)
			{
				GoRemoteSuccess();
				retc = TRUE;
			}
			else
				RemoteSwitchingFailed();
		}
	}
	else
	{
		if(!m_bOtherMode && !m_bRemote)
		{	// When VATE is not started
			GoRemoteSuccess();
			retc = TRUE;
		}
	}
	if(!retc)
		VladLogger("-------GoRemote Failed","");
	return retc;
}

void CAslCtrl::GoRemoteSuccess()
{
	VladLogger("-------------Now is Remote","");
	m_bRemote = TRUE;
	
	hRemoteEvent = ::CreateEvent(NULL, FALSE, FALSE, "$Event_Gem_Is_Remote$");
	SetEvent(g_hRemoteSwitchEvent);
}

void CAslCtrl::RemoteSwitchingFailed()
{
	SetEvent(g_hRemoteSwitchEvent);
}

BOOL CAslCtrl::GoLocal()
{
	DWORD rez = 0;
	DWORD cbRead = 0;	
	BOOL retc = FALSE;

	VladLogger("-------------OnGoLocal()","");

	if(m_bAttachedToAsl)
	{
		if(m_bRemote)
		{
			struct buf
			{
				short	n_ID;
//				char	msg[1000];
			} buff;			

			sprintf(szBuf,"%d",eGoLocal); 
		
			BOOL fSuccess = TransactNamedPipe( 
								hServerPipe,    // pipe handle 
								szBuf,          // message to server 
								COMMAND_SIZE,	// message length 
								&buff,          // buffer to receive reply 
								sizeof(buff),   // size of read buffer 
								&cbRead,        // number of bytes read 
								NULL);               // not overlapped 
			if(!fSuccess)
			{
				DWORD err = GetLastError();
				if(err == ERROR_BAD_PIPE)
					m_bAttachedToAsl = FALSE;
			}
			FlushFileBuffers(hServerPipe);
			if(buff.n_ID == GEM_ASL_GO_LOCAL && fSuccess)
			{
				GoLocalSuccess();
				retc = TRUE;
			}
			else
				RemoteSwitchingFailed();
		}
	}
	else
	{
		if(!m_bOtherMode && m_bRemote)
		{
			retc = TRUE;
			GoLocalSuccess();
		}
	}
	if(!retc)
		VladLogger("-------GoLocal Failed","");
	return retc;
}

void CAslCtrl::GoLocalSuccess()
{
	VladLogger("-------------Now is Local","");
	m_bRemote = FALSE;
	if(hRemoteEvent)
	{
		CloseHandle(hRemoteEvent);
		hRemoteEvent = NULL;
	}
	SetEvent(g_hRemoteSwitchEvent);
}

BOOL CAslCtrl::IsRemote()
{
	return m_bRemote;
}

int CAslCtrl::ResumeProgram() 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnResume()","");
		sprintf(szBuf,"%d",eResumeProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

int CAslCtrl::AbortProgram() 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnAbort()","");
		sprintf(szBuf,"%d",eAbortProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
		else
			if(CheckAslExistanceAndGenerateAlarm(TRUE))
				retc = TRANS_OK;
	}
	if(CheckAslExistanceAndGenerateAlarm(FALSE))
		retc = TRANS_OK;

	return retc;
}

int CAslCtrl::PauseProgram()
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnPause()","");
		sprintf(szBuf,"%d",ePauseProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

int CAslCtrl::CloseLot() 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnCloseLot()","");
		sprintf(szBuf,"%d",eCloseLot); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

BOOL CAslCtrl::SetLotId(LPCTSTR sLotID) 
{
	m_sLotID = sLotID ? sLotID : "";

	if(m_sLotID.GetLength() < MAX_LOTID_STR_LEN && m_sLotID.GetLength() > 0)
		return TRUE;
	else
	{
		VladLogger("*** Lot ID is incorrect or long", "AslCtrl.dll");
		return FALSE;
	}
}

int CAslCtrl::SendLotId() 
{
	int retc = TRANS_ERROR;
	int len = 0;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendLotId","");
		sprintf(szBuf,"%d,",eSetLotId);
		len = strlen(szBuf) + 1; 
		strcat(szBuf, m_sLotID);
		len = strlen(szBuf) + 1; 
		retc = WriteFile(hServerPipe, szBuf, len, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe);
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

BOOL CAslCtrl::SetSubLotId(LPCTSTR sSubLotID) 
{
	m_sSubLotID = sSubLotID ? sSubLotID : "";

	if(m_sSubLotID.GetLength() < MAX_SUBLOTID_STR_LEN)
		return TRUE;
	else
	{
		VladLogger("*** SubLot ID is long", "AslCtrl.dll");
		return FALSE;
	}
}

int CAslCtrl::SendSubLotId() 
{

	int retc = TRANS_ERROR;
	int len = m_sSubLotID.GetLength() + 1;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendSubLotId","");
		sprintf(szBuf,"%d,",eSetSubLotId); 
		strcat(szBuf, m_sSubLotID);
		len = strlen(szBuf) + 1; 
		retc = WriteFile(hServerPipe, szBuf, len, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe);
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

// New Lot returns
// TRANS_OK if correct
// PARAMETER_ERROR if LotID or WaferID are long
// PARAMETER_INCOMPATIBLE when NumWafers incompatible with MissingWafers 
// TRANS_ERROR - problems with PIPE
int CAslCtrl::NewLot(char* sLotID, char* sWaferID, int NumWafers, char * pArray)
{
	if(!SetLotId(sLotID))
		return PARAMETER_ERROR;
	if(!SetSubLotId(sWaferID))
		return PARAMETER_ERROR;
	if(!CheckWafers((DWORD)NumWafers, pArray))
		return PARAMETER_INCOMPATIBLE;

	m_nNumWafers = NumWafers;

	int retc = SendLotId();

	if(TRANS_OK == retc)
	{
		retc = SendSubLotId();
		if(TRANS_OK == retc)
		{
			retc = SendWaferNumber();
			if(TRANS_OK == retc)
			{
				retc = SendMissingWafers();
				if(TRANS_OK == retc)
					retc = NewLot(0);
			}
		}
	}

	return retc;
}

// NewLot(LotId) returns
// TRANS_OK if correct
// PARAMETER_ERROR if LotID is long
// TRANS_ERROR - problems with PIPE
int CAslCtrl::NewLot(char* sLotID)
{
	if(!SetLotId(sLotID))
		return PARAMETER_ERROR;

	int retc = SendLotId();

	if(TRANS_OK == retc)
		retc = NewLot(0);

	return retc;
}

// NewLot() returns
// TRANS_OK if correct
// TRANS_ERROR if write to pipe failed
int CAslCtrl::NewLot()
{
	return NewLot(0);
}

// CheckWafers returns
// 0 if incompatible or pArray is long
// 1 if correct
int CAslCtrl::CheckWafers(int NumWafers, char* pArray)
{
	char localbuf[MAX_MISWAFERS_STR_LEN];
	char  szSep[]   = " ,;\t\n";
	char* szToken;
	int i = 0;
	int j = 0;
	int retc = 0;

	if(!SetMissingWafers(pArray))
		return 0;

	strcpy(localbuf,pArray);

	if(NumWafers < MAX_WAFERS_NUM)
	{
		szToken = strtok(localbuf, szSep);	// first missing wafer's number

		while(szToken != NULL)
		{
			i = atoi(szToken);
			if(i > NumWafers || i < 1)
				break;
			j++;
			szToken = strtok(NULL, szSep);	//	next missing wafer's number
		}
		if((i <= NumWafers && i > 0) || (j == 0 && (strcmp(pArray,"") == 0)))
			retc = 1;
	}
	if(!retc)
		VladLogger("*** Inconsistency between NumWafer and MissingWafer", "AslCtrl.dll");

	return retc;
}

// Real Pipe Command is here
int CAslCtrl::NewLot(int fuflo) 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnNewlot","");
		sprintf(szBuf,"%d",eNewLot); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe);
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

int CAslCtrl::CurrentLot() 
{
	int retc = TRANS_ERROR;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnCurrentlot","");
		sprintf(szBuf,"%d",eCurrentLot); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
			retc = TRANS_OK;
	}

	return retc;
}

BOOL CAslCtrl::AslStarted()
{
	BOOL	retc = FALSE;

	m_bAttachedToAsl = ConnectNamedPipe(hServerPipe,NULL);

	if(!m_bAttachedToAsl)
	{
		DWORD dw = GetLastError();
		if(dw == ERROR_PIPE_CONNECTED)
			m_bAttachedToAsl = TRUE;
		else
		{
			// The client could not connect, so close the pipe. 
			char sMess[100];
			sprintf(sMess,"VisATE ñould not connect to Ñontroller created pipe: LastError code - %d.\n",dw);
			m_pReceiver->StringToClient(GEM_STRID_ERROR_MES, sMess);
	        CloseHandle(hServerPipe);
			hServerPipe = NULL;
			goto ret;
		}
	}
	if(m_bAttachedToAsl)
	{
		m_pReceiver->MessageToClient(START_EXEC_BEGIN);

//		hClientPipe = CreateFile("\\\\.\\pipe\\$AslPipe2$",GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
		hClientPipe = CreateFile("\\\\.\\pipe\\$AslPipe2$",GENERIC_READ,0,NULL,OPEN_EXISTING,0,NULL);
		if( hClientPipe == INVALID_HANDLE_VALUE)
		{
			m_pReceiver->StringToClient(GEM_STRID_ERROR_MES, "AslCtrl.dll *** Connection not established: CreateFile - error occured.");
			m_bAttachedToAsl = false;
			goto ret;
		}

		g_hReceiverThread = CreateThread(NULL, 0, PipeReaderThread, (LPVOID)hClientPipe, 0, NULL);
		if (g_hReceiverThread == NULL) 
		{
			m_pReceiver->StringToClient(GEM_STRID_ERROR_MES, "AslCtrl.dll *** CreateReceiverThread - error occured.");
			m_bAttachedToAsl = false;
			CloseHandle(hClientPipe);
			hClientPipe = NULL;
			goto ret;
		}
		else
			CloseHandle(g_hReceiverThread);

		g_hAslPollingThread =  CreateThread(NULL, 0, AslPollingThread, (LPVOID)g_hAslStartEvent[1], 0, NULL);
		if (g_hAslPollingThread == NULL) 
		{
			m_pReceiver->StringToClient(GEM_STRID_ERROR_MES, "AslCtrl.dll *** CreateAslPollingThread - error occured.");
			m_bAttachedToAsl = false;
			CloseHandle(hClientPipe);
			hClientPipe = NULL;
			goto ret;
		}
		else
			CloseHandle(g_hAslPollingThread);

		// this event used to close ASL polling thread
		g_hAslCloseEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
		if (!g_hAslCloseEvent)
		{
			VladLogger("Failed to create event3","AslCtrl.dll");
			goto ret;
		}
		
		retc = TRUE;
	}
ret:
	return retc;
}

BOOL CAslCtrl::IsProgramValid(LPCTSTR sProg)
{
	BOOL bRet = FALSE;

	ClearStrArray();

	FILE *stream = fopen (sProg,"rb");

	if (!stream)
	{
		VladLogger("Can't open program file.","");
		return bRet;
	}
	long item_size_bytes;
	long items_n;
	long sizeof_custom_header;
	DWORD m_dimension_vld_offset = 0;
	DWORD m_dimension_vld_size = 0;
	DWORD m_database_file_name_id = 0;
	DWORD m_status = 0;
	DWORD m_reserved[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
	DWORD pos = 0;
	long first_record_offset = 0;
	void* buffer = NULL;

	if (fread (&item_size_bytes, sizeof (item_size_bytes), 1, stream) != 1)  goto Err;
	if (fread (&items_n, sizeof (items_n), 1, stream) != 1) goto Err;
	if (fread (&sizeof_custom_header, sizeof (sizeof_custom_header), 1, stream) != 1) goto Err;

	if (fseek (stream, sizeof_custom_header, SEEK_CUR) != 0) goto Err;

	if (fread (&m_dimension_vld_offset,sizeof(DWORD),1,stream) != 1) goto Err;
	if (fread (&m_dimension_vld_size,sizeof(DWORD),1,stream) != 1) goto Err;

	if(m_dimension_vld_size)
	{
		if(buffer = new char[m_dimension_vld_size]) 
		{
			first_record_offset  =	sizeof (item_size_bytes) + 
									sizeof (items_n) + 
									sizeof (sizeof_custom_header) + 
									sizeof_custom_header +
									sizeof (m_dimension_vld_offset) + 
									sizeof (m_dimension_vld_size) +
									sizeof (m_database_file_name_id) +
									sizeof (m_status) +
									sizeof (m_reserved);

			pos = first_record_offset + items_n*(item_size_bytes + 8);
			pos += m_dimension_vld_offset;

			fseek (stream,pos,0);
			fread (buffer,m_dimension_vld_size,1,stream);

			LoadFromBuffer(buffer);
			delete buffer;
			bRet = TRUE;
		}
	}
	else
	{
		// because prg file is defective dimension size = 0 
		// Temporary set LimitSet as "Default" 
		m_pStrArray = new CStringArray;
		m_pStrArray->SetSize(1);
		m_sCurrentLimits = "Default";
		m_pStrArray->SetAt(0,m_sCurrentLimits);
		bRet = TRUE;
//		printf("Selected Program file is empty. Dimension size = 0\n");
//		fclose (stream);
//		return FALSE;
	}
Err:
	fclose (stream);
	if(!bRet)
		VladLogger("Error occured while reading program file.","");

	return bRet;
}

// from  UI\MCTRL\LIB\Bin_db_cpp
BOOL CAslCtrl::LoadFromBuffer (const void *buffer)
{
	WORD idx = 0;
	const char *c = (const char *) buffer;
	WORD m_dimensions_n = 0;
	WORD m_active_dimension = 0;
	CString str;

	idx += sizeof (WORD); // reserved
	m_dimensions_n = (WORD)*(c + idx);
	idx += sizeof(m_dimensions_n);
	m_active_dimension = (WORD)*(c + idx);
	idx += sizeof(m_active_dimension);

	m_pStrArray = new CStringArray;
	m_pStrArray->SetSize(m_dimensions_n,1);

	for (WORD i = 0; i < m_dimensions_n; i++)
	{
		str = (const char *) ( c + idx);
		idx += str.GetLength() + 1;
		m_pStrArray->SetAt(i,str);
		if(i == m_active_dimension)
			m_sCurrentLimits = str;
	}
	return TRUE;
}

void CAslCtrl::ClearStrArray()
{
	if(m_pStrArray)
	{
		for(int i=0; i<m_pStrArray->GetSize(); i++)
			m_pStrArray->RemoveAt(i);
		m_pStrArray->RemoveAll();
		delete m_pStrArray;
		m_pStrArray = NULL;
	}
}

DWORD CAslCtrl::GetWaferNumber()
{
	return m_nNumWafers;
}

const char* CAslCtrl::GetMissingWafers()
{
	return szMissing;
}

const char* CAslCtrl::GetLotId()
{
	memset(szLotID, 0, MAX_LOTID_STR_LEN);
	return strncpy(szLotID, m_sLotID, MAX_LOTID_STR_LEN - 1);
}

const char* CAslCtrl::GetUserName()
{
	return szUserName;
}

BOOL CAslCtrl::CheckAslExistanceAndGenerateAlarm(bool bIsAbortCommand)
{
	BOOL bRetv = FALSE;
	BOOL bAbort = bIsAbortCommand;
	if(!IsAslActive())
	{
		m_bAttachedToAsl = FALSE;
		HANDLE hSendThread = CreateThread(NULL,0,SendStopAndAlarmThread,(LPVOID)bAbort,0,NULL);
		if(!hSendThread)
			VladLogger("Failed to create Send Stop Tread", "AslCtrl.dll");
		else
			bRetv = TRUE;
	}
	return bRetv;
}

BOOL CAslCtrl::AttachedToAsl()
{
	return m_bAttachedToAsl;
}

int CAslCtrl::GetAslInterfaceVer()
{
	return m_nAslInterfaceVer;
}

void CAslCtrl::SetAslInterfaceVer(int num)
{
	m_nAslInterfaceVer = num;
}

DWORD CAslCtrl::GetInterfaceVersion()
{
	return GEM_INTERFACE_VER;
}

void CAslCtrl::ClosePolling()
{
	m_bStopExecBegin = TRUE;

	if(g_hAslCloseEvent)
		SetEvent(g_hAslCloseEvent);
}

void CAslCtrl::SetSkipResetSystem(BOOL Skip)
{
	m_bSkipSystemReset = Skip;
}

void CAslCtrl::SetNetConfigPath(PCSTR path)
{
	if (path)
		m_sNetConfigPath = path;
	else
		m_sNetConfigPath.Empty();
}

