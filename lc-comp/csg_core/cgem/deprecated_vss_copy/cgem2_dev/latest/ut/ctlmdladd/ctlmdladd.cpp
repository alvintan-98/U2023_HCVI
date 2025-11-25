//-----------------------------------------------------------------------------
//
//  Workfile:       ctlmdladd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTLMDLADD-Additional testing of Control State Model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "utils.h"
#include "EquipDB.h"
#include "hsofl.h"
#include "hsonl.h"
#include "eoote.h"
#include "hrt.h"


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "ctlmdladd";
const char SCRIPT_DESC_FULL[] = "Additional testing of Control State Model";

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

bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
				 
{   
	bool bRet = true;
	assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);    

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);

	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();

	if (!enableAllEvents(pDrv) ){		
		return false;
	}

	VID nID = equipDB.getVarID(EC_GEM_ONLINESUBSTATE);
	SECS_U1 ecGemOnlineSubstate;
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF,"Get value of GemOnlineSubstate");
	if(!getOnlineSubstate(pDrv,pLog, SCRIPT_DESC_BRIEF, nID, ecGemOnlineSubstate))
	{
		return false;
	}	

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set equipment off-line");
	
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);

	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	bool bHsofl = hsofl(pDrv, pTestCfg, pLog, EQUIPMENT_STATE_ONLINE);
	if(!bHsofl)
	{
		bRet = false;
	}
	
	VID nCEID = equipDB.getCEID(CE_GEMEQUIP_OFFLINE);
	bool beoote = eoote(pDrv, pTestCfg, pLog, CE_GEMEQUIP_OFFLINE, nCEID, true, 
		ulWaitS6F11, custProc, lockParam);
	if(!beoote)
	{
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request date/time when equipment is"
		" off-line");
	bool bHrt = hrt(pDrv, pTestCfg, pLog);
	if(!bHrt)
	{
		bRet = false;
	}

	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set equipment back on-line");
	bool bHsonl = hsonl(pDrv, pTestCfg, pLog, EQUIPMENT_STATE_OFFLINE);
	if(!bHsonl)
	{
		bRet = false;
	}
	if(ecGemOnlineSubstate == 4)
	{// GemcontrolStateLocal
		nCEID = equipDB.getCEID(CE_GEMCONTROLSTATE_LOCAL);
		beoote = eoote(pDrv, pTestCfg, pLog, CE_GEMCONTROLSTATE_LOCAL, nCEID,
			true, ulWaitS6F11, custProc, lockParam);

	}
	else if(ecGemOnlineSubstate == 5)
	{ // GemcontrolStateRemote
		
		nCEID = equipDB.getCEID(CE_GEMCONTROLSTATE_REMOTE);
		beoote = eoote(pDrv, pTestCfg, pLog, CE_GEMCONTROLSTATE_REMOTE, nCEID, 
			true, ulWaitS6F11, custProc, lockParam);
	}
	if(!beoote)
	{
		bRet = false;
	}
		
	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s passed", SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", SCRIPT_DESC_BRIEF);
	}
    return bRet;
}


