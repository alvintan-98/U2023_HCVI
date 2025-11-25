//-----------------------------------------------------------------------------
//
//  Workfile:       eatecf.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EATECF-Equipment Attempts to Establish Communications\
//					Failed.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "eatecf.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EATECF";
const char SCRIPT_DESC_FULL[] = "Equipment Attempts to Establish Communications\
								 Failed";



using namespace cgem;
using namespace amcl::mt;

bool eatecf(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, eIEstabScriptType& scriptType, MultiCustomProc& custProc, 
		   MultiLockParam& lockParam)
{
    bool bRet = false;
    
    try
    {
	
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		// This parameters should be read from pTestCfg.
		unsigned long ulWaitS1F13 = pTestCfg->getWaitSF();
		unsigned long ulEstabCommDelay = pTestCfg->getEstabCommDelay();
		unsigned long ulT3Timer = pTestCfg->getT3Value();
		unsigned long ulPollCount =  3; 		
			
		scriptType = SCRIPT_EATECF;
		for (unsigned long  i = 0 ; i < ulPollCount ; i++)
		{
			bRet = false;
			if (waitForS1F13Failed(pDrv, pLog, ulWaitS1F13, custProc, lockParam))
			{
				if (waitForUnwantedS1F13(pDrv, pLog, ulEstabCommDelay, 
					SCRIPT_DESC_BRIEF, custProc, lockParam))			
				{
					bRet = true;					
				}
				else
				{
					break;
				}
			}
			else
			{
				break;
			}		
		}
		
		if (bRet)
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
		}
		else
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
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

bool waitForS1F13Failed(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS1F13,
						MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	
	// Waiting for S1F13 from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S%uF%u",
			  1, 13);		

	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 1;
	pSF.second = 13;
	lstSF.push_back(pSF);
	std::list<SMsg> lstMsgRecv;
	SMsg msgRecv;
	
	prepareWait(lstSF, ulWaitS1F13, custProc,lockParam);
	if(!waitCustom(custProc, lockParam, msgRecv))
	{	
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}
	
	if((msgRecv.m_S == 1) && (msgRecv.m_F == 13))
	{	
		pDrv->dropPrimaryRecv(msgRecv.m_T);
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received primary message S1F13");

		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return true;
	}

	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S1F13 message received", SCRIPT_DESC_BRIEF);
	
	
	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);
	
	return false;
}
