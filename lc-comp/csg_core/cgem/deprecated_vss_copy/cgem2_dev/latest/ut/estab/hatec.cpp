//-----------------------------------------------------------------------------
//
//  Workfile:       hatec.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HATEC - Host Attempts to Establish Communications.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//  Date:           31/03/2006
//  Author:         Astghik Barseghyan
//  Comment:        Changed.
//
//-----------------------------------------------------------------------------

#include "hatec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HATEC";
const char SCRIPT_DESC_FULL[] = "Host Attempts to Establish Communications";

using namespace cgem;

bool s1f3(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog)
{ 
	try
    {
        pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F3");

		 //Encode message
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 0);

        //Create message header
        SMsg msgSend(1, 3, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());
        //Send SECS message
		unsigned int uiTicket = 0;
        eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
        if(ret != SMSG_OK)
        {
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
        //Wait for reply
		SMsg msgRecv;
		ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s",
            SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
		
		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if (ret != SMSG_OK) 
		{	
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
	}
    catch (CGEMErr& FErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            "S1F3", FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            "S1F3", SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            "S1F3");
    }
    return true;   
}

bool hatec(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);

		//Create SECS message
		CDataItem diSend;
		createS1F13(diSend);	
		if(sendS1F13(pDrv, pTestCfg, pLog, diSend))
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
			bRet = true;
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
    return bRet;   
}
void createS1F13(CDataItem& diSend)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, 0);
}

bool sendS1F13(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend)
{
	bool bRet = false;
	
	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F13");
	SMsg msgSend(1, 13, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());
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
	SECS_B COMMACK = -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS1F14( &diRecv, COMMACK);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u with"
	" COMMACK:%d", msgRecv.m_S, msgRecv.m_F, COMMACK);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	if(COMMACK == 0)
	{
		bRet = s1f3(pDrv, pTestCfg, pLog);
		return true;
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			" %s: %d", SCRIPT_DESC_BRIEF, 
			"non-zero COMMACK received", COMMACK);		
	}

	return false;
}