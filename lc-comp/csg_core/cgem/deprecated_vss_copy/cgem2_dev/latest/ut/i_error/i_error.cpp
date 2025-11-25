//-----------------------------------------------------------------------------
//
//  Workfile:       i_error.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_ERROR - Tests the equipment's ability to generate "
//					"proper error messages for transaction timeouts.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "utils.h"
#include "EquipCfg.h"
#include "mfdtttt.h"
#include "hlwfnct.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_error";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's ability to generate proper" 
                                "error messages for transaction timeouts"
								"and conversation timeouts";

using namespace cgem;
void GuiMsgeBox0();
void GuiMsgBox1();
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

    pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Operator induces errors at the equipment");
	GuiMsgeBox0();
	GuiMsgBox1();
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Host does not reply to primary with W-bit");
	bool bMfdtttt = mfdtttt(pDrv, pTestCfg, pLog, -1, -1, custProc, lockParam);
	
	if(!bMfdtttt)
	{
		bRet = false;
	}
	
	bool bHlwfnct = hlwfnct(pDrv, pTestCfg, pLog, -1, "", -1, false, custProc, 
		lockParam);
	if(!bHlwfnct)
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

void GuiMsgBox1()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s","Request time from the host.\n", 
			"Click OK BEFORE performing actions at the equipment.");

	MessageBox(NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}
void GuiMsgeBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}


