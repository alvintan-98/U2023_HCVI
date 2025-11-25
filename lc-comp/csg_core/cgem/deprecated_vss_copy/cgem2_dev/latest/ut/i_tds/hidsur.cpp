//-----------------------------------------------------------------------------
//
//  Workfile:       hidsur.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "hidsur.h"
#include "dsur.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HIDSUR";
const char SCRIPT_DESC_FULL[] = "Host Initiated Data Set Upload Request";

using namespace cgem;
using namespace amcl::mt;

bool hidsur(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, const char* pszDSName, 
		   char* tchUploadFilePath,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
   try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
		if(dsur(pDrv, pTestCfg, pLog, pszDSName, tchUploadFilePath,
			custProc, lockParam))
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




