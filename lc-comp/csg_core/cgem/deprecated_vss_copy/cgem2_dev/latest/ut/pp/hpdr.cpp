//-----------------------------------------------------------------------------
//
//  Workfile:       hpdr.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HPDR-Host Program Download Request.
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

#include "hpdr.h"
#include "hpur.h"

#include <fstream>
#include <sstream>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HPDR";
const char SCRIPT_DESC_FULL[] = "Host Program Download Request";

using namespace cgem;

bool hpdr(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, PPParam param)
{
    try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		PPParam localParam = {0} ;
		param.m_bProgramType = false;
		localParam.m_waitDLReport = 30;
		strcpy(localParam.m_szPPID, "");
		strcpy(localParam.m_szPPName, "");
		localParam.m_bProgramValid = true;
		localParam.m_bEquipAccepts = true;
		
		copyPPParameterIfExists(param,localParam);
		
		if(strlen(param.m_szPPID) == 0)
		{
			if(ppSetup(pDrv,pTestCfg,pLog))
			{
				strcpy(localParam.m_szPPID, pTestCfg->getValidPPID1());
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
				strcpy(localParam.m_szPPName, pTestCfg->getValidPPFileForDownload());
			}
			else
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
					SCRIPT_DESC_BRIEF, "expected PP File Name not found");
				return false;
			}
		}
		
		std::string sFormattedBody;
		std::string sUnformattedBody;
		unsigned long ulPPSize = 0;
		CDataItem diUnf;
		if(param.m_bProgramType == false)
		{		
			readPPBody(localParam.m_szPPName,sUnformattedBody);
			diUnf.SetFirstValue(SEMI_L,NULL,2);
			diUnf.SetNextValue(SEMI_A,localParam.m_szPPID,strlen(localParam.m_szPPID));
			diUnf.SetNextValue(SEMI_A,sUnformattedBody.c_str(),sUnformattedBody.length());
			ulPPSize = diUnf.GetActualLength();
		}

		if(ulPPSize >244)
		{
			CDataItem diUnf2;
			unsigned long ulInqSize = strlen(localParam.m_szPPID) - 2;
			diUnf2.SetFirstValue(SEMI_L,NULL,2);
			diUnf2.SetNextValue(SEMI_A,localParam.m_szPPID,strlen(localParam.m_szPPID));
			diUnf2.SetNextValue(SEMI_U4,&ulInqSize,1);
			if(!sendS7F1( pDrv,pLog, diUnf2))
			{
				return false;
			}
		}	

		
		if(localParam.m_bProgramType == false)
		{
			SECS_B ACKC7 = -1;
		   if(!sendS7F3(pDrv, pLog, diUnf, ACKC7))
		   {
			   return false;
		   }
		   
		   if( (!ACKC7 && localParam.m_bProgramValid) ||
			   (!localParam.m_bProgramValid  && localParam.m_bEquipAccepts) ||
			   (ACKC7 && !localParam.m_bProgramValid && 
			   !localParam.m_bEquipAccepts)
			   )
		   {
			   pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "hpdr:PP %s "
				   "downloaded from file %s ",
				   localParam.m_szPPID, localParam.m_szPPName);
			   pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				   SCRIPT_DESC_BRIEF);
			   return true;
		   }
		   else
		   {
			   pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed," 
				   " %s: %d", 
				   SCRIPT_DESC_BRIEF, "expected non-zero ACKC7 code but received ",
				   ACKC7);		   }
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

void copyPPParameterIfExists(PPParam paramSource, PPParam& paramDest)
{
	if(strlen(paramDest.m_szPPID) == 0)
	{
		strcpy(paramDest.m_szPPID, paramSource.m_szPPID);
	}
	if(strlen(paramDest.m_szPPName)== 0)
	{
		strcpy(paramDest.m_szPPName, paramSource.m_szPPName);
	}
	
	paramDest.m_bProgramType = paramSource.m_bProgramType;	
	paramDest.m_bProgramValid = paramSource.m_bProgramValid;
	paramDest.m_bEquipAccepts = paramSource.m_bEquipAccepts;	

}


bool sendS7F1(HDrv* pDrv,Logger* pLog,CDataItem& diSend)
{
	
	//Create SECS message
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
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}	
	
	if(PPGNT != 0)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, "
			"non-zero PPGNT received: %d", SCRIPT_DESC_BRIEF, PPGNT);
		return false;
	}
	
	return true;
}
bool sendS7F3(HDrv* pDrv,Logger* pLog,CDataItem& diSend, SECS_B& ACKC7)
{
	//Create SECS message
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
	processS7F4(&diRecv, ACKC7);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}			
	
	return true;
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



