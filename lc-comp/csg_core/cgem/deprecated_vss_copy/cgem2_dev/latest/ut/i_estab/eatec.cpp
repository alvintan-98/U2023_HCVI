//-----------------------------------------------------------------------------
//
//  Workfile:       eatec.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EATEC - Equipment Attempts to Establish Communications.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "eatec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EATEC";
const char SCRIPT_DESC_FULL[] = "Equipment Attempts to Establish Communications";



using namespace cgem;
using namespace amcl::mt;

bool eatec(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, eIEstabScriptType& scriptType,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		// Waiting for S1F13 from equipment	
		unsigned long ulWaitS1F13 = pTestCfg->getWaitSF() ; 
		unsigned long ulEstabCommDelay = pTestCfg->getEstabCommDelay();
		unsigned long  ulT3Timer = pTestCfg->getT3Value() ;
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S%uF%u",
			1,13);	
		scriptType = SCRIPT_EATEC;		
	
		if(waitForS1F13(pDrv, pLog, ulWaitS1F13, scriptType, SCRIPT_DESC_BRIEF, 
			custProc, lockParam))
        {
			// Waiting for unwanted S1F13 from equipment	
			if(waitForUnwantedS1F13(pDrv, pLog, ulEstabCommDelay+ulT3Timer, 
				SCRIPT_DESC_BRIEF, custProc, lockParam))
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
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return false;   
}

bool waitForS1F13(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS1F13, 
				  eIEstabScriptType scriptType, const char* pszDesc,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	// Waiting for S1F13 from equipment
	pLog->add(DiagL08, pszDesc, "Waiting for primary message S%uF%u",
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

	if((msgRecv.m_S == 1 ) && (msgRecv.m_F == 13 ))
	{
		CDataItem diSendData;
		processS1F13(msgRecv, diSendData, scriptType);
		
		SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
			diSendData.GetBuffer(), diSendData.GetActualLength());

		if(sendReply(pDrv, pLog, pszDesc, msgRecv, msgSend, lockParam))
		{
			pLog->add(DiagL08, pszDesc, 
				"Received primary message S%dF%d",1,13);
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);	
			return true;
		}
	}

	pLog->add(DiagL08, pszDesc, "No S1F13 message received");			

	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);	

	return false;

}
