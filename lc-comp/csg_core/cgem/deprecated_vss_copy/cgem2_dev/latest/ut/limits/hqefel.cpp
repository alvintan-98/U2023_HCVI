//-----------------------------------------------------------------------------
//
//  Workfile:       hqefel.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HQEFEL - Host Queries Equipment for Existing Limits.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "hqefel.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HQEFEL";
const char SCRIPT_DESC_FULL[] = "Host Queries Equipment for Existing Limits";

using namespace cgem;


bool hqefel(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			Limits varLimit) 
{

	try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
		CDataItem diSend;
		createS2F47(varLimit, diSend);
		if(sendS2F47(pDrv,pLog,diSend,varLimit))
		{
			pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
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
void createS2F47(Limits  varLimit, CDataItem& diSend)
{
	//create S2F47 message meat for variable with ID 1500
	diSend.SetFirstValue(SEMI_L, NULL, 1);
	diSend.SetNextValue(SEMI_U4, &varLimit.m_VID, 1);
}
bool sendS2F47(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			   Limits  varLimit)
{
	//Create SECS message
	SMsg msgSend(2, 47, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F47");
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
			SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	SECS_B VLAACK = -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS2F48(&diRecv, varLimit);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u ",
		msgRecv.m_S, msgRecv.m_F);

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