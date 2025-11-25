//-----------------------------------------------------------------------------
//
//  Workfile:       setwrongecd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SWECD - Set wrong EstabCommDelay.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "setwrongecd.h"
#include "sec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "SWECD";
const char SCRIPT_DESC_FULL[] = "Set wrong EstabCommDelay";								

using namespace cgem;
bool swecd(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, SECS_U4 ecGemEstabCommDelay)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			      SCRIPT_DESC_BRIEF);

		SECS_U4 ecGemEstabCommDelayU4 = 50;
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Set GemEstabCommDelay to U4 value.", 
			SCRIPT_DESC_BRIEF);
		if(setGemEstabCommDelay(pDrv, pTestCfg, pLog, ecGemEstabCommDelay,
			ecGemEstabCommDelayU4))
		{
			bRet = true;
		}
		if(bRet)
		{
			pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
					  SCRIPT_DESC_BRIEF);
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
				      SCRIPT_DESC_BRIEF);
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
void createS2F15(CDataItem& diSend, SECS_U4& ECID, SECS_U4& ECV)
{
	//Create SECS message
	diSend.SetFirstValue(SEMI_L, NULL, 1);
	diSend.SetNextValue(SEMI_L, NULL, 2);
	diSend.SetNextValue(SEMI_U4, &ECID, 1);
	diSend.SetNextValue(SEMI_U4, &ECV, 1);
}


bool setGemEstabCommDelay(HDrv* pDrv, const TestCfgItem* pTestCfg, 
						  Logger* pLog, SECS_U4 ECID, SECS_U4& ecEstabCommDelay)
{
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set GemEstabCommDelay value to %d",
		ecEstabCommDelay);
	CDataItem diSend;
	
	createS2F15(diSend, ECID, ecEstabCommDelay);	
	if(sendS2F15(pDrv, pLog, diSend, false))
	{
		return true;	
	}
	return false;
}

