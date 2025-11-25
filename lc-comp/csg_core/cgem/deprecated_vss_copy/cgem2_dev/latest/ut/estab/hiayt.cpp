//-----------------------------------------------------------------------------
//
//  Workfile:       hiayt.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HIAYT - Host-Initiated Are You There.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//  
//	Date:           31/03/2006
//  Author:         Astghik Barseghyan
//  Comment:        Changed.
//
//
//-----------------------------------------------------------------------------

#include "hiayt.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HIAYT";
const char SCRIPT_DESC_FULL[] = "Host-Initiated Are You There";

using namespace cgem;

bool hiayt(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
		CDataItem diSend;
		createS1F1(diSend);
		if(sendS1F1(pDrv, pLog, diSend))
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
void createS1F1(CDataItem& diSend)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, 0);
}

bool sendS1F1(HDrv* pDrv, Logger* pLog, const CDataItem& diSend)
{
	bool bRet = false;
	
	//Send SECS message
	SMsg msgSend(1, 1, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());
	
	unsigned int uiTicket = 0;
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F1");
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

	//Decode message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS1F2(&diRecv);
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