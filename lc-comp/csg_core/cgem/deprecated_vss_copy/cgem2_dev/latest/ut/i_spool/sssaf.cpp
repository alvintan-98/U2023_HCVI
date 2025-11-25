//-----------------------------------------------------------------------------
//
//  Workfile:       sssaf.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SSSAF-Set Spooling Streams and Functions.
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


#include "sssaf.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "SSSAF";
const char SCRIPT_DESC_FULL[] = "Set Spooling Streams and Functions";

using namespace cgem;


bool sssaf(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, lSF lstSF)
{
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		//Create SECS message      
        CDataItem diSend;        
		lSF::iterator iterLst;
		vU1::iterator iterVec;
		SECS_U1 S,F;
		int nCount = lstSF.size();
		diSend.SetFirstValue(SEMI_L, NULL, nCount);
		for (iterLst = lstSF.begin(); iterLst!= lstSF.end() ; iterLst++)
		{
				diSend.SetNextValue(SEMI_L, NULL, 2);
                S = (*iterLst).m_S;				
				diSend.SetNextValue(SEMI_U1, &S, 1);
				nCount = (*iterLst).m_vF.size();
				diSend.SetNextValue(SEMI_L, NULL, nCount);
				for (iterVec = (*iterLst).m_vF.begin(); 
					iterVec != (*iterLst).m_vF.end(); iterVec++)
				{
					F = (*iterVec);
					diSend.SetNextValue(SEMI_U1, &F, 1);
				}
		}

		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F43");
		 SMsg msgSend(2,43, 1, 0, diSend.GetBuffer(), 
         diSend.GetActualLength());	
        
		 //Send SECS message
		unsigned int uiTicket = 0;
        eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
        if(ret != SMSG_OK)
        {
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));  
			return false;
		}
		//Decode received message
        SECS_B RSPACK = -1;
		SMsg msgRecv;
	
	   	ret = pDrv->pollSecondary(uiTicket, msgRecv);
		if (ret != SMSG_OK)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
						SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));								
			return false;
		}
        
		CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
		SECS_U1 STRID = -1;
		SECS_B STRACK = -1;
        pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F44");
		processS2F44(&diRecv,RSPACK,STRID,STRACK);
		
		//Drop ticket
		ret = pDrv->dropPrimarySent(uiTicket);
		if(ret != SMSG_OK) 
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
					SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
			return false;
		}
        if(RSPACK== 0)
        {
			if ((STRID != -1)  && (STRACK != -1))
			{
				switch(STRACK)
				{
					case 1:
							pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
								"Spooling is not allowed for stream %d", STRID);
						break;
					case 2:
							pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
								"Stream  %d unknown", STRID);
						break;
					case 3:
							pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
								"Unknown function is specified for stream %d", 
								STRID);
						break;
					case 4:
						pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
							"Secondary function is specified for stream %d", 
							STRID);
						break;	
				}
			}
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
			return true;       
		}
        else
        {
                pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed, %s: %d", 
                    SCRIPT_DESC_BRIEF, "non-zero RSPACK received", RSPACK);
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