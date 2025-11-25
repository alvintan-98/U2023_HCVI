//-----------------------------------------------------------------------------
//
//  Workfile:       hlwfnct.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HLWFNCT - Host Long Wait for No Conversation Timeout.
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

#include "hlwfnct.h"
#include "hpur.h"
#include "hpdr.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HLWFNCT";
const char SCRIPT_DESC_FULL[] = "Host Long Wait for No Conversation Timeout";

using namespace cgem;
using namespace amcl::mt;

bool hlwfnct(HDrv* pDrv, const TestCfgItem* pTestCfg, 
             Logger* pLog, unsigned long ulCtnDelay, 
			 const char szPPID[MAX_PPID + 1], 
			 unsigned long ulLength, bool bPPType,
			 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
      	
		unsigned long localCTNDelay = pTestCfg->getEqConvTimeoutValue();
		
		// check for valid PPID
		char localPPID[MAX_PPID + 1];
		if(ppSetup(pDrv,pTestCfg,pLog))
		{
			strcpy(localPPID, pTestCfg->getValidPPID1());
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
				SCRIPT_DESC_BRIEF, "expected PP File Name not found");
			return bRet;
		}
		
		std::string sFileBody;
		char szFileName[MAX_PATH + 1] = {0};
		strcpy(szFileName,pTestCfg->getValidPPFileForDownload());
		readPPBody(szFileName , sFileBody);
		
		unsigned long localLength = sFileBody.length();

		bool localPPType = false; //unformatted

		
		localPPType = bPPType;
		if(ulLength != -1)
		{
			localLength = ulLength;
		}
		if(strlen(szPPID) != 0)
		{
			strcpy(localPPID, szPPID);
		}

		if(ulCtnDelay != -1)
		{
			localCTNDelay = ulCtnDelay;
		}
		if(sendS7F1(pDrv, pLog, localPPID, localLength))
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "PP Inquire/Grant completed");
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Waiting %d sec for unwanted Conversation Timeout",
				localCTNDelay);
			
			std::string sFileBody;
			if(waitForS9F13(pDrv, pLog,  localCTNDelay, custProc, lockParam))
			{
				char szFileName[MAX_PATH + 1];	
				strcpy(szFileName, pTestCfg->getValidPPFileForDownload());				
				readPPBody(szFileName, sFileBody);
				if(sFileBody.length() == 0)
				{
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
						"Scenario script %s failed, %s",
						"following file not found", SCRIPT_DESC_BRIEF, szFileName);
				}
				else
				{
					if( sendS7F3(pDrv, pLog, localPPID, sFileBody ))
					{
						bRet = true;
					}
				}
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

bool sendS7F1(HDrv* pDrv, Logger* pLog, const char szPPID[MAX_PPID + 1],
			  unsigned long ulLength)
{
	//Create SECS message
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L,NULL,2);
	diSend.SetNextValue(SEMI_A, szPPID, strlen(szPPID));
	diSend.SetNextValue(SEMI_U4, &ulLength, 1);
	SMsg msgSend(7, 1, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S7F1");
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if ( ret != SMSG_OK)
	{

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S7F2");
	SECS_B PPGNT = -1;
	processS7F2( &diRecv, PPGNT);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF);
		return false;

	}	
	
	if(PPGNT != 0)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s: %d", 
			SCRIPT_DESC_BRIEF, "non-zero PPGNT received", PPGNT);
		return false;
	}
	
	return true;
}
bool waitForS9F13(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS9F13,
				 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	bool bRecv = false;
	CDataItem diSendData;
	bool bRet = true;

	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for no primary message S9F13");		
	
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 9;
	pSF.second = 13;
	lstSF.push_back(pSF);
	std::list<SMsg> lstMsgRecv;
	SMsg msgRecv;
	
	prepareWait(lstSF, ulWaitS9F13, custProc,lockParam);
	if(waitCustom(custProc, lockParam, msgRecv))
	{
		if((msgRecv.m_S == 9) && (msgRecv.m_F == 13))
		{
			SECS_B SHEAD = -1;
			CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);		
			bRecv = true;
			bRet = false;
		}
	}
	if (bRecv)
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received unwanted S9F13");
	}
	else
	{		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S9F13 received", SCRIPT_DESC_BRIEF);			
	}
	
	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);	
	return bRet;
}

bool sendS7F3(HDrv* pDrv,Logger* pLog, const char szPPID[MAX_PPID + 1],
			  std::string sPPBody)
{
	//Create SECS message
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L,NULL,2);
	diSend.SetNextValue(SEMI_A,szPPID,strlen(szPPID));
	diSend.SetNextValue(SEMI_A,sPPBody.c_str(),sPPBody.length());
	SMsg msgSend(7, 3, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S7F3");
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	//Decode received message
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if ( ret != SMSG_OK)
	{

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S7F4");
	SECS_B ACKC7 = -1;
	processS7F4(&diRecv, ACKC7);

	//Drop ticket	
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF);
		return false;
	}			
	
	return true;
}

