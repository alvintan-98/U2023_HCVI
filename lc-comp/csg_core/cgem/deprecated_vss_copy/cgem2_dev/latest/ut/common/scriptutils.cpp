//-----------------------------------------------------------------------------
//
//  Workfile:       scriptutils.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    Script utility structs and functions.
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

#define _WIN32_WINNT 0x0400
#include "cgem.h"
#include "scriptutils.h"
#include "EquipCfg.h"
#include "utils.h"

#include <windows.h>

using namespace cgem;

void cancelWait(CustomProc& custProc , amcl::mt::Mutex& mutCustomProc)
{	
	amcl::mt::MutexLock lockCustomProc(mutCustomProc);
    custProc.m_S = 0;
    custProc.m_F = 0;
    custProc.m_enabled = false;
	custProc.m_bAny = false;
	memset(&custProc.m_msgRecv, 0, sizeof(SMsg));
}

void prepareWait(unsigned int S, unsigned int F, CustomProc& custProc, 
				 amcl::mt::Mutex& mutCustomProc)
{
	amcl::mt::MutexLock lockCustomProc(mutCustomProc);
    custProc.m_S = S;
    custProc.m_F = F;
    custProc.m_enabled = true;
	custProc.m_bAny = false;
}
void prepareWaitAny(CustomProc& custProc, amcl::mt::Mutex& mutCustomProc)
{
	amcl::mt::MutexLock lockCustomProc(mutCustomProc);
	custProc.m_enabled = true;
	custProc.m_bAny = true;
}

bool waitCustom(int iTimeout, LockParam& lockParam)
{
	amcl::mt::MutexLock lockCustomProc(lockParam.m_mutCustomProc);
	while (!lockParam.m_bQuit && !lockParam.m_bCustomRecv) 
	{
		if(iTimeout == -1)
		{
			lockParam.m_evtCustomProc.wait(lockParam.m_mutCustomProc);
		}
		else
		{
			lockParam.m_evtCustomProc.wait(lockParam.m_mutCustomProc, 
				(unsigned int)iTimeout);
			break;
		}
	}
	
	return  lockParam.m_bCustomRecv;
}


void cancelWait(CustomProc& custProc , LockParam& lockParam)
{	
	amcl::mt::MutexLock lockCustomProc(lockParam.m_mutCustomProc);
	custProc.m_S = 0;
	custProc.m_F = 0;
	custProc.m_enabled = false;
	custProc.m_bAny = false;
	memset(&custProc.m_msgRecv, 0, sizeof(SMsg));
	lockParam.m_bCustomRecv  = false;
}

void prepareWait(unsigned int S, unsigned int F, CustomProc& custProc, 
				 LockParam& lockParam)
{
	amcl::mt::MutexLock lockCustomProc(lockParam.m_mutCustomProc);
	custProc.m_S = S;
	custProc.m_F = F;
	custProc.m_enabled = true;
	custProc.m_bAny = false;
	lockParam.m_bCustomRecv  = false;
}

void prepareWaitAny(CustomProc& custProc, LockParam& lockParam)
{
	amcl::mt::MutexLock lockCustomProc(lockParam.m_mutCustomProc);
	custProc.m_enabled = true;
	custProc.m_bAny = true;
	lockParam.m_bCustomRecv  = false;
}

// functions waiting for one and more messages
void prepareWait(std::list<pairSF> lstSF, int iTimerInterval, 
				 MultiCustomProc& multiCustProc, MultiLockParam& multiLockParam)
{
	DWORD dwRet = WaitForSingleObject(multiLockParam.m_hMutCustomProc, INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return;
	}	
	
	std::list<pairSF>::iterator iter;
	pairSF waitSF;
	for(iter = lstSF.begin(); iter != lstSF.end(); iter++)
	{
		waitSF.first = (*iter).first;
		waitSF.second = (*iter).second;
		multiCustProc.m_lstPairWaitSF.push_back(waitSF);
	}
	
	multiCustProc.m_enabled = true;
	multiLockParam.m_bCustomRecv  = false;
	
	ReleaseSemaphore(multiLockParam.m_hSemCustProc, 1, NULL);

	LARGE_INTEGER liDueTime = {0};
	liDueTime.QuadPart = -(__int64)10000000 * iTimerInterval;
	SetWaitableTimer(multiLockParam.m_hTimer, &liDueTime, 0, NULL, NULL, 0);

	ReleaseMutex(multiLockParam.m_hMutCustomProc);
}

void prepareWaitAny(int iTimerInterval, MultiCustomProc& multiCustProc, 
					MultiLockParam& multiLockParam)
{
	DWORD dwRet = WaitForSingleObject(multiLockParam.m_hMutCustomProc, INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return;
	}
	
	multiCustProc.m_enabled = true;
	multiCustProc.m_bAny = true;
	multiLockParam.m_bCustomRecv  = false;	
	
	ReleaseSemaphore(multiLockParam.m_hSemCustProc, 1, NULL);

	LARGE_INTEGER liDueTime = {0};
	liDueTime.QuadPart = -(__int64)10000000 * iTimerInterval;
	SetWaitableTimer(multiLockParam.m_hTimer, &liDueTime, 0, NULL, NULL, 0);
	
	ReleaseMutex(multiLockParam.m_hMutCustomProc);
}

void cancelWait(MultiCustomProc& multiCustProc , MultiLockParam& multiLockParam)
{	
	DWORD dwRet = WaitForSingleObject(multiLockParam.m_hMutCustomProc, INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return;
	}

	if(multiCustProc.m_lstCustProcMsg.size())
	{
		multiCustProc.m_lstCustProcMsg.erase(multiCustProc.m_lstCustProcMsg.begin(),
											multiCustProc.m_lstCustProcMsg.end());
	}
	if(multiCustProc.m_lstPairWaitSF.size())
	{
		multiCustProc.m_lstPairWaitSF.erase(multiCustProc.m_lstPairWaitSF.begin(), 
											multiCustProc.m_lstPairWaitSF.end());
	}
	
	multiCustProc.m_enabled = false;
	multiLockParam.m_bCustomRecv  = false;
	multiCustProc.m_bAny = false;
	memset(&multiLockParam.m_msgRecv, 0, sizeof(multiLockParam.m_msgRecv));	
	
	ReleaseSemaphore(multiLockParam.m_hSemCustProc, 1, NULL);
	
	ReleaseMutex(multiLockParam.m_hMutCustomProc);
	
}
void reinitCustProcTimer(int iTimerInterval, MultiCustomProc& multiCustProc, 
						 MultiLockParam& multiLockParam)
{
	DWORD dwRet = WaitForSingleObject(multiLockParam.m_hMutCustomProc, INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return;
	}

	LARGE_INTEGER liDueTime = {0};
	liDueTime.QuadPart = -(__int64)10000000 * iTimerInterval;
	SetWaitableTimer(multiLockParam.m_hTimer, &liDueTime, 0, NULL, NULL, 0);
	
	ReleaseMutex(multiLockParam.m_hMutCustomProc);
}

void releaseProcessFinishedSemaphore(MultiLockParam& multiLockParam)
{
	
	memset(&multiLockParam.m_msgRecv, 0, sizeof(multiLockParam.m_msgRecv));	
	ReleaseSemaphore(multiLockParam.m_hSemProcessFinished, 1, NULL);

}

bool  waitCustom(MultiCustomProc& multiCustProc, MultiLockParam& multiLockParam,
				 SMsg& msgRecv)

{
	DWORD dwRet = WaitForSingleObject(multiLockParam.m_hMutCustomProc, INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return false;
	}

	HANDLE  h[2];
	h[0] =  multiLockParam.m_hEvtCustomProc;
	h[1] =  multiLockParam.m_hTimer;
	bool bQuit = multiLockParam.m_bQuit;
	bool bCustRecv = multiLockParam.m_bCustomRecv;

	ReleaseMutex(multiLockParam.m_hMutCustomProc);

	dwRet = -1;
	while (!bQuit && !bCustRecv) 
	{
		dwRet = WaitForMultipleObjects(2, h, FALSE,  INFINITE);
		int iIndex = dwRet - WAIT_OBJECT_0;	
		switch(iIndex)
		{
			case 0:  // waited messages are received
				copyReceivedMsg(multiCustProc, multiLockParam, msgRecv);
				return true;
			case 1:// timer is expired
			    break;
			default: 
				break;
		}
		return false;
	}
	
	//if the message is already received, there is no necessity to wait
	if(bCustRecv)
	{
		copyReceivedMsg(multiCustProc, multiLockParam, msgRecv);
		ResetEvent(multiLockParam.m_hEvtCustomProc);
		return true;
	}
	
	return  false;
}
void copyReceivedMsg(MultiCustomProc& multiCustProc, 
					  MultiLockParam& multiLockParam, SMsg& msgRecv)
{
	DWORD dwRet = WaitForSingleObject(multiLockParam.m_hMutCustomProc, INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return;
	}
	
	msgRecv = multiLockParam.m_msgRecv;
	memset(&multiLockParam.m_msgRecv, 0, sizeof(multiLockParam.m_msgRecv));	
	multiLockParam.m_bCustomRecv = false;
	
	ReleaseMutex(multiLockParam.m_hMutCustomProc);	
	
	return;
}


bool waitForS1F1(HDrv* pDrv, Logger* pLog, 
				 unsigned long ulWaitS1F1,
				 const char* pszDesc, 
				 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	// Waiting for S1F1 from equipment
	pLog->add(DiagL08, pszDesc, "Waiting for primary message S%uF%u", 1, 1);		

	bool bErr = false;
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	
	pairSF pSF;
	pSF.first = 1;
	pSF.second = 1;
	lstSF.push_back(pSF);
	
	SMsg msgRecv;
	
	prepareWait(lstSF, ulWaitS1F1, custProc, lockParam);
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		cancelWait(custProc, lockParam);		
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}

	if((msgRecv.m_S == 1 ) && (msgRecv.m_F == 1))
	{
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		if(msgRecv.m_W != 1)
		{
			pLog->add(DiagL07, pszDesc, "Received S1F1 without W bit");
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);
			return false;
		}

		//send the reply message header
		CDataItem diSendData;
		diSendData.SetFirstValue(SEMI_L, NULL, 0);
		SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
			diSendData.GetBuffer(), diSendData.GetActualLength());

		if(!sendReply(pDrv, pLog, pszDesc, msgRecv, msgSend, lockParam))
		{
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);
			return false;
		}

		pLog->add(DiagL08, pszDesc, "Received primary message S1F1");
		cancelWait(custProc, lockParam)	;
		releaseProcessFinishedSemaphore(lockParam);	
		return true;
	}

	pLog->add(DiagL08, pszDesc, "No S1F1 message received");				
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);	
	
	return false;
}


bool waitForUnwantedS1F13(HDrv* pDrv, Logger* pLog, 
						  unsigned long ulEstabCommDelay, const char* pszDesc,
						  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	
	pLog->add(DiagL08, pszDesc, "Waiting for unwanted message S%dF%d", 1, 13);

	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 1;
	pSF.second = 13;
	lstSF.push_back(pSF);
	
	std::list<SMsg>  lstMsgRecv;
	SMsg msgRecv;
	bool bRecvUnwanted = false;


	prepareWait(lstSF, ulEstabCommDelay, custProc, lockParam);
	if(waitCustom(custProc, lockParam, msgRecv))
	{
		if ((msgRecv.m_S == 1) && (msgRecv.m_F == 13))
		{
			pDrv->dropPrimaryRecv(msgRecv.m_T);
			bRecvUnwanted = true;
		}	
	}
	
	if (!bRecvUnwanted)
	{
		pLog->add(DiagL08, pszDesc, 
			"No unwanted primary message S%dF%d received", 1, 13);
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return true;
	}
	else
	{	
		pLog->add(DiagL08, pszDesc, "Received  unwanted primary message S%dF%d", 
			1, 13);	
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
	}
	return false;	
}
bool validateMessage(const std::list<VarParam>& lstParams,
					 std::list<VarParam>& lstRcvParams)
{

	bool bRet = true;
	std::list<VarParam>::const_iterator iter;
	std::list<VarParam>::iterator iterRcv;

	for (iter = lstParams.begin(); iter!= lstParams.end(); iter++)
	{
		for(iterRcv = lstRcvParams.begin(); iterRcv != lstRcvParams.end(); iterRcv++)
		{
			if((*iter).m_varID  == (*iterRcv).m_varID)
			{
				lstRcvParams.erase(iterRcv);
				break;
			}
		}
	}

	if(!lstRcvParams.empty())
	{
		bRet = false;
	}
	return bRet;
}
bool validateMessage(mapU4ToIDLst& mapRep, mapU4ToIDLst& mapRcvRep)
{

	mapU4ToIDLst::iterator iter,iterPos;
	ListID lstID, lstRcvID;
	SECS_U4 ID = 0;
	for(iter = mapRcvRep.begin(); iter!= mapRcvRep.end(); iter++)
	{
		ID = (*iter).first;
		if( (mapRep.find((*iter).first)) == mapRep.end())
		{
			return false;
		}
	}

	return true;
}

void fillReportsMap(const TestCfgItem* pTestCfg, Logger* pLog,
					mapU4ToIDLst& mapReport)
{

	cgem::EquipCfg equipCfg( pTestCfg->getEquipConfigPath());

	ListID  lstRPTID;
	SECS_U4 repID;
	VID nID;

	repID = 1; //rpStarted	
	nID = equipCfg.getVarID(SV_GEM_CLOCK);
	lstRPTID.push_back(nID);
	nID = equipCfg.getVarID(SV_GEM_PPEXECNAME);
	lstRPTID.push_back(nID);
	nID = equipCfg.getVarID(DV_LIMIT_VAR);
	lstRPTID.push_back(nID);
	nID = equipCfg.getVarID(SV_GEM_ALARMS_SET);
	lstRPTID.push_back(nID);
	mapReport.insert( mapU4ToIDLst::value_type(repID,lstRPTID));

	repID = 2; //rpProcessProgramChange
	lstRPTID.clear();
	nID = equipCfg.getVarID(SV_GEM_CLOCK);
	lstRPTID.push_back(nID);
	nID = equipCfg.getVarID(DV_GEM_PPCHANGESTATUS);
	lstRPTID.push_back(nID);
	nID = equipCfg.getVarID(DV_GEM_PPCHANGENAME);
	lstRPTID.push_back(nID);
	mapReport.insert( mapU4ToIDLst::value_type(repID,lstRPTID));

	repID = 3; //rpEquipmentStateChange
	lstRPTID.clear();
	nID = equipCfg.getVarID(SV_GEM_CLOCK);
	lstRPTID.push_back(nID);
	nID = equipCfg.getVarID(SV_GEM_CONTROLSTATE);
	lstRPTID.push_back(nID);
	nID = equipCfg.getVarID(SV_GEM_PROCESSSTATE);
	lstRPTID.push_back(nID);
	mapReport.insert( mapU4ToIDLst::value_type(repID,lstRPTID));
}


bool getOnlineSubstate(HDrv* pDrv,Logger* pLog, const char* szFrom, 
					   SECS_U4 nID, SECS_U1& ecGemOnlineSubstate)
{
	//Create SECS message
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L,NULL,1);
	diSend.SetNextValue(SEMI_U4,&nID,1);
	SMsg msgSend(1, 3, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	pLog->add(DiagL08, szFrom, "Sending S1F3");
	if(ret != SMSG_OK)
	{
		return false;
	}
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket,msgRecv);
	if (ret != SMSG_OK) 
	{
		return false;  
	}

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	pLog->add(DiagL08, szFrom, "Received message S1F4");
	processS1F4_U1(&diRecv, ecGemOnlineSubstate);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{	 
		return false;				
	}

		
	return true;
}
bool fillLstVID(const TestCfgItem* pTestCfg, Logger* pLog,
				std::list<const char*>& lstVarNames,
				std::list<SECS_U4>& lstVID, const char* pszDesc)
{
	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());
	
	std::list<const char*>::iterator iter;
	SECS_U4 nID = 0;
	lstVID.clear();
	
	for (iter = lstVarNames.begin(); iter != lstVarNames.end(); iter++ )
	{
		try
		{
			nID = equipCfg.getVarID((*iter));
		}
		catch (cgem::CGEMErr& FErr) 
		{
			pLog->add(PrgError, pszDesc, "Can not get VarID, error: %s", 
				  FErr.what());
			throw;
		}
		lstVID.push_back(nID);
	}

	return true;
}


void processS1F4_U1(CDataItem* pMsgRecv, SECS_U1& uiVal)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);

	if (nCount == 1)
	{
		SECS_COUNT count = pMsgRecv->GetNextValue(SEMI_U1, &uiVal); 
		if (!count)
			throw ("Wrong variable ID is specified");				
	}
	else if (!nCount)
	{
		throw CGEMErr ("Wrong variable IDs are specified");
	}
	else 
	{
		throw CGEMErr ("Wrong variables are received");
	}

	return;
}

bool sendReply(HDrv* pDrv, Logger* pLog, const char* SCRIPT_DESC_BRIEF, 
			   SMsg& msgRecv, SMsg& msgSend, MultiLockParam& lockParam)
{
	
	//Send the reply message header
	unsigned int uiSecTicket = 0;
	eSMsgErr ret =pDrv->sendSECSMsg(msgSend, uiSecTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
	    return false;
	}

	//Drop ticket
	ret = pDrv->dropPrimaryRecv(msgRecv.m_T);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s (%u)",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret), msgRecv.m_T);
		return false;
	}
	
	return true;
}

bool sendS2F31(HDrv* pDrv, Logger* pLog, const CDataItem& diSend,
			   const char* SCRIPT_DESC_BRIEF, bool bExpectPass)
{
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F31");
	SMsg msgSend(2, 31, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	
	if(bExpectPass) //Expecting success
	{
		if (ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
			return false;
		}
	}
	else //Expecting failure
	{
		if (ret == SMSG_ABORTED)
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "The specified time can not "
				"be set: ABORTED");
			return true;
		}
	}

	//Decode received message
	SECS_B TIACK = -1;
	CDataItem diRcv(msgRecv.m_pBuf,msgRecv.m_BufSize);						
	diRcv.GetFirstValue(SEMI_B,&TIACK);
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F32 with TIACK: %d  ",
		TIACK);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	if(bExpectPass)
	{
		if (TIACK != 0)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, "non-zero TIACK received");
			return false;
		}
	}
	else
	{
		if(!TIACK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s ",
				SCRIPT_DESC_BRIEF, " wrong time has been set");
			return false;
		}
	}	

	return true;

}
bool  getTimeFormat(HDrv* pDrv, Logger* pLog, const char*SCRIPT_DESC_BRIEF,
					SECS_U4 nID, SECS_U1& uiTimeFormat)
{
	//Create SECS message
	CDataItem diSend;
    diSend.SetFirstValue(SEMI_L, NULL, 1);
	diSend.SetNextValue(SEMI_U4, &nID, 1);
	
	SMsg msgSend(1, 3, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
    
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F3");	
    unsigned int uiTicket = 0;
	
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
    if(ret != SMSG_OK)
    {
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if ( ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	
	//Decode received message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F4");		

	CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);		
	processS1F4_U1(&diRecv, uiTimeFormat);		
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{	
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;	
	}
	
	return true;
}

bool waitForIntermediateEvents(cgem::HDrv* pDrv, 
							   const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog,
							   unsigned long ulWaitS6F11,SECS_U4 stopCEID,
							   const std::vector<SECS_U4>& vCEID, 
							   const char* SCRIPT_DESC_BRIEF,
							   MultiCustomProc& custProc, 
							   MultiLockParam& lockParam)
{

	bool bRet = false;
	bool bRecv =  false;
	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());	

	std::vector<SECS_U4> vCopyCEID;
	int iSize = vCEID.size();
	for(int iIndex = 0;  iIndex< iSize; iIndex++)
	{
		vCopyCEID.push_back(vCEID[iIndex]);
	}

	SMsg msgRecv;
	reinitCustProcTimer(ulWaitS6F11, custProc, lockParam);
	for ( ; ; )
	{
		if(!waitCustom(custProc, lockParam, msgRecv))
		{
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);					

			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Intermediate events are not received", SCRIPT_DESC_BRIEF);
			return bRet;
		}

		if ((msgRecv.m_S == 6 ) && (msgRecv.m_F == 11 ))
		{
			CDataItem diSendData;
			CDataItem diRecvData(msgRecv.m_pBuf,msgRecv.m_BufSize);
			SECS_U4 ulRcvEventID = -1;

			processS6F11(&diRecvData,diSendData,ulRcvEventID);
			if(equipDB.isCEExist(ulRcvEventID))
			{
				const char* szRcvEventName = equipDB.getCEName(ulRcvEventID) ;
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Received collection event %s(%d)",
					szRcvEventName, ulRcvEventID);
			}
			else
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Received collection event %d",
					ulRcvEventID);

			}
			SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
				diSendData.GetBuffer(), diSendData.GetActualLength());

			if(!sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, 
				lockParam))
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);
				return bRet;
			}

			if(ulRcvEventID == stopCEID)
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Received process stop CEID");
				break;
			}
			else
			{
				std::vector<SECS_U4>::iterator iter;
				for(iter = vCopyCEID.begin(); iter != vCopyCEID.end();)
				{
					if(ulRcvEventID == (*iter))
					{
						pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
							"Received intermediate CEID (%d)",
							ulRcvEventID);
						iter = vCopyCEID.erase(iter++);
					}
					else
					{
						++iter;
					}
				}
			}

			releaseProcessFinishedSemaphore(lockParam);
		}
	}		

	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);	

	if(!vCopyCEID.empty())
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Missing the following expected CEIDs:",
			SCRIPT_DESC_BRIEF);			
		
		std::vector<SECS_U4>::iterator iter;
		for(iter = vCopyCEID.begin(); iter != vCopyCEID.end(); iter++)
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "%s,(%d)\n", 
				equipDB.getCEName((*iter)), (*iter));
		}
	}
	else
	{
		bRet = true;
	}

	return bRet ;
}
bool waitForStartEvent(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
					   Logger* pLog,
					   unsigned long ulWaitS6F11, SECS_U4 startCEID,
					   const char* SCRIPT_DESC_BRIEF,
					   MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	
	CDataItem diSendData;
	SMsg msgRecv;

	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());	

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Expecting process start CEID (%d)",
		startCEID);

	for( ; ; )	
	{	
		if(!waitCustom(custProc, lockParam, msgRecv))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Start CEID not received",
				SCRIPT_DESC_BRIEF);

			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);					

			return false;
		}

		if ((msgRecv.m_S == 6 ) && (msgRecv.m_F == 11 ))
		{
			CDataItem diSendData;
			CDataItem diRecvData(msgRecv.m_pBuf,msgRecv.m_BufSize);
			SECS_U4 ulRcvEventID = -1;
			processS6F11(&diRecvData,diSendData,ulRcvEventID);
			
			if(equipDB.isCEExist(ulRcvEventID))
			{			
				const char* szRcvEventName = equipDB.getCEName(ulRcvEventID) ;
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Received collection event %s(%d)",
					szRcvEventName, ulRcvEventID);
			}
			else
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Received collection event (%d)",
					ulRcvEventID);
			}

			SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
				diSendData.GetBuffer(), diSendData.GetActualLength());

			if(!sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, 
				lockParam))
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);
				return false;
			}
			if(ulRcvEventID == startCEID)
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Received process start CEID (%d)",
					ulRcvEventID);

				releaseProcessFinishedSemaphore(lockParam);	
				return true;
			}	
			releaseProcessFinishedSemaphore(lockParam);													
		}		
	}

	releaseProcessFinishedSemaphore(lockParam);					
	return false ;
}