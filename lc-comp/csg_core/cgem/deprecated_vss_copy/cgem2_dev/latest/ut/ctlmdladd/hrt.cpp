//-----------------------------------------------------------------------------
//
//  Workfile:       hrt.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HRT - Host Requests Time.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hrt.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HRT";
const char SCRIPT_DESC_FULL[] = "Host Requests Time";

using namespace cgem;

bool hrt(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog)
{
   
    try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		if(sendS2F17(pDrv, pLog))
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Host time request is aborted. Equipment is off-line");
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
			
			return true;
		}		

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

bool sendS2F17(HDrv* pDrv, Logger* pLog)
{
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F17");
	CDataItem diSend;
	SMsg msgSend(2, 17, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);

	if(ret == SMSG_OK)        
	{
		//Wait for reply
		SMsg msgRecv;
		ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if ((ret != SMSG_ABORTED) && (ret != SMSG_WRONG_TICKET))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	return true;
}

