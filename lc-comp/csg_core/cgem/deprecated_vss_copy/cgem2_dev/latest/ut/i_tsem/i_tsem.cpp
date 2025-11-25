//-----------------------------------------------------------------------------
//
//  Workfile:       i_tsem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/8/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_TSEM Tests the TSEM processing state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/8/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "ers.h"
#include "eptsemt.h"



const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "I_TSEM";
const char SCRIPT_DESC_FULL[] = "Tests the TSEM processing state model";
								

using namespace cgem;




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
 	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Operator performs tests at tsem");

	GuiMsgBox0();
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Enable all collection events");
	if(!enableAllCE(pDrv, pTestCfg, pLog))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	if(!checkTransStartingAtGemReady(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	if(!checkTransStartingAtIdle(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;

	}
	if(!checkTransStartingAtIdleWithAlarms(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;

	}
	if(!checkTransStartingAtReady(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}
	
	if(!checkTransStartingAtAlarmPaused(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}
	if(!checkTransStartingAtPaused(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	if(!checkTransStartingAtInitWithAlarms(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s passed", 
		SCRIPT_DESC_BRIEF);	

    return true;
}


