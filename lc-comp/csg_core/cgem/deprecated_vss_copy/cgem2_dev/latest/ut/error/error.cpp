//-----------------------------------------------------------------------------
//
//  Workfile:       error.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ERROR(Tests the equipment's ability to report SECS message 
//                  errors using Stream 9 messages)..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "mfdtidf.h"
#include "mfdtudi.h"
#include "mfdtuft.h"
#include "mfdtust.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "error";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's ability to report" \
                                " SECS message errors using Stream 9 messages";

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
    bool bRet = false;

    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);    

    pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
    bool bMfdtidf = mfdtidf(pDrv, pTestCfg, pLog);
	bool bMfdtuft = mfdtuft(pDrv, pTestCfg, pLog);
    bool bMfdtust = mfdtust(pDrv, pTestCfg, pLog);
    
    if(bMfdtidf &&
       bMfdtuft &&
       bMfdtust)
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
		bRet = true;
    }
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", SCRIPT_DESC_BRIEF);
	}

    return bRet;
}


