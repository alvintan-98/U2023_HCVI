//-----------------------------------------------------------------------------
//
//  Workfile:       tty.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        29/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TTY-Tests the equipment's terminal services.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           29/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "hsited.h"
#include "hsmbdm.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "tty";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's terminal services";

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
    pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);

	SECS_B tID = 0;
	const char* sText = "Testing script HSITED";
	if (!hsited(pDrv, pTestCfg, pLog,tID,sText))
	{
		 bRet = false;
	}
	
	amcl::mt::Thread::sleep(2 * 1000);
    
	int iTerminalLines = 5;
	bool bMultiBlockCapable = true;
	unsigned long ulWaitSF = 5 * 1000;

	sText = "Testing script HSMBDM";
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
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}
    return bRet;
}


