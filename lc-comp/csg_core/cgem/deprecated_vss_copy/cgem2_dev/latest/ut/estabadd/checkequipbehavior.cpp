//-----------------------------------------------------------------------------
//
//  Workfile:       checkequipbehavior.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CHEB-Check equipment behavior in case of EstabCommDelay = 0.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "checkequipbehavior.h"
#include "scriptutils.h"
#include "sec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CHEB";
const char SCRIPT_DESC_FULL[] = "Check equipment behavior in case of EstabCommDelay = 0";

using namespace cgem;
using namespace amcl::mt;

bool cheb(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, SECS_U4 ECID, SECS_U4 ulWaitSF, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		//set GemEstabCommDelay to 0
		SECS_U2 ECV = 0;
		if(setGemEstabCommDelay(pDrv, pTestCfg, pLog, ECID, ECV))
		{
			GuiMsgBox1();
			//as GemEstabCommDelay = 0, wait for no S1F13 message
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting %d sec for "
				"unwanted S1F13 message", ulWaitSF);
			if (waitForUnwantedS1F13(pDrv, pLog, ulWaitSF, SCRIPT_DESC_BRIEF,
				custProc, lockParam))			
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);
				return true;
			} 
		}
		
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
				SCRIPT_DESC_BRIEF);
	}
    catch (CGEMErr& FErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return false;   
}
void createS1F3(CDataItem& diSend, SECS_U4& ECID)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, 1);
	diSend.SetNextValue(SEMI_U2, &ECID, 1);
}

bool sendS1F3(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			  const CDataItem& diSend, SECS_U2& ecEstabCommDelay)
{
	bool bRet = false;
	
	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F3");
	SMsg msgSend(1, 3, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if ( ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F4");
	SECS_B COMMACK = -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS1F4(&diRecv, ecEstabCommDelay);
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	

	return true;
}

bool getGemEstabCommDelay(HDrv* pDrv, const TestCfgItem* pTestCfg, 
						  Logger* pLog, SECS_U4 ECID, SECS_U2& ecEstabCommDelay)
{
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Get GemEstabCommDelay value before"
		" setting to 0");
	CDataItem diSend;
	createS1F3(diSend, ECID);	
	if(sendS1F3(pDrv, pTestCfg, pLog, diSend, ecEstabCommDelay))
	{
		return true;
	}
	
	return false;
}
void createS2F15(CDataItem& diSend, SECS_U4& ECID, SECS_U2& ECV)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, 1);
	diSend.SetNextValue(SEMI_L, NULL, 2);
	diSend.SetNextValue(SEMI_U4, &ECID, 1);
	diSend.SetNextValue(SEMI_U2, &ECV, 1);
}


bool setGemEstabCommDelay(HDrv* pDrv, const TestCfgItem* pTestCfg, 
						  Logger* pLog, SECS_U4 ECID, SECS_U2& ecEstabCommDelay)
{
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set GemEstabCommDelay value to %d",
				ecEstabCommDelay);
	CDataItem diSend;
	createS2F15(diSend, ECID, ecEstabCommDelay);	
	if(sendS2F15(pDrv, pLog, diSend))
	{
		return true;
	}
	return false;
}
void GuiMsgBox1()
{
	std::string  sMsgBoxText = "Click Disable Link.\n";
	sMsgBoxText += "Click Enable Link.\n";
	sMsgBoxText += "Click OK AFTER performing actions at the equipment.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}
