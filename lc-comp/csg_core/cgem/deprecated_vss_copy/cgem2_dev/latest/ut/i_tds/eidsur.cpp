//-----------------------------------------------------------------------------
//
//  Workfile:       eidsur.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EIDSUR - Equipment Initiated Data Set Upload Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "eidsur.h"
#include "dsur.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EIDSUR";
const char SCRIPT_DESC_FULL[] = "Equipment Initiated Data Set Upload Request";

using namespace cgem;
using namespace amcl::mt;

bool eidsur(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, unsigned long ulWaitS13F3, 
		   char* tchUploadFilePath,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
     try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
		std::list<SMsg> lstMsgRecv;
		std::list<pairSF> lstSF;
		pairSF pSF;
		pSF.first = 13;
		pSF.second = 1;
		lstSF.push_back(pSF);
		prepareWait(lstSF, ulWaitS13F3, custProc, lockParam);
		
		char pszDSName[MAX_DSNAME_STR + 1];
		if(waitForS13F1(pDrv, pTestCfg, pLog, pszDSName, custProc, lockParam))
		{	
			if(dsur(pDrv, pTestCfg, pLog, pszDSName, tchUploadFilePath,
				custProc, lockParam))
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
bool waitForS13F1(HDrv* pDrv, const TestCfgItem* pTestCfg,
				  Logger* pLog, char* pszDSName, 			 				  
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S13F1");		

	SMsg msgRecv;
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S13F3 received", SCRIPT_DESC_BRIEF);	
		cancelWait(custProc, lockParam);
		return false;
	}
	if((msgRecv.m_S == 13) && (msgRecv.m_F == 1))
	{
		SECS_B SHEAD = -1;
		unsigned int uiTicket = msgRecv.m_T;
		CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);

		CDataItem diSendData;
		SECS_B ACKC13 = 0;

		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Received primary message S13F1");

		onS13F1(pTestCfg, &diRecv, diSendData, pszDSName);

		SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
			diSendData.GetBuffer(), diSendData.GetActualLength());

		if(sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, lockParam))
		{
			cancelWait(custProc, lockParam)	;
			releaseProcessFinishedSemaphore(lockParam);	
			return true;
		}		
	}		

	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);	

	return false;
}
void onS13F1(const TestCfgItem* pTestCfg, 
			 const CDataItem* pMsgRecv, 
			 CDataItem& diSendData,
			 char* pszDSName)
{

	processS13F1(pMsgRecv, pszDSName);

	SECS_B ACKC13 = 0;	
	createS13F2(pszDSName, ACKC13, diSendData);

	return;
}
