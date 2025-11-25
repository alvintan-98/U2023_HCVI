// Receiver.cpp : implementation file
//
#include "stdafx.h"
#include "AslCtrl.h"
#include "Receiver.h"
#include "C:\Asl_nt\SYSTEM\include\LogUser.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// explicit dll function pointer links
// the below function pointers are globals for this dll which point
// to routines in AslDisp.exe which must be resident to run.

LPFNDLLFUNC1 MesFromAsl;
LPFNDLLFUNC2 StrFromAsl;
LPFNDLLFUNC3 IsRemote;

// Logger /////////////////////////////////////////////////////////////////
#include "C:\Asl_nt\SYSTEM\include\LogUser.h"
#define LOGUSER_PATH "C:\\Asl_nt\\SYSTEM\\bin\\LogUser.dll"
void VladLogger(LPCSTR szSource, LPCSTR szString);
// end Logger /////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// CReceiver
CReceiver::CReceiver()
{
	m_pDll = CAslCtrl::Instate();
	m_pDll->m_pReceiver = this;
	m_bWafer = FALSE;
	m_bAutoLoading = FALSE;
	m_bHandlerSimple = FALSE;
	m_bHandlerManual = FALSE;
	m_bEnableEndLotWoUpload = FALSE;
	m_bAutoStartOnNewLot = FALSE;
}

CReceiver::~CReceiver()
{
	// To terminate the application when all objects created with
	// 	with automation, the destructor calls AfxOleUnlockApp.
	//  Among other things, this will destroy the main dialog
	if (m_pDll != NULL)
		m_pDll->m_pReceiver = NULL;
}

//////////////////////////////////////////////////////////
// Pointers of functions in Executable
///////////////////////////////////////
ASLCTRL_API BOOL ExportF1(void* pFunc)
{
	MesFromAsl = (LPFNDLLFUNC1)pFunc;
	if (MesFromAsl != NULL)
		return TRUE;
	return FALSE;
}

ASLCTRL_API BOOL ExportF2(void* pFunc)
{
	StrFromAsl = (LPFNDLLFUNC2)pFunc;
	if (StrFromAsl != NULL)
		return TRUE;
	return FALSE;
}

ASLCTRL_API BOOL ExportF3(void* pFunc)
{
	IsRemote = (LPFNDLLFUNC3)pFunc;
	if (IsRemote != NULL)
		return TRUE;
	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// CReceiver message handlers

void CReceiver::MessageToClient(short LParam) 
{
	short lp = LParam;
	
	switch(LParam)
	{
		case RESUME_FAIL:
			VladLogger("**** Msg RESUME_FAIL","****    ****");
			break;

		case GEM_SET_DIAL_ALARM:
			VladLogger(" Msg GEM_SET_DIAL_ALARM","****  ****");
			break;
		
		case GEM_DEL_DIAL_ALARM:
			VladLogger(" Msg GEM_DEL_DIAL_ALARM","*********");
			break;

		case WAFER_END:
			VladLogger(" Msg Wafer_END   ****","");
			break;

		case LOT_END:
			VladLogger(" Msg LOT_END","**** END OF TEST ****");
			break;

		case LOT_CLOSE_BEGIN:
			VladLogger(" Msg LOT_CLOSE_BEGIN","**** LOT_CLOSING ***");
			break;

		case LOT_CLOSE_SUCCESS:
			VladLogger(" Msg LOT_CLOSE_SUCCESS","**** LOT_CLOSED ****");
			break;

		case START_SUCCESS:
			VladLogger(" Msg START_SUCCESS", "**** Working ****");
			break;

		case START_BEGIN:
			VladLogger(" Msg START_BEGIN", "**** STARTING ****");
			break;

		case START_FAIL:
			VladLogger(" Msg START_FAIL", "**** SETING UP ****");
			break;

		case STOP_BEGIN:
			VladLogger(" Msg STOP_BEGIN", "**** STOPING ****");
			break;
		
		case STOP_SUCCESS:
			VladLogger(" Msg STOP_SUCCESS", "**** IDLE ****");
			break;
		
		case STOP_FAIL:
			VladLogger(" Msg STOP_FAIL", "****       ****");
			break;
		
		case PAUSE_BEGIN:
			VladLogger(" Msg PAUSE_BEGIN", "**** PAUSING ****");
			break;

		case PAUSE_FAIL:
			VladLogger(" Msg PAUSE_FAIL", "**** PAUSED ****");
			break;

		case PAUSE_SUCCESS:
			VladLogger(" Msg PAUSE_SUCCESS", "**** PAUSED ****");
			break;
		
		case RESUME:
			VladLogger(" Msg RESUME", "**** Working ****");
			break;

		case GEM_ALARM_ON:
			VladLogger(" Msg GEM_ALARM_ON", "**** ALARM PAUSING");
			break;

		case GEM_ALARM_OFF:
			VladLogger(" Msg GEM_ALARM_OFF", "**** PAUSED ****");
			break;
	
		case GEM_ALARM_STOP_PROG:
			VladLogger(" Msg GEM_ALARM_STOP_PROG", "**** ALARM PAUSING ****");
			break;
		
		case NEW_LOT_BEGIN:
			VladLogger(" Msg NEW_LOT_BEGIN", "**** SETING UP LOT ****");
			break;

		case START_EXEC_BEGIN:
			VladLogger(" Msg START_EXEC_BEGIN", "**** INIT ****");
			m_pDll->m_bStartExecBegin = TRUE;
			break;

		case START_EXEC_SUCCESS:
			VladLogger(" Msg START_EXEC_SUCCESS", "**** IDLE ****");
			m_pDll->m_bStartExecBegin = FALSE;
			if(m_pDll->m_bLoader)
				m_pDll->SetLoginName(m_pDll->szUserName);
			m_pDll->SendDefaultParams();
			if(m_pDll->m_bRevisionChanged || m_pDll->m_bLoader)
			{
				if(!m_pDll->m_sProgName.IsEmpty())
					m_pDll->LoadProgram(m_pDll->m_sProgName,m_pDll->m_sLimitsName);
			}
			break;

		case START_EXEC_FAIL:
			VladLogger(" Msg START_EXEC_FAIL", "****  Workstation Ready  ****");
			m_pDll->DetachConnection();
			m_pDll->PreparePipes();
			m_pDll->m_bStartExecBegin = FALSE;
			break;

		case GEM_FAIL_MODE_ON:
			m_pDll->m_bOtherMode = TRUE;
			m_pDll->m_bStartExecBegin = FALSE;
			VladLogger(" Msg GEM_FAIL_MODE_ON", "****  FAIL INIT  ****");
			break;

		case GEM_FAIL_MODE_OFF:
			VladLogger(" Msg GEM_FAIL_MODE_OFF", "**** INIT ****");
			m_pDll->m_bOtherMode = FALSE;
			break;

		case STOP_EXEC_BEGIN:
			VladLogger(" Msg STOP_EXEC_BEGIN", "****  INIT  ****");
			break;

		case STOP_EXEC_SUCCESS:		
			VladLogger(" Msg STOP_EXEC_SUCCESS", "****  Workstation Ready  ****");
			m_pDll->ClosePipe();
			while(1)
			{	// Must match with Window's caption of Test.exe

				HWND test_win = ::FindWindow(NULL, "TEST");
				if(test_win)
				{
					Sleep(800);
					continue;
				}
				else
				{
					Sleep(120);
					m_pDll->DetachConnection();
					m_pDll->PreparePipes();
					m_pDll->m_bOtherMode = FALSE;
					break;
				}
			}
			if(m_pDll->m_bRevisionChanged)
				m_pDll->LaunchAsl();
			break;

		case STOP_EXEC_FAIL:
			VladLogger(" Msg STOP_EXEC_FAIL", "**** IDLE ****");
			break;
			
		case PP_SELECT_BEGIN:
			m_bWafer = FALSE;
			m_bAutoLoading = FALSE;
			m_bHandlerSimple = FALSE;
			m_bHandlerManual = FALSE;
			m_bEnableEndLotWoUpload = FALSE;
			VladLogger(" Msg PP_SELECT_BEGIN", "**** SETTING UP TP ****");
			break;

		case PP_SELECT_SUCCESS:
			m_pDll->m_bRevisionChanged = FALSE;
			VladLogger(" Msg PP_SELECT_SUCCESS", "**** SETTING UP LOT ****");
			break;

		case NEW_LOT_SUCCESS:
			VladLogger(" Msg NEW_LOT_SUCCESS", "**** READY ****");
			m_pDll->m_bNumWaferChanged = FALSE;
			break;

		case PP_SELECT_FAIL:
			VladLogger(" Msg PP_SELECT_FAIL", "**** IDLE ****");
			m_pDll->m_bRevisionChanged = FALSE;
			break;

		case GEM_IS_WAFER_TESTING:
			m_pDll->m_bRevisionChanged = FALSE;
			m_bWafer = TRUE;
			break;

		case GEM_PROBER_CONTROL:
			m_pDll->m_bRevisionChanged = FALSE;
			m_bAutoLoading = TRUE;
			break;

		case GEM_AUTOSTART_ON_NEWLOT:
			m_bAutoStartOnNewLot = TRUE;
			break;

		case GEM_IS_SIMPLE_TESTING:
			m_pDll->m_bRevisionChanged = FALSE;
			m_bHandlerSimple = TRUE;
			break;

		case GEM_IS_MANUAL_HANDLER:
			m_pDll->m_bRevisionChanged = FALSE;
			m_bHandlerManual = TRUE;
			break;
			
		case GEM_ENABLE_END_LOT_WO_UPDATE:
			m_bEnableEndLotWoUpload = TRUE;
			break;

		case GEM_ASL_GO_LOCAL:
			VladLogger("-------------Now is Local","");
			m_pDll->GoLocalSuccess();
			break;

		case GEM_ASL_GO_LOCAL_FAILED:
			VladLogger("Go_Local_Failed","");
			m_pDll->RemoteSwitchingFailed();
			break;
			
		case GEM_ASL_GO_REMOTE:
			VladLogger("-------------Now is Remote","");
			m_pDll->GoRemoteSuccess();
			break;
		
		case GEM_ASL_GO_REMOTE_FAILED:
			VladLogger("Go_Remote_Failed","");
			m_pDll->RemoteSwitchingFailed();
			break;

		default:
			CString str;
			str.Format("***Unknown message ID = %d",LParam);
			VladLogger(str,"");
			break;
	}
	if(!m_pDll->m_bRevisionChanged)
		MesFromAsl(lp);
}

void CReceiver::StringToClient(short nID, LPCTSTR sMes) 
{
	switch(nID)
	{
		case GEM_STRID_PROG_NAME:
			VladLogger("Program Loaded:", sMes);
			break;
		case GEM_STRID_LOTID_NAME:
			VladLogger("Lot Id:", sMes);
			strcpy(m_pDll->szLotID,sMes);
			break;
		case GEM_STRID_OPERATOR_NAME:
			VladLogger("Operator Name:", sMes);
			strcpy(m_pDll->szUserName,sMes);
			break;

		case GEM_STRID_NUM_WAFERS:
			VladLogger("Num Wafers :", sMes);
			m_pDll->m_nNumWafers = atoi(sMes);
			break;
			
		case GEM_STRID_MISSING_WAFERS:
			VladLogger("Missing Wafers :", sMes);
			strcpy(m_pDll->szMissing,sMes);
			break;

		case GEM_STRID_HANDLER_NAME:
			VladLogger("Handler Name:", sMes);
			break;

		default:
			break;
	}
	StrFromAsl(nID, sMes);
}

BOOL CReceiver::IsGemRemote() 
{
	return IsRemote();
}

void CReceiver::IntToClient(short nID, long nVal) 
{
}

void CReceiver::DoubleToClient(short nID, double dMes) 
{
}

