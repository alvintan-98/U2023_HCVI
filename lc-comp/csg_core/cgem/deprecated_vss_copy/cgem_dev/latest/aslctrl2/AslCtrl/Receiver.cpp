// Receiver.cpp : implementation file
//
#include "stdafx.h"
#include "AslCtrl.h"
#include "Receiver.h"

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
LPFNDLLFUNC4 IntFromAsl;

char	*alarm_types[] = 	
{
	"", "Yield Alarm", 	"Defective Program", "Dialog Alarm", "Starting Alarm", "RunTimeAlarm", "TestExeCloseAlarm", "AslExeCloseAlarm"
};

// Logger ///////////////////////////////////////////////////////////////////
void VladLogger(LPCSTR szSource, LPCSTR szString); // in AslCtrl.cpp
// end Logger ///////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// CReceiver
CReceiver::CReceiver()
{
	m_pDll = CAslCtrl::Instate();
	m_pDll->m_pReceiver = this;
	m_bProgramStopped = TRUE;
	m_bPaused = FALSE;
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

ASLCTRL_API BOOL ExportF4(void* pFunc)
{
	IntFromAsl = (LPFNDLLFUNC4)pFunc;
	if (IntFromAsl != NULL)
		return TRUE;
	return FALSE;
}


/////////////////////////////////////////////////////////////////////////////
// CReceiver message handlers

void CReceiver::MessageToClient(short LParam) 
{
	if(!m_pDll->m_bConnected)
		return;

	short lp = LParam;
	
	switch(LParam)
	{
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
			// generate New_Lot command for intelligent robots automaticaly
//			if(m_pDll->m_nScheme == eIntelligentHandler || m_pDll->m_nScheme == eIntelligentProber)
//				m_pDll->NewLot(0);
			break;

		case START_SUCCESS:
			VladLogger(" Msg START_SUCCESS", "**** Working ****");
			break;

		case START_BEGIN:
			VladLogger(" Msg START_BEGIN", "**** STARTING ****");
			break;

		case START_FAIL:
			VladLogger(" Msg START_FAIL", "**** SETTING UP ****");
			break;

		case STOP_BEGIN:
			m_bPaused = FALSE;
			VladLogger(" Msg STOP_BEGIN", "**** STOPPING ****");
			break;
		
		case STOP_SUCCESS:
			if(m_pDll->m_nAlarm)
				VladLogger(" Msg STOP_SUCCESS", "**** IDLE with ALARM ****");
			else
				VladLogger(" Msg STOP_SUCCESS", "**** IDLE ****");
			m_bProgramStopped = TRUE;
			break;
		
		case GEM_ABORT_BEGIN:
			m_bPaused = FALSE;
			VladLogger(" Msg GEM_ABORT_BEGIN", "**** ABORTING ****");
			break;

		case GEM_ABORT_SUCCESS:		
			if(m_pDll->m_nAlarm)
				VladLogger(" Msg GEM_ABORT_SUCCESS", "**** IDLE with ALARM ****");
			else
				VladLogger(" Msg GEM_ABORT_SUCCESS", "**** IDLE ****");
			m_bProgramStopped = TRUE;
			break;
		
		case PAUSE_BEGIN:
			VladLogger(" Msg PAUSE_BEGIN", "**** PAUSING ****");
			break;

		case PAUSE_SUCCESS:
			m_bPaused = TRUE;
			VladLogger(" Msg PAUSE_SUCCESS", "**** PAUSED ****");
			break;
		
		case RESUME:
			m_bPaused = FALSE;
			VladLogger(" Msg RESUME", "**** Working ****");
			break;

		case NEW_LOT_BEGIN:
			m_bPaused = FALSE;
			VladLogger(" Msg NEW_LOT_BEGIN", "**** SETTING UP LOT ****");
			break;

		case START_EXEC_BEGIN:
			VladLogger(" Msg START_EXEC_BEGIN", "**** INIT ****");
			m_pDll->m_bStartExecBegin = TRUE;
			m_pDll->m_bStopExecBegin = FALSE;
			break;

		case START_EXEC_SUCCESS:
			VladLogger(" Msg START_EXEC_SUCCESS", "**** IDLE ****");
			m_pDll->SendStatusSendInfo();
			m_pDll->AllowManualHandler();
			m_pDll->SendCtrlVersion();
			m_pDll->m_bStartExecBegin = FALSE;
			break;

		case START_EXEC_FAIL:
			VladLogger(" Msg START_EXEC_FAIL", "****  Workstation Ready  ****");
			m_pDll->ClosePolling();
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
			m_pDll->ClosePolling();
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
					VladLogger(" Msg STOP_EXEC_SUCCESS", "****  Workstation Ready  ****");
					break;
				}
			}
			m_pDll->m_nAlarm = 0;
			break;

		case LOGIN_SUCCESS:
			m_pDll->SendStatusSendInfo();
			m_pDll->AllowManualHandler();
			m_pDll->SendCtrlVersion();
			VladLogger(" Msg LOGIN_SUCCESS", "**** IDLE ****");
			break;
			
		case PP_SELECT_BEGIN:
			m_bPaused = FALSE;
			VladLogger(" Msg PP_SELECT_BEGIN", "**** SETTING UP TP ****");
			break;

		case PP_SELECT_SUCCESS:
			VladLogger(" Msg PP_SELECT_SUCCESS", "**** SETTING UP LOT ****");
			m_bProgramStopped = FALSE;
			break;

		case NEW_LOT_SUCCESS:
			VladLogger(" Msg NEW_LOT_SUCCESS", "**** READY ****");
			break;

		case PP_SELECT_FAIL:
			VladLogger(" Msg PP_SELECT_FAIL", "**** IDLE ****");
			break;

		case GEM_ASL_GO_LOCAL:
			VladLogger("--------   Go Local From VATE","");
			m_pDll->GoLocalSuccess();	// to update events
			break;

		case GEM_ROBOT_READY:
			VladLogger("GEM_ROBOT_READY","");
			break;

		case SETUP_HANDLER_BEGIN:
			VladLogger("SETUP_HANDLER_BEGIN","**** SETTING UP HANDLER ****");
			break;

		case SETUP_HANDLER_FAIL:
			VladLogger("SETUP_HANDLER_FAIL","");
			break;

		case SETUP_HANDLER_SUCCESS:
			VladLogger("SETUP_HANDLER_SUCCESS","");
			break;

		default:
			CString str;
			str.Format("***Unknown message ID = %d",LParam);
			VladLogger(str,"");
			break;
	}

	MesFromAsl(lp);
}

void CReceiver::StringToClient(short nID, LPCTSTR sMes) 
{
	if(!m_pDll->m_bConnected)
		return;

	switch(nID)
	{
		case GEM_STRID_PROG_NAME:
			VladLogger("*** Program Loaded:", sMes);
			break;
		case GEM_STRID_LOTID_NAME:
			VladLogger("*** Lot Id:", sMes);
			m_pDll->m_sLotID = sMes;
			break;
		case GEM_STRID_OPERATOR_NAME:
			VladLogger("*** Operator Name:", sMes);
			memset(m_pDll->szUserName, 0, MAX_USERNAME_STR_LEN);
			strncpy(m_pDll->szUserName, sMes, MAX_USERNAME_STR_LEN - 1);
			break;

		case GEM_STRID_NUM_WAFERS:
			VladLogger("*** Num Wafers :", sMes);
			m_pDll->m_nNumWafers = atoi(sMes);
			break;
			
		case GEM_STRID_MISSING_WAFERS:
			VladLogger("*** Missing Wafers :", sMes);
			memset(m_pDll->szMissing, 0, MAX_MISWAFERS_STR_LEN);
			strncpy(m_pDll->szMissing, sMes, MAX_MISWAFERS_STR_LEN - 1);
			break;

		case GEM_STRID_HANDLER_NAME:
			VladLogger("*** Handler Name:", sMes);
			break;

		case GEM_STRID_LIMSET_NAME:
			VladLogger("*** LimitsSet Name:", sMes);
			break;

		case GEM_STRID_ERROR_MES:
			VladLogger("*** Error message :", sMes);
			break;

		case GEM_STRID_RT_WARNING_MES:
			VladLogger("*** Warning message :", sMes);
			break;

		case GEM_STRID_RT_INFO_MES:
			VladLogger("*** Info message :", sMes);
			break;

		case GEM_STRID_NEXT_SERIAL:
		case GEM_STRID_YIELD:
		case GEM_STRID_BIN:   // not used now
			break;

		case GEM_STRID_ACTIVE_SITES:
			VladLogger("*** Active Sites :", sMes);		//RM	GetActiveSites in AslCtrl ???
			break;

		default:
			CString str;
			str.Format("*** Unknown string message ID = %d",nID);
			VladLogger(str,"");
			break;
	}
	StrFromAsl(nID, sMes);
}

void CReceiver::ParamToClient(short nID, short nVal) 
{
	if(!m_pDll->m_bConnected)
		return;

	CString str;

	switch(nID)
	{
		case GEM_ALARM_ON:
			if(m_bProgramStopped)
				VladLogger(" Msg GEM_ALARM_ON", "**** IDLE with ALARM");
			else
				VladLogger(" Msg GEM_ALARM_ON", "**** ALARM PAUSED");

			str.Format("*** Alarm number = %d", nVal);
			if(nVal < eLastAlarm)
			{
				VladLogger(str,alarm_types[nVal]);
				m_pDll->m_nAlarm = nVal;
			}
			break;

		case GEM_ALARM_OFF:
			if(m_pDll->m_nAlarm)
				VladLogger(" Msg GEM_ALARM_OFF", "**** IDLE ****");
			else
				VladLogger(" Msg GEM_ALARM_OFF", "**** PAUSED ****");
			str.Format("*** Alarm number = %d", nVal);
			m_pDll->m_nAlarm = 0;
			VladLogger(str,"");
			break;
	
		case GEM_SCHEME:
			str.Format("*** Scheme # = %d", nVal);
			m_pDll->SetScheme(nVal);
			switch(nVal)
			{
				case eSimpleHandler:
					VladLogger(str,"Simple Handler");
					break;
				case eIntelligentHandler:
					VladLogger(str,"Intelligent Handler");
					break;
				case eIntelligentProber:
					VladLogger(str,"Intelligent Prober");
					break;
				case eSimpleParallelProber:
					VladLogger(str,"Simple Prober");
					break;
				default:
					str.Format("***Unknown scheme number = %d", nID);
					VladLogger(str,"");
					break;
			}
			break;

		case GEM_ASL_INTF_VER:
			str.Format("*** Asl_interface_ver # = %d", nVal);
			m_pDll->SetAslInterfaceVer(nVal);
			VladLogger(str,"");
			break;

		case GEM_NUM_SITES:
			str.Format("*** NumSites = %d", nVal);
			VladLogger(str,"");
			break;

		case GEM_SITE_NUMBER:
			str.Format("*** SITE_NUMBER = %d", nVal);
			VladLogger(str,"");
			break;

		case GEM_BIN_NUMBER:
			str.Format("*** bin_number = %d", nVal);
			VladLogger(str,"");
			break;

		case GEM_X_COORDINATE:
			str.Format("*** X_coordinate  = %d", nVal);
			VladLogger(str,"");
			break;

		case GEM_Y_COORDINATE:
			str.Format("*** Y_coordinate = %d", nVal);
			VladLogger(str,"");
			break;


		default:
			str.Format("***Unknown IntToClient message ID = %d", nID);
			VladLogger(str,"");
			break;
	}
	IntFromAsl(nID, nVal);
}
