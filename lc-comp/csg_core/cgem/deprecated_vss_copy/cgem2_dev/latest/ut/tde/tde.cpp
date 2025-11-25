//-----------------------------------------------------------------------------
//
//  Workfile:       ctrc.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TDE-Table Data Exchange.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           19/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "utils.h"
#include "cgem.h"
#include "tblsend.h"
#include "ctrc.h"
#include "ctrsrw.h"
#include "ctrscl.h"
#include "ctanrw.h"
#include "ctacl.h"
#include "ctrrw.h"
#include "ctrcl.h"
#include "ctumwwc.h"
#include "ctumwle.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "tde";
const char SCRIPT_DESC_FULL[] = "Table data exchange";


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
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);   
	
	bool bRet = true;

	assert(pDrv != NULL);
	assert(pTestCfg != NULL);
	assert(pLog != NULL);

	//delete table if exists
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table");
	deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF, true);
		
	if(!ctrc(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(!ctrsrw(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	if(!ctrscl(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	if(!ctanrw(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	if(!ctacl(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	if(!ctrrw(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}	
	if(!ctrcl(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	if(!ctumwwc(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	if(!ctumwle(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed",
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}



	return bRet;
}


