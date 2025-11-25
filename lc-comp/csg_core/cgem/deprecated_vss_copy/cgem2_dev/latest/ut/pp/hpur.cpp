//-----------------------------------------------------------------------------
//
//  Workfile:       hpur.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HPUR-Host Program Upload Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hpur.h"

#include <fstream>
#include <sstream>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HPUR";
const char SCRIPT_DESC_FULL[] = "Host Program Upload Request";

using namespace cgem;


bool hpur(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		  Logger* pLog, PPParam param)
{
	try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		PPParam localParam = {0};
		localParam.m_bProgramType = false;
		strcpy(localParam.m_szPPID, "");
		strcpy(localParam.m_szPPName , "");
		copyPPParameters(param,localParam);

		if(strlen(param.m_szPPID) == 0)
		{
			if(ppSetup(pDrv,pTestCfg,pLog))
			{
				strcpy(localParam.m_szPPID ,pTestCfg->getValidPPID1());
			}
			else
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed, %s", 
					SCRIPT_DESC_BRIEF, "expected PP File Name not found");
				return false;
			}
		}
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
				return false;
			}

		}
		std::string sStringOut;
		std::string sFormattedBody;
		std::string sUnformattedBody;
		CDataItem diUnf,diUnf2;
		
		if(!localParam.m_bProgramType)
		{
			diUnf.SetFirstValue(SEMI_A, localParam.m_szPPID, 
				strlen(localParam.m_szPPID));
			SECS_B ACKC7 = -1;
			if(!sendS7F5(pDrv, pLog,localParam.m_szPPName, diUnf))
			{
				return false;
			}

			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
			return true;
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
	
    return false;   
}

void copyPPParameters(PPParam paramSource, PPParam& paramDest)
{
	if(strlen(paramSource.m_szPPID) != 0)
	{
		strcpy(paramDest.m_szPPID, paramSource.m_szPPID);
	}
	if(strlen(paramSource.m_szPPName) != 0)
	{
		strcpy(paramDest.m_szPPName, paramSource.m_szPPName);
	}
	
	paramDest.m_bProgramType = paramSource.m_bProgramType;		
}
bool sendS7F5(HDrv* pDrv,Logger* pLog, char szFileName[PATH_MAX +1],
			  CDataItem& diSend)
{
	bool bRet = false;
	//Create SECS message
	SMsg msgSend(7, 5, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S7F5");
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
	if (ret != SMSG_OK)
	{

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S7F6");
	char szPPID[MAX_PPID + 1];
	SECS_B*  pPPBody = NULL;
	unsigned int uiPPBodySize;
	processS7F6(&diRecv,szFileName, szPPID, pPPBody,uiPPBodySize);

	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "PP %s stored in file %s", 
			szPPID, szFileName);
	return true;
}
bool  ppSetup(HDrv* pDrv,const TestCfgItem* pTestCfg, Logger* pLog)
{
	WIN32_FIND_DATA FindFileData;
	HANDLE hFind;
	LPCSTR pFileName = pTestCfg->getValidPPFileForDownload();
	hFind = FindFirstFile(pFileName, &FindFileData);
	if (hFind == INVALID_HANDLE_VALUE)
	{

		std::string sText = "Valid PPID request.\n";
		sText += "About to upload valid PPID from the equipment.\n";
		sText += "Click OK to upload or Cancel to edit variable ValidPPID1 in "
			" \"testcfg.xml.\"";
		int iRet = MessageBox(NULL, sText.c_str(),"PP" ,MB_OKCANCEL);
		if(iRet == IDOK)
		{
			PPParam param;
			strcpy(param.m_szPPID, pTestCfg->getValidPPID1());
			strcpy(param.m_szPPName,pTestCfg->getValidPPFileForDownload());
			param.m_bProgramType = false;
			
			if(!hpur(pDrv,pTestCfg,pLog,param))
			{
				pLog->add(DiagL07,SCRIPT_DESC_BRIEF, 
					"Invalid PPID. The specified %s was not found",
					param.m_szPPName);
				return false;
			}
		}
		else if (iRet == IDCANCEL)
		{
			return false;

		}
	}	
	return true;
}
