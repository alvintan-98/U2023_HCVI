//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtuft.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    MFDTUFT - Message Fault Due to Unrecognized Function Type.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "mfdtuft.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "MFDTUFT";
const char SCRIPT_DESC_FULL[] = "Message Fault Due to Unrecognized Function Type";

using namespace cgem;

bool mfdtuft(HDrv* pDrv, const TestCfgItem* pTestCfg, 
             Logger* pLog)
{
    bool bRet = false;
    
	try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
		
		if(sendS1F99(pDrv, pLog))
		{
			bRet = true;
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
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

bool sendS1F99(HDrv* pDrv, Logger* pLog)
{

	//Create SECS message
	CDataItem diSend;
	SMsg msgSend(1, 99, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F99");
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);

	if(ret == SMSG_OK)
	{
		//Decode received message
		SMsg msgRecv;
		ret = pDrv->pollSecondary(uiTicket, msgRecv);

		// THE RETURN CODE SHOULD BE ONLY SMSG_ABORTED. SMSG_WRONG_TICKET
		// IS USED TEMPROARLY.
		if ((ret == SMSG_ABORTED) || (ret == SMSG_WRONG_TICKET)  )
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Unrecognized function type.Aborted");
			return true;
		}
		else
		{
			if(ret == SMSG_OK)
			{
				//Drop ticket
				ret = pDrv->dropPrimarySent(uiTicket);
				if (ret != SMSG_OK) 
				{
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
						SCRIPT_DESC_BRIEF);
					return false;
				}

			}
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		}
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
	}
	
	return false;
}
