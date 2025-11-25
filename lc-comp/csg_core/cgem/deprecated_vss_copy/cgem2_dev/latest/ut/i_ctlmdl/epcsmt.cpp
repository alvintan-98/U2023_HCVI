//-----------------------------------------------------------------------------
//
//  Workfile:       epcsmt.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EPCSMT-Equipment processing control state model test.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------

#include "epcsmt.h"
#include "EquipDB.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EPCSMT";
const char SCRIPT_DESC_FULL[] = "Equipment processing control state model test";

using namespace cgem;
using namespace amcl::mt;

bool epcsmt(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, 
		   unsigned long ulWaitS6F11, unsigned long ulDuration,
		   SECS_U4 startCEID, SECS_U4 stopCEID,
		   const std::vector<SECS_U4>& vCEID,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    try
    {
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		
		cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());		
		
		unsigned long ulLocalWaitS6F11 = pTestCfg->getWaitSF();
		unsigned long ulLocalDuration = pTestCfg->getEQMaxProcessTime();		
		SECS_U4 localStartCEID = equipDB.getCEID(CE_GEM_EQSTART_PROCESS);
		SECS_U4 localStopCEID = equipDB.getCEID(CE_GEM_EQSTOP_PROCESS);
		if(ulWaitS6F11 != -1)
		{
			ulLocalWaitS6F11 = ulWaitS6F11;
		}
		if(ulDuration != -1)
		{
			ulLocalDuration = ulDuration;
		}
		if(startCEID != -1)
		{
			localStartCEID = startCEID;
		}
		if(stopCEID != -1)
		{
			localStopCEID = stopCEID;
		}
		std::vector<SECS_U4> vLocalCEID;
		if(!vCEID.empty())
		{
			int iSize = vCEID.size();
			for(int i = 0; i < iSize; i++)
			{
				vLocalCEID.push_back(vCEID[i]);
			}
		}
		
		if (waitForStartEvent(pDrv, pTestCfg, pLog, ulLocalWaitS6F11, 
			localStartCEID, SCRIPT_DESC_BRIEF, custProc, lockParam))			
		{
			if(waitForIntermediateEvents(pDrv, pTestCfg, pLog, ulLocalDuration, 
				stopCEID, vLocalCEID, SCRIPT_DESC_BRIEF,
				custProc, lockParam))
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);
				return true;
			}
		}		
				
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
				SCRIPT_DESC_BRIEF);		     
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







