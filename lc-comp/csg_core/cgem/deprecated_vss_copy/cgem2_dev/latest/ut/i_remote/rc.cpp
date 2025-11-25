//-----------------------------------------------------------------------------
//
//  Workfile:       rc.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        18/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:   RC - Remote Commands.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           18/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "rc.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "RC";
const char SCRIPT_DESC_FULL[] = "Remote Commands";

using namespace cgem;


bool rc(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		Logger* pLog, std::string sCommand, 
		std::list<std::pair<std::string , std::string > > lstParams,
		bool bExpectPass, bool bSendS2F49)
{
    bool bRet = false;
    
	try
    {
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		std::string localCommand = "STOP";
		bool localExpectPass = true;
		
		if(sCommand != "")
		{
			localCommand = sCommand;
		}
		localExpectPass = bExpectPass;
		
		SECS_B HCACK = -1;
		bool bSendResult = true;
		if(bSendS2F49)
		{
			bSendResult = sendS2F49(pDrv, pLog, localCommand, lstParams, HCACK);
		}
		else
		{
			bSendResult = sendS2F41(pDrv, pLog, localCommand, HCACK);
		}
		if(bSendResult)
		{
			if((HCACK == 0) || (HCACK == 4))
			{
				if(localExpectPass)
				{
					bRet = true;
				}
				else
				{
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
						"Scenario script %s failed, %s: %d", 
                    SCRIPT_DESC_BRIEF, "incorrect HCACK received", HCACK);
				}
			}
			else
			{
				if(!localExpectPass)
				{
					bRet = true;
				}
				else
				{
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
						"Scenario script %s failed, %s: %d", 
                    SCRIPT_DESC_BRIEF, "incorrect HCACK received", HCACK);
				}
			}
		}		
		if(bRet)	
		{
			pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
				SCRIPT_DESC_BRIEF);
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
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, 
			"Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return bRet;   
}

bool sendS2F49(HDrv* pDrv, Logger* pLog, std::string sRCMD, 
			   std::list<std::pair<std::string, std::string > > lstParams,
			   SECS_B& HCACK)
{
	//Create SECS message
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L,NULL,4);
	SECS_U4 DataID  = 1;
	diSend.SetNextValue(SEMI_U4, &DataID, 1);
	diSend.SetNextValue(SEMI_A,"", 1);
	diSend.SetNextValue(SEMI_A, sRCMD.c_str() , sRCMD.size());

	diSend.SetNextValue(SEMI_L, NULL, lstParams.size());
	std::list<std::pair<std::string, std::string > >::iterator iter;
	for(iter = lstParams.begin(); iter != lstParams.end(); ++iter)
	{
		diSend.SetNextValue(SEMI_L, NULL, 2);
		diSend.SetNextValue(SEMI_A, (*iter).first.c_str() , (*iter).first.size());
		diSend.SetNextValue(SEMI_A, (*iter).second.c_str() , (*iter).second.size());
	}

	SMsg msgSend(2, 49, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F49");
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
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F50");
	processS2F50(&diRecv, HCACK);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF);
		return false;
	}
	
	return true;
}

void processS2F50(CDataItem* pMsgRecv,SECS_B& HCACK)
{

	pMsgRecv->GetFirstValue(SEMI_L);
	pMsgRecv->GetNextValue(SEMI_B, &HCACK);
	return;
}

bool sendS2F41(HDrv* pDrv, Logger* pLog, std::string sRCMD, SECS_B& HCACK)
{
	//Create SECS message
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L,NULL,2);
	diSend.SetNextValue(SEMI_A, sRCMD.c_str() , sRCMD.size());
	diSend.SetNextValue(SEMI_L, NULL, 0);
	SMsg msgSend(2, 41, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F41");
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s ",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;		
	}	
	
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s ",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F42");

	processS2F42(&diRecv, HCACK);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF);
		return false;
	}	

	return true;
}
void processS2F42(CDataItem* pMsgRecv,SECS_B& HCACK)
{

	pMsgRecv->GetFirstValue(SEMI_L);
	pMsgRecv->GetNextValue(SEMI_B, &HCACK);
}