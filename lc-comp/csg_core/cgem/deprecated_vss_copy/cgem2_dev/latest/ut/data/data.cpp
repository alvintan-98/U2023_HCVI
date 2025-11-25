//-----------------------------------------------------------------------------
//
//  Workfile:       data.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    DATA-Tests the equipment's data collection capability.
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


#include "hrecn.h"
#include "hrsvn.h"
#include "resvr.h"
#include "ers.h"
#include "hrer.h"
#include "vdc.h"
#include "td.h"
#include "sec.h"
#include "EquipCfg.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "data";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's data collection capability";

using namespace cgem;

bool fillVarParams( const TestCfgItem* pTestCfg, Logger* pLog,
				   const std::list<const char*>& lstVarNames,
				   std::list<VarParam>& lstParams);
bool fillCEReportMap(const TestCfgItem* pTestCfg, Logger* pLog,
					 mapU4ToIDLst& mapCERep);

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

bool get3EQConstants(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	std::list<VarParam> lstParams;
	std::list<const char*> lstVarNames;

	lstVarNames.push_back(EC_GEM_ESTABCOMMDELAY);
	lstVarNames.push_back(EC_GEM_MAXSPOOLTRANSMIT);
	lstVarNames.push_back(EC_GEM_OVERWRITESPOOL);
	
	if (fillVarParams(pTestCfg, pLog, lstVarNames, lstParams))
	{
		bool bHrecn = hrecn(pDrv, pTestCfg, pLog, lstParams);
		if (bHrecn)
		{
			return true;
		}
	}
	
	return false;

}
bool get3EQSVars(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	std::list<VarParam> lstParams;
	std::list<const char*> lstVarNames;

	lstVarNames.push_back(SV_GEM_CONTROLSTATE);
	lstVarNames.push_back(SV_GEM_CLOCK);
	lstVarNames.push_back(SV_GEM_PREVIOUSPROCESSSTATE);

	if (fillVarParams(pTestCfg,pLog,lstVarNames,lstParams))
	{
		bool bHrsvn = hrsvn(pDrv, pTestCfg, pLog, lstParams);
		if (bHrsvn)
		{
			return true;
		}
	}
	return false;
}

bool get3EQSVarReports(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	std::list<VarParam> lstParams;
	std::list<const char*> lstVarNames;

	lstVarNames.push_back(SV_GEM_CONTROLSTATE);
	lstVarNames.push_back(SV_GEM_PROCESSSTATE);
	lstVarNames.push_back(SV_GEM_PREVIOUSPROCESSSTATE);

	if (fillVarParams(pTestCfg,pLog,lstVarNames,lstParams))
	{
		bool bResvr = resvr(pDrv, pTestCfg, pLog, lstParams);
		if (bResvr)
		{
			return true;
		}
	}
	
	return false;

}

bool enableAndLink4CE(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;	

	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());

	fillReportsMap(pTestCfg,pLog,mapReport);
	
	bool bRet = true;
	if(fillCEReportMap(pTestCfg, pLog, mapCERep))
	{
		bool bErs = ers(pDrv,pTestCfg,pLog,"enable",1,mapReport,mapCERep);
		if (!bErs)
		{
			bRet = false;
		}
		CEID ceID;
		try
		{
			ceID = equipCfg.getCEID(CE_GEM_PPCHANGE_EVENT);
		}
		catch (cgem::CGEMErr& FErr) 
		{
			pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
				SCRIPT_DESC_BRIEF, FErr.what());
			throw;
		}
		
		bool bHrer = hrer(pDrv,pTestCfg,pLog,ceID,mapCERep);
		if (!bHrer)
		{
			bRet = false;
		}
		SECS_U4 repID = 2;
		int iVarCount = 3;
		bool bVdc = vdc(pDrv,pTestCfg,pLog,repID,iVarCount);
		if(!bVdc)
		{
			bRet = false;
		}
	}
	else
	{
		bRet = false;
	}

	return bRet;
}

bool runTraceOn3VIDs(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
					 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	bool bRet = true;

	std::list<SECS_U4> lstVID;
	std::list<const char*> lstVarNames;
	
	lstVarNames.push_back(SV_GEM_PROCESSSTATE);
	lstVarNames.push_back(SV_GEM_CLOCK);
	lstVarNames.push_back(EC_GEM_POLLDELAY);
	
	if(fillLstVID(pTestCfg, pLog,lstVarNames,lstVID, SCRIPT_DESC_BRIEF))
	{
		TraceParam prmTrace;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Run trace at equipment on 3 vids,"
			" repgsz = 1.");
		
		prmTrace.m_ulTraceLimit = 0;
		prmTrace.m_ulLateS6F1 = -1;
		prmTrace.m_ulEarlyS6F1 = -1;
		prmTrace.m_ulREPGSZ = 1;
		prmTrace.m_ulTOTSMP = 5;
		strcpy(prmTrace.m_szDSPER , pTestCfg->getDSPER());
		prmTrace.m_ulTRID = 1;
		
		bool bTd = td(pDrv, pTestCfg, pLog, custProc, lockParam, prmTrace, lstVID);
		if(!bTd)
		{
			bRet = false;
		}

		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Run trace at equipment on 3 vids,"
			" repgsz = 2.");

		prmTrace.m_ulREPGSZ = 2;
		prmTrace.m_ulTOTSMP = 10;

		bTd = td(pDrv,pTestCfg,pLog,custProc, lockParam, prmTrace, lstVID);
		if(!bTd)
		{
			bRet = false;
		}
	}
	else
	{
		bRet = false;
	}

	return bRet;
}
bool runTraceOn2VIDs(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
					 MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	bool bRet = true;

	std::list<SECS_U4> lstVID;
	std::list<const char*> lstVarNames;
	
	lstVarNames.push_back(SV_GEM_PROCESSSTATE);
	lstVarNames.push_back(SV_GEM_CLOCK);

	if(fillLstVID(pTestCfg, pLog,lstVarNames,lstVID, SCRIPT_DESC_BRIEF))
	{
		TraceParam prmTrace;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Run trace at equipment on 2 vids,"
			" repgsz = 1.");
		prmTrace.m_ulTraceLimit = 2;
		prmTrace.m_ulLateS6F1 = -1;
		prmTrace.m_ulEarlyS6F1 = -1;
		prmTrace.m_ulREPGSZ = 1;
		prmTrace.m_ulTOTSMP = 5;
		strcpy(prmTrace.m_szDSPER ,  pTestCfg->getDSPER());
		prmTrace.m_ulTRID = 1;
		bool bTd = td(pDrv,pTestCfg,pLog,custProc, lockParam, prmTrace, lstVID);
		if(!bTd)
		{
			bRet = false;
		}

		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Run trace at equipment on 2 vids,"
			" repgsz = 2.");

		prmTrace.m_ulTraceLimit = 3;
		prmTrace.m_ulREPGSZ = 2;
		prmTrace.m_ulTOTSMP = 10;

		bTd = td(pDrv,pTestCfg,pLog,custProc, lockParam, prmTrace, lstVID);
		if(!bTd)
		{
			bRet = false;
		}
	}
	else
	{
		bRet = false;
	}
	
	return bRet;
}
bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = true;
	pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);

	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Get 3 equipment constants");	
	if(!get3EQConstants(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Get names for 3 status variables");
	if(!get3EQSVars(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
    pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Get reports for 3 status variables");
	if(!get3EQSVarReports(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Disable and unlink all event reports");
	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;	
	if (!ers(pDrv,pTestCfg,pLog,"disable",1, mapReport,mapCERep))
	{
		bRet = false;
	}
	
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Enable and link 4 collection events"
		" with reports");
	if(!enableAndLink4CE(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Run trace on 3 VIDs");
	if(!runTraceOn3VIDs(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		bRet = false;
	}

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Run trace on 3 VIDs");
	if(!runTraceOn2VIDs(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		bRet = false;
	}
	

	std::list<std::pair<SECS_U4, CDataItem> > lstVals;
	std::pair<SECS_U4, CDataItem> val;
	val.first = equipCfg.getVarID(EC_GEM_ESTABCOMMDELAY);
	SECS_U2 nEstabCommDelay = 15;
	val.second.SetFirstValue(SEMI_U2, &nEstabCommDelay, 1);
	lstVals.push_back(val);	
	val.first = equipCfg.getVarID(EC_GEM_MAXSPOOLTRANSMIT);
	SECS_U4 nMaxSpoolTransmit = 500;
	val.second.SetFirstValue(SEMI_U4, &nMaxSpoolTransmit, 1);
	lstVals.push_back(val);
	val.first = equipCfg.getVarID(EC_GEM_OVERWRITESPOOL);
	SECS_BOOL nOverwriteSpool = true;
	val.second.SetFirstValue(SEMI_BOOL, &nOverwriteSpool, 1);
	lstVals.push_back(val);
	unsigned int uiDelay = 5 * 1000;
	bool bSec = sec(pDrv,pTestCfg,pLog,lstVals,uiDelay);
	if(!bSec)
	{
		bRet = false;
	}

	lstVals.clear();
	val.first = equipCfg.getVarID(EC_GEM_ESTABCOMMDELAY);
	nEstabCommDelay = 30;
	val.second.SetFirstValue(SEMI_U2, &nEstabCommDelay, 1);
	lstVals.push_back(val);
	val.first = equipCfg.getVarID(EC_GEM_MAXSPOOLTRANSMIT);
	nMaxSpoolTransmit = 0;
	val.second.SetFirstValue(SEMI_U4, &nMaxSpoolTransmit, 1);
	lstVals.push_back(val);
	val.first = equipCfg.getVarID(EC_GEM_OVERWRITESPOOL);
	nOverwriteSpool = false;
	val.second.SetFirstValue(SEMI_BOOL, &nOverwriteSpool, 1);
	lstVals.push_back(val);
	bSec = sec(pDrv,pTestCfg,pLog,lstVals,uiDelay);
	if(!bSec)
	{
		bRet = false;
	}

	
	if(bRet)
	{
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Super script %s passed", SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Super script %s failed", SCRIPT_DESC_BRIEF);
	}

    return bRet;
}


bool fillVarParams(const TestCfgItem* pTestCfg, Logger* pLog,
				   const std::list<const char*>& lstVarNames,
				   std::list<VarParam>& lstParams)
{
	
	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());
	
	VarParam varParam = {0};
	VID nID = 0;
	const CfgItemVAR* pCfgItem;
	std::list<const char*>::const_iterator iter;
	
	for (iter = lstVarNames.begin(); iter != lstVarNames.end(); iter++ )
	{
		try
		{
			nID = equipCfg.getVarID((*iter));
		}
		catch (cgem::CGEMErr& FErr) 
		{
			pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
				SCRIPT_DESC_BRIEF, FErr.what());
			throw;
		}
		varParam.m_varID = nID;
		try
		{
			pCfgItem = equipCfg.getCfgItemVAR(nID);
		}
		catch(cgem::CGEMErr& FErr)
		{
			pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
				SCRIPT_DESC_BRIEF, FErr.what());
			throw;
		}

		strcpy(varParam.m_szName , pCfgItem->getRefName());
		varParam.m_valType = pCfgItem->getDataType();
		varParam.m_varType = pCfgItem->getVarType();
		lstParams.push_back(varParam);
	}
	
	return true;
}

bool fillCEReportMap(const TestCfgItem* pTestCfg, Logger* pLog,
					 mapU4ToIDLst& mapCERep)
{

	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());
	
	ListID  lstRPTID;
	VID nID = 0;	
	
	try
	{
		nID = equipCfg.getCEID(CE_GEM_PROCESSSTATECHANGE);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		throw;
	}
	
	lstRPTID.clear();
	lstRPTID.push_back(3);//rpEquipmentStateChange
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	try
	{
		nID = equipCfg.getCEID(CE_GEM_PPCHANGE_EVENT);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		throw;
	}
	
	lstRPTID.clear();
	lstRPTID.push_back(2);//rpProcessProgramChange
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	try
	{
		nID = equipCfg.getCEID(CE_GEMCONTROLSTATE_LOCAL);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		throw;
	}
	
	lstRPTID.clear();
	lstRPTID.push_back(1);//rpStarted
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));

	return true;

}



