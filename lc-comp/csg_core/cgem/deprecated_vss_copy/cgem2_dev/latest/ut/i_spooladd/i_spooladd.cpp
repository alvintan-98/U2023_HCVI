//-----------------------------------------------------------------------------
//
//  Workfile:       i_spooladd.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    I_SPOOLADD - Additional testing of Spooling capability.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------




#include "rodsd.h"
#include "sssaf.h"
#include "eoote.h"
#include "chss.h"
#include "sec.h"
#include "ers.h"
#include "EquipDB.h"
#include "transmitspool.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_spooladd";
const char SCRIPT_DESC_FULL[] = "Additional testing of Spooling capability";

using namespace cgem;
using namespace amcl::mt;

bool checkSpoolState(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
					 MultiCustomProc& custProc , MultiLockParam& lockParam);
bool checkSpoolStateUponPowerUp(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam);
bool spoolForStream1(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
					 MultiCustomProc& custProc, MultiLockParam& lockParam);
bool chsv(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
		  MultiCustomProc& custProc, MultiLockParam& lockParam);
bool changeMaxSpoolTransmit(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							Logger* pLog,
							unsigned int uiDelay, SECS_U4 ecIDMaxSpoolTransmit, 
							SECS_U4 uiNewMaxSpoolTransmit,
							SECS_U4& uiOldMaxSpoolTransmit);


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


void guiMessageBox1()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";
	sMsgBoxText += "Ensure that Equipment supports spooling.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

}
void guiMessageBox2()
{
	std::string sMsgBoxText = "Enter -d in command line to disable port.\n";
	sMsgBoxText += "Wait for Equipment to spool.\n";
	sMsgBoxText += "Enter -e in command line to enable port.\n";
	sMsgBoxText += "Wait for Equipment to establish communications.\n";
	sMsgBoxText += "Click OK AFTER performing the operations at the equipment.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

}

void guiMessageBox3()
{
	std::string sMsgBoxText =  "Ensure that Equipment supports spooling.\n";
	sMsgBoxText += "Ensure that Overwrite spool is not set at Equipment.\n";
	sMsgBoxText += "Enter -d in command line to disable port.\n";
	sMsgBoxText += "Wait for Equipment to spool.\n";
	sMsgBoxText += "10 times Press Go Local Go Remote.\n";
	sMsgBoxText += "Turn Off Equipment Controller.\n";
	sMsgBoxText += "Turn On Equipment Controller.\n";
	sMsgBoxText += "Enter -e in command line to enable port.\n";
	sMsgBoxText += "Wait for Equipment to establish communications.\n";
	sMsgBoxText += "Click OK AFTER performing the operations at the equipment.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

}
void guiMessageBox4()
{
	std::string sMsgBoxText =  "Ensure that Equipment supports spooling.\n";
	sMsgBoxText += "Enter -d in command line to disable port.\n";
	sMsgBoxText += "Wait for Equipment to spool.\n";
	sMsgBoxText += "10 times Press Go Local Go Remote.\n";
	sMsgBoxText += "Enter -e in command line to enable port.\n";
	sMsgBoxText += "Wait for Equipment to establish communications.\n";
	sMsgBoxText += "Click OK AFTER performing the operations at the equipment.";
	MessageBox( NULL,sMsgBoxText.c_str(), "Configure Equipment" ,MB_OK);

}
bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = true;

    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
  
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", SCRIPT_DESC_BRIEF);

	//check that changing EnableSpooling does not change the spool state
	if(!checkSpoolState(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		bRet = false;
	}
	//check that spooling is rejected for stream 1
	if(!spoolForStream1(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		bRet = false;
	}

	//checks that spooling keeps its Active state upon system power up
	if (!checkSpoolStateUponPowerUp(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		bRet = false;
	}	

	//check the spool variables, i.e. GemMaxSpoolTransmit
	if(!chsv(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		bRet = false;
	}

	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s passed", SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", SCRIPT_DESC_BRIEF);
	}

	return bRet;
}

bool checkSpoolState(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
					 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());

	bool bErr = false;
	VID vID;
	try
	{
		vID = equipDB.getVarID(SV_GEM_SPOOLSTATE);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
		SCRIPT_DESC_BRIEF, FErr.what());
		bErr = true;
	}
	VID vIDConfigSpool;
	try
	{
		vIDConfigSpool = equipDB.getVarID(SV_GEM_CONFIGSPOOL);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
		SCRIPT_DESC_BRIEF, FErr.what());
		bErr = true;
	}

	VID nCEIDSpoolingDeactivated;
	try
	{
		nCEIDSpoolingDeactivated = equipDB.getCEID(CE_GEM_SPOOLING_DACTIVATED);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());

		bErr = true;
	}
	if(!bErr)//the variables are read from file successfully.
	{
		if (!chss(pDrv,pTestCfg,pLog,vID,vIDConfigSpool))
		{
			return false;
		}
	    
		unsigned long ulWaitS6F11= pTestCfg->getWaitSF();
		if (!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_SPOOLING_DACTIVATED,
			ulWaitS6F11, false, custProc, lockParam))
		{
			return false;
		}
		
		if (!chss(pDrv,pTestCfg,pLog,vID,vIDConfigSpool))
		{
			return false;
		}
		if (!waitForEvent(pDrv, pTestCfg, pLog, CE_GEM_SPOOLING_DACTIVATED,
			ulWaitS6F11, false, custProc, lockParam))
		{
			return false;
		}
		return true;
	}

	return false;
}
bool spoolForStream1(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
					 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	lSF lstSF;
	SF structSF;
	lstSF.clear();
	structSF.m_S = 1;
	structSF.m_vF.clear();
	lstSF.push_back(structSF);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Checking spooling for stream 1");
	if(!sssaf(pDrv, pTestCfg, pLog, lstSF))
	{
		return false;
	}
	return true;
}


bool checkSpoolStateUponPowerUp(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
								MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
	
	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;
	
	if (!ers(pDrv, pTestCfg, pLog, "disable", 1, mapReport, mapCERep))
	{
		return false;
	}

	if (!ers(pDrv, pTestCfg, pLog, "enable", 1, mapReport, mapCERep))
	{
		return false;
	}

	lSF lstSF;
	SF structSF;
	lstSF.clear();
	structSF.m_S = 6;
	structSF.m_vF.clear();
	structSF.m_vF.push_back(11);
	lstSF.push_back(structSF);	
	if(!sssaf(pDrv, pTestCfg, pLog, lstSF))
	{
		return false;
	}
	
	SECS_U1	RODSD = 1;
	if(!rodsd(pDrv, pTestCfg, pLog, RODSD))
	{
		return false;
	}
	
	guiMessageBox3();

	bool bErr = false;
	CEID nCEIDRemote, nCEIDLocal;
	try
	{
		nCEIDRemote = equipDB.getCEID(CE_GEMCONTROLSTATE_REMOTE);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());

		bErr = true;
	}
	try
	{
		nCEIDLocal = equipDB.getCEID(CE_GEMCONTROLSTATE_LOCAL);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());

		bErr = true;
	}

	VID nCEIDSpoolingDeactivated;
	try
	{
		nCEIDSpoolingDeactivated = equipDB.getCEID(CE_GEM_SPOOLING_DACTIVATED);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());

		bErr = true;
	}
	VID nCEIDSpoolingActivated;
	try
	{
		nCEIDSpoolingActivated = equipDB.getCEID(CE_GEM_SPOOLING_ACTIVATED);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		bErr = true;
	}
	SECS_U4 ecIDMaxSpoolTransmit;
	try
	{
		ecIDMaxSpoolTransmit = equipDB.getVarID(EC_GEM_MAXSPOOLTRANSMIT);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		bErr = true;
	}
	
	if(!bErr) //CEIDs are read from file successfully
	{
	
		//keep and change current value of EC GemMaxSpoolTransmit.		
		SECS_U4 uiNewdMaxSpoolTransmit  = 0;//transmit all messages
		unsigned int uiDelay = 2 * 1000;
		SECS_U4 uiCurrMaxSpoolTransmit;
	
		if(!changeMaxSpoolTransmit(pDrv, pTestCfg, pLog, 
			uiDelay, ecIDMaxSpoolTransmit,
			uiNewdMaxSpoolTransmit, uiCurrMaxSpoolTransmit))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed");
			return false;
		}		
				
		std::list<SMsg> lstMsgRecv;
		std::list<pairSF> lstWaitSF;
		pairSF pSF;
		pSF.first = 6;
		pSF.second = 11;
		lstWaitSF.push_back(pSF);
		unsigned long ulWaitS6F11= pTestCfg->getWaitSF();
		prepareWait(lstWaitSF, ulWaitS6F11, custProc, lockParam);
		RODSD = 0;
		if(!rodsd(pDrv, pTestCfg, pLog, RODSD))
		{
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);															
			return false;
		}
		
		SECS_U4 ulRecvID;
		int iCounter = 0;		
		do
		{
			if(ts(pDrv, pTestCfg, pLog, ulRecvID, custProc, lockParam))
			{
				if(ulRecvID == nCEIDLocal)
					iCounter++;

				if(ulRecvID == nCEIDRemote)
					iCounter++;	
				
				releaseProcessFinishedSemaphore(lockParam);												
			}
			else
			{				
				releaseProcessFinishedSemaphore(lockParam);	
				break;
			}
		}while(ulRecvID != nCEIDSpoolingDeactivated);
		
		cancelWait(custProc, lockParam);
		
		if(iCounter != 10)
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Incorrect count of messages"
				" are transmitted from spool");
			return false;
		}

		//set GemMaxSpoolTransmit back
		
		mapU4toU4 mapECIDtoECV;
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Set the value of GemMaxSpoolTransmit back");
		mapECIDtoECV.clear();
		mapECIDtoECV.insert(mapU4toU4::value_type(ecIDMaxSpoolTransmit,
			uiCurrMaxSpoolTransmit));
		bool bSec = sec(pDrv,pTestCfg,pLog,mapECIDtoECV,uiDelay);
		if(!bSec)
		{
			return false;
		}

		return true;
	}
	
	return false;
}

bool changeMaxSpoolTransmit(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
							unsigned int uiDelay, SECS_U4 ecIDMaxSpoolTransmit, 
							SECS_U4 uiNewMaxSpoolTransmit, SECS_U4& uiCurrMaxSpoolTransmit)
{
	//get current value of EC GemMaxSpoolTransmit.	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request the value of EC GemMaxSpoolTransmit");
	if(!gsv( pDrv,  pTestCfg,  pLog, ecIDMaxSpoolTransmit,
		uiCurrMaxSpoolTransmit))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}	
	//set new value of EC GemMaxSppolTransmit
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Set EC GemMaxSpoolTransmit to %d",
		uiNewMaxSpoolTransmit);
	mapU4toU4 mapECIDtoECV;
	mapECIDtoECV.insert(mapU4toU4::value_type(ecIDMaxSpoolTransmit,
		uiNewMaxSpoolTransmit));
	
	if(!sec(pDrv,pTestCfg,pLog,mapECIDtoECV,uiDelay))
	{
		return false;
	}

	return true;
}


bool chsv(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		  Logger* pLog, MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
	
	bool bErr = false;

	SECS_U4 ecIDMaxSpoolTransmit;
	try
	{
		ecIDMaxSpoolTransmit = equipDB.getVarID(EC_GEM_MAXSPOOLTRANSMIT);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		bErr = true;
	}

	//keep and change current value of EC GemMaxSpoolTransmit.		
	SECS_U4 uiNewdMaxSpoolTransmit  = 5;
	SECS_U4 uiCurrMaxSpoolTransmit;
	unsigned int uiDelay = 2 * 1000;
	if(!bErr)
	{
		if(!changeMaxSpoolTransmit(pDrv, pTestCfg, pLog, 
			uiDelay, ecIDMaxSpoolTransmit,
			uiNewdMaxSpoolTransmit, uiCurrMaxSpoolTransmit))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed");
			return false;
		}		
	}

	guiMessageBox4();
	
	//get current value of SV GemSpoolCountTotal.
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request the value of SV GemSpoolCountTotal");
	SECS_U4 svIDSpoolCountTotal = equipDB.getVarID(SV_GEM_SPOOLCOUNTTOTAL);
	SECS_U4 svValSpoolCountTotal = -1;
	if(!gsv( pDrv,  pTestCfg,  pLog, svIDSpoolCountTotal,
		svValSpoolCountTotal))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed");
		return false;
	}
	
	pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "GemSpoolCountTotal is %d", 
		svValSpoolCountTotal);

	// 10 Remote, local messages and Spooling activated message
	if(svValSpoolCountTotal != 11) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, "GemSpoolCountTotal contains incorrect value");
		return false;
	}

	CEID nIDSpoolState;	
	try
	{
		nIDSpoolState = equipDB.getVarID(SV_GEM_SPOOL_UNLOAD_SUBSTATE);
	}
	catch (cgem::CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
		throw;
	}	
	
	//transmit data
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstWaitSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstWaitSF.push_back(pSF);
	unsigned long ulWaitS6F11= pTestCfg->getWaitSF();
	prepareWait(lstWaitSF, ulWaitS6F11, custProc, lockParam);
	SECS_U1 RODSD = 0;
	if(!rodsd(pDrv, pTestCfg, pLog, RODSD))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);														
		return false;
	}

	SECS_U4 ulRecvID;
	int iLocalCounter = 0; 
	do
	{
		if (ts(pDrv,pTestCfg,pLog,ulRecvID,custProc, lockParam))
		{
			iLocalCounter++;	
			releaseProcessFinishedSemaphore(lockParam);												
		}
		else
		{
			releaseProcessFinishedSemaphore(lockParam);	
			break;
		}
	}while(iLocalCounter < 5);   

	if(!ts(pDrv,pTestCfg,pLog,ulRecvID,custProc, lockParam, false))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);												
		return false;
	}
	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);												
	
	if (iLocalCounter > 5)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Transmitted messaged count"
			" exceeds the GemMaxSpoolTransmit");
		return false;
	}
	// check spool status is NoSpoolOutput
	SECS_U1 uiSpoolState ;
	if(!gsv(pDrv,pTestCfg,pLog,nIDSpoolState,uiSpoolState))
	{
		return false;
	}
	if(uiSpoolState != 5)// SpoolUnloadSubState = 5 if  NoSpoolOutput
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
			"Incorrect value for GemSpoolUnloadSubstate"
			" GemSpoolUnloadSubstate should be No Spool Output i.e. 5");
		return false;
	}
	
	//set the value of GemMaxSpoolTransmit back
	pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Set the value of GemMaxSpoolTransmit back");
	mapU4toU4 mapECIDtoECV;
	mapECIDtoECV.clear();
	mapECIDtoECV.insert(mapU4toU4::value_type(ecIDMaxSpoolTransmit,
		uiCurrMaxSpoolTransmit));
	if(!sec(pDrv,pTestCfg,pLog,mapECIDtoECV,uiDelay))
	{
		return false;
	}

	//check SpoolCountActual
	pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Request the value of SV GemSpoolCountActual");
	SECS_U4 svIDSpoolCountActual = equipDB.getVarID(SV_GEM_SPOOLCOUNTACTUAL);
	SECS_U4 svValSpoolCountActual = -1;
	if(!gsv( pDrv,  pTestCfg,  pLog, svIDSpoolCountActual,
		svValSpoolCountActual))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "GemSpoolCountActual is %d", 
		svValSpoolCountActual);
	if(svValSpoolCountActual != svValSpoolCountTotal - 5)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			"GemSpoolCountActual contains incorrect value");
		return false;
	}

	//purge the spool	
	pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Purge the spool");
	RODSD = 1;
	if(!rodsd(pDrv, pTestCfg, pLog, RODSD))
	{
		return false;
	}
	return true;

}