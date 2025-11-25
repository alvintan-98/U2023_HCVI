//-----------------------------------------------------------------------------
//
//  Workfile:       rodsd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    RODSD- Request Or Delete Spooled Data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "rodsd.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "RODSD";
const char SCRIPT_DESC_FULL[] = "Request Or Delete Spooled Data";

using namespace cgem;

bool rodsd(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, SECS_U1 RODSD)
{
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

        //Create SECS message
        CDataItem diSend;
		diSend.SetFirstValue(SEMI_U1, &RODSD,1);
        pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S6F23");
		 SMsg msgSend(6,23, 1, 0, diSend.GetBuffer(), 
         diSend.GetActualLength());	
		
		 //Senc SECS message
		unsigned int uiTicket = 0;
        eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
		if(ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed, %s: %d", 
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
		//Decode received message
		SECS_B RSDA = -1;
		SMsg msgRecv;

		ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if (ret != SMSG_OK)
		{
				
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed: %s",
					SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));			
			return false;
		}
        
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S6F24");
        processS6F24(&diRecv,RSDA);

		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if(ret != SMSG_OK) 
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