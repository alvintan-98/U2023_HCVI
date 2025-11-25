//-----------------------------------------------------------------------------
//
//  Workfile:       i_spool.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_SPOOL-Tests the equipment's Spooling capability.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "rodsd.h"
#include "sssaf.h"
#include "eoote.h"
#include "sec.h"
#include "ers.h"
#include "EquipDB.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_spool";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's Spooling capability";

using namespace cgem;
using namespace amcl::mt;

bool spool(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam);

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


void guiMessageBox1()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";
	sMsgBoxText += "Ensure that Equipment supports spooling.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

}
void guiMessageBox2()
{
	std::string sMsgBoxText = "Enter -d in command line to disable port.\n";
	sMsgBoxText += "Wait for Equipment to spool.\n";
	sMsgBoxText += "Enter -e in command line to enable port.\n";
	sMsgBoxText += "Wait for Equipment to establish communications.\n";
	sMsgBoxText += "Click OK AFTER performing the operations at the equipment.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

}

bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
  
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started",
		SCRIPT_DESC_BRIEF);

	//this part of the script contains i_spool of SECSIM pro
	if(spool(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s passed", 
			SCRIPT_DESC_BRIEF);
		return true;
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
	}

	return false;
}

bool spool(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
	
	guiMessageBox1();
	
	SECS_U1 RODSD = 1;
	if(!rodsd(pDrv, pTestCfg, pLog, RODSD))
	{
		return false;
	}

	mapU4toU4 mapECIDtoECV;
	unsigned int uiDelay = 2 * 1000;
	VID vID;
	try
	{
		vID = equipDB.getVarID(EC_GEM_MAXSPOOLTRANSMIT);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		
		throw;
	}

	mapECIDtoECV.insert(mapU4toU4::value_type(vID,0));
	if(!sec(pDrv, pTestCfg, pLog, mapECIDtoECV, uiDelay))
	{
		return false;
	}

	VID nCEIDSpoolingDeactivated;
	try
	{
		nCEIDSpoolingDeactivated = equipDB.getCEID(CE_GEM_SPOOLING_DACTIVATED);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());

		throw;
	}
	
	
	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;
	if (!ers(pDrv, pTestCfg, pLog, "disable", 1, mapReport, mapCERep))
	{
		return false;
	}

	
	if (!ers(pDrv, pTestCfg, pLog, "enable", 1, mapReport, mapCERep))
	{
		return false;
	}

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstWaitSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstWaitSF.push_back(pSF);
	unsigned long ulWaitS6F11= pTestCfg->getStopProcessTimer(); // stopprocesstimer;
	prepareWait(lstWaitSF, ulWaitS6F11, custProc, lockParam);
	
	lSF lstSF;
	SF structSF;
	lstSF.clear();
	structSF.m_S = 6;
	structSF.m_vF.clear();
	structSF.m_vF.push_back(11);
	structSF.m_vF.push_back(1);
	lstSF.push_back(structSF);
	structSF.m_S = 5;
	structSF.m_vF.clear();
	structSF.m_vF.push_back(1);
	lstSF.push_back(structSF);

	if(!sssaf(pDrv, pTestCfg, pLog, lstSF))
	{
		return false;
	}

	guiMessageBox2();

	RODSD = 0;
	if(!rodsd(pDrv, pTestCfg, pLog, RODSD))
	{
		cancelWait(custProc,lockParam);	
		releaseProcessFinishedSemaphore(lockParam);		
		
		return false;
	}	
	
	if (!eoote(pDrv, pTestCfg, pLog, CE_GEM_SPOOLING_DACTIVATED,
		nCEIDSpoolingDeactivated, true, ulWaitS6F11, custProc, lockParam))
	{
		return false;
	} 
	
	return true;
}
