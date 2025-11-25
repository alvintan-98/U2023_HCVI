//-----------------------------------------------------------------------------
//
//  Workfile:       eda.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EDA-Enable/Disable Alarms.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "eda.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EDA";
const char SCRIPT_DESC_FULL[] = "Enable/Disable Alarms";

using namespace cgem;


bool eda(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		 Logger* pLog, const std::string& ALED, 
		 SECS_U4 ALID, bool bReplyExpected)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		std::string localALED = "enable";
		SECS_U4 localALID = 1;
		SECS_B ALEDCode = -1;		
		if(!ALED.empty())
		{
			localALED = ALED;
		}
		if(ALID != -1)
		{
			localALID = ALID;
		}		
		std::string sStringOut;
		toLowerStr(localALED,sStringOut);
		if(sStringOut == "enable")
		{
			ALEDCode = 128;
		}
		else
		{
			ALEDCode = 0;
		}
		CDataItem diSend;
		createS5F3(ALEDCode, ALID, diSend);
		if(sendS5F3(pDrv, pLog, diSend, ALEDCode, localALID, bReplyExpected))
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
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
void createS5F3(SECS_B ALEDCode, SECS_U4 ALID, CDataItem& diSend)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, 2);
	diSend.SetNextValue(SEMI_B,&ALEDCode,1);
	diSend.SetNextValue(SEMI_U4, &ALID,1);
}

bool sendS5F3(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, SECS_B ALEDCode, 
			  SECS_U4 ALID, bool bReplyExpected)
{
	SMsg msgSend;
	msgSend.m_S = 5;
	msgSend.m_F = 3;
	msgSend.m_T = 0;
	msgSend.m_pBuf = diSend.GetBuffer();
	msgSend.m_BufSize = diSend.GetActualLength();

	if(bReplyExpected)
	{	
		msgSend.m_W = 1;	
	}
	else
	{
		msgSend.m_W = 0;
	}
	
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S5F3");
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	SMsg msgRecv;
	if(bReplyExpected)
	{
		//Wait for reply
		ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if ( ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: "
				"%s", SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
		
		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, " 
				"%s", SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
	
		//Decode received message
		SECS_B ACKC5 = -1;
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		processS5F4( &diRecv, ACKC5);
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S%uF%u with ACKC5:%d",
			msgRecv.m_S,msgRecv.m_F, ACKC5);

		if(ACKC5 != 0) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
				SCRIPT_DESC_BRIEF, "non zero ACKC5 received from equipment" );
			return false;
		}
	}
	
	return true;
}

void processS5F4(CDataItem* pMsgRecv, SECS_B& ACKC5)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &ACKC5);    
	if (!nCount)
		throw CGEMErr("Wrong S5F4 message received");
}