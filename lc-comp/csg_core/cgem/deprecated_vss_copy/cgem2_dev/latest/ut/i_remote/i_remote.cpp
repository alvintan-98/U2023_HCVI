//-----------------------------------------------------------------------------
//
//  Workfile:       i_remote.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        18/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_REMOTE-Tests the remote command capability of the equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           18/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "rc.h"
#include "ers.h"
#include "eoote.h"
#include "EquipCfg.h"
const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_remote";
const char SCRIPT_DESC_FULL[] = "Tests the remote command capability of the equipment";

using namespace cgem;


void guiMsgBox0();
void guiMsgBox1(const cgem::EquipCfg& equipCfg);
void guiMsgBox2(const cgem::EquipCfg& equipCfg);
void guiMsgBox3(unsigned long ulTimeout, const cgem::EquipCfg& equipCfg,
				const TestCfgItem* pTestCfg);
void guiMsgBox4();


bool enableProcessStateCE1(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							 Logger* pLog);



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
		
	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);

	guiMsgBox0();
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Disable and unlink all collection events");
	if(!disableAllCE(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Enable and link all process state collection events");
	if(!enableProcessStateCE1(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	guiMsgBox1(equipCfg);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Wait for processing state to be ready");
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_PROCESSREADY, ulWaitS6F11, 
		true, custProc, lockParam))
	{
		bRet = false;
	}

	guiMsgBox2(equipCfg);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Wait for collection event gemControlStateRemote");
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEMCONTROLSTATE_REMOTE, 
		ulWaitS6F11, true, custProc, lockParam))
	{
		bRet = false;
	}

	guiMsgBox3(pTestCfg->getStartProcessTimer(), equipCfg, pTestCfg);	
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	std::list<pairSF> lstSF;
	lstSF.push_back(pSF);
	
	ulWaitS6F11 = pTestCfg->getStartProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	std::string sRCMDStart = "START";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDStart.c_str());
	std::list<std::pair<std::string , std::string > > lstParams;	
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStart,  lstParams, true, true))
	{
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Waiting for processing state to be running");
	
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		equipCfg.getCEName(pTestCfg->getCEProcessRunning()),
		ulWaitS6F11, true, custProc, lockParam))
	{     
		bRet = false;
	}	
			
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);
	ulWaitS6F11 = pTestCfg->getStopProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);	
	std::string sRCMDStop = "STOP";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", sRCMDStop.c_str());
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStop,  lstParams, true, false))
	{
		bRet = false;
	}

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for processing state to %s", 
		sRCMDStop.c_str());
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_EQSTOP_PROCESS, ulWaitS6F11,
		true, custProc, lockParam))
	{     
		bRet = false;
	}
	
	guiMsgBox4();
	ulWaitS6F11 = pTestCfg->getStartProcessTimer();
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEMCONTROLSTATE_LOCAL, 
		ulWaitS6F11, true, custProc, lockParam ))
	{     
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Remote command %s again, expect failure,"
		"since equipment is Online/Local.", sRCMDStart.c_str());
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote command Local");
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStart,  lstParams, false, true))
	{
		bRet = false;
	}

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Enable all collection events");
	if(!enableAllCE(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
	}

    return bRet;
}

void guiMsgBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";
	
	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}
void guiMsgBox1(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_PROCESSREADY ,
		equipCfg.getCEID(CE_GEM_PROCESSREADY),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void guiMsgBox2(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Online/Remote.\n", 
		"Click OK BEFORE going to the Remote State."
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void guiMsgBox3(unsigned long ulTimeout, const cgem::EquipCfg& equipCfg,
				const TestCfgItem* pTestCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%d%s",
		"The script will now issue the START remote command.\n", 
		"Ensure the ",
		equipCfg.getCEName( pTestCfg->getCEProcessRunning()),
		 pTestCfg->getCEProcessRunning(),
		" event occurs within ",
		ulTimeout,
		" seconds.\n");

	MessageBox( NULL,szMsgboxText, "Information" ,MB_OK);
}

void guiMsgBox4()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Set equipment to Local mode.\n", 
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}




bool enableProcessStateCE1(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							 Logger* pLog)
{

	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;

	fillReportsMap(pTestCfg, pLog, mapReport);
	ListID  lstRPTID;
	
	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());

	SECS_U4 nID = equipCfg.getCEID(CE_GEMCONTROLSTATE_LOCAL);	
	
	lstRPTID.push_back(1);//rpStarted
	
	ListID::iterator iter = lstRPTID.begin();	
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));	

	nID = equipCfg.getCEID(CE_GEM_PROCESSREADY);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	nID = pTestCfg->getCEProcessRunning();
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	nID = equipCfg.getCEID(CE_GEM_EQSTOP_PROCESS);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	nID = equipCfg.getCEID(CE_GEMCONTROLSTATE_REMOTE);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));


	bool bErs = ers(pDrv, pTestCfg, pLog, "enable", 1, mapReport, mapCERep);
	if (!bErs)
	{
		return false;
	}

	return true;
}

