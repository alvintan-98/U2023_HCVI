// AslCtrl.cpp : Defines the entry point for the DLL application.
//
#include "stdafx.h"
//#include <afxdllx.h>
#include "AslCtrl.h"
//#include "Aslwrap.h"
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
HANDLE	g_hAslStartEvent  = NULL;
HANDLE	g_hRemoteSwitchEvent = NULL;
HANDLE	g_hWaitAslThread = NULL;
HANDLE	g_hDualMode = NULL;
BOOL	g_bDisconnect = FALSE;
LPSTR	lpPipeName = "\\\\.\\pipe\\$AslPipe$";
/////////////////////////////////////////////////////////////////////////////
// begin Logger /////////////////////////////////////////////////////////////

#include "C:\Asl_nt\SYSTEM\include\LogUser.h"

#define LOGUSER_PATH "C:\\Asl_nt\\SYSTEM\\bin\\LogUser.dll"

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

char s_szLog[100];

void VladLogger(LPCSTR szSource, LPCSTR szString)
{
	if (!g_hLogUserDLL)
		return;
	char buf[256];
	sprintf(buf, "%s\t%s", szSource, szString);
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

DWORD WINAPI WaitForAslStartEvent(PVOID pvParam)
{
	DWORD rez = 0;
	HANDLE hHand = (HANDLE)pvParam;
	CAslCtrl* g_asl = CAslCtrl::Instate();

	VladLogger(" WaitForAslStartEvent ", "*********************");

	while(1)
	{
		rez = WaitForSingleObject(hHand,5000);
		if(rez == WAIT_OBJECT_0)
		{
			ResetEvent(hHand);
			if(g_bDisconnect)
			{
				VladLogger(" WaitForAslStartEvent Thread - break Disconnect ", "*********************");
				break;	
			}
			if(!g_asl->m_bStartExecBegin)
			{
				g_asl->m_bStartExecBegin =TRUE;
				g_asl->AslStarted();
			}
			break;
		}
	}
	g_bDisconnect = FALSE;
	return 0;
}

DWORD WINAPI PipeReaderThread(PVOID pvParam)
{
	BOOL	bSuccess = TRUE;
	CString sBuf;
	CString str;
	DWORD	cbRead;
	struct buf
	{
		short	n_ID;
		char	msg[1000];
	} buff;
	
	CAslCtrl* g_asl = CAslCtrl::Instate();

	g_hRemoteSwitchEvent = CreateEvent(NULL, FALSE, FALSE, "$Remote_Switched$");

	while(1)
	{
		bSuccess = ReadFile(hClientPipe, (LPVOID)&buff ,sizeof(buff), &cbRead, NULL);
		if( !bSuccess || cbRead == 0)
			break;
		if(buff.n_ID == GEM_CLOSE_DLL_PIPE)
			break;
		else
		{
			if(buff.n_ID < GEM_STRID_INFO_FIRSTID)
			{
				g_asl->m_pReceiver->MessageToClient(buff.n_ID);
				if(cbRead != sizeof(buff.n_ID))
					printf("*** Pipe Message: %d - incorrect lenght: %d\n", buff.n_ID, cbRead);
			}
			else
			{
				if(buff.n_ID < GEM_STRID_INFO_LASTID)
				{
					//if(g_asl->m_bShowInfoMsg)
					g_asl->m_pReceiver->StringToClient(buff.n_ID, buff.msg);
				}
				else
					if(buff.n_ID < GEM_STRID_PP_INFO_LASTID || !g_asl->m_bHideErrorMsg)
						g_asl->m_pReceiver->StringToClient(buff.n_ID, buff.msg);
			}
		}
	}
	CloseHandle(hClientPipe);
	hClientPipe = NULL;

	CloseHandle(g_hRemoteSwitchEvent);
	g_hRemoteSwitchEvent = NULL;
	
//	g_asl->Disconnect();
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
	VladLogger(" CAslCtrl::CAslCtrl ", "*********************");

	cbWrite = 0;
	s_pAslCtrl = this;
	m_pReceiver = new CReceiver;
	m_bAttachedToAsl = FALSE;
	m_bRemote	= FALSE;
	m_bOtherMode = FALSE;
	m_bStartExecBegin = FALSE;
	m_bShowInfoMsg = FALSE;
	m_bHideErrorMsg = FALSE;
	m_bRevisionChanged = FALSE;
	m_bLoader = FALSE;
	m_pStrArray = NULL;
	m_nNumWafers = DEFAULT_WAFERS_NUM;
	m_nScheme = eLastScheme;
	m_nRevision = 0;
//	m_nRevision = DEFAULT_REVISION;
	m_sProgName.Empty();
	m_sLimitsName.Empty();
	strcpy(szUserName,"GEM_User");
	strcpy(szMissing,"\0");
	strcpy(szActiveSites,"\0");
	m_nAutostart = 0;
	m_bLotIdsChanged = FALSE;
	m_bNumWaferChanged = FALSE;
	VladLoggerInit();
	VladLogger("------ RemoteController  Started","");
	return; 
}


BOOL CAslCtrl::Disconnect()
{
	if(m_bAttachedToAsl)
	{
		VladLogger("-------------Disconnect()", "");
		sprintf(szBuf, "%d", eClosePipe); 
		WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}

	g_bDisconnect = TRUE;
	DetachConnection();

	if(m_pReceiver)
	{
		delete m_pReceiver;
		m_pReceiver = NULL;
	}
	
	if(m_pStrArray)
		ClearStrArray();

	if(g_hStartEvent)
	{
		CloseHandle(g_hStartEvent);
		g_hStartEvent = NULL;
	}
	
	if(g_hDualMode)
	{
		CloseHandle(g_hDualMode);
		g_hDualMode = NULL;
	}

	if(g_hWaitAslThread)
	{
		CloseHandle(g_hWaitAslThread);
		g_hWaitAslThread = NULL;
	}

	delete this;
//	m_pReceiver = NULL;
//	m_pStrArray = NULL;
	return TRUE;
}

CAslCtrl::~CAslCtrl()
{
	ClearStrArray();
	VladLogger("------ RemoteController  Closed","");
	VladLoggerDone();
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
	HANDLE hEvent = ::CreateEvent(NULL, FALSE, FALSE, "$Event_VATE_Started$");
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{
		VladLogger("------ VATE Already started","");
		return TRUE;
	}
	else
	{
		CloseHandle(hEvent);
		return FALSE;
	}
}

BOOL CAslCtrl::LaunchAsl()
{
	BOOL				bInheritHandles = FALSE;
	DWORD				dwCreationFlags = 0;
	STARTUPINFO			StartupInfo;
	PROCESS_INFORMATION ProcessInfo;
	BOOL				retc = FALSE;
	DWORD				dwLastError;
	char				sExecutable[128]; 
//	char				sBasePath[10]; 
	// Reinitialize pointer
	if(!m_pReceiver)
		m_pReceiver = new CReceiver;

	// initialize
	size_t theSize =  sizeof(StartupInfo);
	ZeroMemory(&StartupInfo, theSize);
	StartupInfo.dwFlags = STARTF_USESHOWWINDOW;
	StartupInfo.wShowWindow = SW_MINIMIZE;
	StartupInfo.cb = theSize;

//	GetEnvironmentVariable("PROTEUS_BASE",sBasePath,10);

	if(m_nRevision == 0 )
		strcpy(sExecutable,"c:\\asl_nt\\system\\bin\\asl.exe c:\\asl_nt\\system\\config\\users.xxx /Develop /Gem");
	else
		strcpy(sExecutable,"c:\\asl_nt\\system\\bin\\asl1.exe c:\\asl_nt\\system\\config\\users.xxx /Develop /Gem");

//	{
//		strcpy(sExecutable,sBasePath);
//		strcat(sExecutable,"\\system\\bin\\asl.exe ");
//		strcat(sExecutable,sBasePath);
//		strcat(sExecutable,"\\system\\config\\users.xxx /Develop /Gem"); 				// Command line
//	}

	// Make the current working directory the same as the directory containing test.exe
	//	CString sProcess("c:\\asl_nt\\system\\bin\\asl.exe c:\\asl_nt\\system\\config\\users.xxx /Develop");
	/////////////////////////////////////////////////////////////////////////////////////
	// Run asl
	/////////////////////////////////////////////////////////////////////////////////////
	if(!CreateProcess(		NULL,				// Application name
							sExecutable,
							NULL,				// Process Attributes
							NULL,				// Thread Attributes
							bInheritHandles,	// Inherit Handles (TRUE,FALSE)
							dwCreationFlags,	// Creation flags
							NULL,				// environment block - use Create's
							NULL,				// current directory of child process - use Create's
							&StartupInfo,			
							&ProcessInfo))
	{
		dwLastError = GetLastError();
		printf ("Can't start Asl Executable: error code %d\n", dwLastError);
		return false;
	}
	return true;
}

BOOL CAslCtrl::Init()
{
	VladLogger(" INIT ", "*********************");

	g_hStartEvent = ::CreateEvent(NULL, FALSE, FALSE, "$Event_RemoteController_Started$");
	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		AfxMessageBox("Controller is already started!",MB_OK|MB_TOPMOST);
		return FALSE;
	}

	//g_hRemoteSwitchEvent = CreateEvent(NULL, TRUE, FALSE, "$Remote_Switched$");
	

	return PreparePipes();
}

BOOL CAslCtrl::PreparePipes()
{
	VladLogger(" PreparePipes ", "*********************");

	g_hAslStartEvent = CreateEvent(NULL, TRUE, FALSE, "$VisATE_Started_Successfully$");
	if (!g_hAslStartEvent)
	{
		AfxMessageBox("Failed to create event", MB_OK|MB_TOPMOST);
		return FALSE;
	}

//	hServerPipe = CreateNamedPipe(lpPipeName,PIPE_ACCESS_DUPLEX, \
//					PIPE_TYPE_MESSAGE|PIPE_WAIT,1,512,512,5000,NULL);
	hServerPipe = CreateNamedPipe(lpPipeName,PIPE_ACCESS_DUPLEX, \
					PIPE_TYPE_MESSAGE|PIPE_READMODE_MESSAGE|PIPE_WAIT,1,512,512,5000,NULL);

    if (hServerPipe == INVALID_HANDLE_VALUE) 
	{
		printf("Create Server Pipe - invalid handle\n");
		return FALSE;
	}

	DWORD mode = PIPE_WAIT|PIPE_READMODE_MESSAGE;
	if(!SetNamedPipeHandleState(hServerPipe,&mode,NULL,NULL))
	{
		printf("Server Pipe - invalid state\n");
		return FALSE;
	}

	g_hWaitAslThread = CreateThread(NULL,0,WaitForAslStartEvent,(LPVOID)g_hAslStartEvent,0,NULL);
	if(!g_hWaitAslThread)
	{
		printf("Create AslStart Wait Tread - invalid handle\n");
		return FALSE;
	}
	
	return TRUE;
}

BOOL CAslCtrl::LoadProgram(LPCTSTR sProgName, LPCTSTR sLimSet, int NumWafers, char* pArray)
{
	BOOL retval = FALSE;
	int i = CheckWafers((DWORD)NumWafers, pArray);
	if(i)
	{
		if(2 == i)
		{
			m_bNumWaferChanged = TRUE;
			m_nNumWafers = NumWafers;
			strcpy(szMissing,pArray);
		}
		retval = LoadProgram(sProgName, sLimSet);
	}
	return retval;
}

BOOL CAslCtrl::LoadProgram(LPCTSTR sProgName, LPCTSTR sLimSet)
{
	BOOL retval = FALSE;
	m_sProgName = sProgName;
	m_sLimitsName = sLimSet;
	

	if(BeepIfLocal())
		return retval;

	if(m_bAttachedToAsl)
	{
		if( (m_sProgName.Find("Manual.prg") >= 0) || (m_sProgName.Find("Manual1.prg") >= 0))
		{		//	Manual - 6.0 (Revision == 1)
			if( m_nRevision == 0)
			{	// from 5.2 to 6.0
				m_pReceiver->MessageToClient(PP_SELECT_BEGIN);
				m_bRevisionChanged = TRUE;
				VladLogger("-------------OnLoad()", "CHANGE Revision");
				CloseAsl();
				m_nRevision = 1;
				retval = true;
			}
			else
			{	// stay in 6.0
				VladLogger("-------------OnLoad()", "");
				SendUpdatedParams();
				sprintf(szBuf, "%d,", eLoadProgram);
				strcat(szBuf, m_sProgName);
				strcat(szBuf, ",");
				strcat(szBuf, m_sLimitsName);
				retval = WriteFile(hServerPipe, szBuf, sizeof(szBuf), &cbWrite, NULL);
				FlushFileBuffers(hServerPipe); 
			}
		}
		else
		{	// program is ver 5.2
			if( m_nRevision == 1)
			{	// from 6.0 to 5.2
				m_pReceiver->MessageToClient(PP_SELECT_BEGIN);
				m_bRevisionChanged = TRUE;
				VladLogger("-------------OnLoad()", "CHANGE Revision");
				CloseAsl();
				m_nRevision = 0;
				retval = true;
			}
			else
			{	// stay in 6.0
				VladLogger("-------------OnLoad()", "");
				SendUpdatedParams();
				sprintf(szBuf, "%d,", eLoadProgram);
				strcat(szBuf, m_sProgName);
				strcat(szBuf, ",");
				strcat(szBuf, m_sLimitsName);
				retval = WriteFile(hServerPipe, szBuf, sizeof(szBuf), &cbWrite, NULL);
				FlushFileBuffers(hServerPipe); 
			}
		}
	}
	else
	{
		if( (m_sProgName.Find("Manual.prg") >= 0) || (m_sProgName.Find("Manual1.prg") >= 0))
			m_nRevision = 1;
		else
			m_nRevision = 0;

		m_bRevisionChanged = FALSE;
		SendUpdatedParams();
		LaunchAsl();
		retval = true;
	}
	return retval;
}

BOOL CAslCtrl::SendDefaultParams()
{
	if(SendScheme())
		if(SendAutoStartForNewLot())
			if(SendLotId())
				if(SendSubLotId())
					if(SendWaferNumber())
						if(SendMissingWafers())
							if(SendStatusSendInfo())
								return TRUE;
	return FALSE;
}

BOOL CAslCtrl::SetWaferNumber(int num)
{
	if(num <= MAX_WAFERS_NUM)
	{
		m_nNumWafers = num;
		m_bNumWaferChanged = TRUE;
	}
	else
	{
		printf("*** Wafers number greater than Max value\n");
		return FALSE;
	}
	return TRUE;
}

BOOL CAslCtrl::SendWaferNumber()
{
	BOOL retval = FALSE;
	
//	if(BeepIfLocal())
//		return retval;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendWaferNumber", "");
		sprintf(szBuf, "%d,%d", eNumWaferInLot, m_nNumWafers);
		retval = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retval;
}

BOOL CAslCtrl::SetScheme(int num)
{
	if(num < eLastScheme)
		m_nScheme = num;
	else
	{
		printf("*** Scheme number greater than Max value\n");
		return false;
	}
	return true;
}
	
BOOL CAslCtrl::SendScheme()
{
	BOOL retval = FALSE;

//	if(BeepIfLocal())
//		return retval;

	if(m_bAttachedToAsl)
	{
		if(m_nScheme < eLastScheme)
		{
			VladLogger("-------------SendSceme", "");
			sprintf(szBuf, "%d,%d", eSetScheme,m_nScheme);
			retval = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
			FlushFileBuffers(hServerPipe); 
		}
		else
			printf("*** Scheme number greater than Max value\n");
	}
	return retval;
}

WORD CAslCtrl::GetScheme()
{
	return m_nScheme;
}

// Only for Prober with OCR for start automaticaly after LotID is received
BOOL CAslCtrl::SetAutoStartForNewLot(int autostart)
{
	m_nAutostart = autostart;
	return TRUE;
}

BOOL CAslCtrl::SendAutoStartForNewLot()
{
	BOOL retval = FALSE;

//	if(BeepIfLocal())
//		return retval;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendAutoStartForNewLot()", "");
		sprintf(szBuf, "%d,%d", eSetAutoStart,m_nAutostart);
		retval = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retval;
}

BOOL CAslCtrl::SetStatusSendInfo(int yes_no)
{
	m_nSendInfo = yes_no;

	return TRUE;
}

BOOL CAslCtrl::SendStatusSendInfo()
{
	BOOL retval = FALSE;
	
//	if(BeepIfLocal())
//		return retval;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnSetStatusSendInfo()", "");
		sprintf(szBuf, "%d,%d", eSendInfo, m_nSendInfo);
		retval = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retval;
}

BOOL CAslCtrl::SetMissingWafers(char* pArray)
{
	int len = strlen(pArray);
	
	if(len >= MAX_MISWAFERS_STR_LEN)
	{
		printf("*** Missing wafer array is long\n");
		return FALSE;
	}
	strcpy(szMissing,pArray);
	return TRUE;
}

BOOL CAslCtrl::SendMissingWafers()
{
	BOOL retval = FALSE;
	
//	if(BeepIfLocal())
//		return retval;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendMissingWafers", "");
		sprintf(szBuf, "%d,", eMissingWafers);
		strcat(szBuf,szMissing);
		retval = WriteFile(hServerPipe, szBuf, sizeof(szBuf), &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retval;
}

BOOL CAslCtrl::SetActiveSites(char* pArray)
{
	int len = strlen(pArray);
	
	if(len >= MAX_MISWAFERS_STR_LEN)
	{
		printf("*** Active sites array is long\n");
		return FALSE;
	}
	strcpy(szActiveSites,pArray);
	return TRUE;
}

BOOL CAslCtrl::SendActiveSites()
{
	BOOL retval = FALSE;
	
//	if(BeepIfLocal())
//		return retval;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnSetActiveSites()", "");
		sprintf(szBuf, "%d,", eActivateSites);
		strcat(szBuf,szActiveSites);
		int i = strlen(szBuf);
		retval = WriteFile(hServerPipe, szBuf, sizeof(szBuf), &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retval;
}


BOOL CAslCtrl::StartProgram()
{
	BOOL retc = FALSE;

	if(BeepIfLocal())
		return retc;
	
	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnStart()","");
		sprintf(szBuf,"%d",eStartProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

BOOL CAslCtrl::StopProgram() 
{
	BOOL retc = FALSE;

	if(BeepIfLocal())
		return retc;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnStop()","");
		sprintf(szBuf,"%d",eStopProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

void CAslCtrl::ClosePipe() 
{
	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnClosePipe()","");
		sprintf(szBuf,"%d",eClosePipe); 
		WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
}

BOOL CAslCtrl::CloseAsl() 
{
	BOOL retc = FALSE;

//	if(BeepIfLocal())
//		return retc;
	
	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnCloseASL()","");
		sprintf(szBuf,"%d",eCloseAsl); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
		if(retc)
		{
//			Sleep(500);
//			VladLogger("-------------OnClosePipe()","");
//			sprintf(szBuf,"%d",eClosePipe); 
//			retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
//			FlushFileBuffers(hServerPipe); 
		}
	}
	return retc;
}

BOOL CAslCtrl::DetachConnection()
{
	VladLogger(" DetachConnection", "*********************");

	if(hServerPipe)
	{
		DisconnectNamedPipe(hServerPipe);
		CloseHandle(hServerPipe);
		hServerPipe = NULL;
	}
	m_bAttachedToAsl = FALSE;
	Sleep(0);
//	Sleep(500);

	return TRUE;
}

BOOL CAslCtrl::SetOperName(LPCTSTR sName)
{
	BOOL retc = FALSE;

	//if(BeepIfLocal())
	//	return retc;
	
	if(m_bAttachedToAsl)
	{
		if(strcmp(szUserName,sName))
		{
			strcpy(szUserName,sName);
			VladLogger("-------------OnSetOperName","");
			sprintf(szBuf,"%d,",eSetOperName); 
			strcat(szBuf,sName);
			retc = WriteFile(hServerPipe, szBuf, sizeof(szBuf), &cbWrite, NULL);
			FlushFileBuffers(hServerPipe); 
		}
	}
	return retc;
}

BOOL  CAslCtrl::SetLoginName(LPCTSTR sName)
{
	BOOL retc = TRUE; 
	VladLogger("-------------OnSetLoginName","");
	sprintf(szBuf,"%d,",eSetOperName); 
	strcat(szBuf,sName);
	retc = WriteFile(hServerPipe, szBuf, sizeof(szBuf), &cbWrite, NULL);
	FlushFileBuffers(hServerPipe); 
	return retc;
}

BOOL CAslCtrl::GoRemote() 
{

	DWORD rez = 0;
	BOOL retc = FALSE;

	VladLogger("-------------OnGoRemote()","");
	if(m_bAttachedToAsl)
	{
		if(!m_bRemote)
		{
			sprintf(szBuf, "%d", eGoRemote); 

			WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
			FlushFileBuffers(hServerPipe); 
//			Sleep(500);
			rez = WaitForSingleObject(g_hRemoteSwitchEvent, 1000);
			//if(rez == WAIT_OBJECT_0)
			//{
				//ResetEvent(g_hRemoteSwitchEvent);
			
				if(m_bRemote)
				{
					//only if remote was sucessfull
					retc = TRUE;
				}
			//}
		}
	}
	else
	{
		if(m_bOtherMode)
		{
			VladLogger("-------GoRemote Failed","");
		}
		else
		{
			if(!m_bRemote)
			{
				retc = m_bRemote = TRUE;
				if(m_pReceiver)
					m_pReceiver->MessageToClient(GEM_ASL_GO_REMOTE);
			}
		}
	}
	return retc;
}

void CAslCtrl::GoRemoteSuccess()
{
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
	BOOL retc = FALSE;

	VladLogger("-------------OnGoLocal()","");

	if(m_bAttachedToAsl)
	{
		if(m_bRemote)
		{
			sprintf(szBuf,"%d",eGoLocal); 
			

			WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
			FlushFileBuffers(hServerPipe);
//			Sleep(500);
			rez = WaitForSingleObject(g_hRemoteSwitchEvent, 1000);
			//if(rez == WAIT_OBJECT_0)
			//{
				//ResetEvent(g_hRemoteSwitchEvent);

				if(!m_bRemote)
				{
					//only if local was sucessfull
					retc = TRUE;
				}
			//}
		}
	}
	else
	{
		if(m_bOtherMode)
			VladLogger("-------GoLocal Failed","");
		else
		{
			if(m_bRemote)
			{
				retc = TRUE;
				m_bRemote = FALSE;
				if(m_pReceiver)
					m_pReceiver->MessageToClient(GEM_ASL_GO_LOCAL);
			}
		}
	}
	return retc;
}

void CAslCtrl::GoLocalSuccess()
{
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

BOOL CAslCtrl::ResumeProgram() 
{
	BOOL retc = FALSE;

	if(BeepIfLocal())
		return retc;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnResume()","");
		sprintf(szBuf,"%d",eResumeProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

BOOL CAslCtrl::PauseProgram() 
{
	BOOL retc = FALSE;

	if(BeepIfLocal())
		return retc;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnPause()","");
		sprintf(szBuf,"%d",ePauseProgram); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

BOOL CAslCtrl::CloseLot() 
{
	BOOL retc = FALSE;

	if(BeepIfLocal())
		return retc;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnCloseLot()","");
		sprintf(szBuf,"%d",eCloseLot); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

BOOL CAslCtrl::SetLotId(LPCTSTR sLotID) 
{
	if(m_sLotID.Compare(sLotID))
	{
		m_sLotID = sLotID;
		strcpy(szLotID,m_sLotID); // TBD
		m_bLotIdsChanged = TRUE;
	}
	return true;
}

BOOL CAslCtrl::SendLotId() 
{
	BOOL retc = FALSE;
	int len = m_sLotID.GetLength() + 1;

//	if(BeepIfLocal())
//		return retc;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendLotId","");
		sprintf(szBuf,"%d,",eSetLotId); 
		strcat(szBuf, m_sLotID);
		retc = WriteFile(hServerPipe, szBuf, len + COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

BOOL CAslCtrl::SetSubLotId(LPCTSTR sSubLotID) 
{
	if(m_sSubLotID.Compare(sSubLotID))
	{
		m_sSubLotID = sSubLotID;
		m_bLotIdsChanged = TRUE;
	}
	return true;
}

BOOL CAslCtrl::SendSubLotId() 
{
	BOOL retc = FALSE;
	int len = m_sSubLotID.GetLength() + 1;

//	if(BeepIfLocal())
//		return retc;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------SendSubLotId","");
		sprintf(szBuf,"%d,",eSetSubLotId); 
		strcat(szBuf, m_sSubLotID);
		retc = WriteFile(hServerPipe, szBuf, len + COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

BOOL CAslCtrl::NewLot(int Upload, int NumWafers, char* pArray) 
{
	BOOL retc = FALSE;

	int i = CheckWafers((DWORD)NumWafers, pArray);
	if(i)
	{
		if(2 == i)
		{
			m_bNumWaferChanged = TRUE;
			m_nNumWafers = NumWafers;
			strcpy(szMissing,pArray);
		}
		retc = NewLot(Upload);
	}
	return retc;
}

// CheckWafers returns
// 0 if incompatible
// 1 if not changed
// 2 if changed and correct
int CAslCtrl::CheckWafers(int NumWafers, char* pArray)
{
	char localbuf[MAX_MISWAFERS_STR_LEN];
	char  szSep[]   = " ,;\t\n";
	char* szToken;
	int i = 0;
	int j = 0;
	int retc = 0;

	if( m_nNumWafers == (DWORD)NumWafers && !strcmp(szMissing,pArray))
		return 1;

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
			retc = 2;
	}
	if(!retc)
		printf("Inconsistency between NumWafer and MissingWafer\n");

	return retc;
}

void CAslCtrl::SendUpdatedParams()
{
	if(m_bLotIdsChanged)
	{
		if(m_nScheme != eWaferAutoProber || m_bLoader)
		{
			SendLotId();
			if(m_nScheme == eWaferManualProber || m_bLoader)
				SendSubLotId();
		}
		m_bLotIdsChanged = FALSE;
	}
	if(m_bNumWaferChanged)
	{
		if(m_nScheme == eWaferManualProber || m_bLoader)
		{
			SendWaferNumber();
			SendMissingWafers();
		}
		m_bNumWaferChanged = FALSE;
	}
}

BOOL CAslCtrl::NewLot(int Upload) 
{
	BOOL retc = FALSE;

	if(BeepIfLocal())
		return retc;

	if(m_bAttachedToAsl)
	{
		SendUpdatedParams();
		
		if(Upload)
			VladLogger("-------------OnNewlot Upload","");
		else
			VladLogger("-------------OnNewlot woUpload","");
		sprintf(szBuf,"%d,%d",eNewLot,Upload); 
		retc = WriteFile(hServerPipe, szBuf, 2*sizeof(int)+1, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

BOOL CAslCtrl::CurrentLot() 
{
	BOOL retc = FALSE;

	if(BeepIfLocal())
		return retc;

	if(m_bAttachedToAsl)
	{
		VladLogger("-------------OnCurrentlot","");
		sprintf(szBuf,"%d",eCurrentLot); 
		retc = WriteFile(hServerPipe, szBuf, COMMAND_SIZE, &cbWrite, NULL);
		FlushFileBuffers(hServerPipe); 
	}
	return retc;
}

void CAslCtrl::OnStartasl() 
{
	LaunchAsl();
}

BOOL CAslCtrl::AslStarted()
{
	BOOL	retc = FALSE;

//	m_bAttachedToAsl = ConnectNamedPipe(hServerPipe,NULL) ?
//			 TRUE : (GetLastError() == ERROR_PIPE_CONNECTED); 

	m_bAttachedToAsl = ConnectNamedPipe(hServerPipe,NULL);

	if(!m_bAttachedToAsl)
	{
		DWORD dw = GetLastError();
		if(dw == ERROR_PIPE_CONNECTED)
			m_bAttachedToAsl = TRUE;
		else
		{
			printf("Could not connect to pipe: LastError code - %d\n",dw);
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
			m_bAttachedToAsl = false;
			printf("Connection not established: CreateFile - error occured \n");
			goto ret;
		}
		g_hReceiverThread = CreateThread(NULL, 0, PipeReaderThread, (LPVOID)hClientPipe, 0, NULL);
		if (g_hReceiverThread == NULL) 
		{
			m_bAttachedToAsl = false;
			CloseHandle(hClientPipe);
			hClientPipe = NULL;
			printf("CreateRerceiverThread - error occured \n");
			goto ret;
		}
		else
			CloseHandle(g_hReceiverThread);
		retc = TRUE;
	}
	else
	{
		// The client could not connect, so close the pipe. 
		printf("VisATE could not connect to Controller created pipe\n");
        CloseHandle(hServerPipe);
		hServerPipe = NULL;
	}
ret:
	return retc;
}

BOOL CAslCtrl::BeepIfLocal()
{
	if(!m_bRemote)
	{
		printf("All comands on Local mode are disabled\n");
		Beep(500,50);
		return TRUE;
	}
	return FALSE;
}

BOOL CAslCtrl::IsProgramValid(LPCTSTR sProg)
{
	BOOL bRet = FALSE;

	ClearStrArray();

	FILE *stream = fopen (sProg,"rb");

	if (!stream)
	{
		printf("Can't open program file.\n");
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
		printf("Selected Program file is empty. Dimension size = 0\n");
		fclose (stream);
		return FALSE;
	}
Err:
	fclose (stream);
	if(!bRet)
		printf("Error occured while reading program file\n");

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
	m_pStrArray->SetSize(m_dimensions_n);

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

BOOL CAslCtrl::IsEndLotWoUploadAvailable()
{
	return m_pReceiver->m_bEnableEndLotWoUpload;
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
//	return szLotID;
	return strcpy(szLotID,m_sLotID);
}

const char* CAslCtrl::GetUserName()
{
	return szUserName;
}