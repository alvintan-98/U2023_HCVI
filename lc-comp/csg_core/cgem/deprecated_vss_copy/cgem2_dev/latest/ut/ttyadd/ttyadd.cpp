//-----------------------------------------------------------------------------
//
//  Workfile:       ttyadd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TTYADD-Additional testing equipment's terminal services.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "hsited.h"
#include "hsmbdm.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "ttyadd";
const char SCRIPT_DESC_FULL[] = "Additional testing equipment's terminal services";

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
    const char* pszDesc = "";
	
	pLog->add(DiagL06,pszDesc, "Scenario script %s started", SCRIPT_DESC_BRIEF);

	SECS_B tID = 0;
	int iTerminalLines = 8;
	bool bMultiBlockCapable = true;
	unsigned long ulWaitSF = 8 * 1000;
	const char* sText = "Testing script HSMBDM";
	if(!hsmbdm(pDrv, pTestCfg, pLog,tID,sText,iTerminalLines,bMultiBlockCapable,
		ulWaitSF))
	{
		bRet = false;
	}
	amcl::mt::Thread::sleep(2 * 1000);
	
	tID = 0;
	sText = "";
	if(!hsited(pDrv,pTestCfg,pLog,tID,sText))
	{
		 bRet = false;
	}

	if(bRet)
	{
		pLog->add(DiagL06,pszDesc, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,pszDesc, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}
		
    
    return bRet;
}


