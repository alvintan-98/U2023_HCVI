//-----------------------------------------------------------------------------
//
//  Workfile:       alarm.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ALARM-Host enables and disables alarms.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "eda.h"
#include "uai.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "alarm";
const char SCRIPT_DESC_FULL[] = "Host enables and disables alarms";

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
	bool bRet = true;
	assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
    
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Host enables and disables alarms");
	
	SECS_U4 ALID = pTestCfg->getALID1();
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Enable alarm with ID %d", ALID);
	bool bEda = eda(pDrv,pTestCfg,pLog,"enable", ALID);
	if(!bEda)
	{
		bRet = false;
	}
	
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Get information for alarm with ID %d", ALID);
	std::vector<SECS_U4> vALID;
	vALID.push_back(ALID);
	bool bUai = uai(pDrv, pTestCfg, pLog, vALID);
	if(!bUai)
	{
		bRet = false;
	}
	
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Disabling alarm with ID %d no reply", ALID);
	bEda = eda(pDrv, pTestCfg, pLog, "disable", ALID, false);
	if(!bEda)
	{
		bRet = false;
	}
	
	bUai = uai(pDrv, pTestCfg, pLog, vALID);
	if(!bUai)
	{
		bRet = false;
	}
	
	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", SCRIPT_DESC_BRIEF);
	}
    
	return bRet;
}


