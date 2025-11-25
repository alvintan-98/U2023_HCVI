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
//  Description:    I_TTY-Tests the equipment's terminal services.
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
#include "osith.h"
#include "EquipDB.h"
#include "eoote.h"
#include "ers.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_tty";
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


void GuiMsgeBox0();
void GuiMsgBox1();
void GuiMsgBox2();
void GuiMsgBox3();

bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = true;

    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
    
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", SCRIPT_DESC_BRIEF);
		
	//enable CE_GEM_S10ACK
	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;
	ListID  lstRPTID;
	ListID::iterator iter;
	SECS_U4 nID = equipDB.getCEID(CE_GEM_S10ACK);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));
	if (!ers(pDrv, pTestCfg, pLog,"enable", 1, mapReport, mapCERep))
	{
		return false;
	}

	GuiMsgeBox0();
	GuiMsgBox1();
	
	if(!osith(pDrv, pTestCfg, pLog, -1, custProc, lockParam))
	{
		bRet = false;
	}
	SECS_B tID = 0;
	const char* sText = "Testing script HSITED";
	if(!hsited(pDrv, pTestCfg, pLog,tID,sText))
	{
		return false;
	}
	
	GuiMsgBox2();
	
	unsigned long ulTimeout = pTestCfg->getWaitSF();	
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_S10ACK, ulTimeout, true,
		custProc, lockParam))
	{
		bRet = false;
	}
	
	int iTerminalLines = 5;
	bool bMultiBlockCapable = true;
	unsigned long ulWaitSF = 5 * 1000;
	sText = "Testing script HSMBDM";

	if(!hsmbdm(pDrv, pTestCfg, pLog,tID,sText,iTerminalLines,bMultiBlockCapable,
		ulWaitSF))
	{
		bRet = false;

	}
	
	GuiMsgBox3();	
	//prepareWait(6,11,custProc, lockParam);
	if(!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_S10ACK, ulTimeout, true,
		custProc, lockParam))
	{
		bRet = false;
	}
	
	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s passed",
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
	}
		
    
    return bRet;
}

void GuiMsgBox1()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Send text message to host.\n", 
		"Click OK BEFORE continuing."
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void GuiMsgBox2()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Acknowledge message at Equipment.\n", 
		"Click OK BEFORE continuing."
		);


	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void GuiMsgBox3()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Repeat Acknowledge message at Equipment.\n", 
		"Click OK BEFORE continuing."
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void GuiMsgeBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}