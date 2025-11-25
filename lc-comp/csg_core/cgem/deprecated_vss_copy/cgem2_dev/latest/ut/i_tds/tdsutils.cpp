//-----------------------------------------------------------------------------
//
//  Workfile:       tdsutils.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TDS utilty functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "tdsutils.h"

using namespace cgem;
void processS13F1(const CDataItem* pMsgRecv, char* pszDSName)
{

	pMsgRecv->GetFirstValue(SEMI_L, NULL);

	SECS_COUNT nCount = pMsgRecv->GetNextDataCount();
	nCount = pMsgRecv->GetNextValue(SEMI_A, pszDSName);
	pszDSName[nCount] = '\0';	
}

void processS13F3(const CDataItem* pMsgRecv, SECS_U4& uiHandle, DataSet& param)
{

	pMsgRecv->GetFirstValue(SEMI_L, NULL);

	pMsgRecv->GetNextValue(SEMI_U4, &uiHandle);

	SECS_COUNT nCount = pMsgRecv->GetNextDataCount();
	char* pszDSName = new char[nCount + 1];  
	nCount = pMsgRecv->GetNextValue(SEMI_A, pszDSName);
	pszDSName[nCount] = '\0';

	SECS_U4 uiChkPnt = 0;
	pMsgRecv->GetNextValue(SEMI_U4, &uiChkPnt);
	strcpy(param.m_szDSName, pszDSName);
	
	param.m_uiCkPnt = uiChkPnt;	

	delete[] pszDSName;
}	
void processS13F4(CDataItem* pMsgRecv, OpenDataSetData& dsData)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	if(nCount != 5)
	{
		throw CGEMErr ("Received message with incorrect number of"
			" arguments in the list");
	}
	eSEMISecsType type = pMsgRecv->GetNextDataType();
	pMsgRecv->GetNextValue(type, &dsData.m_uiHandle);	
	nCount = pMsgRecv->GetNextValue(SEMI_A, dsData.m_szDSName);
	dsData.m_szDSName[nCount] = '\0';	

	pMsgRecv->GetNextValue(SEMI_B, &dsData.m_binACKC13);
	pMsgRecv->GetNextValue(SEMI_U1, &dsData.m_uiRType);
	pMsgRecv->GetNextValue(SEMI_U2, &dsData.m_uiRecLen);
}
void processS13F5(const CDataItem* pMsgRecv, SECS_U4& uiHandle, SECS_U4& uiReadLn)
{
	pMsgRecv->GetFirstValue(SEMI_L, NULL);
	pMsgRecv->GetNextValue(SEMI_U4, &uiHandle);
	pMsgRecv->GetNextValue(SEMI_U4, &uiReadLn);
}

void processS13F6(const CDataItem* pMsgRecv, 
				  SECS_U2 uiDSBufSize,
				  SECS_U4& uiCkPnt,
				  SECS_U4& uiHandle,
				  SECS_B& ACKC13,
				  SECS_B* pFileBuf,
				  SECS_U2& uiBufSize)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	nCount = pMsgRecv->GetNextValue(SEMI_U4, &uiHandle);	
	pMsgRecv->GetNextValue(SEMI_B, &ACKC13);
	pMsgRecv->GetNextValue(SEMI_U4, &uiCkPnt);
	pMsgRecv->GetNextValue(SEMI_L, NULL);
	
	uiBufSize = (SECS_U2)pMsgRecv->GetNextCount();
	if(uiBufSize <= uiDSBufSize)
	{
		pMsgRecv->GetNextValue(SEMI_B, pFileBuf);		
	}
}


void processS13F7(const CDataItem* pMsgRecv, SECS_U4 uiHandle)
{

	//decode received message
	pMsgRecv->GetFirstValue(SEMI_L, NULL);
	pMsgRecv->GetNextValue(SEMI_U4, &uiHandle);
}
void processS13F8(const CDataItem* pMsgRecv, SECS_B& ACKC13)
{
	pMsgRecv->GetFirstValue(SEMI_L, NULL);
	SECS_U4 uiHandle;
	pMsgRecv->GetNextValue(SEMI_U4, &uiHandle);
	pMsgRecv->GetNextValue(SEMI_B, &ACKC13);
}


void createS13F2(const char* pszDSName, SECS_B ACKC13,
				 CDataItem& diSendData)
{
	//create reply message
	diSendData.SetFirstValue(SEMI_L, NULL, 2);
	diSendData.SetNextValue(SEMI_A, pszDSName, strlen(pszDSName));
	diSendData.SetNextValue(SEMI_B, &ACKC13, 1);
}
void createS13F3(SECS_U4 uiHandle, const char* pszDSName, SECS_U4 uiChkPnt,
				 CDataItem& diSendData)
{
	//create reply message
	diSendData.SetFirstValue(SEMI_L, NULL, 3);
	diSendData.SetNextValue(SEMI_U4, &uiHandle, 1);
	diSendData.SetNextValue(SEMI_A, pszDSName, strlen(pszDSName));
	diSendData.SetNextValue(SEMI_U4, &uiChkPnt, 1);
}

void createS13F4(const DataSet& param,  SECS_U4 uiHandle,
				 SECS_B ACKC13,
				 CDataItem& diSendData)
{
	//create reply message
	diSendData.SetFirstValue(SEMI_L, NULL, 5);
	diSendData.SetNextValue(SEMI_U4, &uiHandle, 1);
	diSendData.SetNextValue(SEMI_A, param.m_szDSName, strlen(param.m_szDSName));		
	diSendData.SetNextValue(SEMI_B, &ACKC13, 1);
	SECS_U1 uiRType = 0;
	diSendData.SetNextValue(SEMI_U1, &uiRType, 1);
	SECS_U2 uiRecLen = 0;
	diSendData.SetNextValue(SEMI_U2, &uiRecLen, 1);
}

void createS13F5(SECS_U4 uiHandle,
				 SECS_U2 uiReadLn,
				 CDataItem& diSendData)
{
	//create reply message
	diSendData.SetFirstValue(SEMI_L, NULL, 2);
	diSendData.SetNextValue(SEMI_U4, &uiHandle, 1);
	diSendData.SetNextValue(SEMI_U2, &uiReadLn, 1);
}



void createS13F6(const DataSet& param,  SECS_U4 uiHandle,
				 SECS_U4 uiReadLn,				
				 SECS_B ACKC13,
				 SECS_B* pFileBuf,
				 SECS_U4 uiBufSize,
				 CDataItem& diSendData)
{

	diSendData.SetFirstValue(SEMI_L, NULL, 4);
	diSendData.SetNextValue(SEMI_U4, &uiHandle, 1);	
	diSendData.SetNextValue(SEMI_B, &ACKC13, 1);
	diSendData.SetNextValue(SEMI_U4, &param.m_uiCkPnt, 1);

	if(ACKC13 == 0)
	{
		diSendData.SetNextValue(SEMI_L, NULL, 1);
		diSendData.SetNextValue(SEMI_B, pFileBuf, uiBufSize);
	}
	else
	{
		diSendData.SetNextValue(SEMI_L, NULL, 0);
	}
}
void createS13F7(SECS_U4 uiHandle, CDataItem& diSendData)
{
	//create reply message
	diSendData.SetFirstValue(SEMI_L, NULL, 1);
	diSendData.SetNextValue(SEMI_U4, &uiHandle, 1);	
}

void createS13F8(SECS_U4 uiHandle, SECS_B ACKC13,
				 CDataItem& diSendData)
{

	diSendData.SetFirstValue(SEMI_L, NULL, 2);
	diSendData.SetNextValue(SEMI_U4, &uiHandle, 1);
	diSendData.SetNextValue(SEMI_B, &ACKC13, 1);		
}

bool sendS13F3(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF)
{
	bool bRet = false;

	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F3");
	SMsg msgSend(13, 3, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());

	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));	
		return false;
	}

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if ( ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	OpenDataSetData dsData;
	dsData.m_binACKC13 = 127;
	processS13F4(&diRecv, dsData);

	if(dsData.m_binACKC13 != 127) // Incorrect ACKC13
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u with"
			" ACKC13:%d", msgRecv.m_S, msgRecv.m_F, dsData.m_binACKC13);
	}
	

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	switch(dsData.m_binACKC13)
	{
	case 127:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "The handle type is not U4");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
		SCRIPT_DESC_BRIEF);
		return true;
	case 0:
		return true;
	case 1:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Try later");
		break;
	case 2:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Unknown data set name");
		break;
	case 3:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Illegal checkpoint value");
		break;
	case 4:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Too many open data sets");
		break;
	case 5:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Data set open too many times");
		break;
	case 9:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Handle in use");
		break;
	case 10:
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Pending transaction");
		break;
	}

	pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s: %d",
		SCRIPT_DESC_BRIEF, "non-zero ACKC13 received", 
		dsData.m_binACKC13);


	return false;
}

bool sendS13F5(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF, 
			   SECS_U2 uiDSBufSize,
			   SECS_B* pFileBuf, SECS_U2& uiBufSize,
			   SECS_B& ACKC13,
			   SECS_B binExpectedACKC13)
{
	bool bRet = false;

	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F5");
	SMsg msgSend(13, 5, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());

	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));	
		return false;
	}

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message	
	SECS_U4 uiCkPnt= 0;
	SECS_U4 uiHandle = 0;	
	
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS13F6(&diRecv, uiDSBufSize, uiCkPnt, uiHandle, ACKC13, pFileBuf, uiBufSize);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u with"
		" ACKC13:%d", msgRecv.m_S, msgRecv.m_F, ACKC13);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	if(binExpectedACKC13 == 0)
	{
	
		switch(ACKC13)
		{
		case 0:
			return true;
		case 6:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No open data set");
			break;
		case 7:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Can not continue");
			break;
		case 8:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "End of Data");
			return true;
		case 10:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Pending Transaction");
			break;
		}
	}
	else
	{
		if(ACKC13 == binExpectedACKC13)
		{
			return true;
		}
	}
	pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s: %d", 
		SCRIPT_DESC_BRIEF, "non-zero ACKC13 received", 
		ACKC13);


	return false;
}
bool sendS13F7(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF, 
			   SECS_B binExpectedACKC13)
{
	bool bRet = false;

	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F7");
	SMsg msgSend(13, 7, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());

	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));	
		return false;
	}

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if ( ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	SECS_B ACKC13 = -1;
	processS13F8(&diRecv, ACKC13);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u with"
		" ACKC13:%d", msgRecv.m_S, msgRecv.m_F, ACKC13);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	if(binExpectedACKC13 == 0)
	{
		switch(ACKC13)
		{
		case 0:
			return true;
		case 6:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No open data set");
			break;
		case 10:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Pending transaction");
			break;
		}

	}
	else
	{
		if(ACKC13 == binExpectedACKC13)
		{
			return true;
		}
	}
	
	pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s: %d",
		SCRIPT_DESC_BRIEF, "non-zero ACKC13 received", 
		ACKC13);


	return false;
}

bool sendS13F9(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF)
{
	bool bRet = false;

	//Send SECS message		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F9");
	SMsg msgSend(13, 9, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());

	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));	
		return false;
	}

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}


	return false;
}
bool sendS13F3(HDrv* pDrv, Logger* pLog,  
			   const CDataItem& diSend,
			   SECS_B expectedACKC13,
			   const char* SCRIPT_DESC_BRIEF)
{

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F3");
	SMsg msgSend(13, 3, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());	

	//Send SECS message
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	//Decode received message
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		if(expectedACKC13 == 127)
		{
			if(ret == SMSG_ABORTED)
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "The specified message "
					" contains illegal data: ABORTED");
				return true;
			}
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}		
	}

	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	OpenDataSetData dsData;
	processS13F4(&diRecv, dsData);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u with"
		" ACKC13:%d", msgRecv.m_S, msgRecv.m_F, dsData.m_binACKC13);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if(ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	if(dsData.m_binACKC13 != expectedACKC13)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s: %d", 
			SCRIPT_DESC_BRIEF, "incorrect ACKC13 received", dsData.m_binACKC13);
		return false;
	}

	return true;
}
