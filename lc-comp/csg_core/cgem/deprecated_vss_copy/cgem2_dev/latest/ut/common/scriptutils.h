#ifndef scriptutils_h_included
#define scriptutils_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       scriptutils.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    Script utility structures and functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "HostAPI.h"
#include "Logger.h"
#include "TestCfgItem.h"




struct CustomProc
{
	bool m_enabled;
	bool m_process;
	bool m_bAny;
	unsigned int m_S;
	unsigned int m_F;
	cgem::SMsg m_msgRecv;
} ;
struct LockParam
{
	LockParam(bool bCustomRecv = false, bool bQuit = false)
	{
		m_bCustomRecv = bCustomRecv;
		m_bQuit = bQuit;
	};
	~LockParam()
	{
	};
	amcl::mt::Mutex m_mutCustomProc;
	amcl::mt::Event m_evtCustomProc;
	bool m_bCustomRecv ;
	bool m_bQuit ;
};

// multi-message custom processing structure
struct MultiLockParam
{
	MultiLockParam(bool bCustomRecv = false, bool bQuit = false)
	{
		m_bCustomRecv = bCustomRecv;
		m_bQuit = bQuit;
	};
	~MultiLockParam()
	{
	};
	//amcl::mt::Mutex m_mutCustomProc;
	//HANDLE m_mutCustomProc;
	HANDLE m_hEvtCustomProc;
	HANDLE m_hEvtDefProc;
	HANDLE m_hMutCustomProc;
	HANDLE m_hEvtQuit;
	HANDLE m_hSemCustProc;
	HANDLE m_hSemProcessFinished;
	//CMutex m_mutCustomProc;
	HANDLE m_hTimer;// waitable timer handle
	bool m_bCustomRecv ;
	bool m_bQuit ;
	cgem::SMsg m_msgRecv;
};
typedef std::pair<int, int> pairSF;
 struct CustProcMsg
{
	cgem::SMsg m_msgRecv;
};
struct MultiCustomProc
{
	bool m_enabled;
	bool m_process;
	bool m_bAny;
	std::list<cgem::SMsg> m_lstCustProcMsg;	
	std::list<pairSF> m_lstPairWaitSF;
};

struct VarParam
{
	SECS_U4 m_varID;
	char m_szName[MAX_VAR_NAME_STR + 1];
	eSEMISecsType m_valType;
	cgem::eGemVarType m_varType;
};

struct PPParam
{
	char m_szPPID[MAX_PPID + 1];
	char m_szPPName[PATH_MAX + 1];
	SECS_BOOL m_bProgramType; // false- unformatted, true - formatted
	SECS_BOOL m_bProgramValid;
	SECS_BOOL m_bEquipAccepts;
	SECS_U4 m_waitDLReport;
	SECS_U4 m_waitDLRequest;
	SECS_U4 m_CEIDInvalid;

};
struct Limits
{
	SECS_U4 m_VID;
	SECS_U1 m_LimitsMax;
	SECS_U1 m_LimitsMin;
	SECS_B m_LimitsID1;
	SECS_U1 m_UpperDB1;
	SECS_U1 m_LowerDB1;
};
enum eIEstabScriptType
{
	SCRIPT_IESTAB ,
	SCRIPT_EATECF ,
	SCRIPT_EATECD ,
	SCRIPT_EATEC ,
	SCRIPT_SATEC
};

typedef std::list<SECS_U4> ListID;
typedef std::map<SECS_U4,ListID>  mapU4ToIDLst;

// wait functions
bool waitForS1F1(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS1F1,
				 const char* pszDesc,
				 MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForUnwantedS1F13(cgem::HDrv* pDrv, Logger* pLog, 
						  unsigned long ulEstabCommDelay, const char* pszDesc,
						  MultiCustomProc& custProc, MultiLockParam& lockParam);

// prepare functions
void cancelWait(CustomProc& custProc , LockParam& lockCustomProc);
void prepareWait(unsigned int S, unsigned int F, CustomProc& custProc, 
				LockParam& lockCustomProc);
void prepareWaitAny(CustomProc& custProc, LockParam& lockCustomProc);
bool waitCustom(int iTimeout, LockParam& lockCustomProc);
void reinitCustProcTimer(int iTimerInterval, MultiCustomProc& multiCustProc,
						 MultiLockParam& multiLockParam);
void cancelWait(CustomProc& custProc, amcl::mt::Mutex& mutCustomProc);
void prepareWait(unsigned int S, unsigned int F, CustomProc& custProc, 
				 amcl::mt::Mutex& mutCustomProc);
void prepareWaitAny( CustomProc& custProc, amcl::mt::Mutex& mutCustomProc);

//multi-message waiting functions
void prepareWait(std::list<pairSF> lstSF, int iTimerInterval, 
				 MultiCustomProc& multiCustProc, MultiLockParam& multiLockParam);
void cancelWait(MultiCustomProc& multiCustProc, MultiLockParam& multiLockParam);
void prepareWaitAny(int iTimerInterval, MultiCustomProc& multiCustProc, 
					MultiLockParam& multiLockParam);
bool  waitCustom(MultiCustomProc& multiCustProc, MultiLockParam& multiLockParam, 
				 cgem::SMsg& msgRecv);
void copyReceivedMsg(MultiCustomProc& multiCustProc,
					  MultiLockParam& multiLockParam, cgem::SMsg& msgRecv);
void releaseProcessFinishedSemaphore(MultiLockParam& multiLockParam);

// validate functions
bool validateMessage(const std::list<VarParam>& lstParams, 
					 std::list<VarParam>& lstRcvParams);
bool validateMessage(mapU4ToIDLst& mapCERep, mapU4ToIDLst& mapRcvCERep);

//
void fillReportsMap(const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
					mapU4ToIDLst& mapReport);
bool fillLstVID(const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
				std::list<const char*>& lstVarNames,
				std::list<SECS_U4>& lstVID, const char* pszDesc);
//
bool getOnlineSubstate(cgem::HDrv* pDrv,Logger* pLog, const char* szFrom, 
					  SECS_U4 nID,SECS_U1& ecGemOnlineSubstate);
bool  getTimeFormat(cgem::HDrv* pDrv, Logger* pLog, const char*SCRIPT_DESC_BRIEF,
					SECS_U4 nID, SECS_U1& uiTimeFormat);

bool sendReply(cgem::HDrv* pDrv, Logger* pLog, const char* SCRIPT_DESC_BRIEF, 
			   cgem::SMsg& msgRecv, cgem::SMsg& msgSend,
			   MultiLockParam& lockParam);

// message create, send and process functions
bool sendS2F31(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend,
			   const char* SCRIPT_DESC_BRIEF, bool bExpectPass = true);
void processS1F4_U1(CDataItem* pMsgRecv, SECS_U1& uiVal);

//wait for events
bool waitForStartEvent(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
					   Logger* pLog,
					   unsigned long ulWaitS6F11, SECS_U4 startCEID,
					   const char* SCRIPT_DESC_BRIEF,
					   MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForIntermediateEvents(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog,
							   unsigned long ulWaitS6F11,
							   SECS_U4 stopCEID,
							   const std::vector<SECS_U4>& vCEID,
							   const char* SCRIPT_DESC_BRIEF,
							   MultiCustomProc& custProc,  
							   MultiLockParam& lockParam);


#endif // #ifndef scriptutils_h_included

