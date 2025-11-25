#if !defined(My_AslCtrl_h)
#define My_AslCtrl_h

#pragma once

#include "GemMessages.h"

typedef VOID (* LPFNDLLFUNC1)(SHORT);
typedef VOID (* LPFNDLLFUNC2)(SHORT,LPCSTR);
typedef BOOL (* LPFNDLLFUNC3)(VOID);
typedef VOID (* LPFNDLLFUNC4)(SHORT,SHORT);

#define COMMAND_SIZE 4

#ifdef DLL_EXPORTS
#define ASLCTRL_API extern "C" __declspec(dllexport)
#else
#define ASLCTRL_API extern "C" __declspec(dllimport)
#endif

ASLCTRL_API BOOL ExportF1(void* pFunc);
ASLCTRL_API BOOL ExportF2(void* pFunc);
ASLCTRL_API BOOL ExportF3(void* pFunc);
ASLCTRL_API BOOL ExportF4(void* pFunc);

//////////////////////////////////////////////////////////
// transactions return codes
#define TRANS_ERROR				0
#define TRANS_OK				1
// additional return codes for parametric AslCrtl commands
#define PARAMETER_ERROR			-1
#define PARAMETER_INCOMPATIBLE	-2
// reject command if interface version in VATE is old
#define TRANS_REJECTED			-3
//////////////////////////////////////////////////////////
// SetupHandler  errors
#define HANDLER_NAME_ERROR			-2
#define HANDLER_SITE_NUMBER_ERROR	-3
#define HANDLER_ACTIVE_SITE_ERROR	-4
// also PARAMETER_ERROR but it can not occur for SetupHandler 
//////////////////////////////////////////////////////////

enum Init_Dll_return_Codes
{
	eInitOK,			//	only this one is OK
	eErrorInstance2,
	eErrorAslActive,
	eCreateEventFailed,
	eCreateEventFailed1,
	eCreateEventFailed2,
	eCreateEventFailed3,
	eCreatePipeFailed,
	eSetPipeStateFailed,
	eCreateThreadFailed,
	eLastCode,
};

/////////////////////////////////////////////////////////////////////////////

class AFX_EXT_CLASS CAslCtrl
{
	friend class CReceiver;

public:
	CAslCtrl(void);

private:	
	~CAslCtrl();
	BOOL	m_bRemote;
	BOOL	m_bAttachedToAsl;
	BOOL	m_bAllowedManual;
	WORD	m_nScheme;
	WORD	m_nSendInfo;
	BOOL	m_bOtherMode;
	int		m_nAlarm;
	int		m_nAslInterfaceVer;
	BOOL	m_bConnected;
	BOOL	m_bSkipSystemReset;

	DWORD	cbWrite;
	DWORD	m_nNumWafers;
	char	szBuf[512];
	char	szMissing[MAX_MISWAFERS_STR_LEN];
	char	szLotID[MAX_LOTID_STR_LEN];
	char	szUserName[MAX_USERNAME_STR_LEN];
	char	szLoginName[MAX_USERNAME_STR_LEN];

	CString m_sCurrentLimits;
	CString m_sProgName;
	CString m_sLimitsName;
	CString m_sLotID;
	CString m_sSubLotID;
	CString m_sNetConfigPath;

public:
	CStringArray* m_pStrArray;
	CReceiver*	m_pReceiver; 
	static	CAslCtrl* Instate();
	BOOL	m_bStartExecBegin;
	BOOL	m_bStopExecBegin;
	BOOL	m_bHideErrorMsg;

	BOOL AslStarted();
	BOOL IsAslActive();
	int  Init();
	BOOL IsRemote();
	BOOL AttachedToAsl();
	BOOL SetLoginName(LPCTSTR sName);
	BOOL SetStatusSendInfo(int yes_no);
	BOOL GetStatusSendInfo();
	void SetAllowManual(BOOL allow = TRUE);
	BOOL GetAllowManual();


	BOOL  IsProgramValid(LPCTSTR sProg);
	WORD  GetScheme();
	int   GetAslInterfaceVer();
	DWORD GetWaferNumber();
	const char* GetMissingWafers();
	const char* GetLotId();		//	returns full lot name (Lot_Sublot_wXXX) for wafer lot
	const char* GetUserName();

//	BOOL  IsTesterBusy();
	BOOL  Disconnect();
	
	//  exrternal AslCtrl commands
	BOOL LaunchAsl();
	int  NewLot();
	int  NewLot(char* sLotID, char* sWaferID, int NumWafers, char * pArray);
	int  NewLot(char* sLotID);
	int  LoadProgram(LPCTSTR sProgName, LPCTSTR sLimSet);
	int  AbortProgram();
	int  CloseLot();
	int  CurrentLot();
	BOOL GoRemote();
	BOOL GoLocal();
	int  ResumeProgram();
	int  PauseProgram();
	int  StartProgram();
	int  StopProgram();
	int  AllowManualHandler();
	int  SendStatusSendInfo();
	int  SetOperName(LPCTSTR sName);
	int  CloseAsl();
	int  SetupHandler(LPCTSTR sHandlerName, int NumSites, int RobotCategory, char* pActiveSites);
	DWORD GetInterfaceVersion();
	void  SetSkipResetSystem(BOOL Skip);
	void  SetNetConfigPath(PCSTR path);

// private functions
private:	

	BOOL CheckAslExistanceAndGenerateAlarm(bool bIsAbortCommand);

	BOOL DetachConnection();
	BOOL PreparePipes();
	void ClosePolling();
	
	BOOL LoadFromBuffer(const void *buffer);
	void ClearStrArray();
	BOOL SetScheme(int num); // set AslCtrl's  m_nScheme variable
	void SetAslInterfaceVer(int num);
	void RemoteSwitchingFailed();
	void GoLocalSuccess();
	void GoRemoteSuccess();

	int  SetWaferNumber(int num);
	int  SetMissingWafers(char* pArray);
	int  CheckWafers(int NumWafers, char* pArray);
	BOOL SetLotId(LPCTSTR sLotID);
	BOOL SetSubLotId(LPCTSTR sSubLotID);

	// internal AslCtrl commands
	int  ClosePipe();
	int  SendWaferNumber();
	int  SendMissingWafers();
	int  SendLotId();
	int  SendSubLotId();
	int  NewLot(int Upload); //	real pipe command (Upload parameter is not used now)
	int  SendCtrlVersion();

	BOOL run_launcher_exe();
	BOOL run_asl_exe();
	void append_command_line(char* sCommandLine);
};

#endif

