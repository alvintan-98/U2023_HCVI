//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtct.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    MFDTCT-Message Fault Due to Conversation Timeout.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "mfdtct.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "MFDTCT";
const char SCRIPT_DESC_FULL[] = "Message Fault Due to Conversation Timeout";

using namespace cgem;

bool mfdtct(HDrv* pDrv, const TestCfgItem* pTestCfg, 
             Logger* pLog)
{
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		 pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F3");
		
		 CDataItem diSend;
		 SMsg msgSend(1, 3, 1, 0, diSend.GetBuffer(), 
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
		if (ret != SMSG_ABORTED)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
            SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
		else
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Unrecognized device ID.Aborted");
		}
         
        //Drop ticket    
		ret = pDrv->dropPrimarySent(uiTicket);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
            SCRIPT_DESC_BRIEF);
			return false;
			
		}
		
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
		return true;
      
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