//-----------------------------------------------------------------------------
//
//  Workfile:       pdbth.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    PDBTH-Program Deletion by the Host.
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



#include "pdbth.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "PDBTH";
const char SCRIPT_DESC_FULL[] = "Program Deletion by the Host";

using namespace cgem;

bool pdbth(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		   Logger* pLog, bool bExpectPass, std::vector<const char*>& vPPID)
{
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		
		//Create SECS message
		bool bPDBTHExpectPass = true;
		SECS_B ACKC7 = -1;
		CDataItem diSend;
		int iSize = vPPID.size();
		diSend.SetFirstValue(SEMI_L, NULL,iSize);
		char szPPID[MAX_PPID + 1] ;
		for(int i = 0 ; i < iSize; i++)
		{
			strcpy(szPPID,vPPID.at(i));
			diSend.SetNextValue(SEMI_A,szPPID ,strlen(szPPID));
		}
		
		
		if(!sendS7F17(pDrv, pLog, diSend, ACKC7))
		{
			return false;
		}
		if(ACKC7== 0)
		{
			if(bExpectPass)
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
					"Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);
				return true;
			}
			else
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed, %s %d", 
					SCRIPT_DESC_BRIEF, "incorrect ACKC7 received - ", ACKC7);
			}
		}
		else
		{
			if(!bExpectPass)
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
					"Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);
				return true;
			}
			else
			{

				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed, %s %d", 
					SCRIPT_DESC_BRIEF, "incorrect ACKC7 received - ",ACKC7);
			}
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


bool sendS7F17(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, SECS_B &ACKC7)
{	
	bool bRet = false;
	//Create SECS message
	SMsg msgSend(7, 17, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S7F17");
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
			SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
		return false;
	}
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S7F18");

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);	
	processS7F18(&diRecv,ACKC7);
	
	//Drop tickt
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
		return false;
	}
	
	return true;
}

