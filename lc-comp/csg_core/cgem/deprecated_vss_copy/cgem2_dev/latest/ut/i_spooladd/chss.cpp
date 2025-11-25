//-----------------------------------------------------------------------------
//
//  Workfile:       chss.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CHSS-Check Spooling State.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "chss.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CHSS";
const char SCRIPT_DESC_FULL[] = "Check Spooling State";

using namespace cgem;


bool gsv(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,SECS_U4 svID, SECS_U1& uiVal)
{
    try
    {
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Gsv started");
		if (svID == 1012)//GemSpoolState
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request spool state");
		}
		else if (svID == 26)//GemConfigSpool
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Request spool configuration parameter");
		}
		
		//Create SECS message
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F3");
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 1);
		diSend.SetNextValue(SEMI_U4, &svID,1);
		SMsg msgSend(1,3, 1, 0, diSend.GetBuffer(), 
         diSend.GetActualLength());	
        
		//Send SECS message
		unsigned int uiTicket = 0;
        eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
        if(ret != SMSG_OK)
        {
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Gsv failed: %s",
				cgem::getSMsgDesc(ret));
			return false;
		}
        //Wait for reply          
		SMsg msgRecv;
	   	ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if (ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Gsv %s failed: %s",
					cgem::getSMsgDesc(ret));				
			return false;
		}
		//Decode received message 	
        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F4");
        processS1F4_U1(&diRecv,uiVal);
        
		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if(ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Gsv %s failed: %s", 
						SCRIPT_DESC_BRIEF);
			return false;
		}
		
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Gsv passed");		
		return true;
    }
    catch (CGEMErr& FErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Gsv error: %s", 
            FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Gsv error: %s", 
             SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Gsv unknown error");
    }
    return false;   
}


bool  guiMessageBox(SECS_U1 uiSpoolConfig)
{
	
	std::string sMsgBoxText;
	switch(uiSpoolConfig)
	{
		case 0:
			sMsgBoxText= "Change Spool configuration parameter from\n";
			sMsgBoxText += "Disable Spooling to Use Spooling in the Options"
				" Dialog.\n";
		break;
		case 1:
			sMsgBoxText= "Change Spool configuration parameter from\n";
			sMsgBoxText += "Use Spooling to Disable Spooling in the Options"
				" Dialog.\n";
		break;
		default: 
			return false;
	}
	sMsgBoxText += "Click OK BEFORE performing the operations at the equipment.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

	return true;

}
bool chss(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,SECS_U4 svID,SECS_U4 svIDConfigSpool)
{
	SECS_U1 uiCurrSpoolState;
	SECS_U1 uiConfigSpool;	
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);
	
	if(!gsv(pDrv, pTestCfg, pLog, svID, uiCurrSpoolState))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
                    SCRIPT_DESC_BRIEF);
		return false;
	}

	if(!gsv(pDrv, pTestCfg, pLog, svIDConfigSpool, uiConfigSpool))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}
	
	std::string sSpoolState;
	switch(uiCurrSpoolState)
	{
		case 1:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Current spool state is Spool Inactive");
			sSpoolState = "Spool Inactive";
			break;
		case 2:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Current spool state is Spool Active");
			sSpoolState = "Spool Active";
			break;
		default:
			pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error", 
            SCRIPT_DESC_BRIEF);
			return false;
	}

	if (!guiMessageBox(uiConfigSpool))
	{
		return false;
	}

	SECS_U1 uiChangedSpoolState;
	if(!gsv(pDrv,pTestCfg,pLog,svID,uiChangedSpoolState))
	{
		 pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
                    SCRIPT_DESC_BRIEF);
		return false;
	}

	switch(uiChangedSpoolState)
	{
		case 1:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"The spool state is changed from %s to  Spool Inactive", 
				sSpoolState.c_str());
			break;
		case 2:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"The spool state is changed from %s to  Spool Active", 
				sSpoolState.c_str());
			break;
		default:
			pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error", 
            SCRIPT_DESC_BRIEF);
			return false;
	}
	
	if (uiCurrSpoolState == uiChangedSpoolState)
	{
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
		return true;
	}
	
	return false;
}

bool gsv(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		 Logger* pLog, SECS_U4 varID, SECS_U4& varVal)
{
	try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Gsv started");
		//Create SECS message
		//Encode message
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F3");
		CDataItem diSend;
		diSend.SetFirstValue(SEMI_L, NULL, 1);
		diSend.SetNextValue(SEMI_U4,&varID,1);

		SMsg msgSend(1,3, 1, 0, diSend.GetBuffer(), 
			diSend.GetActualLength());	
		//Send SECS message
		unsigned int uiTicket = 0;
		eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
		if(ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Gsv failed: %s",
				cgem::getSMsgDesc(ret));
			return false;
		}
		
		//Decode received message
		SMsg msgRecv;
		ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if (ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Gsv %s failed: %s",
				cgem::getSMsgDesc(ret));
			return false;
		}

		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F4");
		processS1F4(&diRecv, varVal);
		
		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if(ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Gsv %s failed: %s", 
				cgem::getSMsgDesc(ret));
			return false;
		}
	
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Gsv passed");
		return true;
	}
	catch (CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Gsv error: %s", 
			FErr.what());
	}
	catch (SECSError::SECS_error& SErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Gsv error: %s", 
			SErr.ExDescription());
	}
	catch (...) 
	{
		pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Gsv unknown error");
	}

	return false;  

}

