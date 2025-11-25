//-----------------------------------------------------------------------------
//
//  Workfile:       tblsend.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TBLSEND - Table Send.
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

#include "tblsend.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "TBLSEND";
const char SCRIPT_DESC_FULL[] = "Table Send";

using namespace cgem;

bool tblsend(HDrv* pDrv, const TestCfgItem* pTestCfg, 
			 Logger* pLog, const TableHeader& tblHeader, 
			 const std::list<CDataItem>& lstAttr, 
			 const std::list<CDataItem>& lstCols, 
			 const std::list<CDataItem>& lstRows,
			 bool bIgnoreTBLACK)
{
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started",
			SCRIPT_DESC_BRIEF);

		CDataItem diSend;
		createS13F13(tblHeader, lstAttr, lstCols, lstRows, diSend);
		if(sendS13F13(pDrv, pLog, diSend, bIgnoreTBLACK))
		{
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
void createS13F13(const TableHeader& tblHeader, 
				  const std::list<CDataItem>& lstAttr, 
				  const std::list<CDataItem>& lstCols, 
				  const std::list<CDataItem>& lstRows,
				  CDataItem& diSend)
{

	diSend.SetFirstValue(SEMI_L, NULL, 8);
	diSend.SetNextValue(SEMI_U4, &tblHeader.m_uiDataID, 1);
	diSend.SetNextValue(SEMI_A, tblHeader.m_sObjSpec.c_str(), tblHeader.m_sObjSpec.length());
	diSend.SetNextValue(SEMI_A, tblHeader.m_sTblTyp.c_str(), tblHeader.m_sTblTyp.length());
	diSend.SetNextValue(SEMI_A, tblHeader.m_sTblID.c_str(), tblHeader.m_sTblID.length());
	diSend.SetNextValue(SEMI_U1, &tblHeader.m_uiTblCmd, 1);

	std::list<CDataItem>::const_iterator iter;
	
	//add table attributes
	diSend.SetNextValue(SEMI_L, NULL, lstAttr.size());
	for(iter = lstAttr.begin(); iter!= lstAttr.end(); iter++)
	{
		diSend.SetNextDataItem((*iter));
	}
		
	//add column definitions
	diSend.SetNextValue(SEMI_L, NULL, lstCols.size());
	for(iter = lstCols.begin(); iter!= lstCols.end(); iter++)
	{
		diSend.SetNextDataItem((*iter));
	}

	//add rows
	diSend.SetNextValue(SEMI_L, NULL, lstRows.size());
	for(iter = lstRows.begin(); iter!= lstRows.end(); iter++)
	{
		diSend.SetNextDataItem((*iter));
	}
}

bool sendS13F13(HDrv* pDrv, Logger* pLog, const CDataItem& diSend,
				bool bIgnoreTBLACK)
{
	
	//Create SECS message
	SMsg msgSend(13, 13, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S13F13");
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
	bool bRet = false;
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		if(bIgnoreTBLACK && (ret == SMSG_ABORTED))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Message contains illegal data.Aborted");
			bRet = true;
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
				"Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		}
		return bRet;
	}

	std::list<std::pair<SECS_U4, std::string > > lstErr;
	SECS_B TBLACK = -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS13F14(&diRecv, TBLACK, lstErr);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S%uF%u"
		" with TBLACK:%d", msgRecv.m_S, msgRecv.m_F, TBLACK);
 
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
			
	if(TBLACK != 0)
	{
		if(!bIgnoreTBLACK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s: %d", 
				SCRIPT_DESC_BRIEF, "non-zero TBLACK received", TBLACK);
		}
		else
		{
			std::list<std::pair<SECS_U4, std::string > >::iterator iter;
			std::pair<SECS_U4, std::string > pairErr;
			for(iter = lstErr.begin(); iter != lstErr.end(); iter++)
			{
				pairErr = (*iter);
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "%d-%s", pairErr.first,
					pairErr.second.c_str());
			}
			return true;
		}
	}
	else
	{
		return true;
	}

	return false;
}

void processS13F14(CDataItem* pMsgRecv, SECS_U1& TBLACK, 
				   std::list<std::pair<SECS_U4, std::string > >& lstErr)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);    
	if(nCount == 2)
	{
		eSEMISecsType  type = pMsgRecv->GetNextDataType();
		pMsgRecv->GetNextValue(type, &TBLACK);	
		
		nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		
		std::pair<SECS_U4, std::string> pairErr;
		SECS_U4 errCode;
		char szErrText[MAX_ERRTEXT_STR + 1];
		SECS_COUNT nTextCount;
		for(int i = 0; i < nCount; i++)
		{
			pMsgRecv->GetNextValue(SEMI_L, NULL);
			pMsgRecv->GetNextValue(SEMI_U4, &errCode);
			
			nTextCount = pMsgRecv->GetNextValue(SEMI_A, szErrText);
			szErrText[nTextCount] = '\0';
			
			pairErr.first = errCode;
			pairErr.second = szErrText;
			
			lstErr.push_back(pairErr);
		}
	}
	else
	{
		throw CGEMErr("Wrong S13F14 message received");
	}
}