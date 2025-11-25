//-----------------------------------------------------------------------------
//
//  Workfile:       satec.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SATEC-Simultaneous Attempts to Establish Communications.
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



#include "satec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "SATEC";
const char SCRIPT_DESC_FULL[] = "Simultaneous Attempts to Establish Communications";



using namespace cgem;
using namespace amcl::mt;



bool satec(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,eIEstabScriptType& scriptType,
		   MultiCustomProc& custProc, MultiLockParam & lockParam)
{
    
    SMsg msgFromEquip;
	

    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		//Waiting for S1F13 from equipment
		
		unsigned long ulWaitS1F13 =pTestCfg->getWaitSF() ;
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Waiting for primary message S1F13");	
		scriptType = SCRIPT_SATEC;
		bool bRecv = false;
		
		unsigned int uiSecTicketFromEquip = 0;

		std::list<pairSF> lstSF;
		pairSF pSF;
		pSF.first = 1;
		pSF.second = 13;
		lstSF.push_back(pSF);
		std::list<SMsg> lstMsgRecv;
		SMsg msgFromEquip;
		
		prepareWait(lstSF, ulWaitS1F13, custProc,lockParam);
		if(!waitCustom(custProc, lockParam, msgFromEquip))
		{	
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);			
			return false;
		}		
		
		CDataItem  diDataToEquip;
		if((msgFromEquip.m_S == 1 ) && (msgFromEquip.m_F == 13 ))
		{			
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Received primary message S1F13 with ticket (%u)", 
				msgFromEquip.m_T);
			processS1F13(msgFromEquip, diDataToEquip,scriptType);
			uiSecTicketFromEquip = msgFromEquip.m_T;
			bRecv = true;
		}

		if (!bRecv)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed: %s ",
                SCRIPT_DESC_BRIEF,"No S1F13 received");
			releaseProcessFinishedSemaphore(lockParam);
			cancelWait(custProc, lockParam);	
			return false;
		}

		
		//Sending message s1F13		
		CDataItem diDataFromHost;
		unsigned int uiSecTicketToHost = 0;
		 
        diDataFromHost.SetFirstValue(SEMI_L, NULL, 0);

		SMsg msgFromHost(1,13,1,uiSecTicketToHost,
						 diDataFromHost.GetBuffer(), 
						 diDataFromHost.GetActualLength());
				
		eSMsgErr ret =pDrv->sendSECSMsg(msgFromHost, uiSecTicketToHost);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed: %s",
                SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);			
			return false;	
		}
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Sending message S1F13 with ticket (%u)", uiSecTicketToHost);
		SMsg  msgToHost;
		
		//get reply
        ret =pDrv->pollSecondary(uiSecTicketToHost, msgToHost);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
                SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);
			return false;	
		}

		//Process reply S1F14
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Received message S1F14 with ticket (%u)",uiSecTicketToHost);
		CDataItem  diDataToHost(msgToHost.m_pBuf, msgToHost.m_BufSize);
		SECS_B COMMACK = -1;
		processS1F14(&diDataToHost,COMMACK);
		
		if (COMMACK)
		{
			 pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				 "Scenario script %s failed, %s: %d", 
                    SCRIPT_DESC_BRIEF, "non-zero COMMACK received", COMMACK);
			
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);			
			return false;	
		}
		
		//Drop ticket
		ret = pDrv->dropPrimarySent(uiSecTicketToHost);
		if (ret != SMSG_OK) 
		{
			 pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
                    SCRIPT_DESC_BRIEF);
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);			
			return false;
    	}
			
		
		//Send S1F14 to equipment.
		unsigned int  uiSecTicket= 0;
		SMsg msgToEquip(1,14,1,uiSecTicketFromEquip, diDataToEquip.GetBuffer(),
						diDataToEquip.GetActualLength());
		
		if(sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgFromEquip, msgToEquip,
			lockParam))
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);		
			cancelWait(custProc, lockParam);	
			releaseProcessFinishedSemaphore(lockParam); 
			return true;
		}
					
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
			SCRIPT_DESC_BRIEF);		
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
    return false;   
}