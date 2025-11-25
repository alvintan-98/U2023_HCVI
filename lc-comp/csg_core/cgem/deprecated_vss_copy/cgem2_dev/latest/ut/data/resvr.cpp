//-----------------------------------------------------------------------------
//
//  Workfile:       resvr.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    RESVR-Request Equipment Status Variable Report.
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


#include "resvr.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "RECVR";
const char SCRIPT_DESC_FULL[] = "Request Equipment Status Variable Report";

using namespace cgem;

bool resvr(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, std::list<VarParam>& lstParams)
{
	   try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		CDataItem diSend;
		createS1F3(lstParams, diSend);
		if(sendS1F3(pDrv, pLog, diSend,lstParams))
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

void createS1F3(std::list<VarParam>& lstParams, CDataItem& diSend)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, lstParams.size());
	for(std::list<VarParam>::iterator iter = lstParams.begin(); 
		iter!= lstParams.end(); iter++)
	{
		diSend.SetNextValue(SEMI_U4,&(*iter).m_varID,1);
	}         

}
bool sendS1F3(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			  std::list<VarParam>& lstParams)
{
	SMsg msgSend(1, 3, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F3");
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
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s ",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
		
	//Decode received message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F4");
	std::list<VarParam> lstMissedParams;
	SECS_COUNT nRcvCount;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS1F4(&diRecv, lstParams, lstMissedParams, nRcvCount);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Check if all requested VIDs are received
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