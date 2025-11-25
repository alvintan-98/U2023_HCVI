//-----------------------------------------------------------------------------
//
//  Workfile:       hsited.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HSITED-Host Sends Information to Equipment Display.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           30/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hsited.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HSITED";
const char SCRIPT_DESC_FULL[] = "Host Sends Information to Equipment Display";

using namespace cgem;


bool hsited(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, SECS_B tID, const char* text)
{
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
		
		//Create SECS message
		 CDataItem diSend;
		 diSend.SetFirstValue(SEMI_L, NULL, 2);
		 diSend.SetNextValue(SEMI_B,&tID,1);
		 diSend.SetNextValue(SEMI_A, text, strlen(text));

		
		SMsg msgSend(10, 3, 1, 0, diSend.GetBuffer(), 
					diSend.GetActualLength());
		
		//Send SECS message
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S10F3");
		unsigned int uiTicket = 0;
        eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	
	
		if(ret != SMSG_OK)
        {
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed: %s",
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
        SECS_B ACKC10 = -1;
        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		processS10F4( &diRecv, ACKC10);

		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Received message S%uF%u with ACKC10:%d",
			msgRecv.m_S, msgRecv.m_F, ACKC10);
            

		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if (ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed, %s", 
				SCRIPT_DESC_BRIEF);
			return false;				
		}

        switch(ACKC10)
		{
		
			case 0:
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
					"Scenario script %s passed", SCRIPT_DESC_BRIEF);
				return true;
			case 1:
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
					"Message will not be displayed", SCRIPT_DESC_BRIEF);
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed", 
					SCRIPT_DESC_BRIEF);
				break;
			case 2:
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF,
					"Terminal is not available", SCRIPT_DESC_BRIEF);
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed", 
					SCRIPT_DESC_BRIEF);
				break;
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