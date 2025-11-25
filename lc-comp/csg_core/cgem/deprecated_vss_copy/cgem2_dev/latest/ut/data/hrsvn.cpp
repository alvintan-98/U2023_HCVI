//-----------------------------------------------------------------------------
//
//  Workfile:       hrsvn.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HRSVN-Host Requests Status Variable NameList.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hrsvn.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HRSVN";
const char SCRIPT_DESC_FULL[] = "Host Requests Status Variable NameList";

using namespace cgem;

bool hrsvn(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,std::list<VarParam>& lstParams)
{
    try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		CDataItem diSend;
		createS1F11(lstParams, diSend);
		if(sendS1F11(pDrv, pLog, diSend, lstParams))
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
void createS1F11(std::list<VarParam>& lstParams, CDataItem& diSend)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, lstParams.size());
	for(std::list<VarParam>::iterator iter = lstParams.begin(); 
		iter!= lstParams.end(); iter++)
	{
		diSend.SetNextValue(SEMI_U4,&(*iter).m_varID,1);
	}

}

bool sendS1F11(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			   std::list<VarParam>& lstParams)
{
		
	SMsg msgSend(1, 11, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F11");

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

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F12");

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	std::list<VarParam> lstMissedParams;
	SECS_COUNT nRcvCount;
	processS1F12(&diRecv, lstMissedParams, nRcvCount);			

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Check if all requested SVs are received
	if(!lstParams.size())
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received %d VIDs",nRcvCount);
	}
	else
	{
		if(!validateMessage(lstParams,lstMissedParams))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed:"
				" Missing expected variable IDs", SCRIPT_DESC_BRIEF);
			return false;
		}			
	}
	
	return true;
}
