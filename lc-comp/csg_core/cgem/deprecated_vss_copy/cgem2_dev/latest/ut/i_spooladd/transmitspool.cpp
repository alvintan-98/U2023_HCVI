//-----------------------------------------------------------------------------
//
//  Workfile:       transmitspool.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TS - Tranmit Spool.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "transmitspool.h"
#include "utils.h"
#include "EquipDB.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "TS";
const char SCRIPT_DESC_FULL[] = "Transmit Spool";

using namespace cgem;
using namespace amcl::mt;

bool ts(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,
		   SECS_U4& ulRcvEventId,
		   MultiCustomProc& custProc, MultiLockParam& lockParam,
		   bool bExpectPass)

{
    bool bRet = false;    
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);     
        
		bool bRecvNoMsg = true;			
		bool bRecv =  false;		
		
		cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());			
		
		if(bExpectPass)
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for S6F11"); 
		}
		else
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for No S6F11"); 
		}    

		SMsg msgRecv;
		if(waitCustom(custProc, lockParam, msgRecv))
		{
			if ((msgRecv.m_S == 6 ) && (msgRecv.m_F == 11 ))
			{
				CDataItem diSendData;
				CDataItem diRecvData(msgRecv.m_pBuf, msgRecv.m_BufSize);
				processS6F11(&diRecvData,diSendData, ulRcvEventId);
				if(equipDB.isCEExist(ulRcvEventId))
				{
					const char* szRcvEventName = equipDB.getCEName(ulRcvEventId) ;
					pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
						"Received collection event %s(%d)",
						szRcvEventName, ulRcvEventId);
				}
				SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
					diSendData.GetBuffer(), diSendData.GetActualLength());

				if(!sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, 
					msgSend, lockParam))
				{
					pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
						"Scenario script %s failed", 
						SCRIPT_DESC_BRIEF);
					return false;
				}
			
				if(bExpectPass)	
				{
					pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
						"Scenario script %s passed", 
						SCRIPT_DESC_BRIEF);
					bRet = true;
				}
				else
				{
					pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
						"Received unwanted S6F11");
					pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
						"Scenario script %s failed", 
						SCRIPT_DESC_BRIEF);
					bRet = false;
				}
			}		
		}
		else
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
				"No S6F11 received, wait timeout");
			if(bExpectPass)	
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed", 
						SCRIPT_DESC_BRIEF);
				bRet = false;
			}
			else
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
						SCRIPT_DESC_BRIEF);
				bRet = true;
			}			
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


