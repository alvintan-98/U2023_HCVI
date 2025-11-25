//-----------------------------------------------------------------------------
//
//  Workfile:       i_clock.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_CLOCK - Tests the equipment's Clock capability.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "ert.h"
#include "utils.h"


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_clock";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's Clock capability";



using namespace cgem;
using namespace amcl::mt;

void GuiMsgBox0();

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
				  MultiCustomProc& custProc , MultiLockParam& lockParam)
{
    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
    pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);
	
	GuiMsgBox0();
    
	std::string sMsgBoxText;
	sMsgBoxText = "Request time from the  host.\n";
	sMsgBoxText += "Click OK BEFORE performing action at the equipment.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

	bool bErt = ert(pDrv, pTestCfg, pLog, custProc, lockParam);
	if (bErt)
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

void GuiMsgBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}


