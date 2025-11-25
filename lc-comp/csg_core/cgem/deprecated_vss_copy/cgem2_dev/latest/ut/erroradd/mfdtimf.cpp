//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtimf.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    MFDTIDF - Message Fault Due to Illegal Message Format.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "mfdtimf.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "MFDTIDF";
const char SCRIPT_DESC_FULL[] = "Message Fault Due to Illegal Message Format";


using namespace cgem;

bool mfdtimf(HDrv* pDrv, const TestCfgItem* pTestCfg, 
             Logger* pLog, SECS_U4 SVID)
{
    bool bRet = false;
    
	try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
		CDataItem diSend;
		createS1F11(diSend, SVID);
		if(sendS1F11(pDrv, pLog, diSend))
		{
			bRet = true;
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);        	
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

void createS1F11(CDataItem& diSend, SECS_U4 SVID)
{

	//Create SECS message	
	diSend.SetFirstValue(SEMI_U4, &SVID, 1);
}

bool sendS1F11(HDrv* pDrv, Logger* pLog, const CDataItem& diSend)
{	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S1F11");
	SMsg msgSend(1, 11, 0, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	//Send SECS message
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
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Message contains illegal"
				  " data. Aborted");
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);        		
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
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s "
						" failed, %s", SCRIPT_DESC_BRIEF);
					return false;
				}
			}
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed:"
				" %s ", SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		}
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));

	}

	return false;
}