//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtttt.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    MFDTTT - Message Fault Due to Transaction Timer Timeout.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "mfdtttt.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "MFDTTTT";
const char SCRIPT_DESC_FULL[] = "Message Fault Due to Transaction Timer Timeout";


using namespace cgem;
using namespace amcl::mt;

bool mfdtttt(HDrv* pDrv, const TestCfgItem* pTestCfg, 
             Logger* pLog, unsigned long ulWaitS9F9, 
			 unsigned long ulWaitAnyPrimary,
			 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		unsigned long localWaitS9F9 = pTestCfg->getT3Value()+ 
			pTestCfg->getT6Value();
		unsigned long localWaitAnyPrimary = pTestCfg->getWaitSF();

		if(waitForAnyPrimary(pDrv, pLog, localWaitAnyPrimary, custProc, lockParam))
		{
			if(waitForS9F9(pDrv, pLog, localWaitS9F9, custProc, lockParam))
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);
				return true;
			}
		}	

		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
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
			"Scenario script %s unknown error", SCRIPT_DESC_BRIEF);
	}
    return false;   
}
bool waitForAnyPrimary(HDrv* pDrv, Logger* pLog,
				  unsigned long ulWaitForAnyPrimary,
				   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for any primary message");
	
	SMsg msgRecv;
	prepareWaitAny(ulWaitForAnyPrimary, custProc, lockParam);
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}
	
	if((msgRecv.m_S != 0) && (msgRecv.m_W == 1))
	{
		eSMsgErr ret = pDrv->dropPrimaryRecv(msgRecv.m_T);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed: %s (%u)",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret), msgRecv.m_T);
			cancelWait(custProc, lockParam)	;
			releaseProcessFinishedSemaphore(lockParam);	
			return false;
		}
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received primary message S%dF%d", 
			msgRecv.m_S, msgRecv.m_F);
		cancelWait(custProc, lockParam)	;
		releaseProcessFinishedSemaphore(lockParam);	
		return true;
	}
	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No primary message received", 
		SCRIPT_DESC_BRIEF);			
	
	return false;
}

bool waitForS9F9(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS9F9,
				 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	CDataItem diSendData;

	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for transaction timeout (S9F9)");		
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 9;
	pSF.second = 9;
	lstSF.push_back(pSF);
	SMsg msgRecv;

	prepareWait(lstSF, ulWaitS9F9, custProc, lockParam);		
	if(!waitCustom(custProc, lockParam, msgRecv))
	{	
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}
	
	if((msgRecv.m_S == 9) && (msgRecv.m_F == 9))
	{
		SECS_B SHEAD[10] = {0};
		CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);
		processS9F9(&diRecv, SHEAD);
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received primary message S9F9");
		
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return true;
	}	
	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S9F9 received", SCRIPT_DESC_BRIEF);			
	
	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);	
	
	return false;

}

void processS9F9(CDataItem* pMsgRecv, SECS_B* SHEAD)
{

	SECS_COUNT nCount = pMsgRecv->GetFirstValueEx(SEMI_B, SHEAD, 10);    
	if (!nCount)
		throw CGEMErr("Wrong S2F16 message received");
}