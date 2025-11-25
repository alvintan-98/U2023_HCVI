//-----------------------------------------------------------------------------
//
//  Workfile:       i_ers.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        4/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_ERS-Disable all CE then set enable and link some.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           4/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------




#include "ers.h"
#include "utils.h"
#include "EquipCfg.h"


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_ers";
const char SCRIPT_DESC_FULL[] = "Disable all CE then set enable and link some";



using namespace cgem;
using namespace amcl::mt;
void GuiMsgeBox0();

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


bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
    
	cgem::EquipCfg equipCfg(pTestCfg->getEquipConfigPath());	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);
  
	GuiMsgeBox0();

	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;
	bool bErs = ers(pDrv, pTestCfg, pLog, "disable", 1, mapReport, mapCERep);
	if (!bErs)
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	fillReportsMap(pTestCfg, pLog, mapReport);
	ListID  lstRPTID;
	ListID::iterator iter;
	SECS_U4 nID = equipCfg.getCEID(CE_GEM_PROCESSSTATECHANGE);
	
	lstRPTID.push_back(3);//rpEquipmentStateChange
	iter = lstRPTID.begin();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));
	
	nID = equipCfg.getCEID(CE_GEM_PPCHANGE_EVENT);	
	*iter = 2;//rpProcessProgramChange
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));
	
	nID = equipCfg.getCEID(CE_GEMCONTROLSTATE_LOCAL);	
	*iter = 1;//rpStarted
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));
	
	nID = equipCfg.getCEID(CE_GEMCONTROLSTATE_REMOTE);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));
	
	nID = equipCfg.getCEID(CE_GEM_PPSELCMD);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));
	
	nID = equipCfg.getCEID(CE_GEM_OPERATORCOMMAND);
	lstRPTID.clear();
	mapCERep.insert(mapU4ToIDLst::value_type(nID,lstRPTID));
	
	bErs = ers(pDrv,pTestCfg,pLog,"enable",1,mapReport,mapCERep);
	if (!bErs)
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}
	

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);

	return true;    
}

void GuiMsgeBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}

