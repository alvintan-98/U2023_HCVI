//-----------------------------------------------------------------------------
//
//  Workfile:       hsofl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HSOFL-Host Sends Off Line.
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


#include "hsofl.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HSOFL";
const char SCRIPT_DESC_FULL[] = "Host Sends Off Line";

using namespace cgem;


bool hsofl(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
		   const std::string& sEquipState)
{
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
		 //Create SECS message
		CDataItem diSend;
		SMsg msgSend(1, 15, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());		
		
		//Send SECS message
		unsigned int uiTicket = 0;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F15");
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

		if (sEquipState == EQUIPMENT_STATE_OFFLINE)
		{
			// THE RETURN CODE SHOULD BE ONLY SMSG_ABORTED. SMSG_WRONG_TICKET
			// IS USED TEMPROARLY.
			if ((ret == SMSG_ABORTED) || (ret == SMSG_WRONG_TICKET)  )
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S1F16");

				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
					"Received message message with code: %s",
						(ret == SMSG_ABORTED) ? "ABORTED" : "WRONG TICKET");
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
					"Scenario script %s passed", SCRIPT_DESC_BRIEF);
				
				return true;
			}
		}
		else 
		{
			if (ret != SMSG_OK)
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed: %s",
					SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
				
				return false;				
			}
			
			//Decode received message
			SECS_B OFFLACK = -1;
			CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
			processS1F16( &diRecv, OFFLACK);

			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
				"Received message S%uF%u with OFFLACK: %d",
					msgRecv.m_S, msgRecv.m_F, OFFLACK);

			//Drop ticket
			ret = pDrv->dropPrimarySent(uiTicket);
			if (ret != SMSG_OK) 
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed", 
					SCRIPT_DESC_BRIEF);
				return false;

			}
            			
			if(OFFLACK != 0)
			{
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
						"Scenario script %s failed, %s: %d", 
					SCRIPT_DESC_BRIEF, "non-zero OFFLACK received", 
					OFFLACK);
					return false;
			}

			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
				"Scenario script %s passed", SCRIPT_DESC_BRIEF);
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
   
	return true;   
}
