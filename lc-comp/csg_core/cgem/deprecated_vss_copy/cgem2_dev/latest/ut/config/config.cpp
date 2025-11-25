//-----------------------------------------------------------------------------
//
//  Workfile:       config.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        26/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CONFIG-Host requests all data lists from equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           26/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hrecn.h"
#include "hrsvn.h"
#include "pdr.h"
#include "resvr.h"
#include "uai.h"


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "config";
const char SCRIPT_DESC_FULL[] = "Host requests all data lists from equipment";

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
	pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
	
	assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
  
	bool bRet = true;
	
	std::list<VarParam> lstVars;	
	bool bHrecn = hrecn(pDrv,pTestCfg,pLog,lstVars);
	if(!bHrecn)
	{
		bRet = false;
	}
	
	bool bHrsvn = hrsvn(pDrv, pTestCfg, pLog,lstVars);
	if(!bHrsvn)
	{
		bRet = false;
	}

	bool bResvr = resvr(pDrv,pTestCfg, pLog, lstVars);
	if(!bResvr)
	{
		bRet = false;
	}

	std::vector<SECS_U4> vALID;
	bool bUai = uai(pDrv, pTestCfg, pLog, vALID);
	if(!bUai)
	{
		bRet = false;
	}

	bool bPdr = pdr(pDrv, pTestCfg, pLog);
	if(!bPdr)
	{
		bRet = false;
    }

	if(bRet)
	{
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", SCRIPT_DESC_BRIEF);

	}
    return bRet;
}


