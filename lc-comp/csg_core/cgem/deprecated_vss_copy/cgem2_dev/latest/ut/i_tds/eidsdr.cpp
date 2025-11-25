//-----------------------------------------------------------------------------
//
//  Workfile:       eidsdr .cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EIDSDR- Equipment Initated Data Set Download Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "eidsdr.h"
#include "dsdr.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EIDSDR";
const char SCRIPT_DESC_FULL[] = "Equipment Initiated Data Set Download Request";

using namespace cgem;
using namespace amcl::mt;

bool eidsdr(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, unsigned long ulWaitS13F3,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
     try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
		//prepare wait for custom processing  S13F3
		std::list<SMsg> lstMsgRecv;
		std::list<pairSF> lstSF;
		pairSF pSF;
		pSF.first = 13;
		pSF.second = 3;
		lstSF.push_back(pSF);
		prepareWait(lstSF, ulWaitS13F3, custProc, lockParam);
	
		if(dsdr(pDrv, pTestCfg, pLog, custProc, lockParam))
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
			return true;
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
		pLog->add(OtherError, SCRIPT_DESC_BRIEF, 
			"Scenario script %s unknown error",
			SCRIPT_DESC_BRIEF);
	}

    return false;   
}

