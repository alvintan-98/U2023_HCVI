//-----------------------------------------------------------------------------
//
//  Workfile:       uai.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    UAI-Upload Alarm Information.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "uai.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "UAI";
const char SCRIPT_DESC_FULL[] = "Upload Alarm Information";

using namespace cgem;


bool uai(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		 Logger* pLog, std::vector<SECS_U4> vALID) 
{

	bool bRet = false;
	try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
		
		CDataItem diSend;
		createS5F5(vALID, diSend);
		if(sendS5F5(pDrv, pLog,diSend,vALID))
		{
			bRet = true;			
			pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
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

void createS5F5(const std::vector<SECS_U4>& vALID, CDataItem& diSend)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_U4, &vALID[0], vALID.size());
}

bool sendS5F5(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			  const std::vector<SECS_U4>& vALID)
{
	bool bRet = false;
	SMsg msgSend(5, 5, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S5F5");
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
		
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}	
		
	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	std::vector<SECS_U4> vRcvALID;
	SECS_COUNT nRcvCount;
	processS5F6(&diRecv, vRcvALID,nRcvCount);
    
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S%uF%u",
		msgRecv.m_S, msgRecv.m_F);
		
	//Check if all requested alarms are received
	std::vector<SECS_U4> vMissedALID;
	if(!vALID.size())
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received %d ALIDs", nRcvCount);
	}
	else
	{
		if(!validateMessage(vALID, vRcvALID, vMissedALID))
		{
			int iSize = vMissedALID.size();
			if(iSize)
			{			
				pLog->add(DiagL07,SCRIPT_DESC_BRIEF,"Scenario script %s failed, %s", 
					SCRIPT_DESC_BRIEF, "missing expected ALIDs");
				pLog->add(DiagL08,SCRIPT_DESC_BRIEF,"Missing ALIDS:");
				
				for(int i = 0 ; i < iSize; i++)
				{
					pLog->add(DiagL06,SCRIPT_DESC_BRIEF,"%d\n", 
						vMissedALID[i]);
				}
			}
			return false;
		}
	}	
	return true;
}

bool validateMessage(const std::vector<SECS_U4>& vALID, 
					 const std::vector<SECS_U4>& vRcvALID,
					 std::vector<SECS_U4>& vMissedALID)
{
	for(std::vector<SECS_U4>::const_iterator iter = vALID.begin(); 
		iter!= vALID.end(); iter++)
	{
		vMissedALID.push_back(*iter);
	}
	
	if( vMissedALID.size() == 0)
	{
		return true;
	}
	
	int iRcvCount = vRcvALID.size();	
	for(int i = 0 ; i < iRcvCount; i++)
	{
		if(vRcvALID[i] == vMissedALID[i])
		{
			vMissedALID.erase(&vMissedALID[i]);
		}
	}

	if(vMissedALID.empty())
	{
		return true;
	}
	
	
	return false;
}