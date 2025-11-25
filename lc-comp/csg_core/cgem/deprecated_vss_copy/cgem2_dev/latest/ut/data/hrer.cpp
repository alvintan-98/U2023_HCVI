//-----------------------------------------------------------------------------
//
//  Workfile:       hrer.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HRER-Host Requests Event Report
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


#include "hrer.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HRER";
const char SCRIPT_DESC_FULL[] = "Host Requests Event Report";

using namespace cgem;


bool hrer(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, CEID ceID , mapU4ToIDLst& mapCERep)
{
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		CDataItem diSend;
		createS6F15(ceID, diSend);
		if(sendS6F15(pDrv, pLog, diSend, mapCERep))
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
void createS6F15(CEID ceID, CDataItem& diSend)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_U4, &ceID, 1);
}

bool sendS6F15(HDrv* pDrv, Logger* pLog, CDataItem diSend,  mapU4ToIDLst& mapCERep)
{
	
	bool bRet = false;
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S6F15");

	SMsg msgSend(6, 15, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret == SMSG_OK)
	{
		//Wait for reply
		SMsg msgRecv;
		ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if ( ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
			return bRet;
		}

		//Decode received message
		SECS_B COMMACK = -1;
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		mapU4ToIDLst rcvCEIDRepID;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S6F16");
		processS6F16(&diRecv ,rcvCEIDRepID );

		ret = pDrv->dropPrimarySent(uiTicket);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		}		
		if(!validateMessage(mapCERep,rcvCEIDRepID))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: Missing expected\
										collection events and reports", SCRIPT_DESC_BRIEF);
		}
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));

	}
	
	return true;
}