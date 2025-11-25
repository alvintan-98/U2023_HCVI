//-----------------------------------------------------------------------------
//
//  Workfile:       limits.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    LIMITS-Tests the equipment's limits monitoring capability.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "hdl.h"
#include "hqefel.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "limits";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's limits monitoring capability";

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
   
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Set limits for a limits monitored VID");

	SECS_U4 uiDataID = 1;
	Limits varLimit;
	varLimit.m_VID = pTestCfg->getLimitsVarIDValue(); //SVYieldCounter
	varLimit.m_LimitsID1 = pTestCfg->getLimitsID1Value();
	varLimit.m_LimitsMin =(SECS_U1) pTestCfg->getLimitsMinValue();
	varLimit.m_LimitsMax =(SECS_U1) pTestCfg->getLimitsMaxValue();
	varLimit.m_LowerDB1 = (SECS_U1)pTestCfg->getLimitsLowerDB1Value();
	varLimit.m_UpperDB1 = (SECS_U1)pTestCfg->getLimitsUpperDB1Value();
	std::string sVarType = pTestCfg->getLimitsVarType();
	
	if(!hdl(pDrv,pTestCfg,pLog,uiDataID, varLimit))
	{
		bRet = false; 
	}

	if(! hqefel(pDrv,pTestCfg,pLog,varLimit))
	{
		bRet = false;
	}
	if(!hdl(pDrv,pTestCfg,pLog,uiDataID, varLimit, false))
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



