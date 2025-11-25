//-----------------------------------------------------------------------------
//
//  Workfile:       i_ctlmdl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_CTLMDL - Operator performs tests with control state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "ers.h"
#include "eiayt.h"
#include "osoweios.h"
#include "epcsmt.h"
#include "EquipDB.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_ctlmdl";
const char SCRIPT_DESC_FULL[] = "Operator performs tests with control state model";

const char MSGBOX_STRING[] = "Make sure EC GemOnlineSubstate is Remote";

using namespace cgem;
using namespace amcl::mt;

void GuiMsgBox0();
void GuiMsgBox1();
void GuiMsgBox2(unsigned long );
void GuiMsgBox3();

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
    

    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);    
	
	bool bRet = true;

	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Operator performs tests at control"
		" state model");
	
	GuiMsgBox3();
	
	GuiMsgBox0();
	
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Wait for equipment to send S1F1");
	unsigned long ulWaitS1F1 = pTestCfg->getWaitSF();
	bool bEiayt = eiayt(pDrv, pTestCfg, pLog, ulWaitS1F1, custProc, lockParam);
	if(!bEiayt)
	{
		bRet = false;
	}

	if(bRet)
	{
		mapU4ToIDLst mapReport;
		mapU4ToIDLst mapCERep;
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Enable all collection events");
		bool bErs = ers(pDrv, pTestCfg, pLog, "enable", 1, mapReport, mapCERep);
		if (!bErs)
		{
			pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
				SCRIPT_DESC_BRIEF);
			return false;
		}
	}

	amcl::mt::Thread::sleep(1000);

	if(bRet)
	{
		GuiMsgBox1();
		
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Wait for equipment to send S1F1");
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Then deny it with an abort");
		SECS_U4 CEID = equipDB.getCEID(CE_GEMCONTROLSTATE_REMOTE);
		std::vector<SECS_U4> vUnwantedCEID;
		vUnwantedCEID.push_back(CEID);	
		
		bool bOsoweios = osoweios(pDrv, pTestCfg, pLog, -1, -1, vUnwantedCEID,
			custProc, lockParam);
		
		if(!bOsoweios)
		{
			bRet = false;
		}
	}		
	
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);
	SMsg msgRecv;
	
	unsigned long ulStopProcessTimer = pTestCfg->getStopProcessTimer() ;
	prepareWait(lstSF, ulStopProcessTimer, custProc, lockParam);

	if(bRet)
	{
		GuiMsgBox2(ulStopProcessTimer);
		SECS_U4 startCEID = equipDB.getCEID(CE_GEM_EQSTART_PROCESS);
		SECS_U4 stopCEID = equipDB.getCEID(CE_GEM_EQSTOP_PROCESS);
		std::vector<SECS_U4> vCEID;
		vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTOP_BEGIN));
		vCEID.push_back(equipDB.getCEID(CE_GEM_EXECUTING));
		bool bEpcsmt = epcsmt(pDrv, pTestCfg, pLog, 120, -1, 
			startCEID, stopCEID, vCEID, custProc, lockParam);
		if(!bEpcsmt)
		{
			bRet = false;
		}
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

void GuiMsgBox0()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s",
		 "Online Substate to Remote.\n", "Online Failed to Equipment Offline.\n",
		 "Ensure that Poll Delay is not 0.");

	MessageBox( NULL,szMsgboxText, "Set Equipment Constants" ,MB_OK);
}
void GuiMsgBox1()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s","Go Offline (expect offline to succeed).\n", //Equipment Offline
		"Go Online(expect online attempt to fail).\n",  //Then attempt online
		"Click OK BEFORE performing actions at the equipment.");

	MessageBox( NULL,szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox2(unsigned long ulStopProcessTimer)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s%s%d\n%s","Online local.\n", 
		"Reset process.\n", 
		"Initialize process.\n",
		"Start process Timeout =",
		ulStopProcessTimer,
		"Click OK BEFORE performing actions at the equipment");

	MessageBox( NULL,szMsgboxText, "Set Equipment" ,MB_OK);
}

void GuiMsgBox3()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}
