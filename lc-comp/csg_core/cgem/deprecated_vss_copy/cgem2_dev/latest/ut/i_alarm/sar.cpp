//-----------------------------------------------------------------------------
//
//  Workfile:       sar.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SAR - Send alarm report.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "sar.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "SAR";
const char SCRIPT_DESC_FULL[] = "Send alarm report";

using namespace cgem;
using namespace amcl::mt;


bool sar(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		 Logger* pLog, SECS_BOOL bALCDSet, SECS_U4 ALID,  
		 unsigned long ulWaitS5F1,
		 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);		
		
		SECS_U4 localALID = 0;
		SECS_BOOL localbALCDSet = true;
		unsigned long localulWaitS5F1 = pTestCfg->getWaitSF();
		SECS_B ALCD = -1;		
		
		if(ALID != -1)
		{
			localALID = ALID;
		}
		
		localbALCDSet = bALCDSet;		
		
		if(ulWaitS5F1 != -1)
		{
			localulWaitS5F1 = ulWaitS5F1;
		}				
		
		if(bALCDSet)
		{
			ALCD = 1;
		}
		else
		{
			ALCD = 0;
		}		
		
		SECS_U4 rcvALID  = 0;
		SECS_B rcvALEDCode = -1;
		if(waitForS5F1(pDrv, pLog, localulWaitS5F1, rcvALID, rcvALEDCode, 
			custProc, lockParam))
		{			
			if((ALCD &&  (rcvALEDCode&0x80)) ||(!ALCD &&  !(rcvALEDCode&0x80)))
			{
				if(localALID == 0)
				{
					pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
						"Scenario script %s passed", SCRIPT_DESC_BRIEF);
					return true;
				}
				else
				{
					if(localALID == rcvALID)
					{
						pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
							"Scenario script %s passed", SCRIPT_DESC_BRIEF);
						return true;
					}
					else
					{
						pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
							"Scenario script %s failed, %s", 
							SCRIPT_DESC_BRIEF, "Expected ALID not received");
					}
				}
			}			
			else
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed, %s", 
					SCRIPT_DESC_BRIEF, "Expected ALCD not received");
			}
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

bool waitForS5F1(HDrv* pDrv, Logger* pLog, 
				  unsigned long ulWaitS5F1, 
				  SECS_U4& rcvALID, SECS_B& rcvALEDCode,
				  MultiCustomProc& custProc,  MultiLockParam& lockParam)
{
	
	CDataItem diSendData;
	// Waiting for S5F1 from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S%uF%u",
		5, 1);		
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 5;
	pSF.second = 1;
	lstSF.push_back(pSF);
	
	SMsg msgRecv;
	prepareWait(lstSF, ulWaitS5F1, custProc, lockParam);
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S5F1 message received", SCRIPT_DESC_BRIEF);			
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);
		return false;
	}
	char ALTX[MAX_ALTX + 1] = {0};
	if((msgRecv.m_S == 5 ) && (msgRecv.m_F == 1))
	{
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		processS5F1(&diRecv, rcvALEDCode, rcvALID, ALTX);
		if(msgRecv.m_W == 1)
		{
			CDataItem diSendData;
			SECS_B ACKC5 = 0;
			diSendData.SetFirstValue(SEMI_B, &ACKC5, 1);
			SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
				diSendData.GetBuffer(), diSendData.GetActualLength());

			//send the reply message header
			unsigned int uiSecTicket = 0;
			eSMsgErr ret =pDrv->sendSECSMsg(msgSend, uiSecTicket);
			if (ret != SMSG_OK) 
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
					SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
				cancelWait(custProc, lockParam)	;
				releaseProcessFinishedSemaphore(lockParam);
				return false;
			}
		}

		//Drop ticket
		eSMsgErr ret = pDrv->dropPrimaryRecv(msgRecv.m_T);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			cancelWait(custProc, lockParam)	;
			releaseProcessFinishedSemaphore(lockParam);			
			return false;
		}
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received primary message S5F1");
		cancelWait(custProc, lockParam)	;
		releaseProcessFinishedSemaphore(lockParam);
		return true;

	}	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S5F1 message received", 
		SCRIPT_DESC_BRIEF);		
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);

	return false;
}

void processS5F1(CDataItem* pMsgRecv, SECS_B& ALCD,
				 SECS_U4& ALID, char szALTX[MAX_ALTX + 1])
{

	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	if(nCount != 3)
	{
		throw CGEMErr("Wrong S5F1 message received");

	}
	pMsgRecv->GetNextValue(SEMI_B, &ALCD);
	pMsgRecv->GetNextValue(SEMI_U4, &ALID);

	SECS_COUNT nAlTextCount = pMsgRecv->GetNextValue(SEMI_A, szALTX);
	szALTX[nAlTextCount] = '\0';

}
