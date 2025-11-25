//-----------------------------------------------------------------------------
//
//  Workfile:       epdr.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EPDR - Equipment Program Download Request.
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

#include "epdr.h"
#include "epur.h"
#include "eoote.h"
#include "hpur.h"
#include "EquipDB.h"

#include <fstream>
#include <sstream>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EPDR";
const char SCRIPT_DESC_FULL[] = "Equipment Program Download Request";

using namespace cgem;
using namespace amcl::mt;

bool epdr(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,PPParam& param, MultiCustomProc& custProc, 
		   MultiLockParam& lockParam)
{
    bool bRet = false;
    try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		PPParam localParam = {0} ;
		param.m_bProgramType = false;
        localParam.m_waitDLReport = 30;
		localParam.m_waitDLRequest = pTestCfg->getWaitSF();
		strcpy(localParam.m_szPPName, "");
		localParam.m_bProgramValid = true;
		localParam.m_bEquipAccepts = true;
		localParam.m_CEIDInvalid = 1;
		copyPPParameterIfExists(param,localParam);
		
		if(strlen(param.m_szPPName) == 0)
		{
			
			if(ppSetup(pDrv,pTestCfg,pLog))
			{
				strcpy(localParam.m_szPPName, 
					pTestCfg->getValidPPFileForDownload());
			}
			else
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed, %s", 
					SCRIPT_DESC_BRIEF, "expected PP File Name not found");
				return bRet;
			}			
		}
		
		char szPPID[MAX_PPID + 1];
		unsigned int uiTicket;
		if(waitForS7F5(pDrv, pLog, localParam.m_waitDLRequest, szPPID, uiTicket, 
			custProc, lockParam))
		{
			std::string sUnformattedBody;
			readPPBody(szPPID, sUnformattedBody);
			if(sendS7F6(pDrv, pLog, uiTicket, szPPID, sUnformattedBody))
			{
				if(localParam.m_CEIDInvalid == -1)
				{
								
					bRet = true;
				}
				else
				{
					std::list<SMsg> lstMsgRecv;
					std::list<pairSF> lstSF;
					pairSF pSF;
					pSF.first = 6;
					pSF.second = 11;
					lstSF.push_back(pSF);
					
					prepareWait(lstSF, localParam.m_waitDLReport, custProc, 
						lockParam);

					pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
						"Waiting for S6F11 reporting download failure"
						" from equipment");
					std::string sConfigFile = pTestCfg->getEquipConfigPath();
					cgem::EquipDB equipDB( sConfigFile.c_str() );

					const char* szName = equipDB.getCEName(localParam.m_CEIDInvalid);
					if( localParam.m_bProgramValid || 
					    (!localParam.m_bProgramValid && 
						localParam.m_bEquipAccepts)
					  )
					{						
						bRet = eoote(pDrv, pTestCfg, pLog, szName,
							localParam.m_CEIDInvalid, false, 
							localParam.m_waitDLReport, custProc, lockParam);
					}
					else
					{
						bRet = eoote(pDrv, pTestCfg, pLog, szName,
							localParam.m_CEIDInvalid, true, 
							localParam.m_waitDLReport, custProc, lockParam);
					}
				}
			}
		}
		if(bRet)
		 {
		   pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "PP downloaded from file %s",
									  szPPID);	
		   pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			   SCRIPT_DESC_BRIEF);
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed" 
				" EOOTE results incorrect", SCRIPT_DESC_BRIEF);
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
		pLog->add(OtherError, SCRIPT_DESC_BRIEF, 
			"Scenario script %s unknown error",
			SCRIPT_DESC_BRIEF);
	}

    return bRet;   
}

void copyPPParameterIfExists(PPParam paramSource, PPParam& paramDest)
{

	if(strlen(paramDest.m_szPPName)!= 0)
	{
		strcpy(paramDest.m_szPPName, paramSource.m_szPPName);
	}
	if(paramSource.m_CEIDInvalid != -1)
	{
		paramDest.m_CEIDInvalid = paramSource.m_CEIDInvalid;
	}
	if(paramSource.m_waitDLReport != -1)
	{
		paramDest.m_waitDLReport = paramSource.m_waitDLReport;
	}
		
	if(paramSource.m_waitDLRequest != -1)
	{
		paramDest.m_waitDLRequest = paramSource.m_waitDLRequest;
	}
	
	paramDest.m_bProgramType = paramSource.m_bProgramType;	
	paramDest.m_bProgramValid = paramSource.m_bProgramValid;
	paramDest.m_bEquipAccepts = paramSource.m_bEquipAccepts;	

}
bool waitForS7F5(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS7F5,
				  char szPPID[MAX_PPID + 1], unsigned int& uiTicket,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	
	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S7F5");		

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 7;
	pSF.second = 5;
	lstSF.push_back(pSF);
	SMsg msgRecv;
	
	prepareWait(lstSF, ulWaitS7F5, custProc, lockParam);		
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}
	if((msgRecv.m_S == 7) && (msgRecv.m_F == 5))
	{
		SECS_B SHEAD = -1;
		uiTicket = msgRecv.m_T;
		CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);
		processS7F5(&diRecv, szPPID);
		
		eSMsgErr ret = pDrv->dropPrimaryRecv(msgRecv.m_T);
		if (ret != SMSG_OK) 
		{
			cancelWait(custProc, lockParam)	;
			releaseProcessFinishedSemaphore(lockParam);			
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed. %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S7F5");
		cancelWait(custProc, lockParam)	;
		releaseProcessFinishedSemaphore(lockParam);	
		return true;
	}	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S7F5 received", SCRIPT_DESC_BRIEF);	
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);	
	
	return false;
}

void readPPBody(char szFileName[PATH_MAX +1], std::string& sBody)
{
	std::fstream fi;
	fi.open(szFileName, std::ios_base::in);
	std::stringbuf sb;
	fi >> &sb;
	fi.close();
	sBody = sb.str();
}


void processS7F5(CDataItem* pMsgRecv, char szPPID[MAX_PPID + 1])
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_A, szPPID);
	szPPID[nCount] = '\0';
}

bool sendS7F6(HDrv* pDrv,Logger* pLog, unsigned int uiTicket,
			  char szPPID[MAX_PPID + 1], std::string szBody)
{
	bool bRet = false;
	
	//Create SECS message
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L , NULL, 2);
	diSend.SetNextValue(SEMI_A , szPPID, strlen(szPPID));
	diSend.SetNextValue(SEMI_A, szBody.c_str() , szBody.length());
	SMsg msgSend(7, 6, 0, uiTicket, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S7F6");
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

