  #if !defined(My_AslCtrl_h)
#define My_AslCtrl_h

#pragma once

#include "C:/Asl_nt/ui/asl/include/GemMessages.h"

typedef VOID (* LPFNDLLFUNC1)(SHORT);
typedef VOID (* LPFNDLLFUNC2)(SHORT,LPCSTR);
typedef BOOL (* LPFNDLLFUNC3)(VOID);

#define COMMAND_SIZE 4

#ifdef DLL_EXPORTS
#define ASLCTRL_API extern "C" __declspec(dllexport)
#else
#define ASLCTRL_API extern "C" __declspec(dllimport)
#endif

ASLCTRL_API BOOL ExportF1(void* pFunc);
ASLCTRL_API BOOL ExportF2(void* pFunc);
ASLCTRL_API BOOL ExportF3(void* pFunc);

class CReceiver;
class AFX_EXT_CLASS CAslCtrl
{

public:
	CAslCtrl(void);
	~CAslCtrl();
	
	CReceiver*	m_pReceiver; 
	BOOL	m_bAttachedToAsl;
	BOOL	m_bRemote;
	BOOL	m_bOtherMode;
	BOOL	m_bStartExecBegin;
	BOOL	m_bShowInfoMsg;
	BOOL	m_bHideErrorMsg;
	BOOL	m_bRevisionChanged;
	BOOL	m_bLoader;
	BOOL	m_bLotIdsChanged;
	BOOL	m_bNumWaferChanged;
	static	CAslCtrl* Instate();

	DWORD	cbWrite;
	DWORD	m_nNumWafers;
	WORD	m_nRevision;
	WORD	m_nScheme;
	WORD	m_nAutostart;
	WORD	m_nSendInfo;
	
	char	szBuf[512];
	char	szMissing[MAX_MISWAFERS_STR_LEN];
	char	szActiveSites[MAX_MISWAFERS_STR_LEN];
	char	szLotID[MAX_LOTID_STR_LEN];
	char	szSubLotID[MAX_SUBLOTID_STR_LEN];
	char	szUserName[MAX_USERNAME_STR_LEN];

	CStringArray* m_pStrArray;
	CString m_sCurrentLimits;
	CString m_sProgName;
	CString m_sLimitsName;
	CString m_sLotID;
	CString m_sSubLotID;

	BOOL IsAslActive();
	BOOL LaunchAsl();
	BOOL Init();
	BOOL PreparePipes();
	BOOL AslStarted();

	BOOL LoadProgram(LPCTSTR sProgName, LPCTSTR sLimSet);
	BOOL LoadProgram(LPCTSTR sProgName, LPCTSTR sLimSet, int NumWafers, char* pArray);

	BOOL GoRemote();
	void GoRemoteSuccess();
	BOOL GoLocal();
	void GoLocalSuccess();
	BOOL IsRemote();
	BOOL ResumeProgram();
	BOOL PauseProgram();
	BOOL StartProgram();
	BOOL StopProgram();
	BOOL SetOperName(LPCTSTR sName);
	BOOL SetLoginName(LPCTSTR sName);
	BOOL NewLot(int Upload);
	BOOL NewLot(int Upload, int NumWafers, char* pArray);
	int  CheckWafers(int NumWafers, char* pArray);
	BOOL CurrentLot();
	BOOL CloseLot();
	void OnStartasl();
	BOOL CloseAsl();
	void ClosePipe();
	BOOL IsTesterBusy();
	BOOL DetachConnection();
	BOOL Disconnect();
	BOOL IsProgramValid(LPCTSTR sProg);
	BOOL IsEndLotWoUploadAvailable();

	BOOL LoadFromBuffer(const void *buffer);
	void ClearStrArray();
	BOOL BeepIfLocal();

	BOOL SetScheme(int num);
	BOOL SetAutoStartForNewLot(int autostart); // only for prober with PCWL property (with OCR )
	BOOL SetWaferNumber(int num);
	BOOL SetMissingWafers(char* pArray);
	BOOL SetActiveSites(char* pArray);
	BOOL SetLotId(LPCTSTR sLotID);
	BOOL SetSubLotId(LPCTSTR sSubLotID);
	BOOL SetStatusSendInfo(int yes_no);
	
	WORD GetScheme();
	DWORD GetWaferNumber();
	const char* GetMissingWafers();
	const char* GetLotId();		//	returns full lot name (Lot_Sublot_wXXX) for wafer lot
	const char* GetUserName();

	BOOL SendScheme();
	BOOL SendAutoStartForNewLot();
	BOOL SendWaferNumber();
	BOOL SendMissingWafers();
	BOOL SendActiveSites();
	BOOL SendLotId();
	BOOL SendSubLotId();
	BOOL SendDefaultParams();
	void SendUpdatedParams();
	void RemoteSwitchingFailed();
	BOOL SendStatusSendInfo();
};

#endif

