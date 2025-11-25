//-----------------------------------------------------------------------------
//
//  Workfile:       eoote.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EOOTE-Event Occurs on the Equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "eoote.h"
#include "utils.h"
#include "EquipDB.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EOOTE";
const char SCRIPT_DESC_FULL[] = "Event Occurs on the Equipment";

using namespace cgem;
using namespace amcl::mt;


bool eoote(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, const char* szExpectedEventID, 
		   SECS_U4 ulExpectedEventID,
		   bool bExpectPass, unsigned long ulWaitS6F11,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)

{
	bool bRet = false;
    cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
    
	try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);     
        
		ASMsg  msgRcv;
		
		if(bExpectPass)
        {
            pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting %d sec for a CE %s(%d)",
				      ulWaitS6F11, szExpectedEventID, ulExpectedEventID); 
		}
		else
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting %d sec for no CE %s(%d)",
				      ulWaitS6F11, szExpectedEventID, ulExpectedEventID);
		}    
		
		bool bRecvNoMsg = true;		
		for( ; ; )
		{		
			SMsg msgRecv ;
			if(waitCustom(custProc, lockParam, msgRecv))
			{		
				if((msgRecv.m_S == 6) && (msgRecv.m_F == 11))			
				{
					SECS_U4 ulRcvEventId = 0;
					CDataItem diSendData;
					CDataItem diRecvData(msgRecv.m_pBuf,msgRecv.m_BufSize);
					processS6F11(&diRecvData,diSendData, ulRcvEventId);

					char szBuf[255] = {0};
					sprintf(szBuf, "Processed S%uF%u T%u", msgRecv.m_S,
						msgRecv.m_F, msgRecv.m_T);
					pLog->add(DiagL08, SCRIPT_DESC_BRIEF, szBuf) ;

					if(bExpectPass)
					{
						pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Expecting CE %s (%d)",
							szExpectedEventID, ulExpectedEventID);
					}					
					
				
					pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received CE %s (%d)",
								equipDB.getCEName(ulRcvEventId), ulRcvEventId);
				
					SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
					diSendData.GetBuffer(), diSendData.GetActualLength());
					
					if(!sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, 
						msgSend, lockParam))
					{
						pLog->add(PrgError, SCRIPT_DESC_BRIEF, "sendReply failed");
						cancelWait(custProc, lockParam);
						releaseProcessFinishedSemaphore(lockParam);						
						return bRet;
					}

					if(ulRcvEventId == ulExpectedEventID)
					{
						if(bExpectPass)
						{
							cancelWait(custProc, lockParam);
							releaseProcessFinishedSemaphore(lockParam);		
							pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
								"Scenario script %s passed", SCRIPT_DESC_BRIEF);											
							return true;							
						}
						else
						{
							cancelWait(custProc, lockParam);
							releaseProcessFinishedSemaphore(lockParam);		
							pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
								"Scenario script %s failed, unwanted CE received", 
								SCRIPT_DESC_BRIEF);
							return false;
						}	
						
					}
					releaseProcessFinishedSemaphore(lockParam);												
				}
			}
			else // timeout
			{
				break;
			}
		}
				
		if(!bExpectPass)
		{
			
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No CE %s(%d) received",
					szExpectedEventID, ulExpectedEventID);
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
			bRet  = true;
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed,"
								"expected CE not received, wait timeout", 
								SCRIPT_DESC_BRIEF);
		}

		cancelWait(custProc, lockParam);		
		releaseProcessFinishedSemaphore(lockParam);	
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

bool waitForEvent(HDrv* pDrv, const TestCfgItem* pTestCfg, 
				  Logger* pLog, const char* pszEventName, 
				  unsigned long ulWaitS6F11, bool bExpectPass, 
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	cgem::EquipDB equipCfg(pTestCfg->getEquipConfigPath());

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;

	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);	

	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	bool beoote = eoote(pDrv, pTestCfg, pLog, pszEventName,
		equipCfg.getCEID(pszEventName), bExpectPass, ulWaitS6F11, 
		custProc, lockParam);

	if(!beoote)
	{     
		return false;
	}

	return true;
}
