//-----------------------------------------------------------------------------
//
//  Workfile:       clockadd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CLOCKADD - Additional checking of clock capability.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "utils.h"
#include "EquipDB.h"
#include "clockcheck.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "clockadd";
const char SCRIPT_DESC_FULL[] = "Additional testing of clock capability";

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

void GuiMsgBox0();


bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    
    pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);	

	assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());

	bool bSwt = swt(pDrv, pTestCfg, pLog);

	if(bSwt)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}


    return bSwt;
}


