#ifndef eptsemt_h_included
#define eptsemt_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eptsemt.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/3/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EPTSEMT - Equipment processing tsem test..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/3/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
#include "scriptutils.h"
#include "EquipCfg.h"

bool waitForMultipleEvents(cgem::HDrv* pDrv, 
						   const cgem::TestCfgItem* pTestCfg, 
						   Logger* pLog,
						   unsigned long ulWaitS6F11,
						   const std::vector<SECS_U4>& vCEID, 
						   MultiCustomProc& custProc, 
						   MultiLockParam& lockParam);

bool eptsemt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			Logger* pLog,unsigned long ulWaitS6F11, unsigned long ulDuration,
			const std::vector<SECS_U4>& vCEID,
			MultiCustomProc& custProc, MultiLockParam& lockParam);


//Main transition checking functions
bool checkTransStartingAtGemReady(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog,
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);
bool checkTransStartingAtIdle(cgem::HDrv* pDrv, 
								 const cgem::TestCfgItem* pTestCfg, 
								 Logger* pLog, 
								 MultiCustomProc& custProc, 
								 MultiLockParam& lockParam);
bool checkTransStartingAtReady(cgem::HDrv* pDrv, 
							   const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog, 
							   MultiCustomProc& custProc, 
							   MultiLockParam& lockParam);
bool checkTransStartingAtAlarmPaused(cgem::HDrv* pDrv, 
									 const cgem::TestCfgItem* pTestCfg, 
									 Logger* pLog, 
									 MultiCustomProc& custProc, 
									 MultiLockParam& lockParam);
bool checkTransStartingAtPaused(cgem::HDrv* pDrv, 
								const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam);
bool checkTransStartingAtInitWithAlarms(cgem::HDrv* pDrv, 
										const cgem::TestCfgItem* pTestCfg, 
										Logger* pLog, 
										MultiCustomProc& custProc, 
										MultiLockParam& lockParam);
//Transition checking functions
bool checkTransGemReadyInitIdle(cgem::HDrv* pDrv, 
								const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog,
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam);
bool checkTransGemReadyInitInitWithAlarms(cgem::HDrv* pDrv, 
										  const cgem::TestCfgItem* pTestCfg, 
										  Logger* pLog,
										  MultiCustomProc& custProc, 
										  MultiLockParam& lockParam);
bool checkTransIdleSettingUpReady(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog,
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);
bool checkTransIdleIdleWithAlarms(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog,
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);
bool checkTransIdleGemReady(cgem::HDrv* pDrv, 
							const cgem::TestCfgItem* pTestCfg, 
							Logger* pLog,
							MultiCustomProc& custProc, 
							MultiLockParam& lockParam);
bool checkTransStartingAtIdleWithAlarms(cgem::HDrv* pDrv, 
										const cgem::TestCfgItem* pTestCfg, 
										Logger* pLog, 
										MultiCustomProc& custProc, 
										MultiLockParam& lockParam);
bool checkTransIdleWithAlarmsIdle(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog,
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);
bool checkTransReadyExecutingReady(cgem::HDrv* pDrv, 
								   const cgem::TestCfgItem* pTestCfg, 
								   Logger* pLog, 
								   MultiCustomProc& custProc, 
								   MultiLockParam& lockParam);
bool checkTransReadyPausingPaused(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);
bool checkTransReadyAlarmPaused(cgem::HDrv* pDrv, 
								const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam);

bool checkTransReadyStoppingIdle(cgem::HDrv* pDrv, 
								 const cgem::TestCfgItem* pTestCfg, 
								 Logger* pLog, 
								 MultiCustomProc& custProc, 
								 MultiLockParam& lockParam);

bool checkTransReadyAbortingIdle(cgem::HDrv* pDrv, 
								 const cgem::TestCfgItem* pTestCfg, 
								 Logger* pLog, 
								 MultiCustomProc& custProc, 
								 MultiLockParam& lockParam);
bool checkTransAlarmPausedPaused(cgem::HDrv* pDrv, 
							const cgem::TestCfgItem* pTestCfg, 
							Logger* pLog, 
							MultiCustomProc& custProc, 
							MultiLockParam& lockParam);
bool checkTransAlarmPausedStoppingIdle(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);

bool checkTransAlarmPausedAbortingIdle(cgem::HDrv* pDrv, 
									   const cgem::TestCfgItem* pTestCfg, 
									   Logger* pLog, 
									   MultiCustomProc& custProc, 
									   MultiLockParam& lockParam);
bool checTransPausedCheckingReady(cgem::HDrv* pDrv, 
								   const cgem::TestCfgItem* pTestCfg, 
								   Logger* pLog, 
								   MultiCustomProc& custProc, 
								   MultiLockParam& lockParam);
bool checTransPausedCheckingSettingUp(cgem::HDrv* pDrv, 
									  const cgem::TestCfgItem* pTestCfg, 
									  Logger* pLog, 
									  MultiCustomProc& custProc, 
									  MultiLockParam& lockParam);
bool checTransPausedCheckingExecuting(cgem::HDrv* pDrv, 
									  const cgem::TestCfgItem* pTestCfg, 
									  Logger* pLog, 
									  MultiCustomProc& custProc,
									  MultiLockParam& lockParam);
bool checkTransPausedCheckingAlarmPaused(cgem::HDrv* pDrv, 
										const cgem::TestCfgItem* pTestCfg, 
										Logger* pLog, 
										MultiCustomProc& custProc, 
										MultiLockParam& lockParam);
bool checkTransPausedAbortingIdle(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);
bool checkTransPausedStoppingIdle(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);

bool checkTransInitWithAlarmsIdle(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam);

//functions to wait for events after remote commands
enum eWaitEvents
{
	_READY,
	_SETTING_UP,
	_EXECUTING
};

bool waitForCEEventsAfterSTART(cgem::HDrv* pDrv, 
							   const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog, 
							   MultiCustomProc& custProc, 
							   MultiLockParam& lockParam,
							   bool bOpCompleteStatus = true);
bool waitForCEEventsAfterRESUME(cgem::HDrv* pDrv, 
								const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam,
								bool bOpCompleteStatus = true,
								eWaitEvents eEvent = _READY);
bool waitForCEEventsAfterPAUSE(cgem::HDrv* pDrv, 
							   const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam,
								bool bOpCompleteStatus = true);
bool waitForCEEventsAfterSTOP(cgem::HDrv* pDrv, 
							  const cgem::TestCfgItem* pTestCfg, 
							  Logger* pLog, 
							  MultiCustomProc& custProc, 
							  MultiLockParam& lockParam);
bool waitForCEEventsAfterSTOPEXEC(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam,
								  bool bOpCompleteStatus = true);
bool waitForCEEventsAfterSTARTEXEC(cgem::HDrv* pDrv, 
									const cgem::TestCfgItem* pTestCfg, 
									Logger* pLog, 
									MultiCustomProc& custProc, 
									MultiLockParam& lockParam,
									bool bOpCompleteStatus = true);
bool waitForCEEventsAfterABORT(cgem::HDrv* pDrv, 
								const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog, 
								MultiCustomProc& custProc, 
								MultiLockParam& lockParam,
								 bool bOpCompleteStatus = true);
bool waitForCEEventsAfterPPSELECT(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, 
								  MultiCustomProc& custProc, 
								  MultiLockParam& lockParam,
								  bool bOpCompleteStatus = true);
//Messagebox functions
void GuiMsgBox0();
void GuiMsgBox1(const cgem::EquipCfg& equipCfg);
void GuiMsgBox2();
void GuiMsgBox3(const char* szCmd, bool bSetNormalCompletion = true);
void GuiMsgBox4(const cgem::EquipCfg& equipCfg);
void GuiMsgBox5(unsigned long ulTimeout);
void GuiMsgBox7();
void GuiMsgBox9(const cgem::EquipCfg& equipCfg);
void GuiMsgBox10();
void GuiMsgBox11();
void GuiMsgBox12(const cgem::EquipCfg& equipCfg);
void GuiMsgBox13(const cgem::EquipCfg& equipCfg);
void GuiMsgBox14(const cgem::EquipCfg& equipCfg);
void GuiMsgBox15(const cgem::EquipCfg& equipCfg);
void GuiMsgBox16(const cgem::EquipCfg& equipCfg);
void GuiMsgBox17(const cgem::EquipCfg& equipCfg);
void GuiMsgBox18(const cgem::EquipCfg& equipCfg);

#endif // #ifndef eptsemt_h_included
