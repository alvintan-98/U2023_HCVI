//-----------------------------------------------------------------------------
//
//  Workfile:       estabcheck.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    AVTARCH - Additional variable type and range checking.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           30/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "estabcheck.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "AVTARCH";
const char SCRIPT_DESC_FULL[] = "Additional variable type and range checking";								

using namespace cgem;
bool checkTypeandRange(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, const CfgItemEC* pEC)
{
    bool bRet = false;
    try
    {
        //Create SECS message
		CDataItem diSend;
		createS2F29(diSend, pEC->getID());	
		if(sendS2F29(pDrv, pTestCfg, pLog, diSend, pEC))
		{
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
void createS2F29(CDataItem& diSend, SECS_U4 ECID)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, 1);
	diSend.SetNextValue(SEMI_U4, &ECID, 1);
}

bool sendS2F29(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, 
			   const CfgItemEC* pEC)
{
	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F29");
	SMsg msgSend(2, 29, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());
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
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F30");
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	EC ecEstabCommDelay;
	processS2F30(&diRecv, ecEstabCommDelay);		
		 
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	
	if(!checkRanges(pEC, ecEstabCommDelay))
	{
		return false;
	}
	
	return true;
}

void processS2F30(CDataItem* pMsgRecv, EC& ecEstabCommDelay)
{

	eSEMISecsType  type = pMsgRecv->GetDataType();
	if ( type != SEMI_L)
	{
		throw CGEMErr ("Variable with incorrect type is received");
	}
	else
	{
		pMsgRecv->GetFirstValue(SEMI_L, NULL);
		SECS_COUNT nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		type = pMsgRecv->GetNextDataType();
		if(nCount != 6)
		{
			throw CGEMErr ("Received message with incorrect number of\
						arguments in the list");
		}
		pMsgRecv->GetNextValue(SEMI_U4, &ecEstabCommDelay.m_ECID);

		nCount = pMsgRecv->GetNextValue(SEMI_A, &ecEstabCommDelay.m_szName);
		ecEstabCommDelay.m_szName[nCount] = '\0';	
		CDataItem di;
		pMsgRecv->GetNextDataItem(di);
		ecEstabCommDelay.m_diMin = di;
		pMsgRecv->GetNextDataItem(di);
		ecEstabCommDelay.m_diMax = di;
		pMsgRecv->GetNextDataItem(di);
		ecEstabCommDelay.m_diDefault = di;
	}
 }


bool checkRanges(const CfgItemEC* pEC, EC& ecEstabCommDelay)
{
	if(pEC->getMinValue() != ecEstabCommDelay.m_diMin)
	{
		return false;
	}
	if(pEC->getMaxValue() != ecEstabCommDelay.m_diMax)
	{
		return false;
	}
	if(pEC->getDefaultValue() != ecEstabCommDelay.m_diDefault)
	{
		return false;
	}
	return true;
}


