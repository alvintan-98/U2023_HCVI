//-----------------------------------------------------------------------------
//
//  Workfile:       vdc.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    VDC-Variable Data Collection.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "vdc.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "VDC";
const char SCRIPT_DESC_FULL[] = "Variable Data Collection";

using namespace cgem;


bool vdc(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, SECS_U4 repID,int iVarCount)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);

		
		//Create SECS message
		 CDataItem diSend;
		 diSend.SetFirstValue(SEMI_U4, &repID, 1);
         SMsg msgSend(6, 19, 1, 0, diSend.GetBuffer(), 
         diSend.GetActualLength());
		
		//Send SECS message		
	    pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S6F19");
		unsigned int uiTicket = 0;
        eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
		if(ret == SMSG_OK)
        {
            //Decode received message
			//Wait for reply
			SMsg msgRecv;
			ret = pDrv->pollSecondary(uiTicket, msgRecv);
			if ( ret != SMSG_OK)
			{
				
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
                SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
				return bRet;

			}  
			CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
			int iRcvVarCount = -1;
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S6F20");
			processS6F20(&diRecv, iRcvVarCount);
			ret = pDrv->dropPrimarySent(uiTicket);
			if (ret != SMSG_OK) 
			{
				 pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
                    SCRIPT_DESC_BRIEF);
				
			}
			if(iRcvVarCount != iVarCount)
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: Incorrect number of\
											VIDs received",SCRIPT_DESC_BRIEF);

			}
			else
			{
				pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
				bRet = true;
			}
        }
        else
        {
         	pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
                SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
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