//-----------------------------------------------------------------------------
//
//  Workfile:       osith.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        18/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    OSITH - Operator Sends Information to Host.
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


#include "osith.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "OSITH";
const char SCRIPT_DESC_FULL[] = "Operator Sends Information to Host";

using namespace cgem;
using namespace amcl::mt;

bool osith(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, unsigned long ulWaitS10F1, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    try
	{
		unsigned long localWaitS10F1 = pTestCfg->getWaitSF();
		if(ulWaitS10F1 != -1)
		{
			localWaitS10F1 = ulWaitS10F1;
		}
		if(waitForS10F1(pDrv, pLog, localWaitS10F1, custProc, lockParam))
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
			return true;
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
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return false;   
}
bool waitForS10F1(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS10F1,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	
	bool bRecv = false;
	CDataItem diSendData;


	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting %d sec for S10F1 operator message", 
				ulWaitS10F1);		

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 10;
	pSF.second = 1;
	lstSF.push_back(pSF);
	SMsg msgRecv;
	prepareWait(lstSF, ulWaitS10F1, custProc, lockParam);	
	if(!waitCustom(custProc, lockParam, msgRecv))
	{	
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}
	
	CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);
	if((msgRecv.m_S == 10) && (msgRecv.m_F == 1))
	{

		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S10F1");
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		processS10F1(&diRecv);
		eSMsgErr ret = pDrv->dropPrimaryRecv(msgRecv.m_T);
		if (ret != SMSG_OK) 
		{
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);			
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed. %d",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
		if(msgRecv.m_W == 1)
		{
			SECS_B ACKC10 = 0;
			if(!sendS10F2(pDrv, pLog, msgRecv.m_T, ACKC10))
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);
				return false;
			}
		}
		bRecv = true;
	}


	if(!bRecv)
	{		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S10F1 received", SCRIPT_DESC_BRIEF);			
	}
	
	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);	
	return bRecv;
}

void processS10F1(CDataItem* pMsgRecv)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	if(nCount != 2)
	{
		throw("Wrong S10F1 message received");
	}
	SECS_B TEXTID;
	pMsgRecv->GetNextValue(SEMI_B, &TEXTID);
	nCount = pMsgRecv->GetNextDataCount();
	if (nCount > 40)
	{

		throw("Wrong S10F1 message received.");
	}
	char* szText = new char[nCount];
	pMsgRecv->GetNextValue(SEMI_A, szText);
	szText[nCount] = '\0';


}
bool sendS10F2(HDrv* pDrv,Logger* pLog, unsigned int uiTicket, SECS_B& ACKC10)
{
	bool bRet = false;
	
	//Create SECS message
	CDataItem diSend;

	diSend.SetNextValue(SEMI_B, &ACKC10, 1);
	SMsg msgSend(10, 2, 0, uiTicket, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S10F2");
	unsigned int uiSecTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiSecTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
	}
	return true;

}