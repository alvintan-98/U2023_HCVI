//-----------------------------------------------------------------------------
//
//  Workfile:       hidsdr .cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HIDSDR - Host Initiated Data Set Download Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hidsdr.h"
#include "dsdr.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HIDSDR";
const char SCRIPT_DESC_FULL[] = "Host Initiated Data Set Download Request";

using namespace cgem;
using namespace amcl::mt;

bool hidsdr(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, const char* pszDSName, unsigned long ulWaitS13F3,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
   try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
		//prepare wait for custom processing  S13F3
		std::list<SMsg> lstMsgRecv;
		std::list<pairSF> lstSF;
		pairSF pSF;
		pSF.first = 13;
		pSF.second = 3;
		lstSF.push_back(pSF);
		prepareWait(lstSF, ulWaitS13F3, custProc, lockParam);	

		CDataItem diSend;
		createS13F1(pszDSName, diSend);
		if(sendS13F1(pDrv, pTestCfg, pLog, diSend))
		{		
			if(dsdr(pDrv, pTestCfg, pLog, custProc, lockParam))
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);
				return true;
			}		
		}
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
			SCRIPT_DESC_BRIEF);	
	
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

    return false;   
}

void createS13F1(const char* pszDSName, CDataItem& diSendData)
{
	diSendData.SetFirstValue(SEMI_L, NULL, 1);
	diSendData.SetNextValue(SEMI_A, pszDSName, strlen(pszDSName));
	
}

bool sendS13F1(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend)
{
	bool bRet = false;

	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F1");
	SMsg msgSend(13, 1, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());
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
	SECS_B ACKC13 = -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS13F2(&diRecv, ACKC13);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u with"
		" ACKC13:%d", msgRecv.m_S, msgRecv.m_F, ACKC13);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	if(ACKC13 == 0)
	{
		return true;
	}
	else if(ACKC13 == 1)
	{	
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Try later");
		
	}
	else if(ACKC13 == 2)
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Unknown data set name");
	}
	
	pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
		  " %s: %d", SCRIPT_DESC_BRIEF, "non-zero ACKC13 received", ACKC13);
	
	
	return false;
}

void processS13F2(const CDataItem* pMsgRecv, SECS_B& ACKC13)
{
	pMsgRecv->GetFirstValue(SEMI_B, &ACKC13);
}
