#ifndef utils_h_included
#define utils_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       utils.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    UT utilities functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.

//	Date:           31/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Added processing functions and const chars array.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <cassert>
#include "HostCfg.h"
#include "TestCfg.h"
#include "HostAPI.h"
#include "Logger.h"
#include "amcl_threads.h"
#include "scriptutils.h"



const char EQUIPMENT_STATE_ONLINE[] = "on-line";
const char EQUIPMENT_STATE_OFFLINE[] = "off-line";

const char CE_GEMCONTROLSTATE_REMOTE[] = "GemControlStateRemote";
const char CE_GEMCONTROLSTATE_LOCAL[] = "GemControlStateLocal";
const char CE_GEMCONTROLSTATE_CHANGE[] = "GemControlStateChange";
const char CE_GEMEQUIP_OFFLINE[] = "GemEquipOffline";
const char CE_GEM_SPOOLING_ACTIVATED[] = "GemSpoolingActivated";
const char CE_GEM_SPOOLING_DACTIVATED[] = "GemSpoolingDeactivated";
const char CE_GEM_PROCESSSTATECHANGE[] = "GemProcessStateChange";
const char CE_GEM_PPCHANGE_EVENT[] = "GemPPChangeEvent";
const char CE_GEM_BADDOWLOAD_EVENT[] = "GemBadPPDownload";
const char CE_GEM_PPSELCMD[] = "PPSELECT-BEGIN";
const char CE_GEM_OPERATORCOMMAND[] = "GemOperatorCommandIssued";
const char CE_GEM_EQSTARTEXEC_BEGIN[] = "STARTEXEC-BEGIN";
const char CE_GEM_EQSTARTEXEC_END[] = "STARTEXEC-END";
const char CE_GEM_EQSTARTEXEC_FAILED[] = "STARTEXEC-FAILED";
const char CE_GEM_EQSTART_PROCESS[] = "START-BEGIN";
const char CE_GEM_EQSTART_END[] = "START-END";
const char CE_GEM_EQSTART_FAILED[] = "START-FAILED";
const char CE_GEM_EQSTOP_PROCESS[] = "STOP-END";
const char CE_GEM_EQSTOP_BEGIN[] = "STOP-BEGIN";
const char CE_GEM_ENDOFTESTCYCLE[] = "EndOfTestCycle";
const char CE_GEM_EXECUTING[] = "Executing";
const char CE_GEM_S10ACK[] = "GemS10Ack";
const char CE_GEM_PROCESSREADY[] = "Ready";
const char CE_GEM_INIT[] = "Init";
const char CE_GEM_IDLE[] = "Idle";
const char CE_GEM_SETTINGUP[] = "SettingUp";
const char CE_GEM_DUTRESULT[] = "DUTResult";
const char CE_GEM_ALARMPAUSED[] = "AlarmPaused";
const char CE_GEM_EQPAUSED[] = "Paused";
const char CE_GEM_EQRESUME_BEGIN[] = "RESUME-BEGIN";
const char CE_GEM_EQRESUME_END[] = "RESUME-END";
const char CE_GEM_EQRESUME_FAILED[] = "RESUME-FAILED";
const char CE_GEM_EQCHECKING[] = "Checking";
const char CE_GEM_EQPAUSE_BEGIN[] = "PAUSE-BEGIN";
const char CE_GEM_EQPAUSE_END[] = "PAUSE-END";
const char CE_GEM_EQPAUSE_FAILED[] = "PAUSE-FAILED";
const char CE_GEM_EQPAUSING[] = "Pausing";
const char CE_GEM_EQSTOPPING[] = "Stopping";
const char CE_GEM_EQSTOPEXEC_BEGIN[] = "STOPEXEC-BEGIN";
const char CE_GEM_EQSTOPEXEC_END[] = "STOPEXEC-END";
const char CE_GEM_EQSTOPEXEC_FAILED[] = "STOPEXEC-FAILED";
const char CE_GEM_GEMREADY[] = "GemReady";
const char CE_GEM_EQABORT_BEGIN[] = "ABORT-BEGIN";
const char CE_GEM_EQABORT_END[] = "ABORT-END";
const char CE_GEM_EQABORT_FAILED[] = "ABORT-FAILED";
const char CE_GEM_EQABORTING[] = "Aborting";
const char CE_GEM_IDLEWITHALARMS[] = "IdleWithAlarms";
const char CE_GEM_INITWITHALARMS[] = "InitWithAlarms";
const char CE_GEM_TESTER_EXEC_INIT_01ON[] = "TesterExecInit01ON";
const char CE_GEM_TESTER_EXEC_INIT_01OFF[] = "TesterExecInit01OFF";
const char CE_GEM_PPSELECT_BEGIN[] = "PPSELECT-BEGIN";
const char CE_GEM_PPSELECT_END[] = "PPSELECT-END";
const char CE_GEM_PPSELECT_FAILED[] = "PPSELECT-FAILED";
const char CE_GEM_PPSELECT_FAIL01ON[] = "PPSelectFail01ON";
const char CE_GEM_TESTEREXEC_DEINIT01ON[] = "TesterExecDeInit01ON";
const char CE_GEM_TESTEREXEC_DEINIT01OFF[] = "TesterExecDeInit01OFF";
const char CE_GEM_PAUSE_FAIL01ON[] = "PauseFail01ON";
const char CE_GEM_PAUSE_FAIL01OFF[] = "PauseFail01OFF";
const char CE_GEM_RESUME_FAIL01ON[] = "ResumeFail01ON";
const char CE_GEM_RESUME_FAIL01OFF[] = "ResumeFail01OFF";



const char EC_GEM_MAXSPOOLTRANSMIT[] = "GemMaxSpoolTransmit";
const char EC_GEM_ESTABCOMMDELAY[] = "GemEstabCommTimeout";
const char EC_GEM_OVERWRITESPOOL[] ="GemOverwriteSpool";
const char EC_GEM_POLLDELAY[] = "GemPollDelay";
const char EC_GEM_ONLINESUBSTATE[] = "GemOnlineSubstate";
const char EC_GEM_TIMEFORMAT[] =	"GemTimeFormat";
const char SV_GEM_CONTROLSTATE[] = "GemControlState";
const char SV_GEM_PROCESSSTATE[] = "GemProcessState";
const char SV_GEM_PREVIOUSPROCESSSTATE[] = "GemPreviousProcessState";
const char SV_GEM_CLOCK[] = "GemDateTime";
const char SV_GEM_SPOOLSTATE[] = "GemSpoolState";
const char SV_GEM_CONFIGSPOOL[] = "GemConfigSpool";
const char SV_GEM_SPOOL_UNLOAD_SUBSTATE[] = "GemSpoolUnloadSubstate";
const char SV_GEM_PPEXECNAME[] = "GemPPExecName";
const char SV_GEM_ALARMS_SET[] = "GemAlarmsSet";
const char SV_GEM_SPOOLCOUNTTOTAL[] = "GemSpoolCountTotal";
const char SV_GEM_SPOOLCOUNTACTUAL[] = "GemSpoolCountActual";


const char DV_LIMIT_VAR[] = "GemLimitVariable";
const char DV_GEM_PPCHANGESTATUS[] = "GemPPChangeStatus";
const char DV_GEM_PPCHANGENAME[] = "GemPPChangeName";

const char CPARAM_PROCESSPROGRAMID[] = "PPID";

struct S6F1Vars
{
	SECS_U1 svGemProcessState;
	char  svGemDateTime[17];
	SECS_U2 ecGemPollDelay;
};


// 1st stream functions
void processS1F2(CDataItem* pMsgRecv);
void processS1F4(CDataItem* pMsgRecv,
				 SECS_U2& uiPollDelay);

void processS1F4(CDataItem* pMsgRecv,
				 SECS_U4& uiMaxSpoolTransmit);
void processS1F4(CDataItem* pMsgRecv,
				 std::list<VarParam>& lstParams,
				 std::list<VarParam>& lstMissedParams,
				 SECS_COUNT& nRcvCount);
void processS1F12(CDataItem* pMsgRecv,
				  std::list<VarParam>& lstRcvParams,
				  SECS_COUNT& nRcvCount);
void processS1F13(const cgem::SMsg& msgRecv, CDataItem& diSendData,
				  eIEstabScriptType scriptType);
void processS1F14(CDataItem* pMsgRecv,SECS_B& COMMACK);
void processS1F16(CDataItem* pMsgRecv,SECS_B& OFFLACK);
void processS1F18( CDataItem* pMsgRecv,SECS_B& ONLACK);

//2nd stream functions
void processS2F14(CDataItem* pMsgRecv,std::list<CDataItem>& lECV);
void processS2F14(CDataItem* pMsgRecv,std::list<SECS_U4>& lECV);
void processS2F16(CDataItem* pMsgRecv,SECS_B& EAC);
void processS2F18(CDataItem* pMsgRecv,char szDateTime[MAX_TIMESTAMP_STR+ 1]);

void processS2F24(CDataItem* pMsgRecv, SECS_B& TIAACK);
void processS2F30(CDataItem* pMsgRecv,std::list<VarParam>& lstParams,
				  std::list<VarParam>& lstRcvParams,
				  SECS_COUNT& nRcvCount);
void processS2F34(CDataItem* pMsgRecv,SECS_B& DRACK);
void processS2F36(CDataItem* pMsgRecv,SECS_B& LRACK);
void processS2F38(CDataItem* pMsgRecv,SECS_B& ERACK);
void processS2F44(CDataItem* pMsgRecv,SECS_B& RSPACK,
				  SECS_U1& STRID,SECS_B& STRACK);
void processS2F46(CDataItem* pMsgRecv,SECS_B& VLAACK);
void processS2F48(CDataItem* pMsgRecv,Limits  varLimit);
//3rd stream functions


//4th stream functions


//5th stream functions


void processS5F6(CDataItem* pMsgRecv, std::vector<SECS_U4>& vRcvALID, SECS_COUNT& nRcvCount);

//6th stream functions
void processS6F1(CDataItem* pMsgRecv, SECS_U4& ulTRID, SECS_U4& ulSMPLN,
				 char* pszRecvTime, SECS_COUNT& S6F1Count);
void processS6F11(CDataItem* pRecv,CDataItem& diSendData,SECS_U4& ulEventID);
void processS6F16(CDataItem* pMsgRecv,mapU4ToIDLst& rcvCEIDRepID);
void processS6F20(CDataItem* pMsgRecv, int& iVarCount);
void processS6F24(CDataItem* pMsgRecv,SECS_B& RSPACK);


//7th stream functions
void processS7F2 (CDataItem* pMsgRecv,SECS_B& PPGNT);
void processS7F4 (CDataItem* pMsgRecv,SECS_B& ACKC7);
void processS7F6(CDataItem* pMsgRecv,char szFileName[PATH_MAX + 1],
				 char szPPID[MAX_PPID + 1], SECS_B* pPPBody,unsigned int& uiPPBodySize);
void processS7F18(CDataItem* pMsgRecv,SECS_B& ACKC7);
void processS7F20(CDataItem* pMsgRecv,std::vector<const char *>& vPPID);
//8th stream functions


//9th stream functions
void processS9F1(CDataItem* pMsgRecv,SECS_B& MHEAD);
void processS9F3(CDataItem* pMsgRecv,SECS_B& MHEAD);
void processS9F5(CDataItem* pMsgRecv,SECS_B& MHEAD);
void processS9F7(CDataItem* pMsgRecv,SECS_B& MHEAD);

//10th stream functions
void processS10F4(CDataItem* pMsgRecv,SECS_B& ACKC10);


//utility functions
void stringToTime(const char* pszRcvTime, SECS_U1 uiTimeFormat ,
				  struct tm& tmTime);
bool enableAllEvents(cgem::HDrv* pDrv);


bool sendS2F17(cgem::HDrv* pDrv, Logger* pLog);

#endif // #ifndef utils_h_included
