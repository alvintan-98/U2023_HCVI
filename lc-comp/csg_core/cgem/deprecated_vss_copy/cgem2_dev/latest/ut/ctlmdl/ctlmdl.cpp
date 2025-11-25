//-----------------------------------------------------------------------------
//
//  Workfile:       ctlmdl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTLMDL-Tests the equipment's Control State Model operation.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hsonl.h"
#include "hsofl.h"
#include "eoote.h"
#include "EquipDB.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "ctlmdl";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's Control State Model operation";

const char MSGBOX_STRING[] = "Make sure EC GemOnlineSubstate is Remote";

using namespace cgem;
using namespace amcl::mt;


const char* fahGetScriptVersion()
{
    return SCRIPT_VERSION;
}

const char* fahGetScriptDescBrief()
{
    return SCRIPT_DESC_BRIEF;
}

const char* fahGetScriptDescFull()
{
    return SCRIPT_DESC_FULL;
}

bool getPollDelay(HDrv* pDrv, Logger* pLog,  SECS_U4 nID, SECS_U2& ulPollDelay)
{
	bool bRet = false;
	
	//Create SECS message
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L,NULL,1);
	diSend.SetNextValue(SEMI_U4,&nID,1);	
	 
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending message S1F3");
	
	SMsg msgSend(1, 3, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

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
	ret = pDrv->pollSecondary(uiTicket,msgRecv);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;  
	}

	//Decode received message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S1F4");
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS1F4(&diRecv, ulPollDelay);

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

bool setOnlineSubstate(HDrv* pDrv,Logger* pLog, SECS_U4 ecID, SECS_U1 ecVal)
{
	bool bRet = false;
	
	//Create SECS message
    CDataItem diSend;
	diSend.SetFirstValue(SEMI_L,NULL,1);
	diSend.SetNextValue(SEMI_L,NULL,2);
	diSend.SetNextValue(SEMI_U4,&ecID,1);
	diSend.SetNextValue(SEMI_U1,&ecVal,1);

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending message S2F15");
	
	SMsg msgSend(2, 15, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	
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
	ret = pDrv->pollSecondary(uiTicket,msgRecv);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;  
	}
		
	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	SECS_B EAC = -1;
	processS2F16(&diRecv, EAC);
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S2F16 with EAC: %d",
		EAC);	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{	 
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;				
	}
	
	if(EAC)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
			SCRIPT_DESC_BRIEF, "non zero EAC received");
		return false;
	}		
	
	return true;
}
bool setEQOnlineRemote(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
					   unsigned long ulWaitS6F11,   
					   MultiCustomProc& custProc, MultiLockParam& lockParam,
   				       bool bIsEQOffline = true)
{
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());

	bool bPassFlag = true;

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);

	std::string sEQState;
	if(bIsEQOffline)
	{
		sEQState = EQUIPMENT_STATE_OFFLINE;
	}
	else
	{
		sEQState = EQUIPMENT_STATE_ONLINE;	
	}

	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	bool bHsonl = hsonl(pDrv, pTestCfg, pLog, sEQState);
	if(!bHsonl)
	{   
		bPassFlag = false;
	}

	//Expect success if EQ is off-line, and failure if EQ is on-line
	bool bExpectPass = bIsEQOffline;
	if(bExpectPass)
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Expect success");   
	}
	else
	{
	
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Expect failure since equipment" 
		" already on-line"); 
	}
	SECS_U4 nCEID;
	try
	{
		nCEID = equipDB.getCEID(CE_GEMCONTROLSTATE_REMOTE);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());		
		bPassFlag =  false;
	}	

	bool beoote = eoote(pDrv, pTestCfg, pLog, CE_GEMCONTROLSTATE_REMOTE, nCEID, 
		bExpectPass, ulWaitS6F11, custProc, lockParam);
	if(!beoote)
	{     
		bPassFlag = false;
	}

	return bPassFlag;
}
bool setEQOffline(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  unsigned long ulWaitS6F11,   
				  MultiCustomProc& custProc, MultiLockParam& lockParam,
				  bool bIsEQOnline = true)
{
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());

	bool bPassFlag = true;

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);

	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	
	std::string sEQState;
	if(bIsEQOnline)
	{
		sEQState = EQUIPMENT_STATE_ONLINE;
	}
	else
	{
		sEQState = EQUIPMENT_STATE_OFFLINE;
	}

	bool bHsofl = hsofl(pDrv, pTestCfg, pLog, sEQState);
	if(!bHsofl)
	{
		bPassFlag = false;
	}

	//Expect success if EQ is on-line, and failure if EQ is off-line
	bool bExpectPass = bIsEQOnline;
	if(bExpectPass)
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Expect success");
	}
	else
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Expect failure since equipment"
			" already off-line");   
	}

	SECS_U4 nCEID;
	try
	{
		nCEID = equipDB.getCEID(CE_GEMEQUIP_OFFLINE);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());	
		bPassFlag = false;
	}
	if (nCEID != -1)
	{
		bool beoote = eoote(pDrv, pTestCfg, pLog, CE_GEMEQUIP_OFFLINE, nCEID, 
			bExpectPass, ulWaitS6F11, custProc,lockParam);
		if(!beoote)
		{
			bPassFlag = false;
		}
	}
	
	return bPassFlag;
}
bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
				 
{
    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);    

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);
	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());

	SECS_U4 nOnlineSubStateID = equipDB.getVarID(EC_GEM_ONLINESUBSTATE);
	
	SECS_U1 ecGemOnlineSubstate = 0;
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF,"Get value of GemOnlineSubstate");
	if(!getOnlineSubstate(pDrv, pLog, SCRIPT_DESC_BRIEF, nOnlineSubStateID, 
		ecGemOnlineSubstate))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	pLog->add(DiagL08,SCRIPT_DESC_BRIEF,"Set GemOnlineSubstate to remote");
	SECS_U1 ecGemNewOnlineSubstate = 5; //GemOnlineRemote
	if(!setOnlineSubstate(pDrv, pLog, nOnlineSubStateID, ecGemNewOnlineSubstate))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}			
	
	SECS_U2 ulPollDelay = 0;
	SECS_U4 nID = equipDB.getVarID(EC_GEM_POLLDELAY);
	if (!getPollDelay(pDrv, pLog, nID,  ulPollDelay))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}
	
	unsigned long ulWaitS6F11 = (ulPollDelay + 3);    
	try
	{
		if (!enableAllEvents(pDrv) )
		{		
			pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
				SCRIPT_DESC_BRIEF);
			return false;
		}
	} 
	catch(CGEMErr& FErr)
	{
		 pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, FErr.what());		 
	}	
	
	bool bPassFlag = true;
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set equipment on-line remote");
	if(!setEQOnlineRemote(pDrv, pTestCfg, pLog, ulWaitS6F11, 
		custProc, lockParam, false))
	{
		bPassFlag = false;
	}

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set equipment off-line");
	if(!setEQOffline(pDrv, pTestCfg, pLog, ulWaitS6F11, custProc, lockParam))
	{
		bPassFlag = false;
	}
	
  	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set equipment off-line again");
	if(!setEQOffline(pDrv, pTestCfg, pLog, ulWaitS6F11, custProc, lockParam, 
		false))
	{
		bPassFlag = false;
	}
	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set equipment back on-line/remote");
	if(!setEQOnlineRemote(pDrv, pTestCfg, pLog, ulWaitS6F11, custProc, lockParam))
	{
		bPassFlag = false;
	}

	pLog->add(DiagL08,SCRIPT_DESC_BRIEF,"Set GemOnlineSubstate back");
	if(!setOnlineSubstate(pDrv, pLog, nOnlineSubStateID, ecGemOnlineSubstate))
	{
		return false;
	}	

	if(bPassFlag)
	{
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Super script %s passed", 
				  SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Super script %s failed", 
			      SCRIPT_DESC_BRIEF);
	}
	
	return bPassFlag;
}


