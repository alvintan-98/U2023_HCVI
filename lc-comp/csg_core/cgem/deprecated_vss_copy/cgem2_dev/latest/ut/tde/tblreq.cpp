//-----------------------------------------------------------------------------
//
//  Workfile:       tblreq.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TBLREQ-Table Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "tblreq.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "TBLREQ";
const char SCRIPT_DESC_FULL[] = "Table Request";

using namespace cgem;


bool tblreq(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			TableHeader tblReqHeader, 
			const std::list<CDataItem>& lstReqCols, 
			const std::list<CDataItem>& lstReqRows,
			TableParam& tblRcvParam) 
	
{
	try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		CDataItem diSend;
		createS13F15(tblReqHeader, lstReqCols, lstReqRows, diSend);
		std::string sRcvTblTyp, sRcvTblID;
		CDataItem diRcvTblAttr,diRcvTblCols, diRcvTblRows;
		if(sendS13F15(pDrv, pLog, diSend, tblRcvParam.tblHeader, 
					  tblRcvParam.lstTblAttr, tblRcvParam.lstTblCols,
					  tblRcvParam.lstTblRows))
		{
			pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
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

void createS13F15(TableHeader tblReqHeader, 
				  const std::list<CDataItem>& lstReqCols, 
				  const std::list<CDataItem>& lstReqRows,
				  CDataItem& diSend)
{

	diSend.SetFirstValue(SEMI_L, NULL, 7);
	diSend.SetNextValue(SEMI_U4, &tblReqHeader.m_uiDataID, 1);
	diSend.SetNextValue(SEMI_A, tblReqHeader.m_sObjSpec.c_str(), 
						tblReqHeader.m_sObjSpec.length());
	diSend.SetNextValue(SEMI_A, tblReqHeader.m_sTblTyp.c_str(), 
						tblReqHeader.m_sTblTyp.length());
	diSend.SetNextValue(SEMI_A, tblReqHeader.m_sTblID.c_str(), 
						tblReqHeader.m_sTblID.length());
	diSend.SetNextValue(SEMI_U1, &tblReqHeader.m_uiTblCmd, 1);

	std::list<CDataItem>::const_iterator iter;	
	//add column definitions
	diSend.SetNextValue(SEMI_L, NULL, lstReqCols.size());
	for(iter = lstReqCols.begin(); iter!= lstReqCols.end(); iter++)
	{
		diSend.SetNextDataItem((*iter));
	}

	//add rows
	diSend.SetNextValue(SEMI_L, NULL, lstReqRows.size());
	for(iter = lstReqRows.begin(); iter!= lstReqRows.end(); iter++)
	{
		diSend.SetNextDataItem((*iter));
	}
}

bool sendS13F15(HDrv* pDrv, Logger* pLog, const CDataItem& diSend,  
				TableHeader& tblRcvHeader,  std::list<CDataItem>& lstRcvAttr,
				std::list<CDataItem>& lstRcvCols, 
				std::list<CDataItem>& lstRcvRows)
{

	//Create SECS message

	SMsg msgSend(13, 15, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F15");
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
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
			"Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	SECS_B TBLACK = -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS13F16(&diRecv, TBLACK, tblRcvHeader, lstRcvAttr, lstRcvCols, 
		lstRcvRows);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"Received message S%uF%u with TBLACK:%d", msgRecv.m_S, msgRecv.m_F, 
		TBLACK);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
			"Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	if(TBLACK != 0)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed,"
			" %s: %d", 
			SCRIPT_DESC_BRIEF, "non-zero TBLACK received", TBLACK);
		return false;
	}
	
	return true;
}

void processS13F16(CDataItem* pMsgRecv, SECS_U1& TBLACK,
				   TableHeader& tblRcvHeader,
				   std::list<CDataItem>& lstRcvAttr,
				   std::list<CDataItem>& lstRcvCols, 
				   std::list<CDataItem>& lstRcvRows)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);    
	if(nCount == 6)
	{
		char szTblTyp[MAX_OBJTYPE_STR + 1];
		nCount = pMsgRecv->GetNextValue(SEMI_A, szTblTyp);
		szTblTyp[nCount] = '\0';
		tblRcvHeader.m_sTblTyp = szTblTyp;

		char szTblID[MAX_OBJID_STR + 1];
		nCount = pMsgRecv->GetNextValue(SEMI_A, szTblID);
		szTblID[nCount] = '\0';
		tblRcvHeader.m_sTblID = szTblID;
	
		
		nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		int i;
		CDataItem diAttr;
		for(i = 0 ; i <  nCount; i++)
		{
			pMsgRecv->GetNextDataItem(diAttr);
			lstRcvAttr.push_back(diAttr);
		}

		nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		CDataItem diCol;
		for(i = 0 ; i<  nCount; i++)
		{
			pMsgRecv->GetNextDataItem(diCol);
			lstRcvCols.push_back(diCol);
		}
		
		nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		CDataItem diRow;
		for(i = 0 ; i <  nCount; i++)
		{
			pMsgRecv->GetNextDataItem(diRow);
			lstRcvRows.push_back(diRow);
		}
		
		pMsgRecv->GetNextValue(SEMI_L, NULL);
		pMsgRecv->GetNextValue(SEMI_U1, &TBLACK);
	}
	else
	{
		throw CGEMErr("Wrong S13F16 message received");
	}
}