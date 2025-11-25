//-----------------------------------------------------------------------------
//
//  Workfile:       estabadd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ESTABADD - Additional checking of establish communications capability.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           30/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "utils.h"
#include "EquipDB.h"
#include "estabcheck.h"
#include "checkequipbehavior.h"
#include "setwrongecd.h"
#include "hatec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "estabadd";
const char SCRIPT_DESC_FULL[] = "Additional testing of establish communications capability";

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
    bool bRet = true;

    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);	
	
	GuiMsgBox0();

	SECS_U4 VID = equipDB.getVarID(EC_GEM_ESTABCOMMDELAY);	
	const CfgItemVAR* pCfgItemVar = equipDB.getCfgItemVAR(EC_GEM_ESTABCOMMDELAY);	
	const CfgItemEC* pEC = NULL;	
	if(pCfgItemVar->getVarType() == cgEC)
	{
		pEC = (const CfgItemEC*)pCfgItemVar;
	}
	
	bool bCheck = checkTypeandRange(pDrv, pTestCfg, pLog, pEC);
	if(!bCheck)
	{
		bRet = false;
	}
	
	
	SECS_U2 ecEstabCommDelay = 0;
	//get GemEstabCommDelay before setting to 0
	if(!getGemEstabCommDelay(pDrv, pTestCfg, pLog, VID, ecEstabCommDelay))
	{		
		bRet = false;

	}	
	bool bCheb = cheb(pDrv, pTestCfg, pLog, VID, pTestCfg->getWaitSF(), 
		custProc, lockParam);
	
	if(!bCheb)
    {
        bRet = false;
    }
	
	bool bHatec = hatec(pDrv,pTestCfg, pLog);
	if(!bHatec)
	{
		bRet = false;
	}
	else
	{
		//set GemEstabCommDelay value back
		if(!setGemEstabCommDelay(pDrv, pTestCfg, pLog, VID, ecEstabCommDelay))
		{
			bRet = false;
		}
	}

	bool bSwecd = swecd(pDrv, pTestCfg, pLog, VID);
	if(!bSwecd)
	{
		bRet = false;
	}

	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", SCRIPT_DESC_BRIEF);
	}


    return bRet;
}

void GuiMsgBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}
