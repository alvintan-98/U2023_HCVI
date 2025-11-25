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
//  Description:    I_REMOTE2-Tests equipment's ability to execute commands issued from the Host.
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
const char SCRIPT_DESC_BRIEF[] = "i_remote2";
const char SCRIPT_DESC_FULL[] = "Tests equipment's ability to execute commands"
" issued from the Host";

using namespace cgem;


void guiMsgBox0();
void guiMsgBox1();
void guiMsgBox2();
bool enableProcessStateCE2(HDrv* pDrv, const TestCfgItem* pTestCfg, 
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
	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);

	guiMsgBox0();
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Disable and unlink all collection events");
	
	if(!disableAllCE(pDrv, pTestCfg, pLog))
	{
		return false;
	}
	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Enable and link all process state collection events");
	if(!enableProcessStateCE2(pDrv, pTestCfg, pLog))
	{
		return false;
	}

	 bool bRet = true;

	guiMsgBox1();	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Wait for processing state to be ready");
	unsigned long ulWaitS6F11 = pTestCfg->getStartProcessTimer();

	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_PROCESSREADY, ulWaitS6F11, 
		true, custProc, lockParam))
	{
		bRet = false;
	}
	
	guiMsgBox2();
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Wait for collection event gemControlStateRemote");
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEMCONTROLSTATE_REMOTE, 
		ulWaitS6F11, true, custProc, lockParam))
	{
		bRet = false;
	}

	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);

	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	std::string sRCMDStart = "START";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Remote Command %s to begin processing", sRCMDStart.c_str());
	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStart, lstParams, true, true))
	{
		bRet = false;
	}	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for process state to change");
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		equipCfg.getCEName(pTestCfg->getCEProcessEvent2()), 
		ulWaitS6F11, true, custProc, lockParam))
	{
		bRet = false;
	}
		
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	std::string sRCMDStop = "STOP";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Remote Command %s to halt equipment processing", sRCMDStop.c_str());
	
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStop, lstParams, true, false))
	{
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Waiting for equipment to clear wafer in process");
	ulWaitS6F11 = pTestCfg->getStopProcessTimer();
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_EQSTOP_PROCESS, 
		ulWaitS6F11, true, custProc, lockParam))
	{
		bRet = false;
	}

	
	if(bRet)
	{
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Super script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Super script %s failed", 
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
void guiMsgBox1()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Reset Process.\n", 
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}

void guiMsgBox2()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Set to Remote.\n ",
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}

bool enableProcessStateCE2(HDrv* pDrv, const TestCfgItem* pTestCfg, 
						   Logger* pLog)
{
	
	cgem::EquipDB equipCfg(pTestCfg->getEquipConfigPath());

	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;


	fillReportsMap(pTestCfg, pLog, mapReport);
	ListID  lstRPTID;
	SECS_U4 nID = pTestCfg->getCEProcessEvent2();
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	nID = equipCfg.getCEID(CE_GEM_PROCESSREADY);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	nID = equipCfg.getCEID(CE_GEM_EQSTOP_PROCESS);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	nID = equipCfg.getCEID(CE_GEMCONTROLSTATE_REMOTE);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	bool bErs = ers(pDrv,pTestCfg,pLog,"enable",1,mapReport,mapCERep);
	if (!bErs)
	{
		return false;
	}

	return true;
}