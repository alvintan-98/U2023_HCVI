//-----------------------------------------------------------------------------
//
//  Workfile:       i_estab.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_ESTAB(Tests the equipment's Communication State Model 
//                        operation using interacitve sciprts). 
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "eatecf.h"
#include "eatecd.h"
#include "eatec.h"
#include "satec.h"
const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_estab";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's Communication State Model\
                                 operation using interactive scripts";

using namespace cgem;

namespace
{
	eIEstabScriptType scriptType = SCRIPT_IESTAB ;
}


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


void userPrompt()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Set the Control State to Online Local.\n";
	sMsgBoxText += "Disable Communications Link.\n";
	sMsgBoxText += "Click OK AFTER performing actions.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);
	sMsgBoxText = "Enable Communications Link.\n";
	sMsgBoxText += "Click OK AFTER performing the action.";
	MessageBox( NULL ,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);
	
	return;
}


bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;

    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
	userPrompt();	
	
	bool bEatecf =  eatecf(pDrv, pTestCfg, pLog , scriptType, custProc, lockParam);
	bool bEatecd = eatecd(pDrv, pTestCfg, pLog , scriptType, custProc, lockParam);
	bool bEatec  =  eatec(pDrv, pTestCfg, pLog , scriptType, custProc, lockParam);	
	
	userPrompt();
	bool bSatec = satec (pDrv, pTestCfg, pLog ,scriptType, custProc, lockParam);
	
	if (bEatec && bEatecd && bEatecf &&bSatec)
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


