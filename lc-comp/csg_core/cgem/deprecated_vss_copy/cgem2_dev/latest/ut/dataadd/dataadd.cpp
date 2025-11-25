//-----------------------------------------------------------------------------
//
//  Workfile:       dataadd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    Additional testing of equipment's data collection capability.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "EquipCfg.h"
#include "td.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "dataadd";
const char SCRIPT_DESC_FULL[] = "Additional testing of equipment's data collection capability";

using namespace cgem;


const char* fahGetScriptVersion()
{
    return SCRIPT_VERSION;
}

const char* fahGetScriptDescBrief()
{
    return SCRIPT_DESC_BRIEF;
}

const char* fahGetScriptDescFull()
{
    return SCRIPT_DESC_FULL;
}


bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = true;
	const char* pszDesc = "";
	pLog->add(DiagL06,pszDesc, "Super script %s started", SCRIPT_DESC_BRIEF);

	std::list<VarParam> lstParams;
	std::list<const char*> lstVarNames;
	
	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());


	std::list<SECS_U4> lstVID;
	lstVarNames.clear();
	lstVarNames.push_back(SV_GEM_PROCESSSTATE);
	lstVarNames.push_back(SV_GEM_CLOCK);
	lstVarNames.push_back(EC_GEM_POLLDELAY);

	if(fillLstVID(pTestCfg, pLog, lstVarNames, lstVID, SCRIPT_DESC_BRIEF))
	{
		TraceParam prmTrace;
		pLog->add(DiagL08,pszDesc, "Run trace at equipment using incorrect format for DSPER (9 bytes)");
		prmTrace.m_ulTraceLimit = 0;
		prmTrace.m_ulLateS6F1 = -1;
		prmTrace.m_ulEarlyS6F1 = -1;
		prmTrace.m_ulREPGSZ = 1;
		prmTrace.m_ulTOTSMP = 5;
		strcpy(prmTrace.m_szDSPER, "000000005");
		prmTrace.m_ulTRID = 1;
		bool bTd = td(pDrv,pTestCfg,pLog,custProc, lockParam, prmTrace, lstVID, false);
		if(!bTd)
		{
			bRet = false;
		}

		pLog->add(DiagL08,pszDesc, "Run trace with incorrect DSPER value in 6 bytes.");		
		strcpy(prmTrace.m_szDSPER, "880000");
		bTd = td(pDrv,pTestCfg,pLog,custProc, lockParam, prmTrace, lstVID, false);
		if(!bTd)
		{
			bRet = false;
		}
		
		pLog->add(DiagL08,pszDesc, "Run trace using symbols instead of digits in DSPER.");		
		strcpy(prmTrace.m_szDSPER, "aaaaaa");
		 bTd = td(pDrv,pTestCfg,pLog,custProc, lockParam, prmTrace, lstVID, false);
		if(!bTd)
		{
			bRet = false;
		}
	}
	else
	{
		bRet = false;
	}	


	if(bRet)
	{
		pLog->add(DiagL06,pszDesc, "Super script %s passed", SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,pszDesc, "Super script %s failed", SCRIPT_DESC_BRIEF);
	}

    return bRet;
}



