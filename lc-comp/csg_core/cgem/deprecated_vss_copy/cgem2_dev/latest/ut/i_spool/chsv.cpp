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
//  Description:    .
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
const char SCRIPT_DESC_BRIEF[] = "Chss";
const char SCRIPT_DESC_FULL[] = "Check Spooling State";

using namespace cgem;


bool gss(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,SECS_U4 svID,SECS_U4 svIDConfigSpool, SECS_U1& uiSpoolState,
		   SECS_U1& uiConfigSpool)
{
    bool bRet = false;
    const char* pszDesc = "";

    try
    {
        pLog->add(DiagL08, pszDesc, "Request current spool state");

		//Create SECS message
    
		//Encode message
		pLog->add(DiagL08, pszDesc, "Sending S1F3");
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 2);
		diSend.SetNextValue(SEMI_U4,&svID,1);
		diSend.SetNextValue(SEMI_U4,&svIDConfigSpool,1);
		SMsg msgSend(1,3, 1, 0, diSend.GetBuffer(), 
         diSend.GetActualLength());	
        //Send SECS message
		unsigned int uiTicket = 0;
        eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
        if(ret == SMSG_OK)
        {
            //Decode received message
            
			SMsg msgRecv;
	
	   	    ret = pDrv->pollSecondary(uiTicket, msgRecv);
			if (ret != SMSG_OK)
			{
						
				pLog->add(DiagL07, pszDesc, "Gss %s failed: %s",
						cgem::getSMsgDesc(ret));
					
					
				return bRet;

			}
			
            CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
            processS1F4(&diRecv,uiSpoolState, uiConfigSpool);
            pLog->add(DiagL08, pszDesc, "Received S1F4");
			ret = pDrv->dropPrimarySent(uiTicket);
		    if(ret != SMSG_OK) 
			{
				 pLog->add(DiagL07, pszDesc, "Gss %s failed: %s", 
							 SCRIPT_DESC_BRIEF);
			}
			bRet = true;
        }
        else
        {
            pLog->add(DiagL07, pszDesc, "Gss failed: %s",
                cgem::getSMsgDesc(ret));
        }
    }
    catch (CGEMErr& FErr) 
    {
        pLog->add(PrgError, pszDesc, "Gss error: %s", 
            FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, pszDesc, "Gss error: %s", 
             SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, pszDesc, "Gss unknown error");
    }
    return bRet;   
}

bool  guiMessageBox(SECS_U1 uiSpoolConfig)
{
	
	std::string sMsgBoxText ;
	switch(uiSpoolConfig)
	{
		case 0:
			sMsgBoxText= "Change Spool configuration parameter from\n";
			sMsgBoxText += "Disable Spooling to Use Spooling in the Options Dialog.\n";
			sMsgBoxText += "Enter -d in command line to disable port.\n";
			sMsgBoxText += "Wait for Equipment to spool.\n";
		break;
		case 1:
			sMsgBoxText= "Change Spool configuration parameter from\n";
			sMsgBoxText += "Use Spooling to Disable Spooling in the Options Dialog.\n";
			sMsgBoxText += "Enter -d in command line to disable port.\n";
		break;
		default: 
			return false;
	}
	
	
	sMsgBoxText += "Enter -e in command line to enable port.\n";
	sMsgBoxText += "Wait for equipment to establish communications.\n";
	sMsgBoxText += "Click OK AFTER performing the operations at the equipment.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

	return true;

}
bool chss(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,SECS_U4 svID,SECS_U4 svIDConfigSpool)
{

	bool bRet = false;

	const char* pszDesc = "";
	SECS_U1 uiCurrSpoolState;
	SECS_U1 uiConfigSpool;
	
	
	pLog->add(DiagL06,pszDesc, "Scenario script %s started", SCRIPT_DESC_BRIEF);
	
	bool bGss = gss(pDrv,pTestCfg,pLog,svID,svIDConfigSpool,uiCurrSpoolState,uiConfigSpool);
	
	
	if(!bGss)
	{
		pLog->add(DiagL07, pszDesc, "Scenario script %s failed", 
                    SCRIPT_DESC_BRIEF);
		return bRet;
	}

	std::string sSpoolState;
	switch(uiCurrSpoolState)
	{
		case 1:
			pLog->add(DiagL08, pszDesc, "Current spool state is Spool Inactive");
			sSpoolState = "Spool Inactive";
			break;
		case 2:
			pLog->add(DiagL08, pszDesc, "Current spool state is Spool Active");
			sSpoolState = "Spool Active";
			break;
		default:
			pLog->add(PrgError, pszDesc, "Scenario script %s error", 
            SCRIPT_DESC_BRIEF);
			return bRet;

	}


	if (!guiMessageBox(uiConfigSpool))
		return false;


	SECS_U1 uiChangedSpoolState;
	bGss = gss(pDrv,pTestCfg,pLog,svID,svIDConfigSpool,uiChangedSpoolState,uiConfigSpool);
	if(!bGss)
	{
		 pLog->add(DiagL07, pszDesc, "Scenario script %s failed", 
                    SCRIPT_DESC_BRIEF);
		return bRet;
	}

	switch(uiChangedSpoolState)
	{
		case 1:
			pLog->add(DiagL08, pszDesc, "The spool state is changed from %s to  Spool Inactive",sSpoolState.c_str());
			break;
		case 2:
			pLog->add(DiagL08, pszDesc, "The spool state is changed from %s to  Spool Active",sSpoolState.c_str());
			break;
		default:
			pLog->add(PrgError, pszDesc, "Scenario script %s error", 
            SCRIPT_DESC_BRIEF);
			return bRet;

	}
	if ( uiCurrSpoolState == uiChangedSpoolState)
	{
		pLog->add(DiagL06, pszDesc, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
		bRet = true;
	}
	
	return bRet;
	


}