///-----------------------------------------------------------------------------
//
//  Workfile:       epur.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EPUR - Equipment Program Upload Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "epur.h"
#include "hpur.h"

#include <fstream>
#include <sstream>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EPUR";
const char SCRIPT_DESC_FULL[] = "Equipment Program Upload Request";

using namespace cgem;
using namespace amcl::mt;

bool epur(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		  Logger* pLog,EPURParam param,
		  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	try
	{
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started",
			SCRIPT_DESC_BRIEF);
		EPURParam localParam = {0} ;
		strcpy(localParam.m_szPPFileName, "");
		localParam.m_bProgramType = false;
		localParam.m_ulWaitULRequest =pTestCfg->getWaitSF();
		localParam.m_bGrantFlag = true;
		copyEPURParameterIfExists(param,localParam);

		if(strlen(param.m_szPPFileName) == 0)
		{
			if(ppSetup(pDrv,pTestCfg,pLog))
			{
				strcpy(localParam.m_szPPFileName, 
					pTestCfg->getValidPPFileForDownload());
			}
			else
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed, %s", 
					SCRIPT_DESC_BRIEF, "expected PP File Name not found");
				return false;
			}
		}
	
		char szPPID[MAX_PPID + 1];
		std::vector<SECS_B> vPPBody;	
		unsigned int uiTicket;
		if(waitForS7F3(pDrv, pLog, localParam.m_ulWaitULRequest, szPPID, vPPBody, 
			uiTicket, custProc, lockParam))
		{
		
			SECS_B ACKC7 = 0;
			if(sendS7F4(pDrv, pLog, uiTicket, ACKC7))
			{
				File file(localParam.m_szPPFileName, "wb");
				file.write(&vPPBody[0], sizeof(SECS_B),vPPBody.size());
				
				pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "PP stored in file %s",			
					localParam.m_szPPFileName);	
				pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);			
				return true;
			}				
		}

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
			"Scenario script %s failed EOOTE results incorrect");		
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


void copyEPURParameterIfExists(EPURParam paramSource, EPURParam& paramDest)
{

	if(strlen(paramSource.m_szPPFileName) !=  0)
	{
		strcpy(paramDest.m_szPPFileName, paramSource.m_szPPFileName);
	}
	if(paramSource.m_ulWaitULRequest != -1)
	{
		paramDest.m_ulWaitULRequest = paramSource.m_ulWaitULRequest;
	}
	paramDest.m_bGrantFlag = paramSource.m_bGrantFlag;
	paramDest.m_bProgramType = paramSource.m_bProgramType;

}
bool waitForS7F3(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS7F3,
				 char szPPID[MAX_PPID + 1],
				 std::vector<SECS_B>& vPPBody,
				 unsigned int& uiTicket,
				 MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S7F3");		

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 7;
	pSF.second = 3;
	lstSF.push_back(pSF);
	SMsg msgRecv;
	prepareWait(lstSF, ulWaitS7F3, custProc, lockParam);		
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}
	
	uiTicket = msgRecv.m_T;
	CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);
	if((msgRecv.m_S == 7) && (msgRecv.m_F == 3))
	{
		
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		processS7F3(&diRecv,szPPID, vPPBody);
		eSMsgErr ret = pDrv->dropPrimaryRecv(msgRecv.m_T);
		if (ret != SMSG_OK) 
		{
			cancelWait(custProc, lockParam)	;
			releaseProcessFinishedSemaphore(lockParam);			
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed. %d",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));			
			
			return false;

		}
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S7F3");
		cancelWait(custProc, lockParam)	;
		releaseProcessFinishedSemaphore(lockParam);	

		return true;
	}
			
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S7F3received", SCRIPT_DESC_BRIEF);				
	
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);	

	return false;
}



void processS7F3(CDataItem* pMsgRecv, char szPPID[MAX_PPID + 1], 
				 std::vector<SECS_B>&  vPPBody)
{
	pMsgRecv->GetFirstValue(SEMI_L, NULL);
	SECS_COUNT nCount = pMsgRecv->GetNextValue(SEMI_A, szPPID);
	szPPID[nCount] = '\0';
		
	unsigned int uiPPBodySize  = pMsgRecv->GetNextCount();
	
	if(uiPPBodySize == 0)
	{
		throw CGEMErr("Upload request denied by equipment");
	}

	SECS_B* pPPBody;
	try
	{
		pPPBody = new SECS_B[uiPPBodySize];
		pMsgRecv->GetNextValue(SEMI_B, pPPBody);
		vPPBody.assign(pPPBody, pPPBody + uiPPBodySize);
		delete pPPBody;
		pPPBody = NULL;
		
	}
	catch(CGEMErr&)
	{
		delete pPPBody;
		pPPBody = NULL;
		throw;
	}
}
bool sendS7F4(HDrv* pDrv,Logger* pLog, unsigned int uiTicket, SECS_B& ACKC7)
{
	bool bRet = false;
	
	//Create SECS message
	CDataItem diSend;
	
	diSend.SetNextValue(SEMI_B, &ACKC7, 1);
	SMsg msgSend(7, 4, 0, uiTicket, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S7F4");
	unsigned int uiSecTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiSecTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	return true;
}

void writePPBody(char szFileName[PATH_MAX +1], const std::string& sBody)
{
	std::fstream fi;
	fi.open(szFileName, std::ios_base::out);
	std::stringbuf sb(sBody.c_str());
	fi << &sb;
	fi.close();
}
