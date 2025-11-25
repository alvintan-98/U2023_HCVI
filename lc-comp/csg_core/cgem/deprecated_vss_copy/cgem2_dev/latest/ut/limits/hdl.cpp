//-----------------------------------------------------------------------------
//
//  Workfile:       hdl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HDL-Host Defines Limits.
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


#include "hdl.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HDL";
const char SCRIPT_DESC_FULL[] = "Host Defines Limits";

using namespace cgem;


bool hdl(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
		 SECS_U4 ulDataID, Limits varLimit, bool bIsVarLimitInitialized)
{
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		CDataItem diSend;
		createS2F45(ulDataID, varLimit, diSend, bIsVarLimitInitialized);
		if(sendS2F45(pDrv,pLog,diSend))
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
void createS2F45(SECS_U4 ulDataID, Limits  varLimit,
				 CDataItem& diSend, bool bIsVarLimitInitialized)
{
	//create S2F45 message meat for variable with ID 1500
	diSend.SetFirstValue(SEMI_L, NULL, 2);
	diSend.SetNextValue(SEMI_U4,&ulDataID,1);
	int iVarCount = 1;
	if(!bIsVarLimitInitialized)
	{
		iVarCount = 0;
	}
	
	diSend.SetNextValue(SEMI_L, NULL, iVarCount);	
	if(bIsVarLimitInitialized)
	{
	
		diSend.SetNextValue(SEMI_L, NULL, 2);	
		diSend.SetNextValue(SEMI_U4, &varLimit.m_VID, 1);
		int iLimitCount = 1;	
		diSend.SetNextValue(SEMI_L, NULL, iLimitCount);
		diSend.SetNextValue(SEMI_L, NULL, 2);	
		diSend.SetNextValue(SEMI_B, &varLimit.m_LimitsID1, 1);
		diSend.SetNextValue(SEMI_L, NULL, 2);	
		diSend.SetNextValue(SEMI_U1, &varLimit.m_UpperDB1, 1);	
		diSend.SetNextValue(SEMI_U1, &varLimit.m_LowerDB1, 1);
	}
}
bool sendS2F45(HDrv* pDrv, Logger* pLog, const CDataItem& diSend)
{
	bool bRet = false;
	
	//Create SECS message

	SMsg msgSend(2, 45, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F45");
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
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	SECS_B VLAACK = -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS2F46(&diRecv, VLAACK);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Received message S%uF%u with VLAACK:%d",
		msgRecv.m_S,msgRecv.m_F, VLAACK);
	
	//Drop ticket		
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	if(VLAACK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, "Non zero VLAACK code received");
		return false;
	}
	return true;
}