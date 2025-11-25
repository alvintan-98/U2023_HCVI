//-----------------------------------------------------------------------------
//
//  Workfile:       estab.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ESTAB(Tests the equipment's Communication State Model 
//                        operation).
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//	
//
//  Date:           31/03/2006
//  Author:         Astghik Barseghyan
//  Comment:        Changed.
//
//-----------------------------------------------------------------------------

#include "hatec.h"
#include "hiayt.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "estab";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's Communication State Model operation";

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
  
	assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);
	
	bool bHatec = hatec(pDrv, pTestCfg, pLog);
    
	bool bHiayt = hiayt(pDrv, pTestCfg, pLog);
	
	if(bHatec && bHiayt)
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
		return true;
    }
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}


    return false;
}


