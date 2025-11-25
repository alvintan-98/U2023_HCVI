//-----------------------------------------------------------------------------
//
//  Workfile:       hrecn.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HRECN-Host Requests Equipment Constants NameList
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


#include "hrecn.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HRECN";
const char SCRIPT_DESC_FULL[] = "Host Requests Equipment Constants NameList";

using namespace cgem;


bool hrecn(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		   Logger* pLog, std::list<VarParam>& lstParams)
{
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		CDataItem diSend;
		createS2F29(lstParams, diSend);
		if(sendS2F29(pDrv, pLog,diSend,lstParams))
		{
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

void createS2F29(std::list<VarParam>& lstParams, CDataItem& diSend)
{
	//Create SECS message
	std::list<VarParam>::iterator iter;
	int nCount = lstParams.size();
	
	diSend.SetFirstValue(SEMI_L, NULL, nCount);
	for(iter = lstParams.begin(); iter!= lstParams.end(); iter++)
	{
		SECS_U4 vid = (*iter).m_varID;
		diSend.SetNextValue(SEMI_U4, &(*iter).m_varID, 1);
	}
}
bool sendS2F29(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			  std::list<VarParam>& lstParams)
{
	SMsg msgSend(2, 29, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Sending S2F29");
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{		
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));		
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
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F30");
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	std::list<VarParam>  lstMissedParams;
	SECS_COUNT nRcvCount;
	processS2F30(&diRecv,lstParams, lstMissedParams, nRcvCount);			

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Check if all requested ECs are received
	if(!lstParams.size())
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received %d VIDs", nRcvCount);
	}
	else
	{
		if(!validateMessage(lstParams,lstMissedParams))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed:"
					"Missing expected variable IDs", SCRIPT_DESC_BRIEF);
			return false;
		}
	}

	return true;
}