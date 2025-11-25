//-----------------------------------------------------------------------------
//
//  Workfile:       i_alarm.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_ALARM - Operator causes alarms at equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "eda.h"
#include "sar.h"


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_alarm";
const char SCRIPT_DESC_FULL[] = "Operator causes alarms at equipment";

using namespace cgem;

void GuiMsgeBox0();
void GuiMsgBox1(SECS_U4 ALID);
void GuiMsgBox2(SECS_U4 ALID);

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
	bool bRet = true;
	assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
    pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);

	GuiMsgeBox0();

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Enable an alarm");
	SECS_U4 ALID = pTestCfg->getALID1();

	bool bEda = eda(pDrv, pTestCfg,pLog, "enable", ALID);
	if(!bEda)
	{
		bRet = false;
	}
	
	GuiMsgBox1(ALID);
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Wait for the alarm to be set");
	bool bSar = sar(pDrv, pTestCfg, pLog, true, ALID, -1, custProc, lockParam);
	if(!bSar)
	{
		bRet = false;
	}

	GuiMsgBox2(ALID);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Wait for the alarm to be reset");
	bSar = sar(pDrv, pTestCfg, pLog, false, ALID, 120, custProc, lockParam);
	if(!bSar)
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
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", SCRIPT_DESC_BRIEF);
	}
    
	return bRet;
}

void GuiMsgBox1(SECS_U4 ALID)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%d\n%s","Operate Equipment.Create Alarm with ID ", 
		ALID, "Click OK BEFORE creating alarm.");

	MessageBox( NULL,szMsgboxText, "Configure Equipment" ,MB_OK);
}


void GuiMsgBox2(SECS_U4 ALID)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%d\n%s","Operate Equipment.Reset Alarm with ID ", 
		ALID, "Click OK BEFORE resetting alarm.");


	MessageBox( NULL,szMsgboxText, "Configure Equipment" ,MB_OK);
}
void GuiMsgeBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";
	
	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}
