//-----------------------------------------------------------------------------
//
//  Workfile:       hsonl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HSONL-Host Sends On Line.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "hsonl.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HSNOL";
const char SCRIPT_DESC_FULL[] = "Host Sends On Line";

using namespace cgem;


bool hsonl(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, const std::string& sEquipState)
{
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
		
		//Create SECS message
		CDataItem diSend;
		diSend.SetFirstValue(SEMI_L, NULL, 0);
		
		//Send SECS message
		SMsg msgSend(1, 17, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());		
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F17");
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
		SECS_B ONLACK = -1;
        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F18");
		processS1F18(&diRecv,ONLACK);
		
		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s", 
                SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
            
		if((ONLACK != 0) && (sEquipState== EQUIPMENT_STATE_ONLINE ) ||
			(ONLACK == 0) && (sEquipState == EQUIPMENT_STATE_OFFLINE))
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);          
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
                SCRIPT_DESC_BRIEF);
			return false;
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
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown"
			" error", SCRIPT_DESC_BRIEF);
    }
   
	return true;   
}
