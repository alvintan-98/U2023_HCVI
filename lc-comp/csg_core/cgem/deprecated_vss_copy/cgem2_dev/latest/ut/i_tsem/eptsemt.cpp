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
//  Description:    EPTSEMT - Equipment processing tsem test.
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

#include "eptsemt.h"
#include "scriptutils.h"
#include "rc.h"
#include "eoote.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "EPTSEMT";
const char SCRIPT_DESC_FULL[] = "Equipment processing tsem test";

using namespace cgem;
using namespace amcl::mt;

bool eptsemt(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, 
		   unsigned long ulWaitS6F11, unsigned long ulDuration,
		   const std::vector<SECS_U4>& vCEID,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    try
    {
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		
		cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());		
		if(waitForMultipleEvents(pDrv, pTestCfg, pLog, ulWaitS6F11, vCEID, 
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
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }

    return false;   
}

bool waitForMultipleEvents(cgem::HDrv* pDrv, 
							   const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog,
							   unsigned long ulWaitS6F11,
							   const std::vector<SECS_U4>& vCEID, 
							   MultiCustomProc& custProc, 
							   MultiLockParam& lockParam)
{


	
	SECS_U4 ulRcvEventID = -1;
	const char* szRcvEventName = "";
	CDataItem diSendData;

	std::string sConfigFile = pTestCfg->getEquipConfigPath();
	cgem::EquipDB equipDB( sConfigFile.c_str() );	

	SMsg msgRecv;
	std::vector<SECS_U4>::const_iterator iter;
	for(iter = vCEID.begin(); iter != vCEID.end(); ++iter)
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Waiting for collection event %d", 
			(*iter));

		if(!waitCustom(custProc, lockParam, msgRecv))
		{
			cancelWait(custProc, lockParam);
			releaseProcessFinishedSemaphore(lockParam);					

			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Not all expected events are received", SCRIPT_DESC_BRIEF);
			
			return false;
		}

		if ((msgRecv.m_S == 6 ) && (msgRecv.m_F == 11 ))
		{
			CDataItem diSendData;
			CDataItem diRecvData(msgRecv.m_pBuf,msgRecv.m_BufSize);
			processS6F11(&diRecvData,diSendData,ulRcvEventID);
			char szBuf[255] = {0};
			sprintf(szBuf, "Processed S%uF%u T%u", msgRecv.m_S,
				msgRecv.m_F, msgRecv.m_T);
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, szBuf) ;
			
			szRcvEventName = equipDB.getCEName(ulRcvEventID) ;
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Received collection event %s(%d)", 
				szRcvEventName, ulRcvEventID);
			
			SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
				diSendData.GetBuffer(), diSendData.GetActualLength());

			if(!sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, 
				lockParam))
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);
				return false;
			}
				
			if((*iter) != 0)
			{
				if(ulRcvEventID != (*iter))
				{
					cancelWait(custProc, lockParam);
					releaseProcessFinishedSemaphore(lockParam);		
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
						"Received not expected collection event %s(%d)",
						szRcvEventName, ulRcvEventID);
					return false;
				}			
				else 
				{
					//iter points to the last element of the vector
					if(iter == vCEID.end() - 1)
					{
						cancelWait(custProc, lockParam);
						releaseProcessFinishedSemaphore(lockParam);		
						return true;

					}
				}
			}			
		}	
		releaseProcessFinishedSemaphore(lockParam);
	}
	
	cancelWait(custProc, lockParam);

	return true ;
}

bool checkTransGemReadyInitIdle(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								Logger* pLog,
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause GEMREADY event
	GuiMsgBox1(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_GEMREADY, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//check operation completion successfulness for command START-EXEC
	GuiMsgBox3("START-EXEC");

	//change state from GEMREADY to GemProcessStateChange. 
	//send remote START-EXEC. Wait for event GemProcessStateChange.
	if(!waitForCEEventsAfterSTARTEXEC(pDrv, pTestCfg, pLog, 
		custProc, lockParam))
	{
		return false;
	}
	return true;
}
bool checkTransGemReadyInitInitWithAlarms(HDrv* pDrv, 
										  const TestCfgItem* pTestCfg, 
										  Logger* pLog,
										  MultiCustomProc& custProc, 
										  MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause GEMREADY event
	GuiMsgBox1(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_GEMREADY, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//check operation completion successfulness for command START-EXEC
	GuiMsgBox3("START-EXEC", false);

	//change state from GEMREADY to GemProcessStateChange. 
	//send remote START-EXEC. Wait for event GemProcessStateChange.
	if(!waitForCEEventsAfterSTARTEXEC(pDrv, pTestCfg, pLog, 
		custProc, lockParam, false))
	{
		return false;
	}
	return true;
}

bool checkTransStartingAtGemReady(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtGemReady started");
	//change state from GEMREADY to IDLE.
	if(!checkTransGemReadyInitIdle(pDrv, pTestCfg, pLog, custProc, lockParam))
	{

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransGemReadyInitIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtGemReady failed");
		return false;
	}
	
	//change state from GEMREADY to INIT_WITH_ALARMS
	if(!checkTransGemReadyInitInitWithAlarms(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransGemReadyInitInitWithAlarms failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtGemReady failed");
		return false;
	}

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtGemReady passed");
	return true;
}
bool checkTransIdleSettingUpReady(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								Logger* pLog,
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Idle event
	GuiMsgBox4(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_IDLE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//delete a PP with PPID1 if exists
	GuiMsgBox7();
	
	//create a PP with PPID1
	GuiMsgBox5(ulWaitS6F11);
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_PPCHANGE_EVENT, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}
	
	//check operation completion successfulness for command PP-SELECT
	GuiMsgBox3("PP-SELECT");

	//change state from IDLE to GemProcessStateChange.
	//send remote PP_SELECT. Wait for event GemProcessStateChange.
	if(!waitForCEEventsAfterPPSELECT(pDrv, pTestCfg, pLog, 
		custProc, lockParam))
	{
		return false;
	}
	
	return true;
}
bool checkTransIdleIdleWithAlarms(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog,
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Idle event
	GuiMsgBox4(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_IDLE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}


	//check operation completion successfulness for command PP-SELECT
	GuiMsgBox3("PP-SELECT", false);

	//change state from IDLE to GemProcessStateChange.
	//send remote PP_SELECT. Wait for event GemProcessStateChange.
	if(!waitForCEEventsAfterPPSELECT(pDrv, pTestCfg, pLog, 
		custProc, lockParam, false))
	{
		return false;
	}



	return true;
}
bool checkTransIdleGemReady(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog,
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Idle event
	GuiMsgBox4(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_IDLE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}


	//check operation completion successfulness for command STOP-EXEC
	GuiMsgBox3("STOP-EXEC");

	//change state from IDLE to GemProcessStateChange.
	//send remote PP_SELECT. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterSTOPEXEC(pDrv, pTestCfg, pLog, 
		custProc, lockParam, true))
	{
		return false;
	}

	return true;
}
bool checkTransStartingAtIdle(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtIdle started");
	//change state from IDLE to READY.
	if(!checkTransIdleSettingUpReady(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransIdleSettingUpReady failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtIdle failed");
		return false;
	}

	//change state from IDLE to IDLE_WITH_ALARMS
	if(!checkTransIdleIdleWithAlarms(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransIdleIdleWithAlarms failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtIdle failed");
		return false;
	}

	//change state from IDLE to GEM READY
	if(!checkTransIdleGemReady(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransIdleGemReady failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtIdle failed");
		return false;
	}
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtIdle passed");
	return true;
}

bool checkTransIdleWithAlarmsIdle(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								Logger* pLog,
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause IdleWithAlarms event
	GuiMsgBox9(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_IDLEWITHALARMS, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//clear alarm
	GuiMsgBox10();

	//wait for specified events after clearing alarm
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::vector<SECS_U4> vCEID;	
	SECS_U4 uiVID = 0;
	vCEID.push_back(uiVID);
	vCEID.push_back(equipDB.getCEID(CE_GEM_IDLE));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		 vCEID, custProc, lockParam))
	{
		return false;
	}	

	return true;
}
bool checkTransStartingAtIdleWithAlarms(HDrv* pDrv, 
										const TestCfgItem* pTestCfg, 
										Logger* pLog, 
										MultiCustomProc& custProc, 
										MultiLockParam& lockParam)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtIdleWithAlarms started");
	//change state from IDLE_WITH_ALARMS to IDLE.
	if(!checkTransIdleWithAlarmsIdle(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransIdleWithAlarmsIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtIdleWithAlarms failed");
		return false;
	}
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtIdleWithAlarms passed");
	return true;
}

bool checkTransStartingAtReady(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							  Logger* pLog, 
							  MultiCustomProc& custProc, 
							  MultiLockParam& lockParam)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtReady started");
	//change state from READY to READY
	if(!checkTransReadyExecutingReady(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransReadyExecutingReady failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtReady failed");
		return false;
	}

	//change state from READY TO PAUSED
	if(!checkTransReadyPausingPaused(pDrv, pTestCfg, pLog, custProc, lockParam))
	{

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransReadyPausingPaused failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtReady failed");
		return false;
	}

	//change state from READY to ALARM PAUSED
	if(!checkTransReadyAlarmPaused(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransReadyAlarmPaused failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtReady failed");
		return false;
	}

	//change state from READY to IDLE through STOPPING
	if(!checkTransReadyStoppingIdle(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransReadyStoppingIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtReady failed");
		return false;
	}

	//change state from READY to IDLE through ABORTING
	if(!checkTransReadyAbortingIdle(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransReadyAbortingIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtReady failed");
		return false;
	}
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtReady passed");
	return true;
}
bool checkTransReadyExecutingReady(HDrv* pDrv, 
										const TestCfgItem* pTestCfg, 
										Logger* pLog, 
										MultiCustomProc& custProc, 
										MultiLockParam& lockParam)
{
	
	
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//set testing mode Single
	GuiMsgBox11();
	
	//cause Ready event
	GuiMsgBox12(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_PROCESSREADY, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}
	
	//go Remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//check operation completion successfulness for command START
	GuiMsgBox3("START");


	//change state from READY to GemProcessStateChange.
	//send remote START. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterSTART(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}
	return true;
}

bool checkTransReadyPausingPaused(HDrv* pDrv, 
								   const TestCfgItem* pTestCfg, 
								   Logger* pLog, 
								   MultiCustomProc& custProc, 
								   MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Ready event
	GuiMsgBox12(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_PROCESSREADY, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go Remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//check operation completion successfulness for command STOP
	GuiMsgBox3("STOP");

	//change state from READY to GemProcessStateChange.
	//send remote STOP. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterSTOP(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}
	return true;
}
bool checkTransReadyAlarmPaused(HDrv* pDrv, 
								  const TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Ready event
	GuiMsgBox12(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_PROCESSREADY, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go Remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//clear check operation completion successfulness for command PAUSE
	GuiMsgBox3("PAUSE", false);

	//change state from READY to ALARM-PAUSED.
	//send remote PAUSE. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterPAUSE(pDrv, pTestCfg, pLog, custProc, lockParam, 
		false))
	{
		return false;
	}
	return true;
}

bool checkTransReadyStoppingIdle(HDrv* pDrv, 
								const TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Ready event
	GuiMsgBox12(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_PROCESSREADY, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//check operation completion successfulness for command STOP
	GuiMsgBox3("STOP");

	//change state from READY to GemProcessStateChange.
	//send remote STOP. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterSTOP(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}
	return true;
	
}

bool checkTransReadyAbortingIdle(HDrv* pDrv, 
								 const TestCfgItem* pTestCfg, 
								 Logger* pLog, 
								 MultiCustomProc& custProc, 
								 MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Ready event
	GuiMsgBox12(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_PROCESSREADY, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//go Remote
	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//set check operation completion successfulness for command ABORT
	GuiMsgBox3("ABORT");

	//change state from READY to IDLE.
	//send remote ABORT. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterABORT(pDrv, pTestCfg, pLog, custProc, lockParam, 
		true))
	{
		return false;
	}
	return true;
}
bool checkTransStartingAtAlarmPaused(HDrv* pDrv, 
									 const TestCfgItem* pTestCfg, 
									 Logger* pLog, 
									 MultiCustomProc& custProc, 
									 MultiLockParam& lockParam)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtAlarmPaused started");
	//change state from ALARM PAUSED to PAUSED
	if(!checkTransAlarmPausedPaused(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransAlarmPausedPaused failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtAlarmPaused failed");
		return false;
	}

	//change state from ALARM PAUSED TO IDLE, through STOPPING
	if(!checkTransAlarmPausedStoppingIdle(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransAlarmPausedStoppingIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtAlarmPaused failed");
		return false;
	}

	//change state from ALARM PAUSED to IDLE, through ABORTING
	if(!checkTransAlarmPausedAbortingIdle(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransAlarmPausedAbortingIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtAlarmPaused failed");
		return false;
	}

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtAlarmPaused passed");
	return true;
}
bool checkTransAlarmPausedPaused(HDrv* pDrv, 
							const TestCfgItem* pTestCfg, 
							Logger* pLog, 
							MultiCustomProc& custProc, 
							MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause AlarmPaused event
	GuiMsgBox13(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_ALARMPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}


	//clear alarm
	GuiMsgBox10();


	//wait for specified events after clearing alarm
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::vector<SECS_U4> vCEID;	

	SECS_U4 uiVID = 0;
	vCEID.push_back(uiVID);
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQPAUSED));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	
	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}	

	return true;
}
bool checkTransAlarmPausedStoppingIdle(HDrv* pDrv, 
									   const TestCfgItem* pTestCfg, 
									   Logger* pLog, 
									   MultiCustomProc& custProc, 
									   MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause AlarmPaused event
	GuiMsgBox13(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_ALARMPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//clear alarm
	GuiMsgBox10();

	
	//check operation completion successfulness for command STOP
	GuiMsgBox3("STOP");

	//change state from Alarm Paused to GemProcessStateChange.
	//send remote STOP. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterSTOP(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}

	return true;
}

bool checkTransAlarmPausedAbortingIdle(HDrv* pDrv, 
									   const TestCfgItem* pTestCfg, 
									   Logger* pLog, 
									   MultiCustomProc& custProc, 
									   MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause AlarmPaused event
	GuiMsgBox13(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_ALARMPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	//clear alarm
	GuiMsgBox10();


	//check operation completion successfulness for command STOP
	GuiMsgBox3("ABORT");

	//change state from Alarm Paused to GemProcessStateChange.
	//send remote ABORT. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterABORT(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}

	return true;
}

bool checkTransStartingAtPaused(HDrv* pDrv, 
									 const TestCfgItem* pTestCfg, 
									 Logger* pLog, 
									 MultiCustomProc& custProc, 
									 MultiLockParam& lockParam)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtPaused started");
	//change state from PAUSED to READY
	if(!checTransPausedCheckingReady(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checTransPausedCheckingReady failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtPaused failed");
		return false;
	}
	
	//change state from PAUSED to SETTING UP
	if(!checTransPausedCheckingSettingUp(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checTransPausedCheckingSettingUp failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtPaused failed");
		return false;
	}

	//change state from PAUSED to EXECUTING
	if(!checTransPausedCheckingExecuting(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checTransPausedCheckingExecuting failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtPaused failed");
		return false;
	}
	//change state from  PAUSED to ALARM PAUSED
	if(!checkTransPausedCheckingAlarmPaused(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransPausedCheckingAlarmPaused failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtPaused failed");
		return false;
	}

	//change state from PAUSED to IDLE, through ABORTING
	if(!checkTransPausedAbortingIdle(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransPausedAbortingIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtPaused failed");
		return false;
	}
	//change state from PAUSED to IDLE, through STOPPING
	if(!checkTransPausedStoppingIdle(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransPausedStoppingIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtPaused failed");
		return false;
	}

	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtPaused passed");
	return true;
}

bool checTransPausedCheckingReady(HDrv* pDrv, 
								   const TestCfgItem* pTestCfg, 
								   Logger* pLog, 
								   MultiCustomProc& custProc, 
								   MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Paused event when equipment is in Ready
	GuiMsgBox16(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_EQPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	
	//check operation completion successfulness for command RESUME
	GuiMsgBox3("RESUME");

	//change state from Paused to READY.
	//send remote RESUME. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterRESUME(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}

	return true;
}
bool checTransPausedCheckingSettingUp(HDrv* pDrv, 
									  const TestCfgItem* pTestCfg, 
									  Logger* pLog, 
									  MultiCustomProc& custProc, 
									  MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Paused event when equipment is in Setting Up
	GuiMsgBox17(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_EQPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}


	//check operation completion successfulness for command RESUME
	GuiMsgBox3("RESUME");

	//change state from Paused to READY.
	//send remote RESUME. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterRESUME(pDrv, pTestCfg, pLog, custProc, lockParam,
		true, _SETTING_UP))
	{
		return false;
	}

	return true;
}
bool checTransPausedCheckingExecuting(HDrv* pDrv, 
									  const TestCfgItem* pTestCfg, 
									  Logger* pLog, 
									  MultiCustomProc& custProc,
									  MultiLockParam& lockParam)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Paused event when equipment is in Executing
	GuiMsgBox18(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_EQPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}


	//check operation completion successfulness for command RESUME
	GuiMsgBox3("RESUME");

	//change state from Paused to Executing.
	//send remote RESUME. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterRESUME(pDrv, pTestCfg, pLog, custProc, lockParam,
		true, _EXECUTING))
	{
		return false;
	}

	return true;
}
bool checkTransPausedCheckingAlarmPaused(HDrv* pDrv, 
										const TestCfgItem* pTestCfg, 
										Logger* pLog, 
										MultiCustomProc& custProc, 
										MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Paused event
	GuiMsgBox14(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_EQPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}


	//check operation completion successfulness for command PAUSE
	GuiMsgBox3("RESUME", false);

	//change state from Paused to READY.
	//send remote RESUME. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterRESUME(pDrv, pTestCfg, pLog, custProc, lockParam, 
		false))
	{
		return false;
	}
	return true;
}

bool checkTransPausedAbortingIdle(HDrv* pDrv, 
								 const TestCfgItem* pTestCfg, 
								 Logger* pLog, 
								 MultiCustomProc& custProc, 
								 MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Paused event
	GuiMsgBox14(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_EQPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	
	//check operation completion successfulness for command STOP
	GuiMsgBox3("ABORT");

	//change state from Paused to GemProcessStateChange.
	//send remote ABORT. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterABORT(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}


	return true;
}

bool checkTransPausedStoppingIdle(HDrv* pDrv, 
								  const TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Paused event
	GuiMsgBox14(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_EQPAUSED, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}

	GuiMsgBox2();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEMCONTROLSTATE_REMOTE, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}


	//check operation completion successfulness for command STOP
	GuiMsgBox3("STOP");

	//change state from Paused to GemProcessStateChange.
	//send remote STOP. Wait for event CE_GEM_PROCESSSTATECHANGE
	if(!waitForCEEventsAfterSTOP(pDrv, pTestCfg, pLog, custProc, lockParam))
	{
		return false;
	}

	return true;
}
bool checkTransStartingAtInitWithAlarms(HDrv* pDrv, 
										const TestCfgItem* pTestCfg, 
										Logger* pLog, 
										MultiCustomProc& custProc, 
										MultiLockParam& lockParam)
{
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtInitWithAlarms started");
	//change state from INIT_WITH_ALARMS to IDLE
	if(!checkTransInitWithAlarmsIdle(pDrv, pTestCfg, pLog, custProc, 
		lockParam))
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransInitWithAlarmsIdle failed");
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF,
			"Subscript checkTransStartingAtInitWithAlarms failed");
		return false;
	}
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, 
		"SubScript checkTransStartingAtInitWithAlarms passed");
	return true;

}

bool checkTransInitWithAlarmsIdle(HDrv* pDrv, 
								  const TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam)
{
	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	//cause Init_With_Alarms event
	GuiMsgBox15(equipDB);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	if(!waitForEvent(pDrv, pTestCfg, pLog, 
		CE_GEM_INITWITHALARMS, ulWaitS6F11, true, custProc, lockParam))
	{
		return false;
	}
	
	//clear alarm
	GuiMsgBox10();

	//wait for specified events after clearing alarm
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::vector<SECS_U4> vCEID;	
	SECS_U4 uiVID = 0;
	vCEID.push_back(uiVID);
	vCEID.push_back(equipDB.getCEID(CE_GEM_INIT));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	vCEID.push_back(equipDB.getCEID(CE_GEM_IDLE));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}	


	return true;
}


bool waitForCEEventsAfterSTART(HDrv* pDrv, 
							 const TestCfgItem* pTestCfg, 
							 Logger* pLog, 
							 MultiCustomProc& custProc, 
							 MultiLockParam& lockParam,
							 bool bOpCompleteStatus)
{

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);

	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDStart = "START";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDStart.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStart, lstParams, true, true))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}
	std::vector<SECS_U4> vCEID;
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTART_PROCESS));
	vCEID.push_back(equipDB.getCEID(CE_GEM_EXECUTING));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	if(bOpCompleteStatus)//START command is completed successfully
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTART_END));
		vCEID.push_back(equipDB.getCEID(CE_GEM_DUTRESULT));
		vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSREADY));
	}
	else //START command is completed unsuccessfully
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTART_FAILED));
		vCEID.push_back(equipDB.getCEID(CE_GEM_ALARMPAUSED));
	}
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(!eptsemt(pDrv, pTestCfg, pLog, 120, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}

	return true;
}


bool waitForCEEventsAfterRESUME(HDrv* pDrv, 
								const TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam,
								bool bOpCompleteStatus,
								eWaitEvents eEvent)
{
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);

	unsigned long ulWaitS6F11 = pTestCfg->getStartProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDResume = "RESUME";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDResume.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDResume, lstParams, true, false))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	
	std::vector<SECS_U4> vCEID;	
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQRESUME_BEGIN));
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQCHECKING));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	if(bOpCompleteStatus)
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQRESUME_END));
		if(eEvent == _SETTING_UP)
		{
			vCEID.push_back(equipDB.getCEID(CE_GEM_SETTINGUP));
			vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
			vCEID.push_back(equipDB.getCEID(CE_GEM_PPSELECT_END));
		}
		vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSREADY));
		if(eEvent == _EXECUTING)
		{
			vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
			vCEID.push_back(equipDB.getCEID(CE_GEM_EXECUTING));			
		}
	}
	else
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQRESUME_FAILED));
		vCEID.push_back(equipDB.getCEID(CE_GEM_RESUME_FAIL01ON));
		vCEID.push_back(equipDB.getCEID(CE_GEM_ALARMPAUSED));
	}
	
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}
	return true;
}
bool waitForCEEventsAfterPAUSE(HDrv* pDrv, 
							   const TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam,
								bool bOpCompleteStatus)
{

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);


	unsigned long ulWaitS6F11 = pTestCfg->getStopProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDPause = "PAUSE";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDPause.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDPause, lstParams, true, false))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	std::vector<SECS_U4> vCEID;
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQPAUSE_BEGIN));
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQPAUSING));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	if(bOpCompleteStatus)
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQPAUSE_END));
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQPAUSED));
	}
	else
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQPAUSE_FAILED));
		vCEID.push_back(equipDB.getCEID(CE_GEM_PAUSE_FAIL01ON));
		vCEID.push_back(equipDB.getCEID(CE_GEM_ALARMPAUSED));
	}
	
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	
	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}
	return true;
}

bool waitForCEEventsAfterSTOP(HDrv* pDrv, 
							  const TestCfgItem* pTestCfg, 
							  Logger* pLog, 
							  MultiCustomProc& custProc, 
							  MultiLockParam& lockParam)
{

	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);


	unsigned long ulWaitS6F11 = pTestCfg->getStopProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDStop = "STOP";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDStop.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStop, lstParams, true, false))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	std::vector<SECS_U4> vCEID;
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTOP_BEGIN));
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTOPPING));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTOP_PROCESS));
	vCEID.push_back(equipDB.getCEID(CE_GEM_IDLE));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}
	return true;
}
bool waitForCEEventsAfterSTOPEXEC(HDrv* pDrv, 
								  const TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam,
								  bool bOpCompleteStatus)
{
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);


	unsigned long ulWaitS6F11 = pTestCfg->getStopProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDStopExec = "STOP-EXEC";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDStopExec.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStopExec, lstParams, true, false))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());


	std::vector<SECS_U4> vCEID;
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTOPEXEC_BEGIN));

	if(bOpCompleteStatus)
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTOPEXEC_END));
		vCEID.push_back(equipDB.getCEID(CE_GEM_GEMREADY));
	}
	else
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTOPEXEC_FAILED));
		vCEID.push_back(equipDB.getCEID(CE_GEM_IDLEWITHALARMS));
	}
	
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}
	return true;
}
bool waitForCEEventsAfterSTARTEXEC(HDrv* pDrv, 
									const TestCfgItem* pTestCfg, 
									Logger* pLog, 
									MultiCustomProc& custProc, 
									MultiLockParam& lockParam,
									bool bOpCompleteStatus)
{
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);


	unsigned long ulWaitS6F11 = pTestCfg->getStartProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDStopExec = "START-EXEC";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDStopExec.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDStopExec, lstParams, true, false))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	std::vector<SECS_U4> vCEID;
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTARTEXEC_BEGIN));
	vCEID.push_back(equipDB.getCEID(CE_GEM_INIT));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	if(bOpCompleteStatus)
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTARTEXEC_END));
		vCEID.push_back(equipDB.getCEID(CE_GEM_IDLE));
	}
	else
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQSTARTEXEC_FAILED));
		vCEID.push_back(equipDB.getCEID(CE_GEM_TESTER_EXEC_INIT_01ON));		
		vCEID.push_back(equipDB.getCEID(CE_GEM_INITWITHALARMS));
	}

	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}
	return true;
}
bool waitForCEEventsAfterABORT(HDrv* pDrv, 
							   const TestCfgItem* pTestCfg, 
							   Logger* pLog, 
							   MultiCustomProc& custProc, 
							   MultiLockParam& lockParam,
							   bool bOpCompleteStatus)
{
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);


	unsigned long ulWaitS6F11 = pTestCfg->getStopProcessTimer();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDAbort = "ABORT";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDAbort.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	if(!rc(pDrv, pTestCfg, pLog, sRCMDAbort, lstParams, true, false))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());

	std::vector<SECS_U4> vCEID;
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQABORT_BEGIN));
	vCEID.push_back(equipDB.getCEID(CE_GEM_EQABORTING));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	if(bOpCompleteStatus)
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQABORT_END));
		vCEID.push_back(equipDB.getCEID(CE_GEM_IDLE));
	}
	else
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_EQABORT_FAILED));
		vCEID.push_back(equipDB.getCEID(CE_GEM_IDLE));
		vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));		
		vCEID.push_back(equipDB.getCEID(CE_GEM_IDLEWITHALARMS));
	}
	
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
	
	

	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}
	return true;	
}

bool waitForCEEventsAfterPPSELECT(HDrv* pDrv, 
								  const TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam,
								  bool bOpCompleteStatus)
{
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);


	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);

	std::string sRCMDPPSelect = "PP-SELECT";
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Remote Command %s", 
		sRCMDPPSelect.c_str());

	std::list<std::pair<std::string , std::string > > lstParams;
	std::pair<std::string, std::string> prCmdParam;
	prCmdParam.first = CPARAM_PROCESSPROGRAMID;
	prCmdParam.second = "PPID1";
	lstParams.push_back(prCmdParam);
	if(!rc(pDrv, pTestCfg, pLog, sRCMDPPSelect, lstParams, true, true))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);	
		return false;
	}

	cgem::EquipCfg equipDB(pTestCfg->getEquipConfigPath());


	std::vector<SECS_U4> vCEID;
	vCEID.push_back(equipDB.getCEID(CE_GEM_PPSELECT_BEGIN));
	vCEID.push_back(equipDB.getCEID(CE_GEM_SETTINGUP));
	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));

	if(bOpCompleteStatus)
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_PPSELECT_END));
		vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSREADY));
	}
	else
	{
		vCEID.push_back(equipDB.getCEID(CE_GEM_PPSELECT_FAILED));
		vCEID.push_back(equipDB.getCEID(CE_GEM_IDLE));	
		vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));
		vCEID.push_back(equipDB.getCEID(CE_GEM_PPSELECT_FAIL01ON));		
		vCEID.push_back(equipDB.getCEID(CE_GEM_IDLEWITHALARMS));
	}

	vCEID.push_back(equipDB.getCEID(CE_GEM_PROCESSSTATECHANGE));



	unsigned long ulDuration = pTestCfg->getEQMaxProcessTime();
	if(! eptsemt(pDrv, pTestCfg, pLog, ulWaitS6F11, ulDuration, 
		vCEID, custProc, lockParam))
	{
		return false;
	}


	return true;	
}

void GuiMsgBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox(NULL, sMsgBoxText.c_str(), "Set Equipment" , MB_OK);
}
void GuiMsgBox1(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_GEMREADY ,
		equipCfg.getCEID(CE_GEM_GEMREADY),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}

void GuiMsgBox2()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Online/Remote.\n", 
		"Click OK BEFORE going to the Remote State.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox3(const char* szCmd, bool bSetNormalCompletion)
{
	char szMsgboxText[1024] = {0};
	if(bSetNormalCompletion)
	{
		sprintf(szMsgboxText, 
			"Set check Operation Completion Successfulness for %s command.\n%s",
			szCmd, 
			"Click OK AFTER performing the following changes.\n");
	}
	else
	{
		sprintf(szMsgboxText,
			"Clear check Operation Completion Successfulness for %s command.\n%s",
			szCmd, 
			"Click OK AFTER performing the following changes.\n");

	}

	MessageBox(NULL, szMsgboxText, "Set cgemSIM options" ,MB_OK);
}
void GuiMsgBox4(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_IDLE ,
		equipCfg.getCEID(CE_GEM_IDLE),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox5(unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s%s%d)\n",
		"Create a Process program with PPID1 on equipment.\n", 
		"(Note that PP name is case sensitive).\n",
		"Click OK BEFORE creating PP.\n",
		"(Timeout = " ,
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}


void GuiMsgBox7()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%",
		"Delete Process program with PPID1 on equipment if exists.\n", 
		"Click OK AFTER delete PP.");

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}


void GuiMsgBox9(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_IDLEWITHALARMS ,
		equipCfg.getCEID(CE_GEM_IDLEWITHALARMS),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox10()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s",
		"Clear Alarm.\n", 
		"Click OK BEFORE clearing.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}

void GuiMsgBox11()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s",
		"Set Testing mode - Single.\n",
		"Set Site Number = 1\n",
		"Click OK AFTER performing the following changes.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox12(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_PROCESSREADY,
		equipCfg.getCEID(CE_GEM_PROCESSREADY),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox13(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_ALARMPAUSED,
		equipCfg.getCEID(CE_GEM_ALARMPAUSED),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox14(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_EQPAUSED,
		equipCfg.getCEID(CE_GEM_EQPAUSED),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}

void GuiMsgBox15(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_INITWITHALARMS,
		equipCfg.getCEID(CE_GEM_INITWITHALARMS),
		" collection event.\n",		
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox16(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s\n%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_EQPAUSED,
		equipCfg.getCEID(CE_GEM_EQPAUSED),
		" collection event when equipment is in ",		
		CE_GEM_PROCESSREADY,
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox17(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s\n%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_EQPAUSED,
		equipCfg.getCEID(CE_GEM_EQPAUSED),
		" collection event when equipment is in ",		
		CE_GEM_SETTINGUP,
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}
void GuiMsgBox18(const cgem::EquipCfg& equipCfg)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s(%d)%s%s\n%s",
		"Prepare process to start.\n", 
		"Cause the ",
		CE_GEM_EQPAUSED,
		equipCfg.getCEID(CE_GEM_EQPAUSED),
		" collection event when equipment is in ",		
		CE_GEM_EXECUTING,
		"Click OK BEFORE proceeding.\n"
		);

	MessageBox(NULL, szMsgboxText, "Set Equipment" ,MB_OK);
}