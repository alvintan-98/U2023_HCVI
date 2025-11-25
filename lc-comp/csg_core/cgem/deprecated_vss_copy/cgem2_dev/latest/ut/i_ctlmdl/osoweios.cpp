//-----------------------------------------------------------------------------
//
//  Workfile:       osoweios.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    OSOWEIOS-Operator Sets On-Line When Equipment In Off-Line State.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "osoweios.h"
#include "EquipDB.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "OSOWEIOS";
const char SCRIPT_DESC_FULL[] = "Operator Sets On-Line When Equipment In Off-Line State";

using namespace cgem;
using namespace amcl::mt;

bool osoweios(HDrv* pDrv, const TestCfgItem* pTestCfg, 
              Logger* pLog,unsigned long ulWaitS1F1, unsigned long ulWaitS6F11,
		      std::vector<SECS_U4>& vUnwantedCEID,
		      MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;
    try
    {
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		unsigned long ulLocalWaitS1F1 = pTestCfg->getWaitSF();
		unsigned long ulLocalWaitS6F11 = 30;
		std::vector<SECS_U4> vLocalUnwantedCEID;		
		
		if(ulWaitS1F1 != -1)
		{
			ulLocalWaitS1F1= ulWaitS1F1;
		}
		if(ulWaitS6F11 != -1)
		{
			ulLocalWaitS6F11 = ulWaitS6F11;
		}
		if(!vUnwantedCEID.empty())
		{
			int iSize = vUnwantedCEID.size();
			for(int i = 0; i < iSize; i++)
			{
				vLocalUnwantedCEID.push_back(vUnwantedCEID[i]);
			}
		}
		if(waitForS1F1AndAbort(pDrv, pLog, ulLocalWaitS1F1, custProc, lockParam))
		{			
			if (waitForS6F11(pDrv, pTestCfg, pLog, ulLocalWaitS6F11,
				vLocalUnwantedCEID, custProc, lockParam))			
			{
				bRet = true;

			}
		}
		if(bRet)
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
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
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return bRet;   
}

bool waitForS6F11(HDrv* pDrv, const TestCfgItem* pTestCfg, 
				  Logger* pLog,
				  unsigned long ulWaitS6F11,
				  const std::vector<SECS_U4>& vUnwantedCEID,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	
	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());	
	
	SECS_U4 ulRcvEventID = 0;
	const char* szRcvEventName = "";
	bool bRcvUnwantedCEID = false;
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for unwanted CEIDs");	
	
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);
	
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	SMsg msgRecv;
	for( ; ; )
	{	
		if(waitCustom(custProc, lockParam, msgRecv))
		{
			if((msgRecv.m_S == 6 ) && (msgRecv.m_F == 11))
			{
				CDataItem diSendData;
				CDataItem diRecvData(msgRecv.m_pBuf,msgRecv.m_BufSize);
				processS6F11(&diRecvData,diSendData,ulRcvEventID);

				szRcvEventName = equipDB.getCEName(ulRcvEventID) ;
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF,
					"Received collection event %s(%d)",
					szRcvEventName, ulRcvEventID);

				SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
					diSendData.GetBuffer(), diSendData.GetActualLength());

				if(!sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend,
					lockParam))
				{
					cancelWait(custProc, lockParam);				
					releaseProcessFinishedSemaphore(lockParam);
					return false;
				}
				bRcvUnwantedCEID = true;
				releaseProcessFinishedSemaphore(lockParam);												
			}			
		}
		else
		{
			break;
		}
	}
	if(bRcvUnwantedCEID)
	{		
		int iSize = vUnwantedCEID.size();
		for(int i = 0 ; i < iSize; i++)
		{
			if(ulRcvEventID == vUnwantedCEID[i])
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed."
					"Received unwanted collection event %s(%d)",
					SCRIPT_DESC_BRIEF, szRcvEventName , ulRcvEventID);
				break;
			}
		}
		
		cancelWait(custProc, lockParam);	
		releaseProcessFinishedSemaphore(lockParam);
		return false;
	}	
	
	cancelWait(custProc, lockParam);	
	releaseProcessFinishedSemaphore(lockParam);
	return true ;
}

bool waitForS1F1AndAbort(HDrv* pDrv, Logger* pLog, 
						 unsigned long ulWaitS1F1,
						 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	// Waiting for S1F1 from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S%uF%u",
		1, 1);
	
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 1;
	pSF.second = 1;
	lstSF.push_back(pSF);
	SMsg msgRecv;

	prepareWait(lstSF, ulWaitS1F1, custProc, lockParam);
	if(waitCustom(custProc, lockParam, msgRecv))
	{
		if((msgRecv.m_S == 1 ) && (msgRecv.m_F == 1))
		{
			//Received S1F1
			CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
			CDataItem diSendData;
			SMsg msgSend(msgRecv.m_S, 0, 0, msgRecv.m_T,
				diSendData.GetBuffer(), diSendData.GetActualLength());
			if(!sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, 
				lockParam))
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);				
				return false;
			}

			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received primary message S1F1");
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);
			return true;
		}
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S1F1 message received");			
	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);			
	
	return false;

}
